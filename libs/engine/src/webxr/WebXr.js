// The browser's side of HeadsetWebXr.cpp. Linked in with --js-library, which builds only what C++ calls.
addToLibrary({
    $webXr__deps: ['$GL', 'emscripten_pause_main_loop', 'emscripten_resume_main_loop', 'webXrRunFrame'],
    $webXr: {
        isWanted: false, // Between the game starting VR and stopping it
        isRefused: false, // This browser has no headset to offer
        isEntering: false,
        isStanding: false,
        session: null,
        space: null,
        button: null,
        layer: null, // The one whose framebuffer C++ knows by framebufferId
        framebufferId: 0,
        highest: 1, // What the newest layer was made for
        sharpness: 0, // What the headset's own size is multiplied by; 0 until its lenses are known
        frameRate: 0, // The one the game would like; 0 for none in particular
        samples: 4,
        frame: null, // Only while the game is running one
        time: 0,
        seconds: 0,
        wasRecentred: false,

        showButton() {
            const isShown = webXr.isWanted && !webXr.isRefused && !webXr.session;
            if (isShown && !webXr.button) {
                const button = document.createElement('button');
                button.id = 'enter-vr';
                button.textContent = 'Enter VR';
                button.style.cssText = 'position:fixed;right:16px;bottom:16px;padding:12px 20px;border:0;border-radius:8px;'
                    + 'background:#3f7fe0;color:#fff;font:600 17px sans-serif;cursor:pointer;z-index:1';
                button.addEventListener('click', () => {
                    button.blur(); // Or the space bar would press it again
                    webXr.enter();
                });
                document.body.appendChild(button);
                webXr.button = button;
            }
            if (webXr.button) {
                webXr.button.style.display = isShown ? 'block' : 'none';
            }
        },

        async enter() {
            if (webXr.session || webXr.isEntering) {
                return;
            }
            webXr.isEntering = true;
            let session = null;
            try {
                session = await navigator.xr.requestSession('immersive-vr', { optionalFeatures: ['local-floor'] });
                await GLctx.makeXRCompatible();
                const space = await webXr.findSpace(session);
                if (webXr.isWanted) {
                    webXr.begin(session, space);
                } else {
                    await session.end();
                }
            } catch (error) {
                console.warn(`HEADSET: couldn't enter VR: ${error.message}`);
                if (session && !webXr.session) {
                    session.end().catch(() => {});
                }
            }
            webXr.isEntering = false;
            webXr.showButton();
        },

        async findSpace(session) {
            if (webXr.isStanding) {
                try {
                    return await session.requestReferenceSpace('local-floor');
                } catch (error) {
                    console.warn("HEADSET: it doesn't know where the floor is, so the player starts at the camera's height");
                }
            }
            return session.requestReferenceSpace('local');
        },

        // Some headsets ask for far less than their screens can show
        findSharpness(layer, view) {
            const ENOUGH = 20; // Pixels for each degree seen
            const p = view.projectionMatrix;
            const degrees = (Math.atan((p[9] + 1) / p[5]) - Math.atan((p[9] - 1) / p[5])) * 180 / Math.PI;
            const given = layer.framebufferHeight / webXr.highest / degrees;
            return Math.min(Math.max(Math.round(ENOUGH / given * 20) / 20, 1), 1.25);
        },

        listFrameRates(session) {
            return session.updateTargetFrameRate ? Array.from(session.supportedFrameRates || []) : [];
        },

        askForFrameRate(session) {
            const rates = webXr.listFrameRates(session);
            if (webXr.frameRate <= 0 || rates.length === 0) {
                return;
            }
            const distance = (rate) => Math.abs(rate - webXr.frameRate);
            const nearest = rates.reduce((best, rate) => (distance(rate) < distance(best) ? rate : best));
            session.updateTargetFrameRate(nearest).catch(() => {}); // It keeps the one it has
        },

        begin(session, space) {
            webXr.makeLayer(session, webXr.highest, webXr.samples);
            webXr.askForFrameRate(session);
            session.addEventListener('end', webXr.finish);
            space.addEventListener('reset', () => {
                webXr.wasRecentred = true;
            });
            webXr.session = session;
            webXr.space = space;
            webXr.time = 0;
            // The page's own frames stop or run at another speed while the headset is in use
            _emscripten_pause_main_loop();
            session.requestAnimationFrame(webXr.runFrame);
        },

        finish() {
            webXr.nameFramebuffer(null);
            webXr.session = null;
            webXr.space = null;
            webXr.frame = null;
            webXr.showButton();
            _emscripten_resume_main_loop();
        },

        runFrame(time, frame) {
            frame.session.requestAnimationFrame(webXr.runFrame);
            webXr.seconds = webXr.time > 0 ? Math.max(time - webXr.time, 0) / 1000 : 0;
            webXr.time = time;
            webXr.frame = frame;
            _webXrRunFrame();
            webXr.frame = null;
        },

        // Drawn straight into, as a headset's own chip smooths edges for next to nothing that way
        makeLayer(session, highest, samples) {
            webXr.highest = highest;
            webXr.samples = samples;
            const layer = new XRWebGLLayer(session, GLctx, {
                antialias: samples > 1,
                framebufferScaleFactor: highest * (webXr.sharpness || 1),
                ignoreDepthValues: true,
            });
            session.updateRenderState({ baseLayer: layer });
        },

        // Gives C++ a number for the framebuffer, which the browser makes and frees itself
        nameFramebuffer(layer) {
            if (layer === webXr.layer) {
                return;
            }
            if (webXr.framebufferId) {
                GL.framebuffers[webXr.framebufferId] = null;
            }
            webXr.layer = layer;
            webXr.framebufferId = 0;
            if (layer && layer.framebuffer) {
                webXr.framebufferId = GL.getNewId(GL.framebuffers);
                GL.framebuffers[webXr.framebufferId] = layer.framebuffer;
            }
        },

        writePose(out, at, transform) {
            const p = transform.position;
            const o = transform.orientation;
            out.set([p.x, p.y, p.z, o.x, o.y, o.z, o.w], at);
        },

        writeHand(out, at, source) {
            const grip = source.gripSpace && webXr.frame.getPose(source.gripSpace, webXr.space);
            const aim = webXr.frame.getPose(source.targetRaySpace, webXr.space);
            if (!aim) {
                return;
            }
            webXr.writePose(out, at + 1, (grip || aim).transform);
            webXr.writePose(out, at + 8, aim.transform);
            const buttons = source.gamepad ? source.gamepad.buttons : [];
            const axes = source.gamepad ? source.gamepad.axes : [];
            const value = (i) => (buttons[i] ? buttons[i].value : 0);
            const isDown = (i) => (buttons[i] && buttons[i].pressed ? 1 : 0);
            out.set([value(0), value(1), axes[2] || 0, axes[3] || 0, isDown(4), isDown(5), isDown(3)], at + 15);
            out[at] = 1;
        },
    },

    webXrPrepare__deps: ['$webXr'],
    webXrPrepare: () => {
        if (!navigator.xr) {
            return;
        }
        // Puts the page on the graphics card the headset is plugged into, which can't be changed safely later
        const canvas = Module['canvas'];
        const getContext = canvas.getContext;
        canvas.getContext = (kind, attributes) => getContext.call(canvas, kind, { ...attributes, xrCompatible: true });
    },

    webXrStart__deps: ['$webXr'],
    webXrStart: (isStanding, frameRate) => {
        if (!navigator.xr) {
            return 0;
        }
        webXr.isWanted = true;
        webXr.isRefused = false;
        webXr.isStanding = isStanding !== 0;
        webXr.frameRate = frameRate;
        navigator.xr.isSessionSupported('immersive-vr').catch(() => false).then((isSupported) => {
            webXr.isRefused = !isSupported;
            webXr.showButton();
        });
        // Browsers only allow it just after a click, as when the player picked VR in a menu
        if (navigator.userActivation && navigator.userActivation.isActive) {
            webXr.enter();
        }
        return 1;
    },

    webXrStop__deps: ['$webXr'],
    webXrStop: () => {
        webXr.isWanted = false;
        webXr.showButton();
        if (webXr.session) {
            webXr.session.end().catch(() => {}); // Already ending
        }
    },

    webXrIsRefused__deps: ['$webXr'],
    webXrIsRefused: () => (webXr.isRefused ? 1 : 0),

    webXrIsRunning__deps: ['$webXr'],
    webXrIsRunning: () => (webXr.session ? 1 : 0),

    webXrFindFrameRate__deps: ['$webXr'],
    webXrFindFrameRate: (atLeast) => {
        const rates = webXr.session ? webXr.listFrameRates(webXr.session).filter((rate) => rate >= atLeast) : [];
        return rates.length > 0 ? Math.min(...rates) : 0;
    },

    webXrAskForFrameRate__deps: ['$webXr'],
    webXrAskForFrameRate: (rate) => {
        if (webXr.session && webXr.session.updateTargetFrameRate) {
            webXr.session.updateTargetFrameRate(rate).catch(() => {}); // It keeps the one it has
        }
    },

    // Fills in a WebXrFrame, apart from the eyes. 0 when there's nobody to draw for.
    webXrBeginFrame__deps: ['$webXr'],
    webXrBeginFrame: (pTimes, pHead, pHands, handSize) => {
        const { frame, session, space } = webXr;
        if (!frame) {
            return 0;
        }
        HEAPF32.set([webXr.seconds, session.frameRate ? 1 / session.frameRate : 0, webXr.wasRecentred ? 1 : 0], pTimes >> 2);
        webXr.wasRecentred = false;
        const viewer = frame.getViewerPose(space);
        if (!viewer || session.visibilityState === 'hidden') {
            return 0;
        }
        webXr.writePose(HEAPF32, pHead >> 2, viewer.transform);
        HEAPF32.fill(0, pHands >> 2, (pHands >> 2) + handSize * 2);
        // Out of focus means the headset's own menu is open and has the controllers
        const sources = session.visibilityState === 'visible' ? session.inputSources : [];
        for (const source of sources) {
            const hand = ['left', 'right'].indexOf(source.handedness);
            if (hand >= 0) {
                webXr.writeHand(HEAPF32, (pHands >> 2) + hand * handSize, source);
            }
        }
        return 1;
    },

    // Fills in where the eyes are and which part of the framebuffer each has. Gives its number, or -1 without one.
    webXrOpenEyes__deps: ['$webXr'],
    webXrOpenEyes: (pEyes, eyeSize, pSize, highest, scale, samples) => {
        const { frame, session, space } = webXr;
        const viewer = frame && frame.getViewerPose(space);
        const layer = session && session.renderState.baseLayer;
        if (!viewer || !layer) {
            return -1;
        }
        const isUnmeasured = webXr.sharpness === 0;
        if (isUnmeasured) {
            webXr.sharpness = webXr.findSharpness(layer, viewer.views[0]);
        }
        if (isUnmeasured || highest !== webXr.highest || samples !== webXr.samples) {
            webXr.makeLayer(session, highest, samples); // From the next frame on
        }
        let count = 0;
        for (const view of viewer.views) {
            const eye = ['left', 'right'].indexOf(view.eye);
            if (eye < 0) {
                continue;
            }
            if (view.requestViewportScale) {
                view.requestViewportScale(Math.min(scale / highest, 1));
            }
            const at = (pEyes >> 2) + eye * eyeSize;
            const area = layer.getViewport(view);
            const p = view.projectionMatrix;
            webXr.writePose(HEAPF32, at, view.transform);
            HEAPF32.set([(p[8] - 1) / p[0], (p[8] + 1) / p[0], (p[9] - 1) / p[5], (p[9] + 1) / p[5]], at + 7);
            HEAPF32.set([area.x, layer.framebufferHeight - area.y - area.height, area.width, area.height], at + 11);
            count++;
        }
        webXr.nameFramebuffer(layer);
        HEAPF32.set([layer.framebufferWidth, layer.framebufferHeight], pSize >> 2);
        return count === 2 ? webXr.framebufferId : -1;
    },

    webXrRumble__deps: ['$webXr'],
    webXrRumble: (hand, strength, milliseconds) => {
        const side = hand === 0 ? 'left' : 'right';
        for (const source of webXr.session ? webXr.session.inputSources : []) {
            const motors = source.handedness === side && source.gamepad && source.gamepad.hapticActuators;
            if (motors && motors[0] && motors[0].pulse) {
                motors[0].pulse(strength, milliseconds);
            }
        }
    },
});
