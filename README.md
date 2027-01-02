# CppTemplate

A starting point for C++20 games and simulations that runs on Windows, Linux, Android (phones and the Quest), and in the browser, phones included. It comes with raylib rendering (realistic materials, lights and shadows, baked light, reflections, ray tracing, sky, terrain) and audio, background loading, saved games, translations, 2D tilemaps and sprites, animated menus with themes, Dear ImGui tools, Cyclone physics in 3D and 2D, game AI that finds its way over any surface, an event-driven game architecture, and netcode: TCP, UDP with LAN discovery, a WebSocket relay, and online lobbies that need no server, the last two working the same on desktop and web.

**Status:** builds on Windows (MSVC), for Android (OpenGL ES 3) and for the web (Emscripten, WebGL2). The game in `app/` is a short starting point; the sandbox example shows every library working together; the physics2d example shows the 2D engine; the menus example shows everything menus can do; the playground example is a level to walk around; the gallery example shows off the graphics; the platformer example is a small 2D game; the paths example has characters finding their way about odd places; the creatures example has animals with any number of legs that work out their own steps; the caves example has the same animals in 2D, climbing about a cave; the echoes example has places to hear walls and echoes in; the outdoors example is a valley with wind, clouds, fog and skies to light it; the mist example has fog that sunlight and lamps fall through; the beach example has sand to walk through and drop rocks in; the wind example has places to hear the wind in; the yard example is a scene made in the editor; and the unit tests cover acoustics, core, net, ai, engine, synth, ui, and both physics engines.

## Getting started

Windows 10/11, from the repo folder in File Explorer:

| File | What it does |
| --- | --- |
| `install.bat` | Installs whatever is missing (Git, CMake, Ninja, Python, the MSVC build tools, emsdk). Run once; safe to re-run. Nothing needs restarting afterwards. |
| `run.bat` | Builds the game and starts it. The first build downloads and compiles the libraries (several minutes, once). |
| `run-web.bat` | Builds the browser version and opens it at http://localhost:8080. Closing the window stops the server. |

## Layout

| Folder | Contents |
| --- | --- |
| `app/src/` | The game, as scenes: a title screen, `scenes/PlayScene.cpp`, which drops physics boxes on a floor (Space drops another, R resets) and is where game code goes, and a pause menu (Escape or P). `Game.cpp` adds the scenes. Data a scene needs for one visit goes along with `switchTo()`, like the tower height the title hands the play scene; data that lasts the whole run lives in `Game`, which hands the scenes a reference when adding them, like the sounds, controls and counts in `Session`. |
| `app/assets/` | Images and sounds, loaded as `"assets/name.png"`. `make_audio` makes the ones in `sounds/` and `music/`. |
| `app/config/` | Runtime settings, including the controls, in `game.yaml`, how menus look in `theme.yaml`, and how sounds and music are mixed in `sounds.yaml`; changes apply without a rebuild |
| `examples/sandbox/` | A demo of every library: lighting and shadows, terrain, the physics playground, boids, animated people, audio, networking. Reference for how to use each one. |
| `examples/physics2d/` | The 2D physics engine on its own: stacks, a ramp, a chain on joints; click to drop shapes and drag them around |
| `examples/menus/` | Every kind of menu element, picture and animation on one screen, in four looks |
| `examples/playground/` | A level made in Blender to walk, jump and throw things around in, with effects, sounds that come from somewhere, and debug gizmos |
| `examples/gallery/` | Two rooms that show off the graphics, with a switch for each part: materials, kinds of lamp, baked light, reflections, screen effects, and ray and path tracing |
| `examples/platformer/` | A small 2D game with two levels made of tiles, save slots, and a choice of four languages |
| `examples/paths/` | People, beetles and birds finding their way over stairs, round a planet, along ceilings and through the air |
| `examples/creatures/` | Twelve animals, from a dog to a centipede and a centaur, walking over hills, walls and a planet, with sliders for their speed, size and legs, on dry, wet or icy ground, a ball for them to follow, chase or run from, and buttons to nudge them, knock them over or make them go limp |
| `examples/creaturestudio/` | The first step of a creature creator: any of the twelve animals in one seamless skin, in clay or painted, on a stage to look at from every side and underneath while it walks, runs, coils its spine and bends its joints as far as they go |
| `examples/creatures2d/` | The twelve animals in 2D in a cave of tiles, climbing walls and poles, jumping gaps and finding their own way about, with soft blobs, a flag in the wind and a pixel art look |
| `examples/echoes/` | A field by a cliff, a gorge, a stone hall, a carpeted room and a cave to hear sounds in, with both ways of working out echoes to switch between and compare |
| `examples/outdoors/` | A valley with wind in its trees, reeds, smoke and windmill, clouds that drift and shade it, fog that lies low, any time of day, and a picture of a sky to light it instead |
| `examples/mist/` | Woods, a barn with gaps between its boards, a lane with lamps, a searchlight and a pond, to see fog and mist in at any time of day |
| `examples/wind/` | Grass, a leafy wood, pines, reeds round a pond, wires on poles and a shed with gaps between its boards, to hear wind made up from the air |
| `examples/grass/` | A field of grass with a path, a meadow and a fence, and sliders for how tall, dense, curved and dry it is, the wind and the time of day |
| `examples/yard/` | A scene made of objects in the editor, with a few components of its own: crates drop onto a turntable, and pads light lamps |
| `examples/beach/` | [Sand](#sand-that-moves) to walk through, rocks to pick up and drop in it, and a [sea](#water) whose waves run up it |
| `examples/river/` | A pond on top of a cliff, whose [river](#rivers) runs round it and falls into another pond |
| `packages/` | Things that any project can add in the editor. See [Packages](#packages). |
| `libs/cyclone/` | Cyclone physics (Millington, *Game Physics Engine Development*) |
| `libs/cyclone2d/` | The same engine in 2D: particles, rigid bodies with circle, box and convex polygon shapes, joints, friction, and sleeping. Include `<cyclone2d/cyclone2d.h>`. |
| `libs/engine/` | The game loop and scenes, rendering, lighting, audio, animation, tilemaps and sprites, saved games, translations, crash reports, fonts, loops split across CPU cores (`parallelFor`), and input from keyboard, mouse, gamepads and touch |
| `libs/editor/` | The editor: windows that dock, [workspaces](#workspaces) for each role, layouts, a console, and a view the game runs in, with a command line. See [The editor](#the-editor). |
| `libs/renderer/` | Direct3D 12 and Vulkan drawing, through SDL3 or our own Vulkan code, unless `TEMPLATE_GRAPHICS` is `opengl` |
| `libs/core/` | Memory pools, config, timers |
| `libs/objects/` | Game objects made of components, and scenes of them that the editor opens. See [Objects](#objects). |
| `libs/remote/` | Lets the editor show and change a game that runs by itself, such as in a headset. See [Connecting to a running game](#connecting-to-a-running-game). |
| `libs/moonlight/` | Lets the Moonlight app find the editor, be paired with it, show its game and play it. See [Playing on a phone](#playing-on-a-phone). |
| `libs/ai/`, `net/`, `gpu/` | Game AI, networking, WebGPU compute (optional) |
| `libs/acoustics/` | How walls hold sounds back and what echoes off them, worked out by following rays. See [Walls and echoes](#walls-and-echoes). |
| `libs/creatures/` | Creatures with any number of legs that work out how to walk, climb, jump and grab. See [Creatures](#creatures). |
| `libs/creatures2d/` | The same animals as soft bodies of points on a 2D tile map, with limbs that find their own holds. See [Creatures in 2D](#creatures-in-2d). |
| `libs/music/` | Songs from the Music Maker: playing them, lining up what was tapped, and MIDI |
| `libs/synth/` | Builds sound effects and whole songs from code, with nothing to download or record |
| `libs/ui/` | Menus and on-screen displays: elements, animations and themes |
| `libs/video/` | Looping MPEG-1 video drawn as a texture; `-DTEMPLATE_VIDEO=OFF` leaves it out |
| `libs/vendor/` | Third-party code: raylib, Dear ImGui, rlImGui, FastNoiseLite. `CHANGES.md` there lists what we changed in it. On desktop, raylib uses SDL3 for the window, keyboard, mouse and controllers; CMake downloads it (14 MB) the first time you build. |
| `tests/` | Unit tests for every library |
| `server/` | The WebSocket relay server |
| `tools/` | The install script, the coding rule checks, `build_shaders.py`, which converts the shaders, `make_audio`, which makes the game's sounds and music, `make_menu_art.py`, which draws the pictures in its menus, `make_sky.py`, which works out pictures of skies, `make_figure.py`, which makes the examples' animated person, `make_level.py` and `make_gallery.py`, which make the playground's and the gallery's levels, `make_platformer.py`, which draws the platformer's pictures and maps, and `bake_light.py`, which works out a level's light beforehand |

## Loading in the background

A scene says what it needs in `onPrepare()`, and it's read while whatever came before still shows:

```cpp
void CaveScene::onPrepare(engine::Loader& loader)
{
    loader.load(mLevel, "assets/cave.glb");
    loader.loadMusic(getAudio(), "cave", "assets/music/cave.qoa");
    loader.run("monsters", [this] { return mMonsters.plan(); }); // Anything else slow
}
```

- By `onLoad()` it's all there. `loader.getMissing()` names what couldn't be read.
- For a loading screen, add `ui::LoadingScreen` to the scenes and call `getScenes().setLoadingScene("loading")`. It shows only when reading takes longer than the fade, and the theme's `loading` style says how it looks. Any scene of your own works too, with `getLoadingProgress()` for its bar.
- `getScenes().prepare("cave")` starts early, such as during the title screen or the level before, so there's nothing left to wait for.
- An `engine::Loader` also works without scenes: call `update()` every frame until `isDone()`. `examples/paths/` makes its maps that way.
- Work given to `run()` is on another thread, so it can't draw or touch what the game is using just then. Its second function runs on the main thread afterwards. Browsers have one thread for everything, so there it's done a little each frame, and one long piece of work holds the game up.

## Saved games

A thing that's saved lists its values once, and both saving and loading go by that:

```cpp
struct Progress
{
    int level = 0;
    std::vector<bool> keys;

    template<typename Visitor> void visit(Visitor& v)
    {
        v("level", level);
        v("keys", keys);
    }
};

engine::Saves saves(2); // The version of what's saved
saves.addUpgrade(1, [](core::Data& data) { data.rename("stage", "level"); });

if (!saves.save(slot, progress, "The caves", secondsPlayed))
{
    // The disk is full, say
}
```

- **Slots** are numbered. `getInfo(slot)` has what a menu shows: the title, the time played, when it was saved, and whether it's empty or broken. `findLatest()` is for a Continue button.
- **Updates:** a value added later keeps its default in older saves, so most updates need nothing. When one is renamed or means something else, raise the version and add an upgrade from the one before. An old save goes through each in turn.
- A save from a newer version of the game than this one isn't loaded or written over.
- Each slot keeps the save before too, and goes back to that when the file is damaged or the power went out while saving.
- Things inside things, lists and maps all work, as long as each has a `visit()`. `core/Data.h` reads and writes JSON for anything else.
- Saves are files beside the game, in the app's own storage on Android, and in the browser's storage on the web.

`Progress.cpp` and `MenuScenes.cpp` in `examples/platformer/` are a whole example, with three slots to choose from.

## Drawing the 3D scene

- `onDraw3D()` draws the scene once for each view, starting with one: the game's camera over the whole window. `onArrangeViews()` can change the list, for split screen, a map in a corner, or drawing into a texture; the sandbox's "Map" box shows how.
- Draw solid things first, with the ground last of them, then `Sky`, then anything see-through, so no pixel is worked out just to be covered up. Phones and the Quest only skip hidden pixels well with `setBlend(Blend::NONE)` around the solid things. `InstancedMesh` skips copies out of sight, `Terrain::draw` does the same for ground and for shadows it can't cast, and `Frustum` tells you whether anything else is.
- What's behind hills and walls can be skipped too: give them to `Lighting::blockers` once, with `terrain.addTo(lighting.blockers)`, `level.addTo(lighting.blockers)` or `addBox()`, and clear it when they go. Levels, terrain, grass and `InstancedMesh` then leave out whatever is wholly behind them, and `Lighting::isHidden()` tells you about the rest, such as before `drawMesh()`. Only give it what never moves. It's for places with walls or steep hills between things: a wall across the outdoors example saved the laptop about 1 ms of 5.7, but the Quest nothing that could be measured, as it's held up by pixels. In the open it hides little, so it rests and only looks again every 30 views.
- Only draw in `onDraw3D()`, and move things in `onUpdate()`, as it may run several times a frame. For what depends on where the scene is seen from, use `getView().position` rather than the camera's.

## Light and materials

`examples/gallery/` shows all of this, with switches to see what each part does. `Lighting` draws surfaces the way real ones behave, from the sun, the sky and up to 32 lamps at once.

- **Materials:** Blender's Principled BSDF comes through with a model: colour, metal, roughness, normal maps, glow, shadowed nooks and see-through holes. In code, they're `Material::surface`.
- **Lamps:** points, spotlights, flat panels and tubes, as `Lighting::lights`. An intensity of 1 makes white paper a metre away look white. Those with `castsShadows` cost a picture of what's around them each frame, or six for a point or a tube. Up to 8 have shadows at once, or 15 with virtual shadow maps, which keep what hasn't changed and soften shadows by each lamp's size.
- **Baked light:** `blender --background level.blend --python tools/bake_light.py -- assets/level.glb` exports the level along with its light, worked out by Blender with everything it bounces off. `Level` then uses it by itself, also for what moves through it. Bake again after moving things. It's slow to make but the quickest to draw, so it's the best way to light a room on phones and the Quest.
- **Reflections:** `Lighting::renderReflections()` pictures each of `level.getRooms()` once, so shiny things show the room they're in.
- **Dark corners:** `Lighting::renderNooks()` darkens places where little light gets in.
- **Screen effects:** `Game::getLook()` has everything a [camera in a scene](#how-the-picture-looks) can do to the picture. With them, light can be brighter than white. A headset never uses them, as they cost too much there.
- **Field of view:** `getFieldOfView()` in a game. The player picks one in the settings, `GameConfig::fieldOfView` is the usual one, and `multiplier` changes it at any moment: 0.5 zooms in twice, for aiming. Give it a `speed` each frame and it widens up to `topSpeed`. It eases there over `seconds`. Turn `isOn` off to set the camera's yourself.
- **Motion blur** is `getLook().blur`, and off unless a game gives it an `amount`, up to 1 for what a film camera smears at 24 frames a second. It only knows how the camera moves, so something flying alongside is smeared too, unless it's closer than `nearest`.
- `Quality` sets how much of this there is at each level, and a game passes its numbers on to its own `Lighting`, as `GalleryGame::onRenderOffscreen()` does.
- **Phones, the Quest and `low`** get plainer light, with `Lighting::setPlain()`. Materials, baked light and reflections stay, but only the sun casts shadows as you play, so bake the lamps' into rooms. On a Quest 2 the gallery runs at 72 Hz at about 80% of full resolution each way, and the playground at 120 Hz at 85 to 90%.

### Outdoors

`examples/outdoors/` is a valley with sliders for all of this. Its settings file says what it starts with.

```cpp
mWind.update(dt);
mSky.light(mLighting); // Before renderShadows() and the rest

mLighting.apply(getView());
// Everything solid
mSky.draw(getView(), mLighting.sun.direction, mLighting.fog);
```

- **Sky:** `Sky::light()` lights a scene as its sky would: how much comes from each side, what shiny things reflect, and the colours of the fog. It only works them out again when the sky has changed, a little each frame.
- **Sky pictures:** `SkyPicture` reads a picture that goes all the way round, and `Sky::setPicture()` uses it for all of that. The best are `.hdr` files, which know how bright things were; sites call them HDRIs. `getSun()` is the sun it found in the picture, for `Lighting::sun`. `tools/make_sky.py` works out skies with clouds of your own, such as the example's.
- **Real air:** `Sky::setAtmosphere()` draws the sky that an `Atmosphere` has, from the ground to space, with sunsets, dusk and stars. It's made of layers you can change or add to, each with its thickness, height, colour and haze. `makeEarthAir()` has Earth's: clear air, haze and ozone. Use its `getSun()` for `Lighting::sun`, pass the eye to `Sky::light()`, and far hills turn blue by themselves. `getAir()` is how warm, dense and so on it is at a height. The world lies straight under the eye, so it's for games on or above one, not for flying round it.
- **Clouds:** give a `Clouds` some layers, such as `makeHeapClouds()`, `makeStormClouds()`, `makeBlanketClouds()`, `makeRollClouds()`, `makeVeilClouds()`, `makeWispClouds()` and `makeTowerClouds()`, or your own. Pass it to `Sky::setClouds()`, call its `update()` once a frame with the wind, and `Sky::renderClouds()` in `onRenderOffscreen()` after `light()`. They grow where the air is damp, fade where it's dry, drift with the wind at their height, and always cover as much of the sky as you ask. They shade the ground as they pass and grey the sky's light, and you can fly through them or look down on them. `getSunlight()` says how much sun gets through to a place. Over tens to hundreds of kilometres some places are cloudier than others, by as much as each layer's `patches`. `CloudLayer::towers` stands great towers among the lowest layer's clouds: the seed picks where, which shape, which way round and how big, and they swell up and shrink as the air gets damper and drier. `CloudLayer::rolls` gathers a layer into long rolls along the wind. Clouds are crisp and lumpy where they grow, and soft where they fade. Their light is fitted to a slow, accurate reference, with the bright glow round the sun that real drops give. `Clouds::brightness` is next to how bright real ones are, and lower shows more shading on a screen.
- **Flying through clouds** works at any speed from a hover to Mach 10, whichever way up. They follow sudden changes of speed and height at once. Draw the sky with `Sky::draw(view, lighting)` after `renderNooks()`, and solid things fade into clouds. `Clouds::easing` thins clouds just ahead at high speed, so going into one isn't a flash of white; 0 turns it off. In the outdoors example, "Flying speed" tries all this, towards a point of the compass or the way you look.
- **Going very far** makes things shake, menus and hands in a headset most of all, as a number big enough for hundreds of kilometres has no room left for millimetres. `GameConfig::originReach` stops that: once the camera gets that many metres from where numbers start (1000 is good), they start again beside it. The camera (and so the player and menus in a headset), sounds and gizmos are moved along, and `onOriginMoved(by)` is called between frames for the rest. Take `by` from your own places there, and call `moveOrigin(by)` on `Lighting`, `Wind`, `Clouds`, `Effects`, `FollowCamera` and `BakedLight`. Physics bodies, lights, fog floors and walls given to sounds are yours to move. `getOrigin()` is a `WorldPlace`, in double precision, for where something is in the whole world, and `placeCamera()` puts the camera anywhere exactly. Things that stay put, such as the outdoors example's valley, can be drawn between `pushTransform()` and `popTransform()` with how far off they are.
- **Cloud detail** is `Quality::clouds`, and all four show the same clouds, except that only `FULL` and `KEPT` have great towers. `FULL` works them out every frame, for 1 to 3 ms on an RTX 3060 laptop at 1280x720, or up to 5 ms with towers all round. It keeps how much sun reaches the lowest layer, and how much of the sky each place there can see, for 8 km or more each way, and draws that again as the eye, the sun and the clouds move. `KEPT` draws them round the sky a little at a time, for about 0.3 ms, and while the camera goes faster than 20 m/s works out less detailed ones for the view every frame, for 1 to 1.5 ms. `FLAT` is sheets with shading, for phones, and takes about 0.6 ms of each frame on a Quest 2. `LIGHT` is solid ones for headsets with no computer: cards that face the camera, with the same clouds worked out on each, so it's possible to fly through them. Away from the clouds they're drawn into a picture of the whole sky, a little at a time, about once a second on a Quest 2. That keeps still as the head turns, and shows any change to the clouds within a second or two. Near the clouds, inside them and in quick climbs or flight they're drawn for the view every frame. In a headset, give `Sky::renderClouds()` the view from `Headset::getWideView()`, as they're drawn before the eyes are. A game there asks for it, as they start with `FLAT`. The example does with `vr.solid_clouds`, along with 0.67 of full resolution instead of 0.7, and runs at 72 Hz on a Quest 2, storms included. Views other than the main one always get flat ones, shiny things only reflect new clouds when the sky's light changes, and path tracing has the sun as bright everywhere as it is at the eye.
- **Fog:** set `Lighting::fog`'s `visibility`, the metres until things are all but gone, and its `height`, as low fog lies in valleys. Give `Effects::setFog()` the same one. Gizmos and shapes drawn without light don't have it.
- **Mist** is fog that light falls through: the sun comes down in shafts between trees and boards, shade is darker, lamps and torches have beams, and wind carries it along in patches. Call `Lighting::renderMist(view)` after `renderShadows()`, with `getWholeView()`, and `Lighting::mist.update(dt, wind)` once a frame.
  - `mist.patches` and `mist.patchSize` are how uneven it is, and `mist.lamps` how much lamps light it. Only lamps with `castsShadows` are stopped by walls.
  - `mist.banks` are places that have their own, such as over a pond, with or without fog elsewhere. The first 16 in reach are shown.
  - It's worked out for a grid of air up to `mist.range` metres ahead (140), and even fog carries on from there. Shorter ranges show smaller things in it. It's blurred and blended over frames, so it stays soft, and thin beams widen near their lamps.
  - `mist.detail` is how fine that is, such as `Quality::mist`. On a laptop with an RTX 3060 the fine one takes a bit over 1 ms. A Quest 2 can have the coarse one for about 0.6 ms by day and up to 2 ms among seven lamps, so phones and headsets start with none, and games choose.
  - It costs nothing high above the fog. Reflections, path tracing, particles and a second player's half of the screen have even fog.
- **Far shadows:** set `Lighting::shadowReach` to how far away the sun's shadows go on, and `shadowExtent` to how far they're at their sharpest. Between those they're drawn in wider and coarser squares, or cascades, as many as `Quality::shadowCascades` if you pass it to `Lighting::shadowCascades`. Focus `renderShadows()` on the camera. Four cost about 0.8 ms more than one on an RTX 3060 laptop. Plain light has two at most, and phones and the Quest start with one.
- **Virtual shadow maps:** `renderShadows(getWholeView(), focus, ...)` with `Lighting::shadowPages` set to `Quality::shadowPages` makes shadows from the sun and from lamps as fine as the screen, from right in front of the eye to `shadowReach`, much as Unreal Engine 5 does. Enormous maps are cut into pages of 128 by 128 texels, and only those that show are drawn and kept until something moves in them, so standing still costs next to nothing. It takes our own Vulkan renderer and light that isn't plain; elsewhere, or with 0, the squares above and the lamps' usual maps are used. Meshes, models, copies and terrain can cast shadows this way, but not the shapes in `Draw3D.h`. `high` keeps 2048 pages (160 MB) and `medium` 1024.
  - What hasn't moved for a while has a copy of its own in the pages that need one, so only what does move is drawn again. Outdoors with swaying trees that takes the processor from about 5 ms to 4.
  - Pages are asked for by where the view will be two frames later, so they're there when it is. After a snap turn or a teleport the game waits once for the graphics card to say what shows, so the first frame is right too.
  - Where a page is missing, a coarser one stands in. While more are wanted than there's room for, all shadows get a little coarser until they fit.
  - With `softShadows`, rays to all over a lamp soften its shadows by its `size`, its panel or its tube. What's nearer to it than one and a half times its `size` casts none, as that's usually the bulb.
  - On an RTX 3060 laptop at 720p the graphics card takes about as long outdoors as with four cascades, and about 0.5 ms more in the gallery, with three such lamps. For two eyes at 2016x2160 it's about 11 ms a frame in the gallery against 6, and 15 to 17 outdoors against 12 to 13, so 0 leaves more room for resolution there. In the examples it's `graphics.shadow_pages`.
- **Soft shadows:** with `Lighting::softShadows`, the sun's shadows are sharp where things touch the ground and soften further away, as wide as the sun looks from there, like real ones. Rays are followed through the shadow map at each shadow's edge, so no ray tracing card is needed. It's `Quality::softShadows`, on at `high` only, and costs about 0.6 ms on an RTX 3060 laptop at 720p. Plain light keeps crisp edges. In the outdoors example it's `graphics.soft_shadows`.
- **What fog hides** isn't drawn. Levels, terrain and `InstancedMesh` leave out anything fog covers completely, and `Lighting::isLostInFog()` tells you about the rest. It's only left out of sight: its shadow still falls, and what pokes out of low fog stays.
- **Wind:** one `Wind` for everything, with gusts that drift across the ground. `Lighting::pWind` bends copies of an `InstancedMesh` whose surface has some `sway`, shadows too. `Effects::setWind()` carries particles that have some `wind`. `Wind::layers` are the winds higher up, each with its own height, way and speed. `getAt()` is for anything else, such as a windmill, and shaders of your own can include `wind.hlsli`.
- **Wind noise** is worked out from the air, with no recorded sound: `WindNoise` hears what the wind blows on, at its speed and the air's thickness. Keep it on the game, `add()` what's in the world, call `start(getAudio())` once and `update(dt, wind, listener, air)` every frame. The listener is where `getEars()` says the player hears from, which in a headset is their head, so turning it counts. The air comes from `Atmosphere::getAir()`.
  - `makeLeafyTree()`, `makeNeedleTree()`, `makeReeds()` and `makeGrass()` rustle and hiss. `makeWire()` sings at a note that rises with the wind. `makeGap()` is a crack between boards or a doorway, which howls when the room behind it rings. `setOn()` turns one off, such as a gap a door has closed.
  - The ears roar as the wind blows across them, more on the windward side, and so does running or flying, worked out from where the ears go. Set `hasJumped` on the listener for a teleport. Woods, walls and roofs keep the wind off, and inside you hear the outside dulled by what they're made of. `settings.hood` puts a hood up, which muffles everything and lets in the most wind from in front.
  - The loudest few things near you are each heard from where they are, through walls and with echoes, and the rest as one sound round about. It plays as loud as it really is, so a gale is much louder than a breeze, and only winds too loud to play are eased down.
  - Six thousand things cost about 0.2 ms a frame on a laptop. On a Quest 2 the sound itself takes about 3% of one core, and the outdoors example still runs at 72 Hz.
- **Grass:** a `Grass` grows blades that curve over, face every way, grow in clumps and bend in the `Wind`. Each is lit partly as the field it's part of, and its feet are shaded more where grass is taller and thicker. Light comes through them from behind, as a surface's `translucency` lets it. Where each blade grows in a square metre, which way it faces and how it differs are made once and kept on the graphics card, shared by every square. `load(lighting)` once, `plant()` it between two corners with a function for the ground's height and one for how tall it grows there, such as low on a path, and `draw()` it after `Lighting::apply()`. Where the ground changes later, `plantAgain()` does only that part. It casts no shadows, but shadows fall on it. What changes slowly over the field, such as the wind and how dry it is, is worked out once a frame for each patch of ground rather than for every blade, and blades are lit simply by a small shader of their own. `Lighting::grassLight` turns on more, each by itself: shine with reflections of the sky, softer edges to the sun's shadows, lamps' shadows and nooks. Each takes a little longer.
  - `settings.density` is blades on a square metre, as real grass has: about 30,000 for a lawn, up to 200,000 for turf. Each blade is as wide as `width`, 3 mm.
  - Every blade is drawn while it's at least `thinnest` pixels wide (2). Every change with distance happens a little at a time, so none can be seen at once. Near the eye a blade curves; further off it straightens gradually, drawn with fewer corners and then as one triangle once it's straight enough not to show. Fewer are drawn, each wider and standing for more, and each that goes shrinks away over a long stretch, until they thin out over a floor in their own average colour, with a picture of blades lying on it. Towards `reach` the floor turns plain. Give the ground past it `getFarColor()` and `getFarSurface()`, and the change doesn't show. If that ground's corners have colours of their own, give `plant()` a function for them too. Seen edge on, blades are widened a little across the view, less so from above, and are never much under a pixel wide. Shorter grass is drawn with up to twice as many blades, as it covers less of the ground, and taller with as few as half as many further off. A blade only a few pixels tall is drawn in its average colour and lit as the field is, so a low resolution looks smooth rather than speckled.
  - `most` is about how many blades to draw at once. With more to draw than that, they start to thin out from nearer, so those by the eye stay slim and close together. It counts all round the eye, so nothing changes as you turn, and leaves room for fewer when they're taller, as they cover more pixels. It's there because a headset's chip slows down many times over once it has too many triangles: a Quest 2 took 17 ms for 150,000 blades and 137 for 390,000. `size` draws blades that many times as wide, with fewer to match.
  - `lowSunLight` is how much more of the sky's light it catches when the sun is low, as it'd be nearly black at dawn without. Any surface can have this, as `Surface::skyLight`.
  - `tufts` draws far blades as a few as one triangle with their tips cut out. It's off, as cutting them out costs more than the blades it saves, and they look less even.
  - `cards` draws blades in the middle distance as crossed cards with a picture of 16 blades on. It's off, as they save only about a tenth of the time, since the near blades are the cost, and from a person's height their shapes show.
  - `Quality::grass`, `grassSize`, `grassMost`, `grassReach` and `grassTufts` go in `settings.share`, `size`, `most`, `farthest` and `tufts`. Every level draws blades twice as wide, about 110,000 at once and out to 28 m, on computers as on headsets. Set your own for more: 1, 4,000,000 and 1000 suit a fast graphics card. A `density` above 30,000 draws up to 1.75 times as many as `most`, so thicker grass really has more blades.
  - At 30,000 a square metre one eye at 2496x2688 takes about 5 ms of an RTX 3060 laptop, 5.5 with shine, soft shadows and nooks on blades, and 16 with up to 4,000,000 slim blades out to 100 m. On a Quest 2 at full resolution it takes about 16 ms standing up, 14 with your eyes close to the ground and 20 with 60,000 blades a square metre, against 22 and 24 with flat grass and 8.6 with no grass. Grass 30 or 60 cm tall takes about 16. That's still too long for 72 Hz, so left to itself the resolution goes down to about 70% standing up and 50% near the ground.
  - Ground past the blades should look like them: draw it with the picture from `makeFarPicture()`, `getFarShade()` as its colour and `getFarSurface()`, as `Field.cpp` in the example does.
  - `examples/grass/` is a field with a path, a meadow of long grass and a fence, with sliders for all of it.
- **Flat grass:** a `FlatGrass` is a lawn made only of pictures on the ground: colour, bumps and how high each part is, drawn from blades at `load()`. Draw the ground with `getMaterial(lighting)` each frame, with its texture places going up by 1 every `settings.tile` metres (25 cm). The ground stays where it is however tall the grass gets, and blades stand up from it, with heights from 0 at the soil to 1 at the tallest tips. Close up, the lit shaders step down into it from where you look: blades hide the feet of posts and stones standing in them, hide what's behind them, shade each other from the sun, and lean over in the wind's gusts. How far each step can go is worked out at `load()`, into one small picture with 16 by 16 repeats already laid out, so a step is a single quick look and the layout starts over every 4 m. That takes fewer steps with distance, and past `settings.detailReach` it's a plain picture, still darker between the blades so the change doesn't show, that blurs into one shaded colour. Give `detailReach` and `mostSteps` `Quality::raiseReach` and `raiseSteps`, and call `enlarge(Quality::raiseSize)` before `load()`, as blades 3 mm wide are thinner than a headset's pixels. Seen from the side the pictures would look stretched, so `Grass::drawUpright(flat)` stands pictures of tufts in it, with real blades drawn from the side. They keep their places, bend with the wind, and sink into the lawn as you look down on them. Plant the `Grass` first, and call it after drawing the ground. `uprightCover` says how many of them each look passes through. `detailReach` is the circle where blades stand up; it can change at any time, and a wider one costs more: on a Quest 2, going from 2.5 m to 10 adds about 2.8 ms a frame, and from 10 to 30 about 1 more. `Quality` leaves tufts out on phones and headsets, where they cost more than they add. `pictureSize` says how fine the pictures are, from `Quality::raisePictures`. Finer ones look sharper from close to and cost nothing a frame, but take about 700 MB of a graphics card's memory at 8192, 2.7 GB at 16384 or 170 MB at 4096. The graphics card draws them, in about 0.15 s at 8192 on a Quest 2. A Quest 2 has room for 10240, but at 12288 it starts closing its own background apps, and at 16384 it closes the game. If the graphics card says it has no room, `load()` halves the size. `lowSunLight` says how much more of the sky's light it catches when the sun is low, as it'd be nearly black at dawn without. The pictures hold 4 by 4 repeats, drawn so blades run on from each into the next, and the shaders pick one for each place at random from those whose edges match, so neither edges nor a grid show. `Quality::raisePictures` says how large to make them.
  - On an RTX 3060 laptop the grass example takes 2.0 ms a frame with it and no tufts, against 4.5 with up to 4,000,000 slim blades. On a Quest 2 it's the other way round, as headsets are slow at what each pixel has to do: at full resolution it takes about 22 ms, against 15 with blades. It's also thinner and flatter than blades, and its edges against the sky are flat.
  - Any surface can be raised like it: put heights in its bump map's alpha, set `Surface::raised` with its `steps` from `makeRaisedSteps(bumps, size)`, call `Lighting::allowRaised()` once, and draw it with `drawMesh()`, as for gravel or bricks. Raised surfaces have shaders of their own, so nothing else pays for them. `Surface::Raised::picksRepeats` is for pictures laid out in joined repeats, as `FlatGrass` draws its own.
- Rays see bent trees and reeds as leaning straight over. Path tracing needs everything to hold still, wind included.
- Phones, the Quest and `low` have all of this but the sky's reflections, which are three blended colours there. On a Quest 2 the example runs at 72 Hz, or 90 Hz with a less sharp picture. Real air takes about 0.7 ms more of each frame there than the made-up sky.

### Ray tracing

Newer graphics cards can follow rays of light through the scene. It needs our own Vulkan renderer (see [Direct3D 12 and Vulkan](#direct3d-12-and-vulkan)), the usual one on Windows and Linux, and an NVIDIA RTX, AMD RX 6000 or Intel Arc card, or later. Everywhere else nothing changes, and `Lighting::canFollowRays()` says which it is.

- `Lighting::rays` turns on shadows that are sharp up close and softer further away, reflections of everything wherever it is, and light thrown from one thing onto another as it happens. Call `renderRays(getDrawnViews(), ...)` each frame with the same function as `renderShadows()`. In the playground, the sandbox and the gallery it's `graphics.rays` in the settings file, and in the gallery key 8 does the same.
- **Bounced light** comes in two ways, as `Lighting::rays.bounces` or `graphics.bounced_light` in the settings file, with or without the rest. In the gallery, key 0 turns on the quick one.
  - It's on by itself: `automatic`, the usual setting, is `quick` at high quality where the level has no baked light, and none otherwise. The Scene window follows the same setting, with `quick` in place of `fine`. For your own `Lighting`, set `rays` to `getQuality().getRays()` and call `renderRays()`. `none` turns it off, and `quick` or `fine` is the same at medium quality and with baked light too. Low quality has plain light, which never has any.
  - `quick` keeps the light in small patches on everything solid, 25 cm wide up close and larger further away. It took 1.2 to 1.6 ms in the gallery at 1920 x 1080 on a hot RTX 3060 laptop, or 1.4 to 2.2 with ray traced reflections, and light goes on bouncing for as long as there's any left. Shadows smaller than a patch are missing, so dark corners (`renderNooks()`) stay on at half strength to make up for them.
  - `fine` follows a ray from every pixel to the patches, so small shadows are there too. It took 5.3 to 6.8 ms more than none in the same places, and came within 5 to 10% of path tracing's brightness. When the sun goes off, it's halfway there after about 5 frames and nearly done after 75.
  - Ray traced reflections show the patches' light with either of them, so a mirror under a roof isn't lit as if it saw the sky.
  - Both take the place of baked light. When a lamp goes on or off, the quick one is halfway there after about 10 frames and nearly done after 70. Past 300 metres it's the usual light from all around.
- On a laptop's RTX 3060, the gallery at 1280 x 720 takes 5 to 7 ms of graphics time with all three, against 1 to 2 ms without.
- Each frame follows only a few rays for each pixel, which leaves grain. Our own filter smooths that away, along with some of the detail. NVIDIA cards can use [DLSS Ray Reconstruction](#dlss-xess-and-fsr) in its place.
- **In a headset on a computer** rays are followed for each eye. How much light reaches a spot is the same from both, so the right eye takes shadows and bounced light from the left one wherever both see the same spot (about 70% of its picture in the gallery), and only follows rays for the rest. Reflections depend on where you look from, so each eye has its own. The patches that hold bounced light are for both, and the eyes take turns finding new ones. For two eyes that follow 1344 x 1440 rays each, `quick` took about 2 ms and `fine` about 8 in the gallery.
  - `Quality::eyeRays`, or `graphics.eye_rays` in the settings file, is how finely shadows and bounced light are followed each way, of what the eyes are drawn at. At 0.5 they look the same as at 1. When `auto_resolution` lowers the eyes' resolution, rays follow it in larger steps.
  - It takes a fast graphics card. On a hot RTX 3060 laptop, the gallery took about 50 to 57 ms for two eyes at 2688x2880, against 14 without rays: 12 for the left eye's rays, 7 to 8 for the right one's, and the rest mostly for reflections. At half that resolution each way it took about 18.
- **Path tracing** (`renderPaths()` and `drawPaths()`, key 9 in the gallery) follows light through every bounce, the way film studios do it. The picture starts grainy and is clean after a few seconds of nothing moving, so it's for stills and for seeing how close the quicker ways come.

### DLSS, XeSS and FSR

These draw the 3D scene smaller than it's shown and make the rest out of the frames before, which looks far better than stretching it. They also smooth edges, in place of `edgeSamples`. They work in Windows games with our own Vulkan renderer, in a window or a headset. `graphics.upscaler` in the settings file is `none` at first, and players can change it too:

- `automatic` picks the one from whoever made the graphics card: `dlss` for NVIDIA RTX, `xess` for Intel, and `fsr` for the rest. One that doesn't work on the card falls back to one that does, and `getUpscaler()` says which is in use. Menus only offer DLSS on cards made for it.
- `graphics.resolution` (or the player's `resolution`) says how small to draw it: 0.67 each way is a good start, 0.5 is the least, and 1 only smooths edges. `auto_resolution` still lowers it while frames are late.
- They take time of their own: at 1920x1080 on an RTX 3060 laptop, about 3 ms a frame for FSR, 5.5 for DLSS and 6 for XeSS. So they pay when each pixel takes long. The sandbox with ray tracing goes from about 14.6 ms to 7.4 with DLSS at 0.5, or 6.2 with FSR. The outdoors and grass examples are quicker without there. In a headset the finished pictures are far larger: at 2688x2880 for each eye, DLSS or FSR brings the grass example from about 7 ms to 24 to 30 on that laptop, so leave them off there without a much faster card.
- DLSS uses its newest model, which stays sharper as the camera moves, on cards that work with 8-bit numbers. On others it would take about 25 ms.
- **Ray Reconstruction** is DLSS for scenes with ray tracing. It turns the grain of the rays into smooth light and makes up the resolution in one go. Shadows keep smooth edges, rough metal gets soft reflections that sharpen where things are near, and streaks on curved metal stay. In the gallery it comes closest to path tracing of all the quick ways.
  - It's used by itself whenever `Lighting::rays` has any on and DLSS is the upscaler, on RTX cards with driver 580 or later. `Quality::rayReconstruction`, or `graphics.ray_reconstruction` in the settings file, turns it off. `getUpscaler()` says "DLSS Ray Reconstruction" while it's in use. Your game needs nothing more than passing `getDrawnViews()` to `renderRays()`.
  - It needs a steady resolution, so `auto_resolution` waits while it's on.
  - In a headset on a computer it runs once for each eye, and the right eye still takes the left one's rays where both see the same spot. That takes a very fast card: with the gallery at 2688x2880 for each eye, from 0.5, a hot RTX 3060 laptop took about 99 ms a frame, against 30 with DLSS and our own filter. It uses close to 4 GB of graphics memory there. Nothing lowers the resolution for you while it's on, so where frames are late, turn it off or ask for smaller pictures in your headset's software.
  - It's a much larger network than DLSS. The gallery at 1920x1080 from 0.5 takes about 24 ms with it on a hot RTX 3060 laptop, against 13 with DLSS and our own filter. About 14 of those are the network, and NVIDIA's own tables put that at a small part of it on an RTX 50 card. Turn it off where frames are late.
  - Draw everything solid in the function passed to `renderRays()`. What isn't there, such as smoke and text in the world, is cleaned up as if it were plain gray, so it can look a little softer.
- FSR 4 needs a Radeon RX 6000 or later and a recent driver, and FSR 3.1 is used on everything else. FSR 4 hasn't been tried here.
- Things that move are followed when they're drawn with `drawMesh` or as models. What only moves in a shader, such as leaves and grass in the wind, particles and text in the world, can look softer while it moves. Split screen is drawn without upscaling.
- A shader that looks something up by `SV_Position` in a picture made for the screen has to take `View::shift` off first, as each frame is drawn a different part of a pixel aside. `CloudSky.cpp` does.
- `TEMPLATE_GRAPHICS_CARD=Radeon` in the environment picks the graphics card with that in its name, for trying another in the same computer.
- `TEMPLATE_UPSCALERS=OFF` when configuring leaves them out. Otherwise CMake downloads them once, and a game built for players is about 220 MB larger, 48 of them for Ray Reconstruction.
- **Before giving a game to players,** read the three licences, which go along in its `.zip`. NVIDIA's asks for its logo on the splash screen and in the credits, and to be told before a commercial game comes out. Its Ray Reconstruction guide says the `nvngx_dlssd.dll` in its closed developer package may not be handed out. Ours is the public one from its GitHub page, but ask NVIDIA if you're unsure. Without that file, rays are smoothed our own way. DLSS also sends NVIDIA some facts about how it's used, such as the program's name, the graphics card and the picture's size.

## Animated models

```cpp
engine::Model person("assets/person.glb"); // Once
engine::Animator animator(person.getSkeleton()); // For each character

animator.play("walk"); // In onUpdate(), as often as you like
animator.update(dt);

person.draw(animator, transform, lighting.getAnimatedShader()); // In onDraw3D()
```

- `play()` fades from one animation into the next. Play something once with `Playback::ONCE` and ask `isFinished()` when it's done. `setSpeed()` matches steps to how fast a character moves.
- **Walking to running:** give `play()` a `MoveSet`, with how fast each animation was made to go, and `setMove()` how fast they're going. It blends the nearest ones and keeps their steps together. Ones for stepping back and aside can be in it too.
- **A wave over a walk:** `animator.playOver("wave", { .fromBone = "spine" })` moves only that bone and what hangs on it. `LayerKind::ADD` adds a movement to the one underneath, such as a flinch.
- **Feet that follow the ground:** `engine::Feet` bends the legs for stairs and slopes. Call its `update()` right after the animator's. It also keeps a foot from sliding while it's down, up to `FootSettings::holdWithin`.
- **Poses of your own:** `animator.follow()` takes a pose the game works out, and goes smoothly to and from animations.
- **Sharing animations between bodies:** an `engine::BoneMap` puts some bones' movement on another skeleton, such as a person's waving arms on a centaur. The two can be of any size.
- **Events,** such as a footstep: ask `animator.hasHappened("footstep")` after `update()`. In Blender, give the action a custom property called `events`, such as `footstep 0.2, footstep 0.7`, or call `Skeleton::addEvent()`.
- `lookAt()` turns a head, `reach()` puts a hand or a foot somewhere, and `turnBone()` is for anything else.
- **Shadows under characters:** each model is fitted with a rounded stick, or capsule, per bone when it loads, `Model::getCapsules()`. Each frame, `lighting.capsules.clear()`, then `lighting.capsules.add(model, animator, transform)` for each character before drawing. They darken the ground and walls close by, armpits and the gap between legs, and cast soft shadows from lamps that have no shadow map, and from the sun past its shadows' reach. `add()` also takes capsules of your own. In the sandbox they're "Capsule shadows" and "Show capsules" on the panel. They cost nothing to notice on a laptop, but about 2 ms a frame on a Quest 2 with three characters close by, and nothing there when there are none.
- Characters can share one model, which has to outlive their animators. To draw something held in a hand, put `animator.getBone(person.getSkeleton().findBone("hand"))` before the model's own transform.
- Use `.glb` files with one skeleton each, or [`.blend` and `.fbx` files](#bringing-in-art-and-sound) that the editor has prepared. Any one mesh can use up to 72 bones; a mesh with more is drawn without moving, and the log says so.
- The sandbox's `Walkers.cpp` is a whole example, and `tools/make_figure.py` makes the person in it.

## A 3D world to walk around

`examples/playground/` puts everything in this section together: a level made in Blender with a character to walk round it, in a window, by touch or in VR (`vr.enabled` in its `playground.yaml`). Press G in it to see what the physics sees. It's a [scene of objects](#objects), so it opens in the editor. What follows works without those too.

### Levels

Make the level in Blender, export it as glTF (`.glb`) with **Custom Properties** and **Punctual Lights** ticked under Include, and load it:

```cpp
level.load("assets/level.glb"); // Once
level.addTo(world);
level.setUpLights(lighting);

world.runPhysics(dt); // Each fixed step
level.afterStep();

level.update(alpha); // In onUpdate()
level.draw(lighting, &frustum); // In onDraw3D()
```

Whatever has no custom properties is scenery: solid, drawn and never moving. Give an object properties (Object Properties > Custom Properties) to make it more than that:

| Property | What it does |
| --- | --- |
| `mass` | Falls and gets pushed around, weighing this many kilograms |
| `moves` | Goes where `level.carry()` takes it each step, along with whoever stands on it: lifts, doors, platforms. Whatever is parented to it goes too. |
| `solid` | The shape it has for physics: `mesh`, `hull`, `box`, `ball` or `none` |
| `trigger` | Lets everything through, but the world says what's in it |
| `hidden` | Isn't drawn |
| `echo` | What it's made of to sound: `stone`, `plaster`, `wood`, `metal`, `glass`, `cloth`, `earth`, `water`, or `none` to let sound through. Without it, the name of its material in Blender says, such as "old bricks" or "Wood floor", and anything else counts as plaster. |
| `kind` and any others | For the game: `level.findKind("coin")` and `level.find("door")` find objects, and `object.getNumber("seconds", 2.0f)` reads a property. Empties work well for places such as where the player starts. |
| `intensity` and `range` | On a light, how bright it is and how many metres it reaches |
| `shadows` | On a light, it casts shadows |
| `shape`, `width`, `height`, `size` | On a light, `panel` is a flat one `width` by `height` metres, like a window, and `tube` is a line `width` metres long, like a neon sign. `size` is the radius of a tube, or of a bulb or torch; larger ones have softer highlights, and softer shadows when ray traced. |
| `baked` | On a light, `bake_light.py` works its light out beforehand, so it costs less. It can't move or change then. |
| `room` | On an empty shaped like a box, what's inside it is pictured for shiny things in there to reflect |
| `unreflected` | Left out of those pictures, such as a mirror ball that would see itself |
| `live` | On something that glows, one of the level's lights gives its light, so it isn't counted twice |

`tools/make_level.py` makes a level that uses nearly all of these, `tests/assets/level.glb`, along with the playground's scenery and the models in it. Run it with `blender --background --python tools/make_level.py`.

### Characters and the camera

- A `cyclone::Joint` is a ball joint until you give it `limits`, for how far it turns and swings, and a `muscle`, which turns it towards `wanted` without ever pulling harder than its `strength`. Call `setRest()` with the bodies where they belong first. Colliders with the same `family` only touch each other when both agree in `touchesParts`.
- `cyclone::Character` walks, jumps, climbs steps, slides along walls, stays on slopes, rides lifts and pushes loose things. Each step, call `move()` with the velocity you want, before `runPhysics()`. `CharacterSettings` has its height, jump and steepest slope.
- `engine::FollowCamera` follows behind or looks through their eyes when its distance is 0, and moves in when a wall is in the way. `getWalk()` turns a stick or keys into a direction as seen by the camera. `CameraShake` is for explosions; leave it out in VR.

### Asking the physics world

- `world.castRay()` and `castSphere()` find the first thing in a direction, `findInSphere()` everything near a place, and `findContacts()` what a shape would touch. A `QueryFilter` leaves things out.
- `layers` and `touches` on a collider decide what it can hit. With `isTrigger` it hits nothing, and `getEntered()`, `getInside()` and `getLeft()` say who's been in it after each step.
- `world.getContacts()` lists what's touching, and each contact's `speed` is how hard it hit, for sounds and damage.

### Effects

`engine::Effects` draws particles: `effects.play("explosion", place)` for something that happens once, and `start()`, `move()` and `stop()` for something that goes on, like a torch. Dust, sparks, smoke, fire, explosion and pickup are built in. Draw them last in `onDraw3D()`.

Make your own in the [Effect Editor](#making-effects), without code. It saves `.effect` files, which are played by their path: `effects.play("assets/effects/Dragon Fire.effect", place)`. One that's edited changes at once in a game that's running. `prepare()` reads one beforehand, so playing it the first time doesn't hold anything up, and `addLights()` gives your `Lighting` what they shine. `playTurned()` and `startTurned()` are for those that have a front, such as a portal.

A layer with 1000 or more in the air at once is moved, sorted and drawn by the graphics card, by itself. It looks and behaves the same, but there can be 262,144 of it, or 16,384 on phones and headsets. A whole frame with 333,000 took about 14 ms on a hot RTX 3060 laptop. `countOnCard()` says how many there are. Browsers can't do that, so they show fewer.

A settings file can have small ones too, as `examples/playground/config/playground.yaml` does.

### Debug gizmos

`getGizmos()` draws lines, arrows, shapes and labels from anywhere, even in a fixed step, until the next frame or for as many seconds as you say:

```cpp
engine::Gizmos& gizmos = getGizmos();
gizmos.setShown(true); // They're off to start with, and cost next to nothing then
gizmos.arrow(place, place + velocity, engine::YELLOW);
gizmos.label(place, "target", engine::WHITE, { .seconds = 2.0f, .isOnTop = true });
showPhysics(gizmos, world); // Every collider, contact and trigger
```

It can also draw a camera's view, lights and a model's bones.

## Objects

`libs/objects` makes a scene from game objects, each with a name, a place, others inside it, and components that say what it is and does. The [editor](#the-editor) makes and changes such scenes. A game needn't use them, and can have scenes of both kinds. `examples/yard` is made this way.

```cpp
getScenes().add<objects::WorldScene>("yard", "assets/yard.scene");
getScenes().switchTo("yard");
```

| Component | What it's for |
| --- | --- |
| `Shape` | A box, ball, cylinder, cone, plane or rock, with a colour, roughness and glow. Each `seed` is another rock. |
| `Model` | A `.glb` or `.obj` file, read once however many show it, and [which of its moves](#bringing-in-art-and-sound) it does |
| `Sprite` | A picture or a drawing that stands in the scene, with its moves; see [2D games](#in-scenes) |
| `Light` | A bulb, spot, panel, tube or the sun |
| `Sky` | Light from all around, the sky itself, and haze |
| `Camera` | What the game sees from, being the first one that's on. `flat` is for 2D games, where `height` is how much of the world it sees. It also has [effects for the whole picture](#how-the-picture-looks). |
| `CameraShader` | Changes the whole picture with [a shader of your own](#shaders-for-a-camera) or a ready-made one. It goes on a camera, which can have several. |
| `ComputeShader` | Moves thousands of points, or paints the `Shape` beside it, with [a compute shader](#compute-shaders) of your own or a ready-made one |
| `Body` | Something physics moves, that stays still, or that's carried by its object. As a trigger it's solid to nothing. Its `echo` says what it's made of to sound. |
| `Character` | Someone who walks, jumps, climbs steps and rides lifts, as a script beside it asks with `walk()` and `jump()` |
| `Level` | A place [made in Blender](#levels), with its solid walls, lights and echoes |
| `Sound` | A file, or one of the game's own from its settings, heard from where it is |
| `Effect` | Fire, smoke, sparks or any of the game's own [effects](#effects), such as a file from the [Effect Editor](#making-effects) |
| `Wind` | Blows the way its object faces, and carries smoke, snow, leaves and whatever else is light in effects. It roughens water, and is heard in the ears of whoever stands in it, less behind walls and under a roof: `loudness` is how loud, or 0 for none. |
| `Value` | A number, some text, or a yes or no that anything finds by its name, and that can be saved; see [Named values](#named-values) |
| `Canvas` | A menu or an on-screen display, made of the objects inside it; see [Canvases](#canvases) |
| `Panel`, `Text`, `Picture`, `Bar`, `Space` | What a canvas shows. A panel places what's in it in a column, in a row, or each by itself. |
| `Button`, `Slider`, `Switch`, `Picker`, `TextBox` | What the player uses on one |
| `Theme`, `Language` | How canvases look, and the words on them |
| `Canvases` | Which of the Global scene's canvases a level shows or hides |
| `Door`, `Pickup`, `Health`, `Harm`, `Patrol`, `Talker`, `Checkpoint`, `Goal`, `Mover`, `Spinner`, `Lifter` | What things do in most games, with nothing to write; see [Behaviours](#behaviours) |

**A component of your own** is a class in the game. What `visit()` lists is in the Inspector, scene files, undo and the command line, with nothing more to write:

```cpp
#include <cmath>

#include <objects/Component.h>
#include <objects/GameObject.h>

class Swing : public objects::Component
{
public:
    static constexpr const char* TYPE = "Swing"; // What scene files call it
    static constexpr const char* HELP = "Swings to and fro"; // What the Library says about it

    void visit(objects::Properties& values) override
    {
        values("angle", mAngle, { .help = "How far it swings to each side", .unit = "degrees" });
    }

    void onFixedUpdate(float dt) override
    {
        mTime += dt;
        getObject().setAngles({ 0.0f, 0.0f, mAngle * std::sin(mTime * 2.0f) });
    }

private:
    float mAngle = 30.0f;
    float mTime = 0.0f;
};

const objects::AddComponent<Swing> SWING;
```

- Values can be numbers, flags, text, vectors, colours, enums with `.choices`, files with `.files`, lists of those, and an `objects::Reference<T>` to another object or component, which gives null once that has gone.
- `onStart()` runs once when the game starts, or when it's added later, and `onStop()` before it goes. `onTouch()` tells both sides when something comes into or out of a trigger, including when it's deleted or turned off. `onKnock()` tells them when they run into each other, and how fast.
- `onDraw2D()` draws over everything, such as how many coins there are.
- `onKeep()` lists what else a component goes by, such as a timer, for when a game goes [back a few seconds](#going-back): `void onKeep(core::Snapshot& snapshot) override { snapshot(mTime, mIsOpen); }`. What `visit()` and `publish()` list is kept already. It can list numbers, text, vectors, `Reference`s, lists of those, and structs with a `keep()` of their own.
- `getObject().get<T>()` finds a component beside it, and `getWorld()` everything else: `find("Barn/Lamp")`, `add()`, `copy()`, `remove()`, and `getPhysics()`. What's removed while components are running goes once they have.
- `getWorld().addPrefab("assets/crate.prefab")` adds one of a [prefab](#the-editor), as the yard's `Dropper` does. A value with `{ .files = ".prefab" }` lets the Inspector say which.
- `GameObject` and `Component` are both an `Object`, so each has an id that stays the same through saving, undo and playing.
- A component whose code is missing keeps its values, so opening and saving a scene never loses them.

### Behaviours

What most games need is there already, and works seen from the side, from above and in 3D. Add one to a [card](#the-library) or an object, and change what it's set to right there.

| | |
| --- | --- |
| `Door` | Slides or swings open when someone is near, when they use it, or only when it's told to, and shuts behind them. It can need something, such as a key. |
| `Pickup` | Something to take by touching it. It adds to a number with a name you choose, such as `coins` or `key`, or gives back `Health`. |
| `Health` | How much someone can take. The player goes back to the last `Checkpoint` when there's none left, and anything else goes away, unless you say otherwise. |
| `Harm` | Hurts who touches it and pushes them back: spikes, an enemy, or only at a move such as `attack` |
| `Patrol` | Walks there and back, turns at walls and edges, and goes after the player when it `sees` them |
| `Talker` | Says something a line at a time, over its head. It can want something, and give something for it. |
| `Checkpoint`, `Goal` | Where the player goes back to, and where the level is won |
| `Mover`, `Spinner` | Goes there and back, such as a lift, or round and round |
| `Lifter` | Lets the player pick up loose things, carry them and throw them. It's as long as they hold the control called `lift`, which is E, the left face button or the left mouse button. In a headset it's squeezing either hand. Where they look at sand that moves, it's a [handful of that](#sand-that-moves). |

- **The player** is whoever has a [`Walker`](#characters-and-the-camera) that listens to the controls. Nothing has to be told who that is.
- **Names join them up.** A `Pickup` that counts `key`, a `Door` that needs `key` and a `Talker` that gives `key` are all about the same keys. It's a [named value](#named-values), so a canvas can show it and code can change it. A `Value` with that name in the [Global scene](#the-global-scene) keeps it from one level to the next.
- **What the player has** is shown in a free corner of the screen, until a canvas of the game's own shows that name. What needs a key says so over itself, such as "0 / 1 key".
- **To use something** they press the control called `use`, which is E, the left face button or Use on a touch screen until the [settings](#controls) say otherwise. Only the nearest thing hears it.
- **Each tells of what happens**, as [events](#events) such as `Opened`, `PickedUp`, `Hurt`, `Died`, `Agreed` and `Won`. A **Sound** or an **Effect** can go off with any of those, and a [link](#links) can have one do something: a chest that opens once an enemy has `Died`, say.
- **Moves go by name.** Someone who's hurt does their `hurt`, and one with no health left their `die`, if the art has those.

### The Global scene

A project can have one more scene, for what's there whichever scene is played: music, the score, menus, or what the player carries. It loads before the first `WorldScene`, and goes on while others load, start again or are paused. It takes the place of singletons and static variables, with everything in it to be seen and changed in the [editor](#the-editor), and it starts afresh each time the game does. The playground has its coin counter there, and the most coins there have ever been.

The game's settings name it, which the editor does for you with the first object you add under **Global**:

```yaml
scenes:
  global: assets/playground_global.scene
```

- Things in a scene find what's Global as they find each other: `getWorld().findComponent<Score>()`, `find("Music")`, or a `Reference` picked in the Inspector. Their own scene is looked through first.
- Something Global can't have a `Reference` to a thing in a scene, which comes and goes. It asks for what's there now instead, `getWorld().getLevel()`, which is null between scenes, or is told: `onLevelStart()` and `onLevelEnd()` give it each scene as it comes and before it goes.
- Everything there is drawn, heard and lights the scene as usual, but nothing solid belongs there and no `Effect`, as each scene has its own physics and particles. A player who goes from scene to scene keeps their belongings there, and has a body in each.

### Named values

A component can publish a value by name, such as `health`, and anything can show or change it with only that name. A health bar then needs no pointer to the player, who comes and goes with each scene. `publish()` lists them as `visit()` lists what's kept in the scene file:

```cpp
void publish(objects::NamedValues& values) override
{
    values("health", mHealth, { .full = mMostHealth });
    values("gems", mGems, { .isSaved = true });
}
```

```cpp
const std::optional<std::string> text = getWorld().fillText("{health} / {health.full}"); // Nothing while nobody publishes it
const std::optional<objects::NamedValue> health = getWorld().findValue("health"); // Its getShare() is how full a bar is
const std::int64_t gems = getWorld().getValue("gems").getWhole();
if (!getWorld().setValue("gems", core::Data(gems + 1)))
{
    // Nothing publishes it now
}
```

- **It's found wherever it is**: in the scene that's played, one that's paused under it, or the [Global scene](#the-global-scene), whoever asks. When its component is turned off or goes, there's no such value, so what shows it can hide.
- **Saved** ones are kept between runs with nothing else to write, and put back before `onStart()`. They also last when a scene starts again, so what should start afresh each time isn't one to save.
- **A `Value`** is a component that's only that, for one with no code. The playground's `best_coins` is one, on an object in its Global scene, with **Saved** ticked.
- Each name is for one thing. When two in a scene publish it, the first is used and the log says so. For something that several have, such as the health of every enemy, publish it only for the one that others look for.
- `{speed:1}` in a text has one digit after the point.
- A game without objects can use `getSavedValues()` itself, with `set()` and `get()`. For progress in slots that players choose from, use [Saves](#saved-games).
- They're kept in one file for each game, in the same places as saves.

In the editor, **Windows > Values** lists them all, to watch and change while the game plays, and to forget what's saved.

### Events

A named value is for how things are. For something that *happens*, a component tells of an event, and whatever cares does something about it. Neither has to know the other. An event is any struct with a `TYPE`, and a `visit()` when it carries something:

```cpp
struct CoinTaken
{
    static constexpr const char* TYPE = "CoinTaken";

    int worth = 1;

    void visit(objects::Properties& values) { values("worth", worth); }
};
```

```cpp
tell(CoinTaken{ .worth = 5 }); // In a component. Anything else has getWorld().tell(...), which comes from nobody.
```

`connect()` lists all that a component has to do with events, as `visit()` lists what's kept in the scene file:

```cpp
void connect(objects::Events& events) override
{
    events.on<CoinTaken>([this](const CoinTaken& taken) { mFound += taken.worth; }); // From anyone
    events.from(mDoor).on<Opened>([this]() { ringBell(); }); // Only from what this Reference points at
    events.tells<LevelDone>("When all the coins are found"); // One it tells of
    events.can("ring", [this]() { ringBell(); }); // Something it can be told to do
    events.can<float>("dim", [this](float by) { mBrightness -= by; }, { .help = "Darker by this much" }); // With one value
}
```

- **Who hears it:** everything that's on in the same scene, and in the [Global scene](#the-global-scene). One told of in the Global scene is also heard in the scene on top, but not in one that's paused under it.
- There's nothing to sign up for or take back. It stops with the component, goes on after [going back](#going-back), and when `mDoor` points at another door it hears that one.
- What's done can take the event, the event and the `GameObject*` it came from, or nothing. That pointer is null when it came from nobody or that has gone.
- Everyone hears one event before the next. What's told of in `onStart()` waits until everything that starts along with it has, so the order doesn't matter. The playground's coins are counted that way.
- Something that starts later doesn't hear what happened before. What it needs to know then is a named value.
- When two events keep setting each other off, they're stopped after 32 rounds and the log says so.
- `connect()` has to list the same things each time, whatever the component is like then. It's also asked in the editor, where nothing plays, so only what's inside the `{ }` of each may use the object or the world.
- `getWorld().act(object, "Bell.ring")` has an object do what it can be told to, and `getWorld().act(object, "Lamp.dim", "0.5")` gives it a value. Every component can `turnOn`, `turnOff` and `toggle`, and so can every object, which can also be told to `remove` itself, to `goToScene` or to `announce` an event by its name. A `Sound`, an `Effect`, a `Canvas` and a `Value` have more.
- Some events are there without any code: a `Button` tells of `Clicked`, a `Body` of `Entered` and `Left` when it's a trigger and of `Knocked` when it isn't, and a `Character` of `Knocked`. They're in `objects/UsualEvents.h`.
- What the player does is there too, in `objects/InputEvents.h`. `ControlPressed` is one of the game's [controls](#controls), such as "jump", whichever key or button it's on. `KeyPressed`, `MousePressed`, `GamepadPressed` and `GamepadConnected` are for one in particular. Each has one for the opposite. They come from no object, so hear them from anyone. While a menu is open or the player types nothing is pressed, but what was already down still comes up.
- For one object and one other that it always works with, a `Reference` and a plain function call are still simplest.

#### Links

A `Link` has something done about an event without any code: when this Button is `Clicked`, the Door does `turnOff`. It's a component, so it's kept in the scene file, and undo, prefabs, merging and going back work as they do for any other.

In the Inspector, **Events** lists what an object tells of. The **+** beside one links it to something, and then:

| Value | What it says |
| --- | --- |
| From | Whether the event has to come from this object, from another one, or from anyone |
| To, Does | Which object does something about it, and what. The button beside **Does** lists all that it can. |
| With | What it's given for that, if it takes anything. `{worth}` is what the event carries by that name, and `{coins}` a [named value](#named-values). |
| Only If | One of those names, and how it has to compare: `coins` is at least `{coins.full}` |
| Every, Once, Wait | Only each third time, never again after the first, or some seconds later |

- The playground's gold light goes on that way when the last coin is found.
- Under a link's title is all of it in words, such as "When CoinTaken anywhere, Menu does Canvas.show". When it can't do anything as it is, that's said there too, and in the log if that happens while the game plays.
- Keep one for an event from anyone on the object that does something about it.
- Links hear an event after everything in code has, so a named value that the event changes is already right for **Only If**.
- For something the player does, pick `ControlPressed`, and **Only If** its `control` is `jump`, or another of the game's [controls](#controls). For one key whatever the player has chosen, pick `KeyPressed`, and **Only If** its `key` is `E`. There's nothing to say under **From** then, as it's always the player.
- The yard's Space key, or A on a controller, drops a crate that way.
- One that has its own object `turnOn` or `toggle` still works while that's off, so one key can turn a lamp off and on again. Nothing else on an object that's off hears anything.
- They're for joining things up. What needs loops or sums is still a component.
- A link can also have an object `announce` an event for anyone, such as `GateOpened`. That needs no struct, but when there is one by that name it's told of with its usual values.

**The Event System window**, in the Windows menu, has the same links as a flow chart, for a whole scene and Global at once. What tells of events is on the left, and what does something about them on the right.

- **Drag from an event** onto what another object can do, or onto the object to pick from all that it can. In empty space, it finds anything there is.
- **An event for anyone** is a purple box, which says how many hear it or that nobody does. Drag an event onto it to have it announced, and from it to have something listen. **+** makes a new one or adds one of the player's, such as `ControlPressed`, and choosing one has the Inspector say who tells of it and who hears it.
- **Drag either end** of a link to put it somewhere else. Right click it to turn it off or have it wait, count or happen only once, and press Delete to take it away. That never takes an object out of the scene.
- **Dashed lines** are written in C++ and can only be changed there. A double click opens the code.
- **Red lines** can't work as they are, such as when an object they point at has gone or when events set each other off in a circle. Point at one to see why.
- Things that are alike, such as every coin, are one box, and linking that links them all. Right click it for a box for each.
- It shows **What's Linked** at first, and otherwise only what has to do with **What's Chosen**, or **Everything** that tells of events. Drag objects in from the Hierarchy to link something new.
- F goes to what's chosen, A shows all of it, the wheel zooms, and the right or middle button moves it. Boxes stay where you put them until **Lay it all out anew**.

While the game plays, the chart shows what happens in it:

- **What just happened is green**, with a dot that goes along its line, and stays marked with how often it has. Hold the mouse over a link to see how often it held back, such as one that's only for once.
- **The history** below has every event in order: when it was, who told of it, what it carried and what came of it, or why a link did nothing. The search at the top looks through it too. A click chooses what it was about in the chart.
- **Go back** by dragging along the top of the history, or to right after something by double clicking it. The game is held [as it was then](#going-back), and the counts are those of that moment.
- **Pause the Game When It Happens** is in the menu of a link, an event and the round end that a line starts from, and in the Inspector. Those have a red dot, and are remembered until you take it off.
- **Try It** has a link do what it's for right away, whatever its event, **Only If** and the rest say. **Make It Happen** tells of an event with its usual values.

The engine's own events, such as `Clicked`, are only in the history when something hears them. All of this also works on [a game that runs by itself](#connecting-to-a-running-game), but for going back.

### Canvases

A menu or an on-screen display can be made of objects too. An object with a `Canvas` is one, and the objects inside it are its elements, in the order the Hierarchy has them. In the [Global scene](#the-global-scene) it's set up once and is there in every level. The playground's coin counter is made this way, with no code of its own.

- **Text and values:** a `Text` such as `{coins} / {coins.full}` shows [named values](#named-values), and `@menu.play` a word from the `Language`. A `Bar` shows how full a value is. Both are gone while nothing publishes the value.
- **Shown while** takes a value's name, and has an element there only while that's yes or more than nothing, or the other way round after a `!`. **Usable while** does the same for whether it can be used.
- **Tied to** has a slider, switch, picker or text box show a value and set it. If the value is a saved one, that's a whole setting without any code.
- **A button** can open another canvas, close its own, or go to another scene. For anything else, `onClick(GameObject& button)` is called on every component of the button and of what it's inside, up to the canvas.
- **Menus** are canvases with **Menu** ticked. The topmost one that's open gets the keyboard and controllers, and nothing under it can be used, whichever scene each is in. It frees the mouse, and can pause the level while it's open. Escape closes it, or opens it with **Opens with start** ticked.
- **Which are over which:** Global's are over the level's, and in one scene those with more **Order** are over the others.
- **In a level**, a `Canvases` component says which of Global's to show or hide there, such as no coin counter on the title screen.
- **Place** says where it is: on the screen, in the world where its object is, or on a wrist. In a headset the screen is the panel that floats ahead, and a hand points at the others; without one, a wrist is the screen. In the world, **Area** is how much room there is on it, **Width** how many metres that takes up, and **Faces player** turns it to them, as for bars over enemies. It's only seen from its front, and is used with the mouse, or by looking at it while the mouse turns the camera.
- **How it looks** is up to a `Theme`, the scene's own or else Global's, which names a [theme file](#themes). Without one it's the `glass` base.
- In code, `getWorld().findComponent<T>()` finds any of them. Set its values and call `onChanged()`, or `show()` and `hide()` a canvas. `isClicked()` on a button and `isChanged()` on a setting say what happened this frame.

In the editor, the Game window shows them while nothing plays. Click an element there to choose it, and drag it to move it. A hidden canvas is seen while something on it is chosen.

## Finding a way

`examples/paths/` has people on stairs and bridges, round a planet and inside a spinning space station, beetles on walls and ceilings, and birds flying through windows. Click to send them somewhere or put a crate in their way. `libs/ai` does the work:

```cpp
const ai::Walker person = { .radius = 0.3f, .height = 1.7f, .step = 0.4f }; // Metres
ai::SurfaceMap map(engine::collectTriangles(level), person); // While loading
ai::PathFinder finder;
ai::Path path;
if (finder.find(map, engine::toAi(from), engine::toAi(to), path))
{
    follower.follow(path); // An ai::PathFollower, one for each character
}
```

- **Which way is up** is the third thing a `SurfaceMap` takes, an `ai::UpRule`: `oneWay()` for ordinary ground, `awayFrom()` a planet's middle, `towards()` the middle of a hollow ball, `towardsLine()` for a spinning station, `awayFromLine()` for a tree trunk, `anySurface()` for things that climb, or `custom()` for a function of your own.
- `ai::AirMap` is for what flies or swims, in a box of space. `ai::GridMap` is for flat 2D maps, and `Tilemap::makeGridMap()` makes one.
- **Following:** `advance()` and `getFooting()` move something along the path exactly, with its up turning over corners. `steer()` only says which way to go, for a `cyclone::Character` or anything else with physics.
- **In the way:** `addObstacle()`, `moveObstacle()` and `removeObstacle()` are quick enough while playing. When `map.getVersion()` changes, find the way again.
- **Ground that's slow or forbidden:** mark it with `setArea()`, then say what each kind costs in a `PathWish`.
- **Leaps and ladders:** `addJump()` joins two places. The follower stops there, `getJump()` says which it is, and the game makes the jump in its own way.
- When there's no way there, the path goes as near as it can and `find()` gives false.
- A map for a large level takes a moment to make, so do it in `onPrepare()` with `loader.run()`.
- `showMap()` and `showPath()` in `engine/PathGizmos.h` draw them.

## Creatures

`libs/creatures` moves things with legs: it decides when and where each foot comes down, and the body goes along with it. No animations are needed, and the dog shows how it looks with some. `examples/creatures/` has them all to try.

```cpp
const creatures::Design design = creatures::makeAnimal("dog"); // Or loadDesign("assets/tripod.json")
const creatures::Skin skin(design); // Something to look at, once for all of them
creatures::Creature creature(design); // For each one
creatures::Mover mover(design);

mover.update(wanted, up, findGround, dt); // Which way and how fast, in metres a second
creature.update(mover.getMotion(), findGround, dt);

skin.draw(creature, lighting); // In drawSolids()
```

`findGround` is a function that gives what's hit between two places as an `engine::RayHit`, from a physics world, an `ai::TriangleTree` or anything else.

- **Animals:** person, dog, cat, horse, bird, lizard, spider, ant, crab, centipede, centaur and oddity. `scaleDesign()`, `addLegs()` and `removeLeg()` change them, and they still know how to walk. A big one takes slow steps and a small one quick ones, without being told.
- **Your own:** a creature's file lists a spine, limbs and details, and `"moves_like"` says which animal it takes after. `assets/tripod.json` in the example is a short one. `design.check()` says what's wrong with one. Files from older versions still load.
- **Running:** how the body rises and falls comes from when its feet push, so a fast one flies between its steps, falls freely while it does, and comes down hard. Less time on the ground (`ground` and `ground_drop` in a `Style`) means longer in the air.
- **Ground:** feet stay where they're put, aim for where the body is going, step onto and over things, and keep off edges and out of each other's way. Lizards, spiders and ants also go up walls and along ceilings. On a planet, give `update()` the way that's up there.
- **Moving about:** a `Mover` walks, climbs, stops at walls and cliffs, and leaps over gaps. `jump()` goes to a place, and `jumpAhead()` takes it as far as its speed does. One that's running keeps its speed through a jump and lands back in its run. Something else can do the moving, such as a `cyclone::Character`: fill in a `creatures::Motion` with where the body is.
- **Grip:** a creature can only push as hard as the ground holds. One that stops short from a run skids with its legs braced, and on ice its legs run on the spot before it gets going. Set `grip` in the `RayHit` that `findGround` gives: 1 is dry ground, 0.45 is wet and 0.15 is ice. `MoverSettings::grip` is how good its own feet are. `creature.getSkid()` is how fast its feet slide, for dust and scraping. Those that cling to walls, and long ones like centipedes, never slip.
- **Daring:** `MoverSettings::daring` is how much slipping it will put up with. At 0 it slows down and turns within what its feet can hold, so it never skids when there's no hurry. At 1 it does whatever it takes: it stops short in a skid, and in a sharp turn or a U-turn it whips round and runs the new way while it's still sliding. A creature that's sliding fast enough goes over an edge, even with `stopsAtEdges`.
- **Standing:** once it stops, its body moves over where its feet are instead of its feet shuffling under the body. `creature.getPlace()` is where it really is.
- **Limbs with a job:** `creature.reach()`, `carry()`, `strike()` and `release()` work on any limb, found with `findLimb("arm", 1)`. When it's a leg, the others spread out and carry on walking. The dog strikes with its mouth, also while it runs: a neck with `"jaw": true` has one more part at its end, which opens.
- **Movements:** `creature.setMoves()` gives it whole-body poses to go by from a file made with `loadMoves()`, which are fitted to its size, its steps and the ground. They hold for other bone lengths too, such as a dog with a longer back or shorter legs. The dog and the cat have them, in `examples/creatures/assets/`, written by `tools/make_dog.py` and `tools/make_cat.py` with what they share in `tools/moves_kit.py`. The cat's gallops were matched to 3D recordings of running cheetahs, made smaller for its size. `creature.act("sit")` does one of its own once it's standing; both also have sniff, stretch and shake, and their own ways to jump, to jump while running, to bite and to skid.
- **A mind of its own:** `creatures::Mind` picks somewhere to go, steers round what's in the way, slows down near things, looks before it turns, and stops to look about or rest. Give what its `update()` returns to the `Mover`. `goTo()`, `halt()`, `notice()` and `wantTo("sniff")` tell it what to do. It slows down in time to arrive without a skid, and less fast on slippery ground. `follow()`, `chase()` and `flee()` take something that moves, each frame; it pulls up hard when what it follows stops dead, and corners in a skid when it's chasing. Copy `getDaring()` into the `Mover`'s settings after each `update()`. `MindSettings::sense` is how well it judges slippery ground and drops when it's in a hurry: at 1 a frightened dog never slides off a wet cliff, at 0 it does.
- **Solid all over:** the body, neck, head, tail and knees keep out of walls, slopes and ceilings. On rough ground at speed a leg can still brush into a rock for a moment.
- `lookAt()` turns the head. `getFootfalls()` has each foot that came down this frame, and how hard, for sounds and dust.
- **Models from Blender:** a `creatures::Rig` takes the names of the bones in the spine and at both ends of each limb, and puts the creature's pose on the model. The model's own animations still play, and an `Animator` goes smoothly between the two.
- **Crowds:** `updateCrowd()` uses every CPU core and goes to less trouble for those far away. 300 dogs take about 5 ms on a gaming laptop.
- **Slow frames:** long ones are worked through in short pieces, so legs don't go wrong when the game stutters. Past 0.15 seconds a crowd just falls behind for a moment.
- **Knocks and falls:** give each `Member` of a crowd a `creatures::Reflexes`, and call `updateReflexes()` after `updateCrowd()` with a `cyclone::World` that has the ground in it. `knock()` hits one somewhere: a light knock makes it flinch and step to catch itself, and a hard one floors it, after which it lies still for a moment and gets up. `drop()` makes it go limp. `ReflexSettings` has how hard it is to floor, how long it lies there and whether it gets up without `getUp()`. Call `quicken()` on the world once, for speed: 24 animals all falling at once take about 11 ms a frame on a gaming laptop, 100 take about 50, and those that lie still cost little. Physics isn't exact for animals with hips under about 5 cm, so make an ant bigger before knocking it over.
- **Limping:** `creature.setHurt(limb, 0.6f)` makes a leg sore. It spends less time on the ground, only its toes rest, and the body comes up off it. From 0.9 the leg is held up and the others do the walking. Crowds slow down for it.
- **Skin:** `creatures::Skin(design)` draws a creature with a tube for its spine and each limb. `Skin(design, SkinShape::SMOOTH)` instead wraps one seamless skin over the whole body, the way clay would go over a wire frame: the body flows into each hip, shoulder, neck and tail, and each part of it bends with the bones nearest it. It's made with any arm, leg or wing that lies against the body swung out just far enough to clear the body and the other limbs, as in an X pose, and then folded back, so it never webs to them. Heads, muzzles and hands are part of the same skin, while eyes, ears and jaws stay as they are. It's drawn from both sides, so skin squeezed inside out at a tight bend still shows. It takes a few tenths of a second to make, so make it once for each design. `examples/creaturestudio/` (`creature_studio`) shows it from every side, next to the tubes.

### Creatures in 2D

`libs/creatures2d` makes 2D creatures from the same designs, for side-on games on a tile map. Each body is points held together by links, with its limbs reaching for holds on the tiles and pulling it along, so it bends, slumps and gets knocked about. `examples/creatures2d/` (`creature_caves`) has all twelve in a cave to drive or watch.

```cpp
const creatures::Design design = creatures::makeAnimal("lizard");
creatures2d::Creature lizard(design, pixelsPerMetre, feet, 628.0f); // Gravity in pixels a second, each second
lizard.setGoal({ 1.0f, 0.0f }, 0.45f); // Which way, and how fast for its size
lizard.update(map, physics, dt); // Each fixed step
creatures2d::drawCreature(lizard, look);
```

- **Getting about:** legs step to the gait of the animal they come from. Climbers such as the lizard, spider, ant and centipede go up walls, along ceilings and over edges. Arms grab poles and the tops of ledges, and a person pulls up onto one at their waist. `jump()` crouches and leaps; `setLimp()` lets it fall in a heap and get up again; `knock()` sends it flying.
- **Tiles:** the same tilemaps as 2D games, with `solid`, `platform` and `slope`, and also `pole`: `up` for one to climb and `across` for a bar to hang from.
- **Finding a way:** `creatures2d::Ways` works out where a body of that size can go: walking, stepping up and down, dropping off edges, jumps and, for climbers, walls and ceilings. A small one squeezes through a tunnel a big one goes round. `WayFollower` steers along what `find()` gives.
- **Soft things:** `Blob` keeps its size as it squashes, and splits in two; `Cloth` hangs and blows in the wind.
- **Looks:** an outline, the far legs a shade darker, and turning round drawn as the body squashing through side-on. Draw into a `PixelCanvas` for pixel art.

## 2D games

`examples/platformer/` is a small but whole 2D game: two levels, a title screen with save slots and four languages, and sounds made in code.

- **Levels:** `engine::Tilemap` loads maps from [Tiled](https://www.mapeditor.org) saved as JSON (`.tmj`), with their tilesets, animated tiles, pictures further back, and objects. Give tiles the properties `solid`, `platform` or `slope` (such as `0 1`, its height at the left and at the right) in Tiled, and `TileMover` walks and falls by them. `matchEdges()` picks edge and corner tiles for maps made in code.
- **Physics:** `TileMover` needs no physics world. For one, `findSolidAreas()` joins the tiles into a few rectangles for `cyclone2d`.
- **The view:** `FollowCamera2D` follows someone, looks ahead of them, stays inside the map and keeps to whole pixels. Draw into a `PixelCanvas` for pixel art, between `beginCamera2D(camera.getView())` and `endCamera2D()`. `sharpen()` keeps text on one sharp, `Kind::OVERLAY` is see-through for a HUD over another, and `enlarge()` with `presentIn()` fills any area with even pixels.
- **Characters:** `SpriteSheet` loads [Aseprite](https://www.aseprite.org) files as they're saved, `assets/hero.aseprite`, with each tag as a move by that name. It also takes Aseprite's exports (JSON with tags), and cuts up a plain picture. Each character has a `SpritePlayer`, and `hasReached()` is for things like footsteps.
- Seen from above works too: leave out gravity, and use `makeGridMap()` to find ways.
- `python tools/make_platformer.py` draws the example's pictures and writes its maps. Once you edit them in Tiled, don't run it again, as it would write over them.

### In scenes

Scenes and the editor do all of this too, and 2D and 3D share one kind of scene. Tick **For a 2D game** when making a scene, or press **2D** above the Scene window at any time, then drag pictures in from the Project window. They arrive as [what they were said to be](#bringing-in-art-and-sound): a character walks, a wall is solid, and those that are seen from above don't fall.

- A `Sprite` stands with its foot on its object's place. `layer` puts it over others, and `byFoot` has those further down be in front, for things seen from above. In a 3D place, `facesPlayer` and `lit` have a flat drawing stand among the rest, turned to whoever looks and lit by the same lamps.
- `move` is what it does at first. A link can have it `play` another, and it tells `Finished` and `Reached` as a `Model` does.
- `seenFrom` on a `Body` or a `Character` makes it flat. From the `side` it falls, tips over and never leaves the picture. From `above` it doesn't fall, and drag slows what's pushed. It's still solid from front to back, by `depth`, so it can bump into 3D things as well.
- Colours are just as they were painted while the camera is flat, with `background` behind everything.

In code it's a component like any other: `getObject().get<objects::Sprite>()->play("jump")`. 2D lights aren't in scenes yet.

### Painting with tiles

Levels are painted in the Scene window with **tiles**, small parts of a drawing that fit together. **Painted with tiles**, when making a scene, starts one with some ground and simple tiles to paint more with. Any drawing can be cut into tiles as well: choose it in the **Tile Painter** window and say how large they are, or give it a name with `tiles` in it before [bringing it in](#bringing-in-art-and-sound). Dropping such a drawing in a scene starts a layer of it.

Choose something in the Tile Painter and drag in the Scene window. What's about to be painted shows under the mouse.

- **Joins itself** has things like ground, brick and water, whose corners, edges and middle find their own places. To make one, draw 3 by 3 tiles that are its corners and edges round its middle, drag over them under **Single tiles**, give them a name and press **Join Them**. A row of 3, such as planks, or a column of 3 works too. 2 by 2 tiles drawn round a hole are its **inner corners**.
- **Single tiles** are painted as they are. Dragging over several makes a stamp of them all. X and Y flip it and Z turns it.
- The **tools** are B brush, U box, G fill, E eraser and I to take what's there, which a click with the right mouse button does with any of them. Holding Shift draws a line from where you were. Each stroke is one step for Ctrl+Z. Escape, or any of the handles, goes back to choosing things, and T paints again.
- **What it is to stand on** is guessed from the drawing: a full tile is a wall, a slanted one a slope, and a thin one along the top a platform, which can be jumped up through and dropped down from with down and jump. Choose another if that's wrong, or **Only looks** for flowers.
- **Layers** go from the front to the back. **Only looks** has nothing bump into a whole layer, such as for hills far behind.
- **Draw on It** opens the tiles in the [Pixel Editor](#drawing-with-pixels), with lines round each and a small picture of how the one under the mouse fits with others. The level changes when you save, also while you play.

Painting while you play works too, and **Play Changes** keeps it for the scene. Two people can paint different places of one level, and Git puts both together.

In code, `getObject().get<objects::Tiles>()->setTile({ 12, 4 }, "ground")` changes a level as it's played, such as for a wall that breaks. Everything here has a command: `engine tiles paint ground 0,0 --to 9,1`, and `engine tiles read` shows a level as text.

## Fonts

`engine::Font font("assets/name.ttf")` loads a `.ttf`, `.otf` or `.fnt` file, and `engine::drawText(font, "Hello", { 20, 20 }, 32, engine::WHITE)` draws with it at any size. It has the letters of English and other European languages written like it; pass any others you need when loading it. Load a bigger size than the usual 48 pixels for huge titles, so they stay sharp.

For text in the 3D world, such as names, signs and damage numbers, load an `engine::Font3D` at the start (it takes about a quarter of a second) and draw at the end of `onDraw3D()`, after the sky:

```cpp
engine::drawText3D(font3D, "Ada", engine::faceView(getView(), place), 0.3f, engine::WHITE); // 0.3 m tall, turned to the viewer
```

It stays sharp up close, hides behind whatever is in front of it, and works in VR. `faceView` gives a transform that turns to the viewer; use any other one for a sign that stays put.

A menu's font is set in its theme, below.

## Menus

Menus and on-screen displays are made with `libs/ui`, and how they look is in a theme file. The title screen, pause menu and box counter in `app/` use it, and `examples/menus/` has everything it can do on one screen, in four looks. Dear ImGui is still there for tools and debugging, as in the sandbox. In a scene made of objects they can be [objects as well](#canvases), made in the editor; what follows is for making them in code.

Add the elements once, then each frame update the canvas, ask what happened, and draw it:

```cpp
// The scene has a ui::Canvas mMenu(session.theme). In onLoad():
const ui::Id panel = mMenu.addPanel();
mMenu.setAnchor(panel, ui::Anchor::MIDDLE);
mMenu.addText(panel, "Options", "heading");
mVolume = mMenu.addSlider(panel, "Music", { .low = 0.0f, .high = 100.0f, .step = 5.0f, .unit = "%" }, 70.0f);
mDone = mMenu.addButton(panel, "Done", "primary");

// In onUpdate():
mMenu.update(getInput(), (float)frameDt);
if (mMenu.isChanged(mVolume))
{
    setMusicVolume(mMenu.getValue(mVolume));
}
if (mMenu.isClicked(mDone))
{
    pop();
}

// In onDraw2D():
mMenu.draw();
```

- **Elements** are panels, rows, text, pictures, buttons, sliders, switches, pickers, boxes to type in, bars, and lists that scroll. A panel that's too tall for the screen scrolls as well, by dragging it with a finger, the mouse or the trigger in VR. Where a menu scrolls, dragging a slider up or down scrolls and dragging it sideways moves it. They all work with a mouse, a finger, the keyboard, a controller, and a hand in VR. Columns and rows place what's in them; `setSize`, `setShare` and `setAnchor` change that.
- **Text boxes:** `addTextBox` is for typing a name and the like: `getTyped` is what's in it, `isChanged` says when a letter changes it, and `isClicked` when the player presses Enter. Phones bring up their own keyboard. There's no keyboard on the screen for controllers and VR, so don't make players type to get on.
- **One of several:** `setOn` on a button shows that it's the chosen one, as for tabs. The theme's `on` says how that looks.
- **Something that stays up**, such as a score, is a canvas that's never hidden. Make it in the scene, or in `Game` to keep it across scenes, and change what it says with `setText` and `setValue`. `setUsesKeys(false)` leaves the keyboard to the game.
- **Animations:** elements arrive and leave by themselves when they're shown and hidden. `setIdle` gives one something to do all the time: pulse, bob, sway, spin, blink, or a band of light. `play` does something once: bump, shake, hop or flash. `animate` moves, turns, resizes or fades one, with a choice of easing. `setFrames` plays the frames of a sprite sheet.
- **Pictures:** `setPicture` puts one on anything. With `slice`, how many pixels its corners take up, those keep their size while the middle stretches, so one picture fits a button of any size. `sliceSize` is how large the corners are drawn. The style's `corners` round the result off, and stay sharp at any roundness and size, so leave the picture itself square.
- **Shaders:** `setShader` draws an element with the game's own. Start from `examples/menus/shaders/energy.frag.hlsl`: `ui.hlsli` gives the rounded shape, and the values named `size`, `time` and `scale` are set for you. Make it with `engine::Shader(ui::Painter::getVertexShader(), shaders::NAME_FRAG)`.

### Themes

`menus: theme:` in `game.yaml` names the theme file in `config/`. There are two to compare: `theme.yaml` is smooth and see-through, and `arcade.yaml` is bright and chunky, with a picture for its buttons. To see another without changing that, set the `GAME_THEME` environment variable to the file's path. Saving the file while the game runs shows the change straight away.

A theme starts from a `base` (`glass`, `flat`, `arcade` or `paper`) and only lists what's different:

| Key | What it is |
| --- | --- |
| `colors` | `accent`, `second`, `surface`, `ink`, `shade`, `good` and `bad`, which the base's styles are made from, and any of the game's own. Wherever a colour goes, use a name or `"#RRGGBB"`, with how solid it is after it if needed: `accent 40%`. |
| `font`, `title_font`, `extra_letters` | Files in the assets folder, and letters they need beyond European ones |
| `motion` | How long animations take. 1 is as designed, and 0 turns them off, for players who get ill from them |
| `stagger` | Seconds between one element arriving and the next |
| `sounds` | `move` and `click`, named as in `sounds.yaml` |
| `styles` | One entry for each style: `plain`, `panel`, `button`, `primary`, `text`, `title`, `heading`, `hint`, `tag`, `image`, `slider`, `switch`, `picker`, `text_box`, `bar`, `track`, `fill`, `knob`, `switch_track`, `switch_knob`, `arrow`, `field`, `caret`, `selection`, `bar_fill`, `bar_trail`, `focus`, `scroll`, `dim`, and any of the game's own |

In a style:

| Key | What it is |
| --- | --- |
| `like` | Starts a style of the game's own from another |
| `fill`, `fill_end`, `angle` | The colour, the one it fades into, and which way. `fill` alone makes it one colour. |
| `corners` | How round: one number, or four clockwise from the top left. A large one, such as 999, makes round ends. |
| `border`, `border_width` | An outline's colour and width |
| `shadow`, `shadow_size`, `shadow_shift` | Its colour, softness and place, such as `0, 8`. A bright one makes a glow, and one with no softness a thick edge. |
| `text`, `text_edge`, `text_edge_width`, `text_shadow`, `text_shadow_shift` | The colour of the letters, and an outline and a shadow for them. An outline can be up to about a 25th of the text's size |
| `scale`, `shift` | Size and place, mostly for the states below |
| `on`, `hover`, `pressed`, `disabled` | Any of the above that's different while it's chosen, pointed at, held or switched off. It glides from one to the next. |
| `seconds` | How long that takes |
| `image`, `slice`, `slice_size` | A picture from the assets folder to draw it with, tinted by `fill` |
| `text_size`, `letter_gap`, `upper`, `align`, `title_font` | Letters: their size, extra room between them, all capitals, `left`, `middle` or `right`, and whether they're in the title font |
| `padding`, `gap`, `size` | Room inside its edges, between what's in it, and its smallest size |
| `enter`, `leave` | How it arrives and leaves: `fade`, `rise`, `drop`, `from_left`, `from_right`, `pop` or `spin`, or `{ kind: pop, seconds: 0.4, distance: 30, ease: back }` |
| `idle` | What it does all the time: `pulse`, `bob`, `sway`, `spin`, `blink` or `sheen`, or `{ kind: sheen, seconds: 4, amount: 1 }` |

### Languages

Words go in `config/languages/en.yaml`, and the same for each other language:

```yaml
name: English
words:
  menu:
    play: Play
    gems:
      0: no gems yet
      one: "{count} gem"
      other: "{count} gems"
```

- `mWords.open({ "en", "de", "pl" })` reads them, the first being used for anything the others don't have, and the log lists what's missing. `chooseSystemLanguage()` picks the one the player's computer uses.
- After `mTheme.setTranslations(&mWords)`, an element whose text is `@menu.play` shows that word, and changes as soon as another language is chosen.
- In code, `get("menu.play")`, `fill("hello", { { "name", name } })` and `count("menu.gems", 3)`. Languages differ in how many forms a word has for numbers; the language's own rules choose between `zero`, `one`, `two`, `few`, `many` and `other`, or an exact number.
- Letters the font needs are loaded by themselves. Where it doesn't have them, as with Japanese, name one that does with `font:` in that language's file.
- Right-to-left writing and letters that change shape, such as in Arabic and Hindi, aren't drawn properly yet.

## Settings

What a setting does and how a menu shows it are kept apart, so a settings menu can look and be laid out in any way.

`getSettings()` in a game or scene has what the player can change, by name. These are in every game, and take effect as soon as they change: `window_mode` (a window, borderless or fullscreen), `monitor`, `frame_rate`, `quality`, `resolution`, `upscaler`, `field_of_view`, `volume`, `music`, `effects`, `voices`, `surroundings`, `menu_sounds` and `rumble`. In code they're in `engine::setting::`. One that can't be changed where the game is running, such as the monitor in a browser, isn't there. Add the game's own in `onInit()`, with what each is until the player changes it:

```cpp
getSettings().addSwitch("subtitles", true);
getSettings().addNumber("aim_speed", { .low = 0.1f, .high = 3.0f, .step = 0.1f }, 1.0f);
getSettings().addChoice("difficulty", { { "easy", "Easy" }, { "hard", "Hard" } }, 0);

// Anywhere, at any time
if (getSettings().isOn("subtitles"))
```

Only what the player has chosen is saved, half a second after they change it, and it's back the next time. So a later version of the game can still change what the rest are, or add to them.

`ui::SettingsLink` connects a menu to them:

```cpp
// In the scene: ui::SettingsLink mLink(mMenu, getSettings())
mLink.add(panel, engine::setting::VOLUME, "Volume"); // a slider, switch, picker or text box, whichever suits it
mLink.connect(myBar, engine::setting::VOLUME); // or any element of your own, to show it, change it or both
mLink.connectStep(myArrow, engine::setting::VOLUME, 1); // a button that moves it along
mLink.connectOption(myButton, engine::setting::QUALITY, "low"); // a button for one choice, "on" while it's chosen
mLink.connectReset(myReset);

// Each frame, after mMenu.update()
mLink.update();
```

- Several elements can share a setting, and stay in step. One whose setting isn't there is hidden, or never added.
- `ui::ControlsLink` does the same for the controls: each button shows the key or controller button an action is on, and clicking it waits for another. Two actions swap when one takes the other's, unless `bind()` put them in different groups. Give it `getBindings()`, which saves the changes by itself.
- `app/src/scenes/SettingsMenu.cpp` is one to start from, in three pages. `examples/menus/src/SettingsPage.cpp` is the same settings as one screen of buttons and bars. Both are only layout: change or replace them freely.
- `mark()` and `goBack()` are for menus with a Cancel button.
- Alt and Enter fill the screen on a computer, unless `GameConfig::altEnter` is false.
- `getInput().rumble()` shakes a controller, as hard as the `rumble` setting allows.

### What a game starts with

`engine::loadStartSettings("mygame.yaml", settings)` in `main()` fills in a `GameConfig` from the game's `config/mygame.yaml`, and gives the file so the game can read settings of its own from it. A file only needs what differs from the default. `libs/engine/src/StartSettings.cpp` lists what every game understands, such as `graphics.quality`, `window.width` and `vr.enabled`, and the editor's Project Settings change them.

## Shaders

- Shaders are written in HLSL, as `name.vert.hlsl` and `name.frag.hlsl` in a `shaders/` folder. Building the project turns any you've edited into the GLSL that OpenGL and browsers use, and into `.gpu` files for Direct3D 12 and Vulkan, in `shaders/generated/`. Commit them all. CI reports any that were edited but not converted.
- Only editing shaders needs extra tools: dxc and SPIRV-Cross. The install script, `build.ps1` and `python tools/build_shaders.py --get-tools` ask before downloading them. A build in CLion can't ask, so it stops and says what to run.
- `centroid` keeps a value inside its triangle, which phones, headsets and browsers go without because it's slow there. `template_embed_shaders` in `cmake/Targets.cmake` decides that for each platform.
- `template_embed_shaders` builds a folder's shaders into a target as `shaders::NAME_VERT` and `shaders::NAME_FRAG`, for `engine::Shader`.
- Copy an existing shader to start a new one: its numbered inputs and registers are the ones the engine uses. `Shader::set` finds a value by its name in the HLSL. A texture's sampler is named after it, as in `texture0` and `texture0Sampler`. In a fragment shader, don't count on which way up `SV_Position` and `ddy` are: with Vulkan on Android the window is the other way up from everything else.

### Shaders for a camera

A shader can change the whole picture a camera gives, after its effects. **New > Camera Shader** in the Project window makes one that works already: waves, an old monitor, night vision, a comic, mist by distance, or a blank one. Drop it on a camera, or on the Scene window for the scene's own. **Begin With...** on a `CameraShader` does both at once.

```hlsl
cbuffer Settings : register(b0, space3)
{
#include "camera_values.hlsli"
    float height; // 0.01 from 0 to 0.1: How far it sways
    float3 tint; // #d8f0ff: Multiplies every colour
};
#include "camera.hlsli"

float3 change(float2 place)
{
    return readPicture(place + float2(sin(time + place.y * 30.0) * height, 0.0)) * tint;
}
```

- Each value becomes a slider or a colour in the Inspector, from the comment beside it: what it starts as, its limits, and what it's for. `int` can be `yes` or `no`, and `float2` is `0.5,1`.
- `readPicture` gives the colour at a place, from 0,0 at the bottom left to 1,1. `readDistance` says how many metres away it is. `getBrightness`, `scatter`, `time`, `pixel` and `size` are there too.
- Save the file while the editor is open, and the picture changes a moment later. A mistake is explained in the Console with its line, and the shader from before stays meanwhile. This needs the shader tools above.
- The file goes in `assets/`, and what's made of it in `generated/` beside it. Commit both.
- In code, put an `engine::ScreenShader` in `getLook().shaders`, or change a value of a `CameraShader` with `set("height", ...)`.

### Compute shaders

A compute shader has the graphics card work something out for thousands of things at once. **New > Compute Shader** in the Project window makes one that works already. Drag it into the scene, and it plays while it's chosen, and always while the game does. **Begin With...** on a `ComputeShader` does both at once.

- **Thousands of points:** Points, Galaxy and Flock. They go where their object goes, and turn and grow with it.
- **A picture on a Shape:** Picture, Ripples and Life, which paint whatever `Shape` is beside them, such as a floor, a pond or a screen.
- **Reacts to** is another object whose place the shader is told. The flock flees from it, and it makes waves where it touches the water.

One that moves points says how each begins, and what happens to it each frame:

```hlsl
// Sparks that rise and start over
// Suits: count 5000, picture spark, glowing yes
cbuffer Settings : register(b0, space2)
{
#include "scene_values.hlsli"
    float speed; // 1 from 0 to 10: Metres a second
    float3 tint; // #ffb040: Of all of them
};
#include "points.hlsli"

void start(inout Point one, uint number)
{
    one.place = float3(random(number, 1) - 0.5, random(number, 2) * 2.0, random(number, 3) - 0.5);
    one.color = float4(tint, 1.0);
}

void move(inout Point one, uint number)
{
    one.place.y = fmod(one.place.y + speed * seconds, 2.0);
}
```

- One that paints includes `canvas.hlsli` instead. `work(at)` gives what's kept of each pixel, 60 times a second, and `show(at)` its colour. `get(at)` reads what was kept of any of them. The Points and Picture ones explain all there is in their notes.
- Values, saving, mistakes and `generated/` are as for a camera's shaders. The `Suits` line says what the component is set to when the file is put in a scene.
- A `ComputeShader` can be told to `restart` in the [Event System window](#events), and a script can use `set("speed", ...)`.
- `shader new Stars --like galaxy --use` makes one and puts it in the scene.
- Browsers can't run them, and neither can very old graphics cards and phones, so nothing is there. Phones and headsets have 16,384 points at most. Going back in time while playing leaves them as they are.

**In code**, `engine::ComputeShader` runs any of your own, on lists (`ComputeBuffer`) and pictures (`ComputePicture`). Name it `name.comp.hlsl`, and `template_embed_shaders` makes it `shaders::NAME_COMP`.

```cpp
if (engine::ComputeShader::isPossible()) // Have something else for browsers
{
    mBalls = engine::ComputeBuffer(std::span<const Ball>(balls));
    mMove = engine::ComputeShader(shaders::MOVE_COMP);
}
...
mMove.set("seconds", dt);
mMove.set("balls", mBalls);
mMove.run((int)balls.size()); // This many threads, or a few more
```

- What it reads goes in `space0`, pictures before lists. What it writes goes in `space1`, in the same order, and its values in `space2`. Each kind of register counts from 0. The converter says what's wrong if they don't.
- A struct has to be laid out the same everywhere, so put a `float` after each `float3`.
- Threads come in groups, so leave out those past the end, as in `if (id.x >= uint(count)) { return; }`.
- Run them in `onUpdate()`, as phones and headsets are slowed down by one in the middle of drawing.
- `ask()` and `take()` read a list back a few frames later without holding anything up. `read()` waits, so it's for tools and tests.

## Direct3D 12 and Vulkan

Games on Windows and Linux draw with our own Vulkan code, and Android ones with OpenGL ES. `TEMPLATE_GRAPHICS` picks something else, and games need no changes. Vulkan is the one to use on a computer, with or without a headset: it's the only one that follows rays. If something looks wrong, try OpenGL to see whether it's the cause.

- **In CLion:** enable the `windows-release-opengl` profile, or the debug one, and pick it at the top of the window.
- **With `build.ps1`:** add `-OpenGl`.
- **For `sdl3`:** it has no preset, so give the choice yourself: `cmake --preset windows-release-vulkan -B build/windows-release-sdl3 -DTEMPLATE_GRAPHICS=sdl3`.

raylib still makes the window, the sound and the input with every choice.

| Choice | Draws with | VR |
|---|---|---|
| `opengl` | OpenGL, and OpenGL ES on Android | Windows and Quest apps |
| `sdl3` | SDL3: Direct3D 12 or Vulkan on Windows, Vulkan on Linux and Android | none, which needs a later version of SDL3 |
| `vulkan` | our own Vulkan code, on Windows, Linux and Android | Windows and Quest apps |

Browsers always use WebGL.

```
cmake --preset windows-release-opengl
cmake --build --preset windows-release-opengl

cmake --preset android-vulkan
cmake --build --preset android-vulkan
```

- In VR on a Quest 2, the sandbox takes 5 to 11% less graphics time with `vulkan` than with OpenGL ES, and about a fifth less processor time. It looks the same. No other headset and no phone has been tried yet.
- `sdl3` can't tell how long the graphics card takes, and makes a game with `vr: enabled: true` a windowed one on Android.
- `vulkan` breaks one of Vulkan's rules on the Quest on purpose, as keeping it costs a quarter more graphics time: see `getPictureRules` in `OpenXrBindingVulkan.cpp`. If a headset ever shows wrong colours, look there first.
- `cmake/SdlDeps.cmake` corrects a mistake in SDL 3.4.22 that crashed Android games using `sdl3` when the player came back to them.
- Shaders have to go through `template_embed_shaders`, as GLSL text doesn't work here.
- A shader can use rays inside `#ifdef HAS_RAYS`, and so can a compute shader. It then gets a second version, which is used while `Lighting` follows rays. `rays.hlsli` has what it takes.
- `TEMPLATE_GRAPHICS_CHECKS=1` in the environment logs mistakes in how the graphics card is used, and is slow. For Vulkan it needs the Vulkan SDK. With `sdl3`, `SDL_GPU_DRIVER` picks `direct3d12` or `vulkan`.
- `libs/renderer` has its own version of the functions raylib draws through. Its `Graphics.h` knows nothing of raylib; only the `rlgl` folder does. `src/sdl` and `src/vulkan` each carry it out in their own way.

## Android phones and the Quest

Each game is also an Android app, which runs on phones and, in a window, on Quest headsets. With `vr: enabled: true` in its `game.yaml` it's a VR app instead, which a Quest starts in VR (see VR headsets below).

```
.\build.ps1 -Android -Run
```

- `install.bat` offers to download the Android pieces that are missing, from Google: usually the NDK (748 MB), as the rest comes with Visual Studio or Android Studio. `python tools/android.py --get-tools` does the same on its own. A JDK 17 or newer is also needed. Android Studio isn't.
- The `android-vulkan` and `android-opengl` presets build `<game>.apk` beside each game's library in the build folder of the same name, so CLion can build them too. `python tools/android.py run <app.apk>` installs it on the phone or headset plugged in by USB, starts it and shows its log.
- `python tools/android.py resume <app.apk>` starts the app, leaves it and comes back three times, and reports a crash. `--times` changes how many. Going Home doesn't hide a window on the Quest, so there add `--cover <other.apk>` with another game built for VR, which does. Both commands stop and say so if the device is locked.
- `python tools/android.py unlock` unlocks a Quest from the computer. It opens a window with the same dots as the headset's lock screen; draw your unlock pattern there and press Unlock. It doesn't save the pattern, and doesn't work with PINs or phones.
- The device needs developer mode and USB debugging. On a Quest, developer mode is turned on in Meta's phone app and needs a Meta developer account; then accept "Allow USB debugging" inside the headset.
- On first start, and after each update, the app copies its data folders (`config/`, `assets/`) out to its own storage and runs the game there, so files are opened the same way as on desktop. Saved files and `frame_log.txt` go to the app's storage; `getWritableFolder()` says where.
- A finger works as on the web (`engine::touch()`), and a Quest's controller points at the window like a finger. Sound stops while the app is in the background.
- Apps are signed with the usual Android debug key, made in `~/.android` if it isn't there. Each game's app ID is `org.cpptemplate.<target>`; `TEMPLATE_ANDROID_ID` changes the first part. `android/` holds the manifest and the small Java class that starts the game.

## Picture quality

- `graphics.quality` in `game.yaml` is `low`, `medium` or `high`, and players can change it on the title screen. It sets the 3D scene's resolution, how smooth edges are, how sharp shadows are, how finely [moving water](#water) flows and how far away things are drawn. The GUI and 2D drawing stay sharp at every level.
- `graphics.auto_resolution` lowers the resolution further while frames are late because of the graphics card, and raises it again when there's room. It works in VR too. Some browsers don't say how long the card takes; a headset there tries a lower resolution and keeps it only if it helped, and elsewhere the resolution stays as set.
- In code, `setQuality()` changes it at any time, starting from `makeQuality()` or with numbers of your own. Pass `getQuality().shadowMapSize` to `Lighting::setShadowMapSize()` each frame, and skip things further than `drawDistance`.
- `Lighting::shadowSharpness` sets how crisp shadows' edges are up close, from 0 for soft to 1, and costs next to nothing. A bigger shadow map shows more detail but is far slower on a Quest.

## VR headsets

On Windows, games run in any headset that works with OpenXR, through Virtual Desktop, SteamVR or Meta's own software, with Vulkan or OpenGL (see [Direct3D 12 and Vulkan](#direct3d-12-and-vulkan)). Vulkan has only been tried through Virtual Desktop so far. The game has to run on the graphics card the headset is on, and the log says so when it doesn't. Set `vr: enabled: true` in `game.yaml`, or tick "VR headset" in the sandbox. Without a headset the game carries on in its window, and with one the window shows what the left eye sees.

**On the Quest** the Android app runs in VR by itself, through OpenXR and OpenGL ES (or Vulkan, see above), when `vr: enabled: true` is set before building. Its window, which nobody sees, keeps the game's window size and holds the menus that float in front of the player. Phone graphics don't time their work reliably, but the headset itself says about once a second how long the graphics took. The resolution goes down only when frames are late and that shows the graphics are why. While it leaves room, the picture goes up to 1.3 times the usual resolution each way, about as sharp as a Quest's screens. That needs `auto_resolution` and the high quality. There are pictures for the eyes ready in three sizes, as the chip goes over a whole one however little of it is in use. Both eyes are drawn at once, so `getView()` there is one view from between them, and edges are smoothed inside the graphics chip, which makes 4x smoothing far cheaper. The engine makes a second version of each shader for this by itself; the code is in `BothEyesEs.cpp` and `BothEyesVulkan.cpp` in `libs/engine/src/`.

**In browsers** the same games run through WebXR, in the Quest's own browser or a desktop one with a headset connected. With `vr: enabled: true`, or the sandbox's box ticked, an "Enter VR" button appears on the page when there's a headset, as browsers only let the player start VR. The page has to be on https or localhost; `.\build.ps1 -Web -Run -Lan` serves it so a headset can open it. The page itself shows nothing of what the headset sees, and pressing the left stick stands in for the menu button, which browsers keep for themselves.

- `onDraw3D()` runs once for each eye, so a game that draws through it needs no changes. `onDraw2D()` and Dear ImGui go on a panel that floats in front of the player; pointing at it works like a mouse, with the trigger to click, or held to drag a menu that scrolls, and the stick to scroll.
- Players can move the panel out of the way. Pointing at it or just below it shows a bar: gripping there carries it, and pushing the stick meanwhile sends it nearer or further. Gripping anywhere with the other hand too makes it bigger or smaller, by just as much as the hands move apart or together. The trigger on the button beside the bar hides it. Once moved it stays where it was put, facing the player. The menu button brings a hidden panel back in front of them, and the game doesn't see that press. `getHeadsetPanel()` has the same for games: `setShown()` (call it when a menu opens by itself, as the player may have hidden the panel), `setMovable()`, and `setMenuButton(PanelButton::TOGGLES)` to have the menu button hide the panel too.
- The headset shows the panel by itself, as sharp as its screens whatever resolution the scene is drawn at. That takes a Quest about a millisecond a frame, so a busy scene may get less sharp in return. `vr: sharp_panel: false` draws the panel along with the scene instead, and `getHeadset().setSharpPanel()` changes it at any time, as the sandbox's "Sharp panel" box does.
- A Quest app draws less finely towards the edges of what each eye sees, where the lenses blur things anyway, and spends the time saved on the middle. `vr: foveation` is `none`, `low`, `medium` or `high`. It's `low` at first: `medium` and `high` save more time, but far edges look stepped from about 20 degrees off the middle, which shows when the player looks there without turning their head. In code it's `Quality::foveation`, and the sandbox has it in its menu.
- **Space Warp:** with `vr: space_warp: true` a Quest app draws half as many frames and the headset makes the rest from how the player moved. It runs at 36 frames shown as 72 unless `frame_rate` is set, so each has about 28 ms and can be much sharper. It's off at first: things that move by themselves only move at the lower rate, and very near things can look ragged at the edge of the view while the player moves fast. It works the same with OpenGL ES and Vulkan. `getHeadset().setFillsFrames()` changes it at any time, as the sandbox and the grass example's panel do. `getHeadset().getShownRate()` says how many frames a second the player sees, and `getDrawnRate()` how many the game drew; both panels show them.
- **Space Warp on a computer:** Virtual Desktop makes frames with its own Synchronous Spacewarp, which it only starts once a game can't keep up, and doesn't let games ask for it or say how things moved. The engine notices when it starts and gives each frame twice as long, so the picture stays sharp. With `space_warp: true` the engine also holds the picture at its sharpest until that happens, rather than lowering it to keep up. That needs Synchronous Spacewarp on Automatic or Always in Virtual Desktop's settings on the headset. After 10 seconds of late frames without it, the engine lowers the sharpness as usual and says so in the log. A game that's quick enough at its sharpest keeps drawing every frame itself. On Automatic it can start with `space_warp` off too, as that's up to the player, so `getHeadset().canChooseFilling()` says whether a switch for it belongs in a menu.
- With `sharp_panel` off, the Quest sharpens the whole picture a little, which makes the panel's text easier to read for about 0.2 ms a frame. `vr: sharpening: false` stops that. In code it's `Quality::sharpening`.
- The player's head starts at the camera and moves from there, so moving the camera moves the player. `vr: standing: true` puts the floor at the camera instead. The camera looking up or down is ignored, as tilting the world makes people ill. One unit is one metre.
- The controllers count as a gamepad, so `Bindings` work as they are. `getHeadset()` gives what a gamepad hasn't got: `getHand()` for where each hand is and points, `getHead()`, and `rumble()`.
- `FlyCamera::updateInHeadset()` flies with the left stick and turns in steps with the right.
- Standalone headsets such as the Quest are far slower than a PC. In their browsers the game asks for a picture closer to the screen's own sharpness than the browser would choose. There and in a Quest app, it runs at the headset's highest frame rate, such as 120. When a scene is too much for that, the picture gets less sharp first (with `auto_resolution`), and only after 8 seconds of late frames does the rate go down a step. It then stays down until VR is started again, as the screen goes black for a moment at each change. `vr: frame_rate:` sets a fixed rate instead.
- Everything is drawn for two eyes at a high resolution, 60 to 120 times a second, so keep an eye on how much there is to draw.
- `-DTEMPLATE_VR=OFF` leaves it out. The code for each kind of headset is behind `HeadsetDevice.h`: OpenXR's in `libs/engine/src/openxr/`, and WebXR's in `webxr/` beside it.

## Screen sizes, phones and gamepads

- Lay out menus and text in GUI units, not pixels: multiply by `engine::uiScale()`, as `TouchControls.cpp` does. `ui::Canvas` and Dear ImGui are scaled to match, so they need nothing extra.
- `engine::touch()` gives taps, drags, pinches and on-screen zones. One finger also acts as the left mouse button, so menus work as they are, and `TouchGui.h` has helpers that make Dear ImGui easier with a finger: roomier widgets and scrolling by dragging.
- `engine::TouchControls` draws a thumb stick and buttons over the game; `scenes/PlayScene.cpp` shows them once the screen is touched. The stick appears where the thumb lands and stays there. `Stick::FOLLOWING` has it pulled along by a thumb that goes past its rim, and `Stick::FIXED` keeps it in its corner.
- `InputSystem` says what's down, which keys and buttons were just pressed (`getPresses()`), which gamepads there are and how their sticks are held. In a game made of objects, [events](#events) tell of the same. A Switch Pro Controller on USB is woken up by `SwitchProController` on Windows.
- `getInput().getMotion(pad)` says how a controller is being turned and what pulls at it, for aiming or steering with it. `canFeelMotion()` says whether it can. It's off until a game asks, to save its battery, so the first moment says nothing. It works for controllers plugged in here, such as PlayStation's, and for those at a phone that plays with Moonlight.
- `debug.frame_log` in `game.yaml` makes a desktop build write a log of slow frames and what they spent their time on.

### Controls

A game's controls are what the player can do, by name, and the keys and buttons each is on. They're in its settings file:

```yaml
controls:
  keyboard:
    jump: "Space, W"
    throw: "F, RightMouse"
  gamepad:
    jump: "A" # by Xbox's names or PlayStation's
    throw: "RB, RT"
```

- That's all it takes: `getBindings().isPressed(getInput(), "jump")` asks for one in a scene or a game, and `getWorld().getServices().pBindings` has the same ones in a component. [Events](#events) and [links](#links) go by the name too, so they need no change when a key does.
- In the editor's Project Settings, **Add Setting** makes a new one: type its name. A key that doesn't exist isn't taken. The command line has `settings addControl open_door` and `settings set controls.keyboard.open_door E`.
- `getBindings().bind("jump", { Key::SPACE }, { PadButton::FACE_DOWN })` adds one in code, for a game without a settings file or with groups. What the file has for it comes first.
- Players can change them with any menu: see "Settings". What they choose is saved, and used the next time.
- For what isn't a key or a button, such as one of `TouchControls`, call `getBindings().setHeld("jump", mTouchControls.isDown(mJumpButton))` every frame. It then counts for everything above.
- `getKeyLabel()` and `getPadLabel()` give the names to show players, matched to an Xbox, PlayStation or Nintendo controller.

## Sounds and music

- Sound effects are short recipes in `tools/make_audio/src/Sounds.cpp`, built from waves, noise and ready-made impacts, whooshes, bells and jingles. Each names a texture (clean, or like an old chip or sampler) and a loudness, so the whole set sits well together.
- Songs can be made in the editor's [Music Maker](#making-music), and `getAudio().loadMusic("cave", "assets/music/cave.song")` loads one like any other music. `goToPart()` and `setMusicIntensity()` have it follow the game.
- Songs made in code are in `Music.cpp`: a tune and a chord for each bar, and a style saying what the band does with them. They loop without a gap, with an intro that plays only once if wanted.
- Natural sounds are in `synth/Foley.h`: `strike()` for wood, clay, stone, metal, glass and pipes, `scatter()` for gravel, sparks or bubbles, and `call()` for animals. The same seed always gives the same sound, so a few seeds make a few takes. `synth/Stereo.h` puts them in a room, or makes them wide.
- Music and places can also be made up from what their instruments are like, in `Pieces.cpp`. Each `synth::Layer` is plucked, held, a drum or air, with how often it plays, how it rises and fades, and how its overtones move. `synth::composePiece()` picks the chords, tunes and rhythms, and another name gives others. `make_audio evening cave --out <folder>` makes the two examples.
- `synth::colourLike()` and `stirLike()` bring a sound closer to a wanted balance from deep to crisp, and to how much it flutters.
- `.\build.ps1 -Audio` makes the files and reports how loud and harsh each one is, and whether it clicks or clips. Run `make_audio` with `--check` to only get the report.
- `engine::SoundBank` plays them by name, mixed by `sounds.yaml`: volumes, varied pitch, fades between songs, and music that drops under jingles. A sound can have several takes that never repeat back to back, a chance of being heard, and a pitch of its own, and a song can rest between two times round. Long sounds and songs can be read only once they're wanted.
- `playMusic()` takes a `MusicStart` for a level, fades of any length, or playing only once. `getTrack()` says what should be playing.
- `setFade()` and `setPitch()` change a sound that's still playing, on top of what its settings say.
- `getAudio().getField().setFlat()`, or `across` in the settings, is for games seen from the side: sounds slide from ear to ear and fade evenly, without echoes. One with its own camera says so with `Game::placesOwnEars()`, and calls `getAudio().setListener()` itself.
- `playAt()` and `startAt()` play a sound from a place in the 3D world: louder up close and on the side it comes from. `full_within` and `silent_past` in the settings say how far it carries. The ears are wherever the camera or the headset is. `getAudio().getField()` can move, muffle or stop one that's playing.
- `engine::LiveSound` plays a sound made up on the spot. With `synth::Roar` it makes a rocket engine that follows the throttle, which the sandbox's "Engine roar" box turns on.
- `engine::SoundTap` hears all that the program plays, to send or save it elsewhere.
- `engine::LiveSamples` is a sound made up on the spot that plays from a place, with walls and echoes. `getField().start()` takes one. `getField().setCovered()` dulls everything, as a hood or a helmet would.

- `group:` in `sounds.yaml` says which volume a sound goes by: `effects` (the usual), `voices`, `surroundings` or `menus`. Each has a setting of its own, and so does music.

### Walls and echoes

Sounds that come from a place are held back and dulled by walls, come round corners and through doorways, and echo as the place they're in would. It starts once the sounds know what's around:

```cpp
acoustics::Space& space = getAudio().getField().getSpace();
level.addTo(space); // After level.load(). Lifts and doors are followed as they move.
level.leave(space); // Before loading another

acoustics::Solid wall; // Or without a level
wall.pShape = acoustics::makeBoxShape({ 4.0f, 3.0f, 0.2f });
wall.material = acoustics::Material::WOOD;
const std::size_t number = space.getScene().add(wall); // Move it with getScene().move()
```

Rays go out from the listener's head and bounce around. What they find is a short list of echoes, each with a direction, a delay and a loudness in low, middle and high notes, and each ear hears every echo at its own time and loudness. The clearest twelve are played one by one, each after a ray has followed its exact way, bounce by bounce. Between two cliffs that gives the same clap back again and again. The rest is a lingering sound that lasts as long as the place would make it. It comes from wherever the rays found it, such as a doorway, and stays there as the player turns their head.

- `getField().setTracing()` picks what follows the rays. `PROCESSOR` is the usual and works everywhere, on a thread of its own, or a little each frame in the browser. `GRAPHICS_CARD` uses the card's ray tracing, so it needs what [Ray tracing](#ray-tracing) does, and the processor takes over where there isn't any. `NONE` turns it off.
- Both give the same echoes, to within about 0.2 dB in the echoes example's hall. The card is for more rays: with 1024, the processor takes about 32 ms for each picture of the echoes, on its own thread, and the card takes 0.5 to 1.1 ms in every third frame while something moves, on a laptop with an RTX 3060.
- The processor traces at least 192 rays for each picture, and up to 768 while that takes no more than a quarter of one core. `space.settings` has those as `rays`, `mostRays` and `busiest`, how many times they bounce, and `smoothing`, how many seconds echoes take to settle. `getSoundRays()` has the rays and bounces for the card. With 192 rays and no smoothing, echoes waver by 0.3 dB in the hall and 3 dB from another room. At the usual 0.4 seconds that's under 0.1 and about 0.5, less than people notice, so there's no denoiser.
- Sounds take as long to arrive as they really would for the way they come, round corners too, so a blast 340 metres off is heard a second late, and whatever comes closer sounds higher. `getField().setDoppler()` is how much moving changes the pitch: 1 is true to life, where running past a tune at 7 metres a second bends it by a third of a semitone, and 0 keeps everything in tune. `getField().setTravelTime(false)` has them start at once, with echoes still as far behind them. Moving something or the camera somewhere else all at once makes a short gap rather than a screech.
- Echoes are worked out 20 times a second, and 4 times while neither the listener, the sounds nor anything in the way moves. Those are blended for longer, so they waver no more. `space.settings.picturesWhenStill` changes it.
- `getField().setEchoes()` is how loud echoes are: 1 is true to life. `setBounces()` lifts only those that come back on their own, such as off a cliff. They really are 30 to 40 dB quieter than a clap, which is hard to notice through headphones. 0 is true to life, and the echoes example starts at 0.5.
- The 8 loudest sounds have echoes of their own. Others are still held back by walls.
- Put a sound just outside whatever makes it, or that thing muffles it. The ground is taken care of.

## Editing while the game runs

On a computer, saving a file shows the change in the running game: models, levels, pictures, sounds, music, shaders, tilemaps, sprite sheets, words and themes. It works on the project's own copy, so there's no need to build first, and a file with a mistake in it changes nothing.

- Shaders are converted with the same tools as when building, which have to be there already.
- A scene that made things out of a level or a map has to make them again: ask `mLevel.hasBeenEdited()` or `mMap.reloadIfEdited()` each frame, as the playground and the platformer do.
- The build lists where those files are in `live_reload.txt` beside the game. Games built for players don't have it. `GameConfig::liveReload = false` turns it all off.

## The editor

`.\build.ps1 -Run -Editor` opens the game in the editor, on Windows and Linux. It's one program, `editor`, for every game: **File > Open Project** switches between them, and `editor sandbox` starts it with one. Without a name it opens the last.

- A project is a folder with a `<target>.project` file, which says what the game is called, its version, who made it and which target of the build it is. Anything `template_add_game` adds can be opened once it has one.
- **Saving code builds it** while the editor carries on, and swaps the new code in, which takes a few seconds after changing one file. While the game plays, the new code waits until it stops, or **Build** (Ctrl+B, or the hammer) starts it again with it now. **File > Build When Code Is Saved** turns this off.
- Mistakes are listed in the Console, and the game stays as it was. Double click one to open the file at that line, in CLion or Visual Studio Code if the build found either. `TEMPLATE_CODE_PROGRAM` picks another.
- **File > Rebuild and Restart Editor** is for when the engine has changed as well, which the editor is using. It closes, builds both and opens again, with what went wrong in the Console if it couldn't. `.\engine rebuild` does the same from a terminal, whether or not it's open.
- **Project Settings** has the project's name and version, and everything in its [settings files](#what-a-game-starts-with), whose comments stay as they are. **Add Setting** lists the others that every game understands. The game has changes the next time it starts.
- Games need no changes for it, and their own programs and players' copies have none of it. Each is also built as a library, in `games/` beside the editor, and they share one copy of the engine, `editor_engine`.
- Each Play runs the game's `main()` again, so it has the newest settings from its files.
- **Play** (Ctrl+P) starts the game in the Game window and stops it again, as often as you like. **Pause** (Ctrl+Shift+P) holds it, still drawn, and **Step** (Ctrl+Alt+P) moves it on by one fixed step. [Step Back](#going-back) goes the other way. These work while the game has the keyboard too. Escape gives the mouse back from a game that locked it.
- The Game window can take a shape such as 16:9, or a size such as 1920x1080, which is shown smaller when there isn't room.
- Drag a window by its tab to put it beside another, in a tab with it, or by itself. The Layout menu saves where everything is under a name. Layouts are files in `.editor/layouts`, which Git leaves out, and every project shares them.
- Drag a tab past the editor's edge, such as onto a second monitor, and its window is one of its own, which others can be docked in as well. Right click a tab and choose **Take Out** for the same: it goes to another monitor if there is one. Drag it back to dock it again. Layouts remember windows outside too, by where they are on the desk. Everything has the size that suits the editor's own monitor, even on one Windows scales differently. Linux's Wayland doesn't let programs place their windows, so they stay inside there unless the editor is started with `SDL_VIDEO_DRIVER=x11`.
- The Console has the game's log and its failed checks. The lines raylib writes for each file and mesh are under Options, "Show details".
- Games run in the window there unless they're [played in VR](#playing-in-vr), and don't list settings for the window itself.
- A game built before the engine was is built again before it opens, as it may no longer fit.
- It needs `TEMPLATE_GRAPHICS` to be `vulkan` or `sdl3`, and `TEMPLATE_NET_SOCKETS`. `-DTEMPLATE_BUILD_EDITOR=OFF` leaves it out.

### Workspaces

The first time, the **Start** window asks what you do: **Art**, **Sound**, **Design** or **Code**. The windows are then set out for that. The four are at the top right, to go to another at any time, and each stays as you leave it. Code has every window at hand.

**Start** is where to begin, in the words of whoever works there:

- **Waiting for you** has what others have [asked for](#the-library), and what still needs something that you make. Click one for its card.
- **What would you like to do?** opens to a few steps and a button for each thing, such as bringing in a model, having a sound heard with each footstep, or locking a door with a key.
- **What the windows are for** says so for each that's open. Point at one to see where it is.

Ctrl+K finds the same by what other programs call it: `sfx`, `texture`, `rig` or `blueprint` lead to how it's done here. Pointing at a window's tab says what it's for as well.

**Layout > Default** puts the windows of the workspace you're in back where they were at first, and a saved layout only arranges that one.

`.\engine workspace open sound` goes to one, `workspace waiting --for art` lists what waits for them, `workspace tasks` says how everything is done, with its command, and `workspace show give-sound` shows one in the window. A window of your own says what it's for with a third value to `Window`.

### Scenes and files

**Scenes** are the `.scene` files in a project's `assets/`, made of [objects](#objects). File has New, Open and Save (Ctrl+S). While nothing plays, the Game window shows the open scene through its camera, with its [canvases](#canvases).

- The **Hierarchy** lists the objects. Click to choose one, with Ctrl or Shift for several, and drag them onto another to put them inside it, or between two. F2 renames, Ctrl+D copies, Delete deletes, and **+** adds more, with everything for menus under UI. Its search finds names and components.
- **Global**, at the top of it, has what's there [in every scene](#the-global-scene). Its **+** adds something, and dragging an object onto it makes that Global, with whatever points at it still doing so. It stays open while you go from scene to scene, and saving, undo and everything else works on both.
- The **Inspector** changes what's chosen, all of them at once when there are several. It leaves out what makes no difference, such as the angle of a light that isn't a spot. Typing a name that isn't there into **Add Component**, such as `DoorBell`, writes the code for a new one, builds it and adds it.
- The **Scene** window shows the scene from a camera of your own, to choose things and move them. It keeps where it was for each scene, and is only drawn again when something in it changes. While the game plays it shows the game's objects as they go.
- The **Project** window has the project's files. Double click a scene or a prefab to open it, and anything else opens in the computer's own program for it. Drawings open in the [Pixel Editor](#drawing-with-pixels), sounds in the [Sound Editor](#making-sounds), songs and MIDI files in the [Music Maker](#making-music), and effects in the [Effect Editor](#making-effects).
- **Event System**, beside the Scene window, has [the links between events and actions](#links) as a flow chart, and they're made and changed there by dragging. While the game plays it shows what happens, and why something didn't.
- **Stage**, beside the Inspector, is for [trying a drawing or a model out](#trying-things-out-on-a-stage) before it's in any scene.
- **Library**, beside the Scene window, has [everything the game is made of](#the-library) by what it is, such as its characters, and **Card**, beside the Inspector, all the parts of one of them.
- **Values**, in the Windows menu, has everything that's [published by name](#named-values): what it is while the game plays, what's saved, and which object it's from. What's saved can be forgotten there once the game has stopped, so it starts as it would for a new player.
- Ctrl+Z and Ctrl+Y undo and redo everything done to a scene, however it was done.
- Play starts with the open scene as it is, saved or not, even one the game's code doesn't know of yet. **Play > Play From the Start** starts where players do. The same windows then show the game's own objects, and what's changed there is gone when it stops, unless you keep it.
- **Play Changes** lists what you changed by hand while the game played, and nothing of what the game did itself. Once it has stopped, **Keep** puts one in the scene, and Ctrl+Z takes it out again. The button beside Play says how many there are, and opens it. Only one part of where something is counts if only that was changed, so a crate moved sideways as it falls stays as high as it was in the scene. The order of an object's components isn't listed, and neither is what was changed in Values. The next Play starts a new list.
- Changes that aren't saved are copied to `.editor/unsaved` every few seconds, and are there again if the editor crashes. It asks before giving them up, and commands need `--discard`.

| In the Scene window | |
| --- | --- |
| Right button, with W, A, S, D, Q and E | Looks around and flies. Shift goes faster, and the wheel sets how fast. |
| Alt and the left button | Goes around what's in the middle |
| Middle button | Slides across |
| Wheel, or Alt and the right button | Nearer and further |
| F, or a double click in the Hierarchy | Goes to what's chosen |
| The compass in the corner | Looks along one of its ends. Its middle makes the view flat, as on a map. |
| 2, or the button that says so | Straight from the front, for 2D games. The mouse then only slides and zooms, and things only move across and up. |
| Click | Chooses what's there, and clicking again what's behind it. Ctrl and Shift choose more, and dragging chooses everything in a box. |
| W, E, R and Q | Handles to move, turn or stretch what's chosen, or none |
| X | Has the handles lie the way the object does, or the world |
| Z | Puts them where the last one chosen is, or in the middle of them all |
| Ctrl while dragging | Goes in steps, or doesn't if the magnet is on. Right click the magnet for how large they are. |
| Escape while dragging | Puts it back |
| Ctrl+Shift+F | Puts what's chosen where the view is, such as the game's camera |

**Files** are what's in a project's `assets/`, with small pictures of its models, pictures, scenes and prefabs.

- Drag a model, a picture, a sound or a prefab into the Scene window to put it on the ground there, into the Hierarchy to put it inside something, or onto a value in the Inspector that takes such a file.
- Drag files in from other programs, or choose them with **File > Bring In Files**, to [bring them into the project](#bringing-in-art-and-sound).
- Files that are moved or renamed there are changed in the scenes and prefabs that name them. Code that names them isn't, so it says where that is. **Say what uses it**, with a right click, lists every place.
- Deleted files go to `.editor/trash`. It asks first when something still uses them.

**Prefabs** are objects kept in a file of their own, to have many of the same. Drag an object from the Hierarchy into the Project window to make one, and drag that into the scene for each one more. They're blue in the Hierarchy.

- Changing the prefab changes them all, but for what each one has changed itself. Its name and where it is are always its own.
- What one has changed is blue in the Inspector. Right click it to put it back, or to put it in the prefab, or use **Revert** and **Apply** for everything at once. Applying writes the prefab's file at once, and Ctrl+Z doesn't undo that.
- **Open** shows a prefab by itself to work on, and the arrow at the top of the Hierarchy goes back to the scene.
- A prefab can have others inside it.

**A window of your own** is a class that draws with ImGui. Add its file in the game's `CMakeLists.txt` with `template_add_editor_windows(mygame editor/JukeboxWindow.cpp)`, which its own program leaves out:

```cpp
#include <editor/Editor.h>
#include <imgui.h>

class JukeboxWindow : public editor::Window
{
public:
    JukeboxWindow() : Window("Jukebox", "Audio/Jukebox") {} // Its title, and where it is in the Windows menu

    void onDraw() override
    {
        if (ImGui::Button("Play"))
        {
            getEditor().use("jukebox play");
        }
    }

    void onCommands(editor::Commands& commands) override
    {
        const auto play = [this](const core::Data&) -> core::Result<core::Data>
        {
            mIsPlaying = true;
            return core::Data();
        };
        commands.add({ .name = "jukebox play", .help = "Plays a song", .run = play, .menu = "Audio/Play" });
    }

private:
    bool mIsPlaying = false;
};

const editor::AddWindow<JukeboxWindow> ADDED;
```

It docks and goes in layouts like the others, and comes and goes with its game. `onUpdate()` runs each frame even while it can't be seen, and `onSave()` and `onLoad()` keep what it should still know next time. Whatever the editor can do is a command, run by name from menus, shortcuts and buttons, so give a window's actions names the same way.

### Searching

**Ctrl+K**, or the magnifying glass beside the hammer, opens one search for commands, objects and files, from anywhere, even while the game has the keyboard. Type some of a name, choose with the arrow keys and press Enter, or click.

- Words go in any order, and capitals don't matter. The start of a word fits best, and the first letters of a name's words do too, so `sb` finds Step Back.
- An object is found by its name, its components and what it's inside, in the scene and the Global scene, or in the game while it plays. Enter chooses it and goes to it in the Scene window. Ctrl+Enter only chooses it.
- A scene, a prefab or a drawing opens in the editor, and any other file in the computer's own program for it. Ctrl+Enter shows it in the Project window instead.
- Commands include the menus with their shortcuts, windows, layouts, and whatever a game's own windows add. Grey ones can't be used at the moment.
- What's on the command line can be typed out here too, such as `object set Lamp Light.intensity 4`, and it answers below. Names with spaces go in quotes.
- Tab shows only commands, objects or files. With nothing typed, what you used last is there.

### Going back

While a game plays, the editor keeps its last 20 seconds. Pause it, and there's a slider along the bottom of its picture, like that of a video. Drag it to go back, look around in the Scene window and the Inspector, and change things. Press Pause again, and the game plays on from what's shown.

- **Step Back** (Ctrl+Alt+O), beside Pause, goes back one moment at a time, and holds the game if it was running.
- Everything about the objects comes back: where they are, their speeds, values and children, which ones there are, what's touching, the camera and the particles. So does the [Global scene](#the-global-scene).
- What you changed by hand stays changed when you go back past it, unless the game had come to change the same thing. A lamp you made brighter is bright all along, and one you deleted stays gone. Undo it to be rid of it.
- What came after is forgotten once the game plays on, and all of it when another scene starts.
- A component's own members come back when it lists them in [`onKeep()`](#objects). One that has a timer and doesn't list it goes on from where the timer is now.
- Sounds aren't kept, and neither is what a game holds outside its objects, such as in its `Game` or a `static` variable. A game that isn't made of objects can't go back.
- Keeping it takes at most a tenth of the time and 256 MB. A game with very many objects has fewer moments each second for that, or fewer seconds. `editor status` says how long one takes.
- A game can turn back time itself with an `objects::Rewinder`: `keep(world)` after each update, and `goTo(world, which)` between two.

### Seeing what surfaces are like

The layers button in the Scene window's bar shows one thing alone in place of light, with a legend for its colours. It works on a game that plays, too.

- **Normals** colours each surface by the way it faces, so one that's inside out or a normal map that's upside down stands out.
- **Colors**, **Roughness** and **Metalness** show just that, without any light.
- **Sun's Shadow Pages** and **Lamps' Shadow Pages** colour how sharp the shadow maps are at each place, with a shade for each page. They need our own Vulkan renderer. Only lamps that cast shadows have pages.
- **Light Patches** and **Bounced Light** show the light that things throw onto each other, which is kept in small patches on everything solid. The first has a shade for each patch and a colour for each size, and the second is their light alone, as if everything were white. They need a graphics card that can trace rays. They work without `graphics.bounced_light: quick` too, which lights the game with them.

Sky, particles and mist are left out meanwhile. It goes back to light when the editor opens again.

### Where a frame's time goes

**Windows > Costs** shows what each part of a game's frame takes, for the processor and the graphics card, averaged over half a second, with the last few seconds as a graph. What's inside a part counts for it too, and the rest is the part's own.

- It's only measured while the window can be seen, or for a moment when the command line asks. Measuring takes a little time itself.
- Each kind of component has a row for its updates. Shadows, sky, clouds, mist, grass, the ground, reflections, rays, upscaling and screen effects have theirs in any game.
- A game's own code gets one with `const engine::CostPart part("Pathfinding", engine::CostPart::Of::PROCESSOR);`, which counts to the end of its scope. Leave out the second value for what draws.
- With OpenGL the graphics card only says how long the whole frame took.
- `FrameCosts::getCurrent()->count("Birds", 40)` shows how many there were of something, above the parts. It's null while nothing measures. Bounced light tells of its patches that way.
- A card with little to do slows itself down to save power, so a light scene can seem to cost more than it would in a busy one.

### Playing in VR

The headset button beside Play, or **Play > In the Headset**, has games play in the headset that's connected to this computer, whatever `vr: enabled` says in their settings. It's remembered, and turning it on or off while a game plays changes over at once.

- The Game window shows what the eyes see. Next to its shape is a choice of the left eye, the right one or both, side by side.
- Everything else is as in the window: objects can be looked at and changed, Play Changes keeps them, and pictures can be saved. In the Scene window a blue outline shows where the player's eyes are.
- **Pause**, **Step** and [going back](#going-back) hold only the game. The headset still gets every frame, so the player can look around in a moment that stands still. Menus don't react until the game carries on.
- The headset says when each frame starts, and the editor's own windows are drawn in what's left of it. The Scene window follows a game with a quarter as many frames meanwhile, except while you move its camera. Close it, or put another window over it, if a heavy game needs the time, which **Costs** shows.
- The game's picture has at least 1080 rows, shown smaller in the Game window, as menus in the headset are as sharp as that.
- Without a headset the game plays in the window, and the bottom of the editor says so. Once one is connected, turn the button off and on again.
- On Windows only, as with any [VR on a computer](#vr-headsets).

From the command line it's `engine play vr --on yes` and `engine game show_eyes both`.

### Playing on a phone

The **Phone** window has the game that plays in the editor on a phone as well, to play it there with your fingers. It opens in the phone's browser, so there's nothing to install or build.

1. Press **Start** in the Phone window, with the phone on the same Wi-Fi as the computer. The first time, the system may ask whether to let the editor be reached. An iPhone that shares its Personal Hotspot over its cable has a way of its own in the list, though that hasn't been tried yet.
2. Point the phone's camera at the code there, or type the address below it into the phone's browser.
3. Press **Play**. Stopping and playing again needs nothing on the phone, and it finds its way back by itself after a while without a network.

- The game has the phone's shape meanwhile, also when the phone is turned, unless you turn off **Give the game the phone's shape**. Menus are laid out for fingers, and on-screen controls show, as on a phone. This computer's mouse and keys still work.
- **Picture** goes from Smoothest to Sharpest. The window says how many pictures a second the phone shows and how long a touch takes until it's seen. The game still runs on this computer, so it's for trying things out, not for judging how fast it is on a phone. For that, [build it for one](#android-phones-and-the-quest).
- **Sent as** is how the pictures get there. H.264 video takes a half to a third as much of the network as separate JPEG pictures, and the graphics card makes it straight from the game's picture, which costs the game next to nothing. That takes our own Vulkan renderer and a card that can, such as NVIDIA's RTX ones; otherwise Windows does it. **Whatever's best** picks video for browsers that can show each picture of it at once. They only do that on pages they trust, such as one on this computer. A phone on Wi-Fi gets separate pictures, as its browser holds video back a little, but choose video there if the network is slow. On a hot RTX 3060 laptop, with a browser on it as well and pictures of 2338x1080, a touch was seen after about 45 ms with quick video, 115 with separate pictures and 145 with the slower kind of video.
- There's no sound in the browser, and turning or shaking it isn't passed on.
- Only one phone plays at a time, the one that opened the page last.
- The address ends in a key that's new each time the editor starts, and nobody gets anything without it. The page isn't encrypted, so use it on networks you trust. Nothing listens until you press Start, and with **Only a browser on this computer** nothing else can reach it.

From the command line it's `engine phone start --network yes`, `phone status`, `phone set_picture sharp`, `phone set_way card`, `phone fit --on no` and `phone stop`.

**With the Moonlight app.** [Moonlight](https://moonlight-stream.org) is a free app for phones, tablets, computers and televisions. It shows the game that plays in the editor, as smooth H.264 video with its sound, and you play it from there.

1. Press **Start** under **With Moonlight** in the Phone window.
2. Open Moonlight on the same network. The computer is there as "Editor on" and its name. If it isn't, add it with the address in the Phone window, along with the number after the colon if there's one.
3. Choose it there, and type the PIN that it shows into the Phone window, which comes to the front by itself. That's only needed once. If it says the PIN is wrong though it wasn't, try again: Moonlight for Windows gets about one in sixteen wrong itself.
4. Choose the game in Moonlight. The editor starts playing it if it doesn't already.

- A mouse, a keyboard, fingers, pens and up to four controllers there all play the game, and only the game: nothing done there reaches the editor or the rest of the computer. This computer's own mouse, keys and controllers still work in the Game window.
- The game is laid out for fingers once one touches the screen, and for a mouse again when that moves. The mouse gets a cursor in the picture, which a pen above the screen moves too.
- Moonlight on an iPhone turns fingers into a mouse. With its touch mode set to Touchscreen the editor turns that back into a finger, but only one at a time gets through. For several at once, such as to walk and press a button, use the page in the phone's browser, or VoidLink with its touch mode set to Native Touch, or a controller. VoidLink costs money in the App Store, and can make a stick or a mouse of how the phone is turned. On an iPhone 2560x1440 suits it better than the phone's full size, which it shows a little off to the side. If a finger or a mouse is taken for the other, choose which it is in the Phone window, or with `engine moonlight point finger`.
- While a phone shows the game, the Phone window says which address it came from and how long it takes there and back.
- An iPhone can be connected with its cable as well, which is steadier than Wi-Fi and works where there's none:
  1. Turn on Personal Hotspot on the phone and plug it in. Windows needs Apple's driver for it, which comes with iTunes or the Apple Devices app.
  2. Windows then uses the phone for its internet too, which costs mobile data. `Set-NetIPInterface -InterfaceAlias "Ethernet 2" -InterfaceMetric 500` keeps that on Wi-Fi, in PowerShell as an administrator and with the name the cable has on your computer. Making it a metered connection only has some programs use less.
  3. Make it a private network in Windows' settings, or the firewall may keep the phone out.
  4. Press **Start** in the Phone window after that, and add its address that begins with 172.20.10 in Moonlight.
- Controllers there shake when the game says so, and tell it how they're turned if they can. A phone can count as one of those, depending on the app. See [controllers](#screen-sizes-phones-and-gamepads).
- Letters typed on a keyboard there are those of a US one. A phone's own keyboard types any.
- The size, how many pictures a second and how much of the network it may take are set in Moonlight. The game has that size in the editor too meanwhile, and a phone's browser gets no pictures until it's over.
- The game is heard there and not on this computer, unless Moonlight's settings say to play its sound on both. Muting the game in the editor doesn't mute it there. This computer needs something to play sound on, even if it's turned down.
- Video needs the same as above: a graphics card that makes H.264 with our own Vulkan renderer, or Windows. Where there's neither, Moonlight says so.
- Some of what gets lost on the way is made up for by extra packets. In a trial with one in twelve lost, no picture was missing.
- Stopping the game in the editor leaves Moonlight connected, so you can press **Play** again. **End** in the Phone window, or leaving in Moonlight, ends it there and lets the game play on here.
- Only one phone at a time is shown the game. Another one is told so.
- The sound is encrypted, but the video isn't, so use it on networks you trust.
- It can be on beside Sunshine or Apollo. Those have the usual ports then, so the editor takes others.
- Only while it's started does it announce itself and listen. Whoever's paired stays so until you press **Forget**.
- Who's paired is kept in your own folder on this computer (`CppTemplate/editor` in `%APPDATA%` or `~/.local/share`), not in a project. The key there is what phones know this computer by, so don't share it.
- From the command line it's `engine moonlight start --network yes`, `moonlight status`, `moonlight pair 1234 --name "My phone"`, `moonlight refuse`, `moonlight end`, `moonlight forget "My phone"` and `moonlight stop`.

### Connecting to a running game

The editor can also show and change a game that runs by itself, on this computer or in a headset or on a phone that's plugged in. Open its project, then:

- **Play > Connect to the Game in the Headset** starts it there if it isn't running, and connects within a second or two. The game has to be [installed](#android-phones-and-the-quest) and the headset unlocked, as it starts nothing while it's locked.
- **Play > Connect to the Game on This Computer** connects to one that you started yourself from the same build, such as from CLion.

The Hierarchy, Inspector and Scene window then have the game's own objects, as they do while it plays in the editor. What you change is changed in the game at once, Ctrl+Z undoes it, and Play Changes can keep it for the scene. A blue outline in the Scene window shows where the player's eyes are and which way they look. Pause and Step hold the game and move it on, Costs shows where its frames' time goes on that device, and its log is in the Console. Stop lets go of the game, which carries on by itself.

- The game's picture stays on its own screen, and it can't [go back in time](#going-back). What it has saved by name stays with it.
- Its objects need the same components as in the editor's build, so build and install it again after changing those. New code isn't swapped into it.
- Meshes, pictures and other files are this computer's, so one that only the device has looks like a missing one.
- If the connection keeps getting lost, close programs such as SideQuest: they can switch the headset to wireless debugging, which cuts it off each time.
- Everything goes over the cable. The editor listens for this computer only, and a game obeys it only with a key that's made anew each time, which only someone with access to the device can read.
- Games built for players have none of this, and neither have games on the web. `editor_link: false` under `debug` in its settings turns it off in any other.
- It needs `TEMPLATE_NET_SOCKETS`, which is on unless it was turned off, and Python for headsets and phones.

### Bringing in art and sound

Drop a file on the editor from wherever you work on it: Aseprite's `.aseprite`, Blender's `.blend`, `.psd`, `.png`, `.jpg`, `.glb`, `.fbx`, `.wav`, `.ogg`, `.mp3` and others. It's in the project right away. **There's nothing to export**, and saving it again changes it in the editor and in the game, whether or not that's playing.

The **Import** window then shows it as it will look, with its moves playing or from any side, and a guess at the rest. Every guess can be changed there, at once or months later: right click the file in the Project window and choose **What it is**. With several files the arrows go through them, and **Same for All** has the others of its sort be the same thing.

- **What it is**, such as a character, something to use, part of the surroundings or part of a menu. Hold Ctrl for several. It decides what it gets when it's put in a scene: a character can walk, and surroundings are something to bump into.
- **Where it will be seen**, such as from the side or from above. It decides how a drawing stands in a scene: from the side it falls and stands on floors, from above it doesn't, and in 2.5D it turns to whoever looks.
- **Pictures** made of few colours keep their pixels crisp, and others are smoothed. Tags in Aseprite are moves. A plain picture with frames side by side is cut into them, and each of its rows can be a move. How tall it is goes by how many pixels make a metre, and new ones take that from those that are there.
- **Models** stand as tall as you say. One made in centimetres is noticed.
- **Sounds** that are quiet are made louder.

What's chosen goes in a small file beside it, `hero.aseprite.import`, which the Project window leaves out. Keep it in Git with the rest. It moves along when the file is moved or renamed in the editor.

**Following your file.** The project gets a copy, and the editor remembers where it came from, on this computer only. Save the original and the copy changes too, also if the editor was closed at the time. If someone has changed the project's copy meanwhile, it stops following and says so, and nothing is lost. Double clicking the file opens your original.

**Blender's files** are read by Blender, which has to be installed but not open; `BLENDER` can say where it is. The editor runs it in the background whenever one is saved, and keeps what games need beside the file, as `chest.blend.glb`. Keep that in Git too, so that people without Blender, phones and the web have it. What's hidden in Blender stays out. `.fbx` files go the same way, with their moves by plain names such as `walk`; those from Mixamo are called after the file, `person@walk.fbx` or just `walk.fbx`. A `.psd` has to be saved with "Maximize Compatibility".

**Surfaces.** Press one on the model, or find it in the list under **Surfaces**. It can have another colour, any picture in the project, bumps, and be rougher, shinier, metal or glowing. **Holes** are for leaves and fences, and **Crisp pixels** for pixel art. The model shows it as you drag, and everything in the scene that uses the file follows. Nothing is done to the file itself, so saving it again keeps what you changed, by the names its surfaces have in there. **As in the File** takes it back.

**Moves** are the animations of a model or a drawing. Play one, stop it anywhere, and call it what you like: `walk` says more than `Take 001`, and scenes go by that name. Choose whether it goes again and again or once, and how fast. **Mark This Moment** puts a mark in it, such as `footstep` where a foot comes down, for a [link](#links) to play a sound at.

- **Moves from Another File** has it do what another model does, such as from a library of them. The bones have to go by the same names, but not be the same size or stand the same way. What Mixamo, Blender and Unreal call the arms, legs and hips of a person counts as the same.
- A file with only moves is shown as a stick figure, with **Give These Moves to...** under it. One called `person@walk.fbx` gives them to the `person` beside it by itself.

In a scene, `move` on a **Model** or a **Sprite** says what it does at first: it stands about if it has a move called `idle`. A link can have it `play` another, and it tells `Finished` when one that goes once is done and `Reached` at each mark. In code that's `getObject().get<objects::Model>()->play("wave")`.

**Players** get `.aseprite` files as they are, with their hidden layers, but not `.blend` and `.fbx` files.

In code all of these are used by their own names: `engine::Model chest("assets/chest.blend")`.

### Drawing with pixels

The **Pixel Editor** draws characters, how they move, things and backgrounds. **New Drawing...** in the File menu asks for a name, what it is and how many pixels it has. **Draw It** on [a card in the Library](#the-library) makes the art of whatever has none yet, and **Draw on It** with a right click in the Project window goes on with a picture you have. Each time you save, it changes in the game, also while you play, and **Try It** walks about with it [on a stage](#trying-things-out-on-a-stage).

- The left mouse button draws with the front colour and the right one with the other, which rubs out until you choose one. Alt takes a colour from the drawing. The wheel goes closer, Space and dragging moves the view, and F shows all of it. Below the drawing it says what the tool does.
- The **tools** have the letters they have in Aseprite: B pencil, E eraser, G fill, I take a colour, L line, U box, O oval, M select, W select what's alike, V move. Shift keeps lines straight and boxes square, and draws on from where the last line ended. `[` and `]` change the size.
- **Mirror** draws the other half too. **Clean corners** leaves out the extra pixel where a line drawn by hand bends.
- What's **selected** is all that anything is drawn on. It can be moved with the mouse or the arrows, copied, turned and flipped. Holding Shift selects more, and Alt less.
- **Change It Everywhere** changes one colour for another in every layer and frame.
- The size of the drawing, at the top right, can be changed with everything staying where it is or stretching along.

**Making it move.** **Copy** adds a frame like this one, to change what moves. The frame before shows faintly in red and the one after in blue. Drag over the numbers of some frames, press **Name a Move...** and call it `walk`: that's all a game needs to play it whenever they walk. The small picture plays the move that you're in.

**Layers** are sheets over each other, such as for a hat. The eye hides one, here and in the game, the lock keeps it from being drawn on, and a right click has the rest. A body that stays still while the arms move can be **the same as the one before**, and then changes in all of those frames at once.

**Aseprite.** Drawings are `.aseprite` files, and those made in Aseprite open here as they are. Whatever this editor has no buttons for, such as slices and notes, stays in the file when it's saved here. Drawing on a layer that's made of tiles changes each tile everywhere it is, and makes a new one where there was none. If Aseprite saves a file that's open here it's shown at once, and if you had changes here as well, you're asked which to keep. A drawing that [follows a file of yours](#bringing-in-art-and-sound) opens your original in its own program, and once it's saved here it no longer follows it. A `.png` is saved as one, until it gets layers or frames: then it becomes an `.aseprite` file, and whatever used it uses that.

Each step can be undone with Ctrl+Z, and closing the editor asks about drawings that aren't saved.

### Making effects

The **Effect Editor** makes fire, smoke, magic, sparks and weather. **New Effect...** in the File menu shows 27 that are ready-made, all playing: a campfire, an explosion, a portal, healing, snow, confetti and more. Click the one that's nearest to what you have in mind, name it, and change it from there. **Make a new one...** under **Effects** on [a card in the Library](#the-library) does the same, and gives it to whoever's card it is.

It plays in the middle all the while, beside a person to see how large it is. Drag to look round it and use the wheel to go closer. The buttons above only change how you see it: once or going on, slowly, on something that moves, in the wind, at night or by day, on the ground or in the air, and in 2D.

- **Layers** are what it's made of, such as the flames, smoke and embers of a fire. **Add...** has more of them, and **Light on what's around it**. The eye leaves one out, a double click renames it, Ctrl+D makes another like it and Delete takes it away.
- **All of it** makes everything larger, quicker, fuller or another colour together, so a campfire turns into a blue bonfire with two drags.
- **When** has a bar for each layer. Drag one for it to begin later, such as smoke after a flash, and its end for it to go on longer.
- **How it looks** has the pictures it's drawn with, or any drawing of yours, whose frames play as well. Click the strip of colours to add one, and drag it to when it should be that colour. The line below it is how large it is from its start to its end. What **Shines** adds light, like fire, and what **Covers** hides what's behind it, like smoke.
- The rest is how many there are, where they come from and how they move: up, outwards, round the middle, drawn in, swirling, falling, bouncing off the ground or carried by the wind. Point at anything to see what it does. **A second** and **At once** can be typed far beyond the ends of their sliders, for whole storms.

**Save** changes it in the game at once, also while you play. **Try It** plays it by itself [on a stage](#trying-things-out-on-a-stage), and **Put It in the Scene** puts it where the Scene window looks. An effect that's chosen there plays, though the game doesn't. A **Wind** in the scene carries whatever is light.

`.\engine effect new "Dragon Fire" --from torch --for dragon` makes one and gives it to the dragon. `effect set colors "#50c8ff #2850ff" --layer Flames` changes a layer, `effect resize --size 2` all of it, `effect starters` lists the ready-made ones and `effect values` everything that can be set.

### How the picture looks

Choose the scene's **Camera**, and the Inspector has effects for the whole picture, each with a tick to turn it on. The Game window shows them at once, also while nothing plays.

- **Light:** exposure, automatic exposure, what becomes of light that's too bright, bloom, and dark corners where little light gets in. Bloom and dark corners start turned on.
- **Colors:** contrast, saturation, warmth, a tint, and a table that says what every colour turns into, also called a LUT. That's a `.cube` file from Photoshop or Resolve. Or make one with **New > Color Table...** in the Project window, and change that picture in a painting program as you'd change a screenshot.
- **Lens:** depth of field, which can keep an object sharp wherever it goes, motion blur, vignette, colour fringes, a bend like a fisheye, and water that runs down after coming out of a [Water](#water).
- **Finish:** sharpening, film grain, outlines, large pixels, and few colours.

A camera can be told to `startEffect` and `stopEffect` in the [Event System window](#events), such as black and white when the player is hurt. For a look of its own, add a [Camera Shader](#shaders-for-a-camera).

A flat camera has all but those that need distances. None are shown in a headset, and the `low` quality turns them off. Depth of field costs the most: 1 ms more at 1920x1080 on a laptop's RTX 3060, where the others took up to 0.2 ms each.

`camera choose` shows it all, `object set Camera Camera.bloom no` changes one, `shader new Sea --like waves --use` makes a shader and puts it on the camera, and `colors new Evening` makes a table.

### Making sounds

The **Sound Editor** records, makes, cuts and changes sounds. Double click a sound in the Project window to open it, or press the pencil beside one on [a card in the Library](#the-library). **New Sound...** in the File menu starts a new one:

- **Record One** takes what the microphone hears.
- The rest are 27 ready-made ones: a jump, a laser, a coin, a door, rain and more. Click one to hear it, then have it higher, longer, brighter or rougher with the sliders. **Another Like It** makes one that's a little different, such as for each footstep.
- **Open a File...** brings one in, and **Start With Nothing** has room to put others together.

Drag over a part of a sound to choose it. The buttons cut it out, copy it, keep only it or make it silent, with the keys any other program has for that. Space plays what's chosen, or from where you clicked, and **Over and Over** keeps on.

- **Tracks** are heard together. **Add a Sound...** puts another below, or drag one in from the Project window. Drag the bar on top of a sound to move it, also to another track, and the ends of the bar to trim it. The dots fade it in and out. Each track has how loud it is and on which side.
- **How Loud** says how it compares with other sounds, and **As Loud as Others** makes it so.
- **Change It** has fades, pitch, speed, echo, room, deep and bright, muffle, rougher, even out, remove noise, backwards, make it loop and old radio. Each is there at once with its sliders, and plays on while you move them. **Take It Away** has it as it was.

**Save** keeps it as a `.wav` with its tracks inside, which any other program plays as well, and it's heard in the game at once. Sounds of other kinds become a `.wav` when they're saved, everywhere they're used. **Give It to...** has something in the Library make it, and **Put It in the Scene** puts it where the Scene window looks.

`.\engine sound new "Big Jump" --from jump --pitch -3 --for hero` makes one and gives it to the hero. `sound open step.wav`, `sound keep --from 0.1 --to 0.4`, `sound change echo --with "late=0.2 loud=0.6"` and `sound save` change one, `sound add rain.wav --at 1.5` puts another with it, and `sound show` says all about it, with the parts that are silent. `sound starters` lists the ready-made ones and `sound changes` everything it can be put through.

### Making music

The **Music Maker** makes songs by tapping, playing or drawing notes, and songs can follow what happens in the game. **New Song...** in the File menu starts one from 9 ready-made ones, a MIDI file, a beat you tap, or nothing.

**Tap or Play It In** takes a beat from the space bar, the letters or a MIDI keyboard:

1. Choose **With a Click** to play along with the song's speed, or **My Own Speed** to tap what's in your head and have the speed found from that.
2. Press Space to start, tap away, and press Enter when you're done.
3. It's lined up with the beat as you meant it: eighths, sixteenths, threes or a swing, going by how many beats there are to a bar, what repeats, and whether you're late as a rule. The picture shows where each press went.

**Simpler / Busier** changes what hurried presses are taken for, and **As Played / On the Beat** how much of your own timing is left. How you really played is kept with the song, so both can be changed later too, under **Line It Up**.

- **Instruments** are on the left: drums, pianos, guitars, strings, horns, old computers and more, all made by the engine. A sound of your own can be one as well, and is played higher and lower. The panel on the right has how each sounds.
- **Notes** are drawn with the mouse: click to put one, drag to move it, drag its end to make it longer, right-click to take it out. The letters play the instrument. **Notes That Fit** picks a key and a mood, and marks the notes that go with it. One click can put a whole chord.
- **Patterns** are a few bars each, and are put in order along the bottom, on several rows to be heard together.
- **Save** keeps it as a `.song`, which is text, so Git can put the work of two people together. **...** makes a MIDI file for other music programs, or a sound file.

**Put It in the Scene** adds a **Music**, which plays the song while its scene is there. In the Global Scene it goes on from scene to scene. It follows the game in two ways, and both can be tried in the Music Maker first:

- **Parts** are named bars, such as Calm and Fight. Drag along the top of the timeline to make one, and click it to say what comes after it. A part can go round until the game asks for another, which then comes in on the next beat, on the next bar, or when the part ends.
- **How exciting it is**, from 0 to 1, brings instruments in and out. Each has how exciting the game must be before it's heard, such as big drums only in a fight.

[Links](#links) can do both without code, with the Music's `go` and `setIntensity`. It also tells of each `Beat` and of `PartBegan`, so lights and doors can move to the music. In code:

```cpp
objects::Music& music = *getWorld().findComponent<objects::Music>();
music.go("Fight");
music.intensity = 0.8f;
```

`.\engine music new cave --from adventure` makes a song. `music tap "0 0.52 0.98 1.51"` lines up a beat from when each press was, `music put "1 C4, 2 E4, 3 G4 2"` puts notes, and `music place`, `music part` and `music set-instrument` do the rest. `music show` says all that's in it, `music export cave.mid` is for other programs, and `music sounds`, `music scales` and `music starters` list what there is.

### Painting the world

The **World Painter** is for making the ground of a 3D level, what grows on it, its sky, and blocks to try things out with. Choose something in it and drag in the Scene window. A ring shows how large the brush is, which Ctrl and the wheel or `[` and `]` change, and holding Shift does the opposite, such as digging in place of raising. Each stroke is one step for Ctrl+Z, and Escape goes back to choosing things.

- **Shape:** ground begins **Flat**, or as **Hills**, a **Valley**, an **Island**, **Mountains** or a **Beach**, from 50 to 500 metres wide. Then raise it, dig, smooth, flatten, roughen it, or drag a ramp from one place to another. It can be walked on at once.
- **Surfaces:** grass, soil, rock, sand and snow blend into each other, and grass thins out where anything else is painted. **Paint Steep Places With Rock** does all cliffs at once. Their colours are in the Inspector, with the ground chosen. **Sand can be dug and pushed** makes [sand that moves](#sand-that-moves). **Soaking** is for how fast water [goes into the ground](#where-water-comes-from-and-goes) in one place, such as to seal a pond or to have a crack swallow a stream.
- **Plants:** grass of any length, pines, trees, bushes, flowers and reeds, which bend in the wind, and stones. They stand on the ground and move along when it's shaped again. **Yours...** plants anything from the Library, such as trees you made, coins or crates.
- **Sky:** choose a weather, then add clouds to some of the sky or clear it up there. What's painted stays where it is, while the wind changes the clouds in it. The time of day is that of the Sun, which can be turned.
- **Blocks:** drag a floor plan for a box, a ramp, stairs, a wall or a pillar, to find out whether a level is fun before anything is drawn for it. They fit together by half a metre unless **Snap** is changed, reach down to the ground under them, and are solid. Each is an object of its own. **Show a person for size** stands somebody by the mouse.
- **Paths:** footpaths, dirt roads, stone ways, sand tracks, ways mown into the grass and stream beds, along a smooth curve. Click where one begins and go on clicking where it should go. See [Paths and roads](#paths-and-roads).

**Add a Player** puts in somebody plain to walk around as, for as long as there's no player of the game's own. Then press Play.

Ground can have up to 512 places across to shape, which its **Detail** sets. It's kept in the scene file in small squares, so that two people can paint different places of it and Git puts both together.

In code, `Ground` knows its `getHeight(place)` and `getSurface(place)`, such as for the sound of a footstep, and `edit(area)` changes it as the game is played, such as for a crater. Rewinding puts it back.

`.\engine ground new --start hills --size 200` makes ground. `ground raise 10,10 --size 20 --by 3`, `ground ramp 0,0 --to 20,5`, `ground paint soil 0,0 --to 30,10` and `ground grass 5,5 --length 60` change it, `ground soak 5,5 --size 8 --speed 0` seals it, `ground loose` has its sand move, `plants add pines 20,20 --size 30` plants, `sky weather cloudy` sets the weather, `block add stairs 0,0 --to 2,6` puts up a block, and `player add` adds somebody. `ground read` says what there is, and `water read 4,-5` how deep the water is there.

### Paths and roads

A **Path** lies over the ground along a smooth curve. The land, grass and plants under it are only hidden while it's there, so it can be moved as often as you like, and where it's gone from is as it was. Shaping or painting the ground under one by hand works too, and shows up around it.

- In the World Painter, on the **Paths** page: click to go on, click on the line to put a point in between, and drag a point to move it. Hold Ctrl while dragging to lift it off the land or cut into it, such as for a dam or a hollow way. Shift and a click takes a point away, Ctrl and the wheel or `[` and `]` make the whole path wider, and Escape finishes it. Click one that's there to change it.
- **Evens out** is how long the bumps are that it takes out along its way. A footpath goes over every rise, and a road cuts through hills and fills up dips. **Banks** is how far beside it the land is as it was.
- It's an object like any other: moving or turning it takes the whole path along. Where several cross, the one that's later in the Hierarchy goes over the others.
- How fine its edges can be is up to the ground's **Detail**. On ground with places 1 metre apart, nothing narrower than about 2 metres comes out well.

In code, `path.walk()` gives the places along its middle, such as for someone to walk along it.

`.\engine path add "0,0 12,-4 20,3" --kind road` lays one. `path move 2 --to 14,-6`, `path insert "25,8"`, `path cut 3`, `path kind stone` and `path read` go on with the one that's chosen, or with `--path` and a name.

### Sand that moves

Where a ground is painted with sand and has `looseSand` on, as a **Beach** has from the start, things sink into the sand as it's played. What lands throws up a rim, what's dragged leaves a furrow, feet leave prints, and a slope that's too steep slides until it holds. No sand is ever lost or added on the way.

- Heavy things sink further, and wide ones less. `firmness` has everything sink less, `sandDepth` says how far down there's sand, and `dampFrom` how far down it's damp and holds steeper sides.
- Whatever has a `Body` that moves presses into it, with nothing to set up. Someone with a `Character` leaves prints where their model's feet come down, or a step at a time without one.
- Landing in it is a knock like any other, so a **Sound** or an **Effect** can go off with `Knocked`.
- **Handfuls:** whoever has a **Lifter** can take some with nothing to set up. Look at the sand and hold E, or squeeze a hand in a headset, and a small hole is left where it came from. They carry it as a ball, and let go or throw it. It comes apart into about 8,000 loose grains as it hits something, which bounce, run down rocks, pile up and become part of the ground again. **Sand** on the Lifter is how many litres they take, 2 to begin with and at most 4, or 0 for none. It tells `TookSand`, with how many litres, and `LetSandGo`, with how fast, for [links](#links). In code, `ground.scoop(place, 0.002f)` takes some, in cubic metres.
- `dig` and `heap` are things a Ground can be told to do, at a place, by a [link](#links) or in code: `ground.dig(place)`.
- Up close it's made of single grains, a few of which glint or are darker. Where nothing has moved it, it has the ripples wind leaves, which lie across the way the scene's **Wind** blows. What's dug up from below is damp and darker. There's nothing to set up for any of it, and at `low` quality it has no grains or glints.
- It starts smooth each time the scene is played, and rewinding puts it back as it was. Only sand that's moving takes time, and so do things that lie in it only until they've settled: on a laptop about 1.5 ms of each step with 49 square metres sliding at once, about 3 ms when a dozen boulders land in a heap, with single steps of up to 11 ms, about 3 ms while a handful flies, and 0.7 ms in the beach example, where waves keep washing over it. What waves wash away is only drawn anew once there's enough of it to see. Its ripples and grains take the graphics card 0.1 ms more than plain sand.

### Water

An object with a **Water** component is a sea or a pond that flows over the ground as it's played. Its waves run up the beach and back down, go round rocks, fill what's been dug and run out again where there's a way. Put the object in the middle of the water and as high as it is when it's still, and turn it the way the waves should go.

- **Size** is how far it flows, 48 metres from one side to the other unless changed. A sea is drawn on past that, out to the horizon. **Detail** is how far apart the places it's worked out at are, 6 cm to begin with.
- **Wave Height** and **Wave Period** are for the usual waves. Their crests bend and differ along the way, and high ones break in foam that tumbles down their fronts. They can't get higher than the sea they come in from is deep enough for: about half of its depth, so for larger ones dig it deeper there. Now and then a far larger one comes in, as **Big Wave Height** and **Big Wave Every** say, or whenever something tells the water to `sendWave`. `pour` puts a bucket of it anywhere. `splash` makes one as if something had hit it there. All three work with a [link](#links) or in code.
- Without **Sea** it's a pond. It fills the hollow its object is in, up to the object's height or to the hollow's lowest edge, and from there on it holds as much as [runs in and out](#where-water-comes-from-and-goes). Holes dug lower than a sea fill from beneath.
- [Sand that moves](#sand-that-moves) gets dark and shines where water was, slides until it's far flatter while it's under water, and is carried along where it was dug up or pushed. None of it is lost on the way.
- What's under it is seen bent, and dimmer and bluer the deeper it is, as **Color** and **Clearness** say. The sky, and whatever stands around it, is mirrored on top, and light plays over the bottom in bright lines. **Ripples** is how steep the small waves that do all that are.
- **Wind** roughens it, when the scene has a [Wind](#objects): it's like glass in a calm, gusts darken it as they pass, and the small waves go the way it blows. From a fresh breeze on, about 8 metres a second, tops of waves turn white here and there on a sea, and a gale draws their foam out into long lines. How high the large waves are stays up to you, as they often come from far away.
- It foams where waves break and where it runs round something, and the foam goes along with the water, comes apart into threads and single bubbles, and is left on the sand for a moment. Breaking waves throw up drops, and so does every Body or Character that hits the water fast enough: a boulder that falls in sends up a ring of them. **Foam** is how readily all of it happens, or 0 for never.
- Ground and grass get darker where it was, and rock and soil shine, until they dry.
- What was in it stays dark and shiny up to where the water reached, also when it's lifted out and turned, and dries within a minute. Shapes and models do so by themselves. A component of your own can do something else then, such as put a torch out: `onSoak` tells it how high the water is. One that never gets wet returns false from `canSoak`, which saves looking.
- **Things in it** float when they're lighter than water and sink when they aren't, going by the mass and size of their **Body**: a crate lies half under, a beach ball on top, and a boulder on the bottom. They bob, right themselves, drift along and are carried by waves. Turn **Floats** off for a Body that water should leave alone. Whatever moves pushes water aside, so a stone that falls in makes rings and someone who walks leaves a wake.
- **People** with a **Character** wade more slowly the deeper it gets, and swim where they can't stand, with their head out. Turn **Swims** off for those who walk along the bottom. A **Walker** has them do a move called `wade` or `swim` then, and without one they walk or run.
- **Diving:** whoever plays a Walker dives with Left Ctrl, C, the gamepad's right button or a Dive button on a touch screen, and comes up with the key they jump with. Let go of both and they stay as deep as they are, but for drifting up slowly. Once they're under, going ahead takes them where they look. They do a move called `dive` then, or `swim` without one. Nobody runs out of breath by themselves: `CameUp` says how long they were under, and `isUnder` in code whether they are.
- **From under water** it gets hazier and bluer the further off things are, light comes down in shafts, and specks drift by. The surface is a mirror from below, but for a round window overhead through which there's the sky. Half in, the camera sees both, with the water's edge across the lens. After coming up, water runs down the lens and leaves drops that dry, which **Water On Lens** on the [Camera](#how-the-picture-looks) turns off. There are none in a headset.
- **Events:** whatever goes into water tells `EnteredWater`, with how fast, and `LeftWater` once it's out. A Character tells `WentUnder` and `CameUp`, with for how long. They work with [links](#links), such as for a bell that rings when the boulder lands in the sea. A Walker tells `Reached` with the mark `stroke` as they swim, as it does with `footstep`.
- **It's heard:** surf where it foams, louder the more of it breaks and from where it does, the sea far out, which rises with each wave and with the wind, splashes that are larger and lower for larger things, and steps and strokes of whoever is in it. All of that is made up as it happens, so there are no files to add. **Loudness** is how loud it is, or 0 for none. Under water everything sounds dull and quiet, with a low hum.
- In code, `getDepth`, `getSurface`, `getFlow` and `getFoam` say how deep it is at a place, how high its surface is, where it goes and how much of it is foam. They're a few frames late, or up to 45 thousandths of a second when the processor works it out.
- Rewinding puts it back, to one of the moments it keeps every half second: the last 20 seconds or so at the size it begins with, and fewer when it's larger. Drops in the air aren't kept.
- It runs everywhere. [Compute shaders](#compute-shaders) work it out in cells as small as **Detail** says at high quality, and twice as wide at medium. At low quality, on phones and Quest headsets, and in browsers, the processor does it in cells of about 30 cm: waves still run up the beach, fill holes, carry things and wet the sand, but fewer small shapes show and no drops fly. It takes an ordinary laptop's processor about 2 to 3 ms a frame for each water that's moving all over. On a phone or headset that hasn't been measured. `Quality::water` picks one in code. In the editor it's a flat sheet while nothing plays. At high quality the sea in the beach example takes the graphics card of a laptop with an RTX 3060 a bit under 4 ms a frame and the processor about 1.5 ms. While a big wave carries sand, all of the processor's work there goes from about 5 ms a frame to about 10.
- **Calm water rests:** a couple of seconds after a part of it has come to rest it isn't worked out any more, until something stirs it: a splash, something that moves in it, more water, ground that changes or a wave from beside it. It looks the same, as its small waves and light go on. So a calm pond takes next to nothing, one with a waterfall only takes time where that stirs it, and only a sea is always awake. `water read` says how much of it is awake while playing.
- Where the processor works it out, and with both of a headset's eyes drawn at once, it's only see-through: nothing is bent, and only the sky's colours are in it. It still foams wherever it moves. From below there's haze and a plain window to the sky then, with no line across the lens.

### Where water comes from and goes

Water isn't made or lost by itself. It comes in from springs, rivers and other waters, and goes out over an edge, into the ground or down a drain. Every bit of that can be changed.

- **Stays Full** holds a pond at its height, whatever runs in or out, in every place within its square that's lower than that. A sea always does. Without it a pond rises when a river runs into it, spills over its lowest edge, and can run dry. New ponds are made without it, and those in scenes from before this was there have it on, so they stay as they were.
- **Starts Full** is how full a pond is to begin with, from 0 for an empty hollow to 1.
- A **Spring** on an object pours in as many cubic metres a second as **Flow** says, wherever that object is, or takes them away with **Drains**. A [link](#links) can `open`, `close` or `turn` it, such as for a lever that empties a pool. It needs a **Water** around it: put one over a dry hollow with **Starts Full** at 0 and the spring fills it.
- **What the ground drinks** depends on what it's painted with: nothing for rock, slowly for soil and grass, and fast for sand. So a stream that finds its way into a hollow of rock makes a pool, and in one of soil it's gone again soon after the stream stops. **Soaks**, on the Ground, has how many centimetres a minute that is for each surface. Dry ground drinks twice as fast as wet ground.
- Ground that's under water from the start is full already, so a pond on soil stays.
- **Soaking**, among the World Painter's surfaces, changes it for one place: **Sealed** lets nothing in, and **Swallows** takes all of it. Blue dots show where it's sealed, and orange ones where it drinks.
- **Fast Soaks Less** is how much less of it goes into the ground where it runs fast: 0 for no less, and 1 for hardly any. The Soaking brush can set that for one place as well. **Soaks In** off has the ground drink none of that water.
- **From one to the next:** what runs over a pond's edge into another's square is that one's from there on. A square is as wide as **Size** says, so make it wide enough to reach the next water. What runs out of it where there's no other is gone.
- There's one height of water at each place, so none runs through tunnels or caves under other water.

### Rivers

A **Water** on the same object as a **Path** is a river. It comes out of the ground at the path's first point, runs down along the curve and into whatever other water it comes to: a pond, the sea or another river.

- On the World Painter's **Paths** page choose **Brook** or **River** and click where it should go, from the top down. It's drawn and changed as any path is, and shows how it will run right away. **Stream Bed** is the same without water. Picking another kind for one that's there turns it into that.
- **Flow** is how much water comes down it, in cubic metres a second: 0.1 is a brook, 1 a stream and 10 a small river. It's deeper with more, quick and shallow where it's steep, and slow where it's flat. With more than fits between its banks it runs over them.
- **Falls**, on its Path, has the bed only ever go down. The bed cuts through rises on its way, so have it go around hills unless you want a gorge.
- To have it run into other water, let its last point be well inside that, where the ground is lower than the water. It then ends as high as that water is, waves of a sea run up into it, and its current goes on for a little way. Without any it's gone at its last point.
- A pond rises with what runs in, unless it **Stays Full**. A river that another one runs into gets more as well.
- One that begins in a hollow makes a pond of it: the hollow fills up to its lowest edge, and the river runs out from there. Put the path's first point anywhere in it.
- Where its path goes over a cliff, land that drops by 1.5 metres or more within about one, it falls. The water leaves the edge as fast as it runs there, comes apart into strands on its way down, and stirs, foams and splashes in whatever water it lands in, louder the more comes down and the higher it falls from. Its banks have to be higher than the water at the edge, or some runs down beside it. The river ends there, so give a stream further down a path of its own.
- All that's said about water goes for it as well: things float down it, people wade against it, it foams and is heard where it's quick, and wets its banks. How far it flows and how high it is come from the path, so **Size** and where its object is don't matter.
- It's worked out in one square around the whole curve, with 1024 places each way at most. For a long river it's better to have two, each running into the next, than one across the whole map.

`.\engine path add "-40,0 -10,6 20,2" --kind river` makes one, and `object set River Water.flow 6` has more come down. `water read 4,-5` tells of the water that's there, if there are several.

A scene can have as many waters as you like. Up to four of them play light on what's under them.

### Trying things out on a stage

**Try It**, in the Import window or with a right click in the Project window, puts a drawing or a model somewhere to try it out before it's in any scene. Somebody can be played there at once, with no code: W, A, S and D or the arrows walk, Shift runs, Space jumps, and a gamepad or a headset's controllers work as well. Something to use stands beside them to bump into, and anything else can be looked at from every side. It plays in the Game window, and nothing in it changes your game. Escape goes back.

- The buttons over the picture change the stage: **Side**, **Top-down**, **2.5D**, **3D**, **First person**, **VR** and **Just looking**. It starts with whichever suits what the file was said to be. In first person a character is somebody to meet, and something small is held in a hand. So is anything said to be for first person, shown smaller if it's too large for one.
- **Moves** in the Stage window says which are yours and what's done for the others until they're made: running is your walk but faster, and falling is your jump held at its end. They go by their names, such as `walk`, `hero_walk_down` or `Walking`, and one for each way they face is used from above. Click one to see it.
- **How It Feels** has how fast they walk, how high they jump, and whether they fall floaty or heavy. It changes as you drag, is kept with the file, and they feel the same wherever they're put.
- Save your drawing or model where you work on it, and it changes on the stage while you play.
- **Ask for One**, next to a move that's missing, [lets whoever draws or models it know](#the-library), and **Open Its Card** is for its sounds and all the rest.
- **Put It in the Scene** goes back and puts it where the Scene window looks. A player walks there as well, by a **Walker** that anything with a Character can have. Games that move them in their own way take it off.
- **Your own** makes a scene in `assets/stages` from the one that's open, to change like any other. What makes a scene a stage is an object with a **Stand In**, which is where things are put: `player` for somebody, `thing` for something and `hand` for what's held. Every scene in the project with one is among the buttons.

`.\engine stage open side --with hero` does the same, `stage show` says which moves are missing, and `stage feel --jumps 2 --falls floaty` changes how it feels.

In code, `getObject().get<objects::Walker>()->isListening = false` takes the controls away, such as while somebody talks, and `walk()`, `jump()` and `perform("wave")` tell them what to do instead. Links can do these too.

### The Library

The **Library** in the Windows menu shows what the game is made of by what it is, rather than by its files: **Characters**, **Players**, **Interactables**, **Environment**, **UI**, **Effects** and whatever else you add. The hero is one thing there, though someone draws them, someone else does their footsteps and a third decides how they walk. Everyone adds their part to the same one, and none of it takes code.

Click something and its **Card** opens beside the Inspector, with all of its parts and whose they usually are:

| | |
| --- | --- |
| **Looks** and **Moves** | A drawing or a model, with the animations in it. **Swap** has it look like something else, and all the rest stays. **Open** has its surfaces, its size and the names of its moves. |
| **Sounds** | What it's heard doing, and when: at each footstep, on landing, with any of its moves, all the time, or when a [link](#links) tells it to. The speaker plays one right there, and **Volume and Distance** has how loud it is and from how far off. |
| **Body** | How it's bumped into, which is worked out from how it looks |
| **Behaviours** | What it does by itself, with everything the project's own code adds |
| **Controls** | Whether the player moves it, and with which keys |
| **Effects** | Dust, smoke, sparks and the game's own, at the same moments as sounds. **Add** can [make a new one](#making-effects) for it, and the pencil changes the one that's there. |
| **Events** | What others hear of from it, and what's [done about it](#events) |

- **Dropping a file** on a card, from the Project window or any other program, puts it where it fits. From the Project window it can be dropped on a picture in the Library as well. A sound called `jump.wav` goes off with the jump, and one called `step` with each footstep, until you say otherwise.
- **New** makes something before there's any art of it. It's grey, and can be put in scenes, walk about, be [tried on a stage](#trying-things-out-on-a-stage) and be heard already. The art takes its place later, everywhere at once.
  **Start from something that works** there gives you somebody to play, a coin, a key, a heart, a door, an enemy, a villager, spikes, a moving platform, a checkpoint or a goal, made of plain shapes. A small level with a way to win it is a few of those.
- **Behaviours** say what they're set to on the card, and are changed there. **Add** lists what there is with what each does: the engine's [behaviours](#behaviours) first, and then your game's own. Each brings what it takes, so somebody on patrol gets legs and a door something solid.
- **The dots** under each picture are its parts. Green ones are there, and yellow rings are still needed. **Show what needs** lists only what waits for **Art**, **Sound**, **Design** or **Code**.
- **Ask for It** lets the others know what you need, in your own words, such as footsteps on two frames of the walk. It's on the card and at the bottom of the Library for everyone, until someone adds it there or presses **Done**. **Ask**, above the pictures, is for what isn't in the Library yet, or isn't like anything there.
- **Categories** are labels, and something can have several: Ctrl and a click on its card. Drag it onto another to move it. **New category** makes one of your own, with what each thing in it usually has, and the Import window offers it too. What a category usually has is only what's asked about, and anything can have any part.
- **Ctrl+Z** in either window takes back what was done there.

Behind it, a thing is a [prefab](#the-editor) in the project's `assets`, so the Scene window can change everything about it as well. A drawing or a model that nobody has added to is there by itself, and gets a prefab with its first part. Requests are small files in the project's `requests` folder, and categories of your own are in `library.json`. Keep both in Git, and everyone has them.

Sounds and effects go by the names of moves and never by files, so nothing has to be done again when the art changes. In a scene that's the `when` of a **Sound** or an **Effect**, such as `jump`, `land`, `footstep`, any move or mark of whoever it's part of, or what [happens to it](#behaviours) such as `Opened`. Steps are heard as someone walks even if nobody has marked them in the art, and exactly there once somebody has.

`.\engine thing add hero sounds step.wav --at walk:2,6` adds a sound on two frames of the walk, `library list --needs art` says what there's still to draw, and `request add "a splash" --name fish --part effects --by design` asks for something.

### Packages

A **package** is something others can add to their own games: trees, footsteps, a whole camp, or a behaviour with its code. The **Packages** window, beside the Library, finds them, adds them and makes them. Whatever the engine itself can do is built in, and never a package.

- **Find** shows what there is, with a picture, who made it, its licence and what's inside. **Add to Project** brings it in along with whatever it needs, and its things are in the Library right after. `packages/` in this repository is where it looks at first, with a camp and a weathervane.
- **Add From...** takes a `.zip`, a folder such as one on a shared drive, or a web address of a `.zip` or of something kept in Git. A `.zip` can also be dropped anywhere on the editor. Packs of art and sound that nobody made for this engine work as well.
- **Sources** are more places for Find to look in: a folder full of packages, one kept in Git, or a list of them. The project remembers them for everyone who works on it.
- **In This Project** lists those you have, removes them, and says when a newer version is out. Nothing changes until you press **Update**. When you've changed a package's files yourself, it first asks whether to keep yours.
- **Make One** turns things from the Library into a package: tick them, give it a name and choose a licence. Whatever they use comes along by itself, down to a model's pictures and the code of a behaviour. **Make a Package of It...** in the menu of a card or of a file starts it with that. Send the `.zip` to anyone, or put it in this engine's own folder.

Art and sound go straight in. A package **with code** asks first, as code can do anything on your computer that you can. Only add it if you trust whoever made it, and look at it before if you like.

A package's files are kept with the project, in `assets/packages/<id>` and `packages/<id>`, so they're in Git, and a game doesn't depend on somebody's page still being there. Their licences go in the `licenses.txt` of a computer's or a web page's build by themselves. Android apps have no such file yet.

By command it's `package find tree`, `package add weathervane`, `package add https://github.com/ada/oak-trees`, `package update`, `package remove camp` and `package make "Oak Trees" "Oak, Stump" --maker Ada --license CC0`. `--trust yes` agrees to code, and `--changed keep` or `--changed replace` settles files that were changed. `help package` lists the rest.

<details>
<summary><b>What a package is made of</b></summary>

A folder, whether by itself, in a `.zip` or in Git:

| | |
| --- | --- |
| `package.json` | What it is. Only its name and version have to be there. |
| `assets/` | Its art, sounds, prefabs and scenes. They name each other as they'll be in a project, such as `assets/packages/oak-trees/oak.prefab`. |
| `src/`, `include/` | Code that's built with the game. Everyone's warnings are their own: they don't stop a game's build. |
| `editor/` | Code for the project's [own windows](#the-editor) |
| `LICENSE` | Goes along with every game that uses it |

```json
{
  "id": "oak-trees",
  "name": "Oak Trees",
  "version": "1.2",
  "maker": "Ada",
  "about": "Four oaks for a windy hill",
  "license": "CC0",
  "picture": "picture.png",
  "engine": "0.1.0",
  "tags": ["forest", "plants"],
  "needs": { "weathervane": "1.0" }
}
```

- **Versions** have up to three numbers. With the same first number a newer one is taken to work wherever the older one did, and before 1.0 the second number has to be the same too. `engine` is the oldest version of the engine it works with.
- **`needs`** are other packages. When one isn't in any source, `{ "version": "1.0", "from": "https://..." }` says where it is.
- **`libraries`** are parts of the engine that its code uses beyond the usual, such as `["paths"]`.
- **Git:** a version is a tag such as `v1.2`, and the newest is taken unless the address ends in `#v1.1`. `?path=oaks` before that says which folder in it to take.
- **A source** is a folder with a folder for each package, or a `list.json` that says where each one is: `{ "packages": [ ... ] }`. `package entry <folder> <address>` writes a package's part of it.
- **To share one with everyone who has this engine,** choose **This engine** under **Put it in** when you make it, and open a pull request with the folder that's then in `packages/`.

</details>

### The command line

`engine` tells the open editor what to do, for scripts, tests and AI agents. Everything in its menus is there, and so is every command a window adds, such as `engine jukebox play` above. In the project's folder:

```powershell
.\engine open sandbox
.\engine play start
.\engine capture game --path before.png
.\engine project build
.\engine console get --level warning
```

On Linux it's `build/release-vulkan/bin/engine`.

- `engine` by itself lists every command, `engine play` those that start with play, and `engine help play step` says all about one.
- Values go in order or by name: `layout save Mine` is the same as `layout save --name Mine`. Paths are counted from the folder you're in.
- `engine open` starts the editor if it isn't open, and returns once it's ready.
- It waits for what takes a while: `play start` until the game runs, `project build` until the new code is in, with the compiler's errors if it isn't. `--no-wait` doesn't, and `--timeout 20` gives up waiting after 20 seconds instead of 300, while the editor carries on.
- `engine editor status` answers at once even while the editor is busy, and says for how long it has been.
- `--json` gives answers for programs to read.
- `object set Lamp Light.intensity 4` changes a scene, and `object get Lamp` says all about an object. Objects go by name, by path such as `Barn/Lamp`, or by id, and without one it's what's chosen. `object`, `component`, `scene` and `edit` list the rest.
- `object add Score --parent Global` adds something that's there in every scene, `object move Lamp Global` makes something so, and `Global:Score` is its name wherever one is asked for. `scene global` says which file they're in.
- `value list` has everything that's [published by name](#named-values), and what's saved. `value set coins 9` changes one in the game while it plays, or what's saved while it's stopped, and `value forget --all` has the game start as if it had never been played.
- `event list` has every [event](#events), with what tells of it and what hears it, and `event get CoinTaken` says what one carries and which objects those are. `event actions Siren` says what an object can be told to do, and `event act Siren Sound.play` has it do so while the game plays.
- `event link Clicked Play Canvas.hide --to Menu` adds a [link](#links), `event link KeyPressed Door turnOff --onlyIf key --against E` one for a key, and `--wait 2`, `--once` and its other values go along by name. `event links` lists them all in words, with what's wrong with any that can't work.
- `event chart` gives the Event System window's boxes and lines, `event show CoinTaken` goes to one there, `event arrange` lays it out anew, and `event code Rules CoinTaken` says where that's written.
- `event history` lists what has happened since the game started, what came of it and why a link did nothing, and `event rewind 12` goes back to right after number 12 there. `event pause CoinTaken --from Coin` holds the game whenever that happens, and `event pause` lists all that does.
- `event tell CoinTaken --from Coin` has an event happen, and `event try Button Link:2` has a link do what it's for.
- `settings list` has everything the game starts with, and `settings set graphics.quality medium` changes one. `component new DoorBell` writes a new component, and `release make web` a file for players.
- `search find lamp` lists the commands, objects and files that [fit](#searching), the best first. `--kind object` has only those, and `--count 50` more of them.
- `window float Console` takes a window out, and `--left 2000 --top 100 --width 900 --height 600` says where to, in pixels from the editor's corner. `window list` says which are outside.
- `asset import hero.aseprite --as character --view side` [brings a file in](#bringing-in-art-and-sound) and says what was made of it, once it's ready. `asset choose assets/hero.aseprite` tells what's chosen about it, and changes what's named, such as `--smooth no`, `--height 1.8`, or `--frames 16x24 --rows` to cut a picture. `asset review` shows it in the Import window, `asset follow` and `asset unfollow` are about its original, and `asset prepare` has Blender do its part again.
- `library list` has [what the game is made of](#the-library), `--needs sound` only what waits for someone, and `library category Vehicles --parts "looks, controls"` adds a category. `thing show hero` says all about one, `thing new Shopkeeper --as character` makes one, and `thing add`, `drop`, `when` and `sort` change it. `thing new Gate --from door --view side` starts from [something that works](#behaviours), which `library starts` lists. `thing set Gate Door.needs key` changes what a behaviour is set to, and `library behaviours` says what each can be. `request list --for art` has what was asked for, with `request add`, `answer` and `done`. `library undo` takes back the last of these.
- `drawing new Fox --size 32x32 --as character --view side` makes [a drawing](#drawing-with-pixels) and opens it. `drawing paint line "3,4 9,4" #ff8800` draws on it, `drawing write ".aa./abba" "a=#ff8800,b=#202020"` paints rows of letters, and `drawing show` gives the frame back as those. `drawing frame copy`, `drawing layer add Hat` and `drawing move add walk --from 1 --to 4` do the rest, and `drawing save` has it in the game. `drawing export sheet.png --all --scale 4` writes all its frames as one picture.
- `asset surface assets/chest.glb wood --color #a06030 --rough 0.8` changes [a surface of a model](#bringing-in-art-and-sound), and `asset animation assets/person.glb "Take 001" --name walk --marks "footstep 0.2, footstep 0.7"` one of its moves, or of a drawing's. With only the file they list them. `asset animation assets/person.glb --from assets/dance.fbx` has it do another's moves as well, and `--without` no longer.
- `scene new cave --flat` makes a scene for [a 2D game](#in-scenes), and `view 2d` has the Scene window look straight from the front, or no longer.
- `asset place assets/crate.prefab` puts a file in the scene, and `asset rename` and `asset move` keep what names it right. `prefab make Lamp assets` makes a prefab of an object, and `prefab changes Lamp` says what one has changed.
- `scene diff` says what changed in each scene since the last commit, such as `Barn/Lamp Light.intensity: 2.0 to 4.0`, or in one: `scene diff examples/yard/assets/yard.scene`. A commit or another file after that is what to compare with. It needs no editor. `scene conflicts` and `scene settle 2 there` settle what two people changed.
- `play changes` lists what was changed by hand while the game played, and once it has stopped `play keep 2`, `play keep 1,3` or `play keep all` puts that in the scene. `play forget` takes changes off the list.
- `play rewind 2` holds the game as it was two seconds earlier, `play rewind --to 5` five seconds before the newest moment, `play forward 1` goes forward again, and `play step_back` goes back by one moment. Each says how far back that is and how much is kept, as `editor status` does. `capture game` then shows what happened there.
- `play connect` [connects to a game](#connecting-to-a-running-game) that runs by itself on this computer, and `play connect --headset` to one in the headset. Everything below then works on it, but for `capture game` and going back. `editor status` says how fast it runs there and where the player's eyes are.
- `play costs` says [where each frame's time goes](#where-a-frames-time-goes), in milliseconds for the processor and then the graphics card. `--least 0.5` leaves out the small parts.
- `play light` says how many patches [bounced light](#ray-tracing) is kept in, how many of them are new each frame, and the milliseconds it takes the graphics card.
- `view show normals` shows [one thing alone](#seeing-what-surfaces-are-like) in the Scene window, `view show light` goes back, and `view show` says which it is.
- `play start --paused`, which holds the game after its first frame, and then `play step --count 60` moves a game on by exactly as much each time.

| Exit code | Meaning |
| --- | --- |
| 0 | It's done |
| 1 | It couldn't be done, and why is printed |
| 2 | The command makes no sense, so nothing was done |
| 3 | No editor is open |
| 4 | It's still going after the time it was given |

**Pictures** are `.png` files, in `.editor/captures` unless `--path` says where. `--largest 1000` shrinks one to at most that many pixels across or down.

- `capture game` has the game alone, at the size it's drawn. `game set_shape 1920x1080` sets that, whatever room its window has.
- `capture scene` has the scene, from the Scene window's camera or from anywhere: `capture scene --from 3,2,5 --at Barn`. With only `--at Barn` the barn is seen whole, and `--side top` looks from above. The window needn't be open, and nothing in the editor moves. `--show normals` has that in place of light, here and for `capture object`.
- `capture object Barn` has the barn from twelve sides on one sheet: all around, all around from above, from the top, and from below. It fills each picture however long or flat it is, and its front is the side it faces, which is along -z until it's turned. When something hides more than half of it from a side, that's left out there and named over the picture, though its shadow stays. A game stands still until all twelve are taken. `--alone` leaves out everything else, with a light that follows the camera, `--each` writes each picture to a file of its own too, such as `barn_front.png`, and `--size 800` makes them larger than 480 pixels. Without a name it's what's chosen, which **Picture from every side** in the Hierarchy's menu does too.
- `capture editor` has all of the editor, and `capture window Console` one window. A window that's closed or behind another tab is brought to the front for a moment, and then everything goes back as it was.

The editor only listens to programs on the same computer that can read the key in `.editor/connection.json`, which changes each time it opens.

A command gets its values in a group, already checked against its `.arguments`, each of which has a name, help, whether it's needed, and a kind such as `editor::Argument::Kind::WHOLE`. One that takes a while also has `.finish`, which is asked each frame until it has the answer.

## Giving a game to players

In the editor, **File > Build for Players** makes one file to give to players, for Windows or Linux (whichever it's on), the web, or Quest and Android. The first of each kind takes several minutes, as the whole engine is built for it, and the editor carries on meanwhile. It uses the scenes as they were last saved.

Without the editor, `.\build.ps1 -Package` makes one zip in `build\windows-package-vulkan\packages`, with the program, its files and the licences of what it's made with. It runs on computers with nothing else installed, without a console window. On Linux, `cmake --preset package-vulkan` and then `cmake --build --preset package-vulkan --target app_package` make a `.tar.gz`. `.\build.ps1 -Web -Package` makes a zip with an `index.html`, as sites such as itch.io ask for.

- The game's `<target>.project` says what it's called, which version it is, and who made it, which Project Settings change. Code has them as `GAME_NAME`, `GAME_VERSION` and `GAME_MAKER`.
- The icon is `assets/icon.png`, a square picture 256 pixels across or more. The build makes the Windows program's, the Android app's and the web page's from it. `tools/make_icon.py` drew the one that's there.
- A game built for players keeps saves, settings and crash reports in the player's own folder (`%APPDATA%\<maker>\<title>`, or `~/.local/share` on Linux), as it can't write beside itself in Program Files. While you're making the game they stay beside it.
- The `.pdb` next to the zip is for reading crash reports. Keep the one from each version, and don't give it out.
- Every game has a `<target>_package`, such as `platformer_package`.
- Windows warns about programs that aren't signed, which takes a certificate you buy. Android apps are signed with a key for testing, and stores want one of your own.

## When a game crashes

The game writes a report to a `crashes` folder, in the same place as its saves: what went wrong, the functions it was in, what computer it was on, and the last lines of the log. The last five are kept.

- `engine::noteForCrash("level", name)` adds something worth knowing.
- `findCrashReports()` finds them the next time the game starts, to ask the player whether to send one. Nothing is sent by itself.
- On Windows, functions have names and line numbers when the game's `.pdb` file is beside it. Without it there's an offset for each, and a `.dmp` file that Visual Studio opens along with the `.pdb`, so keep the one of each version you give out.
- On Linux and Android functions are named as the compiler writes them, which `c++filt` makes readable, and `addr2line` turns offsets into lines. On the web there are fewer details.
- `engine::crashOnPurpose()` is for trying it.

<details>
<summary><b>Troubleshooting</b></summary>

- **"was not found" or "emsdk was not found":** a tool is missing or failed to install. `install.bat` lists what is still missing.
- **The first build seems stuck:** it is downloading and compiling the networking libraries; allow up to 10 minutes.
- **A build fails:** the last red lines in the window name the step and the error. `install.bat` reports anything still missing.
- **The browser page is blank:** refresh once the window says "Serving".

</details>

<details>
<summary><b>Playing over the network</b></summary>

Start `build\windows-debug-vulkan\bin\relay_server.exe`, open two copies of the sandbox (`.\build.ps1 -Run -Sandbox`, or two tabs of http://localhost:8080/sandbox.html), press **Host** in one and **Join** with its code in the other. Pressing R in either one resets both scenes.

**Without a server:** the sandbox's "Online lobby" panel uses `net::PeerRoom`, which needs nothing running. Host gives a code, and up to three others join with it from anywhere, desktop or web. Devices find each other through free public message brokers and then link directly. When a direct link isn't possible, the same brokers carry the game, more slowly.

- The brokers are public: anyone can read what passes through them, so never send anything private. They also come with no guarantee of staying up.
- Pass your own game's name to `PeerRoom` so its codes don't mix with other games'.
- To try the slower path, set the `NET_FORCE_RELAY` environment variable or add `?relay` to the web page's address.

**Fast games:** `net::RollbackSession` keeps a quick game in step by guessing the other players' inputs and replaying the last few steps when a guess was wrong. The game supplies `tick`, `checksum`, `saveState` and `loadState`; `tests/RollbackTests.cpp` has a small complete one. With `net/StateVisitor.h` a game lists its state once, and the last three all work from that list. Every device has to work out exactly the same result from the same inputs, so keep clocks, unseeded random numbers and compiler shortcuts like fused multiply-add out of the step. The host's state replaces a guest's that drifts.

</details>

<details>
<summary><b>Command line</b></summary>

From PowerShell in the repo root:

| Command | What it does |
| --- | --- |
| `.\build.ps1` | Debug build, then the unit tests that something changed for since they last passed |
| `.\build.ps1 -Run` | Also starts the game |
| `.\build.ps1 -Run -Sandbox` | Starts the sandbox example instead |
| `.\build.ps1 -Run -Physics2D` | Starts the 2D physics example instead |
| `.\build.ps1 -Run -Menus` | Starts the menus example instead |
| `.\build.ps1 -Run -Editor` | Opens the game in the editor, also with `-Sandbox`, `-Physics2D` or `-Menus` |
| `.\build.ps1 -Config Release` | Release build |
| `.\build.ps1 -OpenGl` | Draws with OpenGL instead of Vulkan |
| `.\build.ps1 -SkipTests` | Skips the unit tests |
| `python tools/run_tests.py build/windows-debug-vulkan` | Every unit test of a build, several at once. `--changed` leaves out those that nothing changed for |
| `cmake --preset web-check` and `cmake --build --preset web-check` | Checks that the browser build works, in much less time. Its pages are bigger and slower, so give players the ones from `web` |
| `.\build.ps1 -Package` | One zip to give to players, also with `-Web`; see "Giving a game to players" |
| `.\build.ps1 -Audio` | Also makes the sounds and music again |
| `.\build.ps1 -Web -Run` | Browser build, served on :8080 |
| `.\build.ps1 -Android -Run` | Android build, installed and started on the phone or headset plugged in by USB; see Android below |
| `.\build.ps1 -Web -Run -Lan` | Serves it over https to phones and headsets on the same network, and prints the address to open |
| `.\build.ps1 -GpuCompute` | Also builds libs/gpu (WebGPU compute); stays on until set OFF |
| `.\tools\install-windows.ps1 -CheckOnly` | Reports what's installed without changing anything |
| `.\tools\install-windows.ps1 -NoWeb` | Installs everything except emsdk (desktop builds only) |

</details>

<details>
<summary><b>CLion</b></summary>

Open the folder and enable the `windows-debug-vulkan`, `windows-release-vulkan` or `web` profile when CLion offers the presets. They use CLion's bundled Ninja and its default "Visual Studio" toolchain, and share build folders with `build.ps1`, so the libraries are only compiled once. `build.ps1` uses the same Visual Studio version as the profiles CLion has enabled, even when a newer one is installed.

CLion's list of configurations begins with the programs. Everything else that's built is in folders in it, such as Android Apps and Packages, which are the builds for players. `template_group_targets()` in `cmake/Targets.cmake` sorts them.

</details>

<details>
<summary><b>Linux (Ubuntu 24.04)</b></summary>

```bash
sudo apt install build-essential cmake ninja-build git libx11-dev libxext-dev libxfixes-dev libxrandr-dev libxcursor-dev libxi-dev libgl1-mesa-dev
```

```bash
cmake --preset release-vulkan && cmake --build --preset release-vulkan && ctest --preset release-vulkan
```

</details>

<details>
<summary><b>Licenses</b></summary>

The cat's gallops were compared with the cheetah recordings of [AcinoSet](https://github.com/African-Robotics-Unit/AcinoSet) (Joska et al., "AcinoSet: A 3D Pose Estimation Dataset and Baseline Models for Cheetahs in the Wild", ICRA 2021). None of that data is in this repository.

The engine, its tools and its examples are under the [zlib license](LICENSE). You can make anything with them, sell it, and keep your own code to yourself. Only don't say you wrote the engine, and mark copies of it that you've changed.

Cyclone, in `libs/cyclone`, is Ian Millington's and under the [MIT license](libs/cyclone/LICENSE), with changes of ours. Vendored and downloaded libraries keep their own licenses as well: raylib and SDL (zlib), Dear ImGui and rlImGui (MIT), FastNoiseLite (MIT), pl_mpeg (MIT), CPM.cmake (MIT), Asio (Boost), nlohmann_json (MIT), yaml-cpp (MIT), doctest (MIT), MbedTLS (Apache-2.0), the Roboto font in VR menus and the sandbox (Apache-2.0), libdatachannel (MPL-2.0).

</details>
