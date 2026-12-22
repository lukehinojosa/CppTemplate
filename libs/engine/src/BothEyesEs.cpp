#include "BothEyes.h"

#include <algorithm>
#include <cmath>
#include <span>
#include <string>
#include <string_view>

#include <EGL/egl.h>
#include <GLES3/gl3.h>
#include <GLES2/gl2ext.h>

#include <raylib.h>
#include <raymath.h>
#include <rlgl.h>

#include <SDL3/SDL_video.h>

#include "Platform.h"
#include "core/Assert.h"
#include "shaders/shape.frag.h"
#include "shaders/shape.vert.h"

namespace engine::bothEyes
{
    namespace
    {
        constexpr GLsizei NUM_EYES = 2;
        constexpr GLuint EYES_SLOT = 0; // Where blocks of uniforms go unless told otherwise

        // Extensions, so the driver has to be asked for them
        struct Functions
        {
            PFNGLFRAMEBUFFERTEXTUREMULTIVIEWOVRPROC pAttach = nullptr;
            PFNGLFRAMEBUFFERTEXTUREMULTISAMPLEMULTIVIEWOVRPROC pAttachSmooth = nullptr;
        };

        // For drawMotion(). Only this library draws two pictures at once this way, so the shader is in its own language.
        const char* const MOTION_VERTEX = "#version 300 es\n"
                                          "#extension GL_OVR_multiview2 : require\n"
                                          "layout(num_views = 2) in;\n"
                                          "out highp vec2 place;\n"
                                          "void main()\n"
                                          "{\n"
                                          "    place = vec2(float((gl_VertexID << 1) & 2), float(gl_VertexID & 2));\n"
                                          "    gl_Position = vec4(place * 2.0 - 1.0, 0.0, 1.0);\n"
                                          "}\n";

        constexpr double NEAREST_SAID = 0.1; // In metres. Nearer things count as this near.

        // Says how near everything is in the pictures' opacity, while its depth is still inside the graphics chip. A Quest 2
        // stores nothing but colours when edges are smoothed.
        const char* const NEARNESS_FRAGMENT = "#version 300 es\n"
                                              "#extension GL_OVR_multiview2 : require\n"
                                              "#extension GL_ARM_shader_framebuffer_fetch_depth_stencil : require\n"
                                              "precision highp float;\n"
                                              "uniform vec3 nearness;\n"
                                              "out vec4 said;\n"
                                              "void main()\n"
                                              "{\n"
                                              "    float near = mix(nearness.x, nearness.y, gl_LastFragDepthARM);\n"
                                              "    said = vec4(clamp(log(near / nearness.y) / nearness.z, 0.0, 1.0));\n"
                                              "}\n";

        // Takes the nearest of what's in each of its pixels, so things in front move as a whole. It's laid out just like the
        // eyes' pictures, and carries on past the part of them in use, as headsets look a little past it. What's drawn after
        // the world counts as nearest of all, and goes along with the player.
        const char* const MOTION_FRAGMENT = "#version 300 es\n"
                                            "#extension GL_OVR_multiview2 : require\n"
                                            "precision highp float;\n"
                                            "precision highp sampler2DArray;\n"
                                            "uniform sampler2DArray eyes;\n"
                                            "uniform vec4 part;\n"
                                            "uniform vec2 quarterPixel;\n"
                                            "uniform vec3 nearness;\n"
                                            "uniform float nearestSaid;\n"
                                            "uniform vec4 edges[2];\n"
                                            "uniform vec4 oldEdges[2];\n"
                                            "uniform mat4 worldMoves[2];\n"
                                            "uniform mat4 carriedMoves[6];\n"
                                            "uniform mat4 intoCarried[6];\n"
                                            "uniform vec4 hands[2];\n"
                                            "uniform vec2 panel;\n"
                                            "uniform vec4 bar;\n"
                                            "uniform vec3 button;\n"
                                            "uniform sampler2D panelPicture;\n"
                                            "in vec2 place;\n"
                                            "out vec4 moved;\n"
                                            "float readNearness(vec2 side)\n"
                                            "{\n"
                                            "    vec2 at = clamp(place + side * quarterPixel, part.xy + quarterPixel, part.xy + part.zw - quarterPixel);\n"
                                            "    return texelFetch(eyes, ivec3(at * vec2(textureSize(eyes, 0).xy), gl_ViewID_OVR), 0).a;\n"
                                            "}\n"
                                            "float say(float near)\n"
                                            "{\n"
                                            "    return clamp((nearestSaid - near) / (nearestSaid - nearness.y), 0.0, 1.0);\n"
                                            "}\n"
                                            "bool isPanel(vec2 hit, float away)\n"
                                            "{\n"
                                            "    float around = 0.005 * away;\n"
                                            "    bool isOnBar = distance(hit, vec2(clamp(hit.x, bar.x, bar.y), bar.z)) < bar.w + around;\n"
                                            "    bool isOnButton = distance(hit, button.xy) < button.z + around;\n"
                                            "    if (bar.w > 0.0 && (isOnBar || isOnButton))\n"
                                            "    {\n"
                                            "        return true;\n"
                                            "    }\n"
                                            "    return all(lessThan(abs(hit), panel)) && textureLod(panelPicture, 0.5 + 0.5 * hit / panel, 2.0).a > 0.05;\n"
                                            "}\n"
                                            "void main()\n"
                                            "{\n"
                                            "    int eye = int(gl_ViewID_OVR);\n"
                                            "    vec4 sides = edges[eye];\n"
                                            "    vec2 seen = (place - part.xy) / part.zw;\n"
                                            "    vec3 ray = vec3(mix(sides.xz, sides.yw, seen), -1.0);\n"
                                            "    float nearest = max(max(readNearness(vec2(-1.0, -1.0)), readNearness(vec2(1.0, -1.0))),\n"
                                            "                      max(readNearness(vec2(-1.0, 1.0)), readNearness(vec2(1.0, 1.0))));\n"
                                            "    float world = nearness.y * exp(nearest * nearness.z);\n"
                                            "    float near = world;\n"
                                            "    mat4 move = worldMoves[eye];\n"
"    if (nearest > 0.99)\n"
                                            "    {\n"
                                            "        near = 1.0;\n"
                                            "        move = carriedMoves[4 + eye];\n"
                                            "    }\n"
                                            "    if (panel.x > 0.0)\n"
                                            "    {\n"
                                            "        vec3 from = intoCarried[4 + eye][3].xyz;\n"
                                            "        vec3 along = mat3(intoCarried[4 + eye]) * ray;\n"
                                            "        float away = -from.z / along.z;\n"
                                            "        vec2 hit = from.xy + along.xy * away;\n"
                                            "        if (away > 0.05 && isPanel(hit, away))\n"
                                            "        {\n"
                                            "            near = 1.0 / away;\n"
                                            "            move = carriedMoves[4 + eye];\n"
                                            "        }\n"
                                            "    }\n"
                                            "    for (int i = 0; i < 2; i++)\n"
                                            "    {\n"
                                            "        if (hands[i].w >= 0.0)\n"
                                            "        {\n"
                                            "            mat4 into = intoCarried[i * 2 + eye];\n"
                                            "            vec3 from = into[3].xyz;\n"
                                            "            vec3 along = mat3(into) * ray;\n"
                                            "            float away = -dot(from.xy, along.xy) / max(dot(along.xy, along.xy), 0.000001);\n"
                                            "            vec3 beside = from + along * away;\n"
                                            "            if (away > 0.05 && length(beside.xy) < 0.0015 + 0.003 * away && beside.z < 0.0 && -beside.z < hands[i].w)\n"
                                            "            {\n"
                                            "                near = 1.0 / away;\n"
                                            "                move = carriedMoves[i * 2 + eye];\n"
                                            "            }\n"
                                            "            float ahead = dot(hands[i].xyz - from, along) / dot(along, along);\n"
                                            "            if (nearest > 0.99 && ahead > 0.05 && distance(from + along * ahead, hands[i].xyz) < 0.13)\n"
                                            "            {\n"
                                            "                near = 1.0 / ahead;\n"
                                            "                move = carriedMoves[i * 2 + eye];\n"
                                            "            }\n"
                                            "            if (distance(from + along / world, hands[i].xyz) < 0.13)\n"
                                            "            {\n"
                                            "                near = world;\n"
                                            "                move = carriedMoves[i * 2 + eye];\n"
                                            "            }\n"
                                            "        }\n"
                                            "    }\n"
                                            "    vec4 before = move * vec4(ray, near);\n"
                                            "    float ahead = max(-before.z, 0.0001);\n"
                                            "    vec4 oldSides = oldEdges[eye];\n"
                                            "    vec2 was = (before.xy / ahead - oldSides.xz) / (oldSides.yw - oldSides.xz);\n"
                                            "    float said = say(near);\n"
                                            "    moved = vec4((seen - was) * 2.0, (said - say(near / ahead)) * 2.0, 0.0);\n"
                                            "    gl_FragDepth = said;\n"
                                            "}\n";

        struct State
        {
            bool isAllowed = false;
            bool isChecked = false;
            bool isPossible = false;
            Functions functions;
            GLuint eyes = 0; // The buffer shaders read the eyes' places from
            bool isNearnessKept = false;
            GLuint nearnessShader = 0;
            GLuint motionShader = 0;
            GLuint motionTarget = 0; // The framebuffer
        };

        State& getState()
        {
            static State state;
            return state;
        }

        template <typename Function>
        bool findFunction(const char* pName, Function& pFunction)
        {
            CORE_ASSERT(pName != nullptr);
            pFunction = reinterpret_cast<Function>(eglGetProcAddress(pName));
            return pFunction != nullptr;
        }

        bool check(Functions& functions)
        {
            CORE_ASSERT(functions.pAttach == nullptr);
            return SDL_GL_ExtensionSupported("GL_OVR_multiview2") &&
                   SDL_GL_ExtensionSupported("GL_OVR_multiview_multisampled_render_to_texture") &&
                   findFunction("glFramebufferTextureMultiviewOVR", functions.pAttach) &&
                   findFunction("glFramebufferTextureMultisampleMultiviewOVR", functions.pAttachSmooth);
        }

        void attach(GLenum place, unsigned int texture, GLsizei samples)
        {
            CORE_ASSERT(texture != 0);
            CORE_ASSERT(samples >= 1);
            const Functions& functions = getState().functions;
            if (samples > 1)
            {
                functions.pAttachSmooth(GL_DRAW_FRAMEBUFFER, place, texture, 0, samples, 0, NUM_EYES);
            }
            else
            {
                functions.pAttach(GL_DRAW_FRAMEBUFFER, place, texture, 0, 0, NUM_EYES);
            }
        }

        void sendMatrices(GLuint shader, const char* pName, std::span<const Matrix> matrices)
        {
            CORE_ASSERT(shader != 0 && pName != nullptr);
            const GLint place = glGetUniformLocation(shader, pName);
            CORE_ASSERT(place >= 0);
            std::array<float16, 6> values{};
            CORE_ASSERT(matrices.size() <= values.size());
            for (std::size_t i = 0; i < matrices.size(); i++)
            {
                values[i] = MatrixToFloatV(matrices[i]);
            }
            glUniformMatrix4fv(place, (GLsizei)matrices.size(), GL_FALSE, values[0].v);
        }

        void sendEdges(GLuint shader, const char* pName, const std::array<ViewEdges, NUM_EYES>& edges)
        {
            const GLint place = glGetUniformLocation(shader, pName);
            CORE_ASSERT(place >= 0);
            CORE_ASSERT(edges[0].left < edges[0].right);
            const std::array<float, 8> values = { edges[0].left, edges[0].right, edges[0].down, edges[0].up,
                                                  edges[1].left, edges[1].right, edges[1].down, edges[1].up };
            glUniform4fv(place, NUM_EYES, values.data());
        }

        // One over the distance to the nearest and furthest things that are drawn, and how many steps of opacity lie between
        void sendNearness(GLuint shader)
        {
            const double furthest = rlGetCullDistanceFar();
            CORE_ASSERT(shader != 0);
            CORE_ASSERT(furthest > NEAREST_SAID);
            glUniform3f(glGetUniformLocation(shader, "nearness"), (float)(1.0 / rlGetCullDistanceNear()), (float)(1.0 / furthest), (float)std::log(furthest / NEAREST_SAID));
        }

        void sendMotion(GLuint shader, const Motion& motion)
        {
            CORE_ASSERT(motion.size.width > 0);
            CORE_ASSERT(motion.nearestSaid > 0.0);
            glUniform1i(glGetUniformLocation(shader, "eyes"), 0);
            glUniform1i(glGetUniformLocation(shader, "panelPicture"), 1);
            glUniform4f(glGetUniformLocation(shader, "part"), motion.part.x, motion.part.y, motion.part.width, motion.part.height);
            glUniform2f(glGetUniformLocation(shader, "quarterPixel"), 0.25f / (float)motion.size.width, 0.25f / (float)motion.size.height);
            sendNearness(shader);
            glUniform1f(glGetUniformLocation(shader, "nearestSaid"), (float)(1.0 / motion.nearestSaid));
            sendEdges(shader, "edges", motion.edges);
            sendEdges(shader, "oldEdges", motion.oldEdges);
            sendMatrices(shader, "worldMoves", motion.worldMoves);
            sendMatrices(shader, "carriedMoves", motion.carriedMoves);
            sendMatrices(shader, "intoCarried", motion.intoCarried);
            glUniform4fv(glGetUniformLocation(shader, "hands"), (GLsizei)motion.hands.size(), &motion.hands[0].x);
            glUniform2fv(glGetUniformLocation(shader, "panel"), 1, &motion.panel.x);
            glUniform4fv(glGetUniformLocation(shader, "bar"), 1, &motion.bar.x);
            glUniform3fv(glGetUniformLocation(shader, "button"), 1, &motion.button.x);
        }

        // Over the whole of what's bound to draw into with the shader in use, leaving things as raylib expects them
        void drawOverAll(bool writesDepth)
        {
            const GLboolean wasBlending = glIsEnabled(GL_BLEND);
            const GLboolean wasCulling = glIsEnabled(GL_CULL_FACE);
            const GLboolean wasTesting = glIsEnabled(GL_DEPTH_TEST);
            glDisable(GL_BLEND);
            glDisable(GL_CULL_FACE);
            writesDepth ? glEnable(GL_DEPTH_TEST) : glDisable(GL_DEPTH_TEST); // None is written without testing it
            glDepthFunc(GL_ALWAYS);
            glDepthMask(GL_TRUE);
            glBindVertexArray(0);
            glDrawArrays(GL_TRIANGLES, 0, 3);
            glUseProgram(0);
            glDepthFunc(GL_LEQUAL);
            wasBlending ? glEnable(GL_BLEND) : glDisable(GL_BLEND);
            wasCulling ? glEnable(GL_CULL_FACE) : glDisable(GL_CULL_FACE);
            wasTesting ? glEnable(GL_DEPTH_TEST) : glDisable(GL_DEPTH_TEST);
            CORE_ASSERT(glGetError() == GL_NO_ERROR);
        }

        void drawMoved(GLuint shader, const Motion& motion)
        {
            CORE_ASSERT(shader != 0);
            CORE_ASSERT(motion.eyes != 0);
            glViewport(0, 0, motion.size.width, motion.size.height);
            const std::array<GLenum, 2> places = { GL_COLOR_ATTACHMENT0, GL_DEPTH_ATTACHMENT };
            glInvalidateFramebuffer(GL_DRAW_FRAMEBUFFER, (GLsizei)places.size(), places.data()); // All of it is about to be drawn over
            glUseProgram(shader);
            glActiveTexture(GL_TEXTURE1);
            glBindTexture(GL_TEXTURE_2D, motion.panelPicture);
            glActiveTexture(GL_TEXTURE0);
            glBindTexture(GL_TEXTURE_2D_ARRAY, motion.eyes);
            sendMotion(shader, motion);
            drawOverAll(true);
            glBindTexture(GL_TEXTURE_2D_ARRAY, 0);
            glActiveTexture(GL_TEXTURE1);
            glBindTexture(GL_TEXTURE_2D, 0);
            glActiveTexture(GL_TEXTURE0);
        }
    }

    void allow()
    {
        CORE_ASSERT(!getState().isChecked);
        getState().isAllowed = true;
    }

    bool isPossible()
    {
        State& state = getState();
        if (!state.isAllowed || !CORE_ASSERT(IsWindowReady()))
        {
            return false;
        }
        if (!state.isChecked)
        {
            state.isChecked = true;
            state.isPossible = check(state.functions);
            TraceLog(LOG_INFO, "HEADSET: drawing %s", state.isPossible ? "both eyes at once" : "one eye at a time");
        }
        return state.isPossible;
    }

    std::string makeVertex(const char* pVertex)
    {
        CORE_ASSERT(pVertex != nullptr);
        std::string text = platform::shaderHeader();
        const std::size_t firstLine = text.find('\n');
        CORE_ASSERT(firstLine != std::string::npos);
        // Extensions have to be named before anything else. The shader's own main becomes a step of this one.
        text.insert(firstLine + 1, "#extension GL_OVR_multiview2 : require\n");
        text += "layout(num_views = 2) in;\n"
                "layout(std140) uniform Eyes { highp mat4 eyeMoves[2]; };\n"
                "#define main drawBetweenEyes\n";
        std::string vertex = pVertex;
        const std::string_view side = "uniform float eyeSide;"; // Works some things out for each eye by itself
        if (const std::size_t sidePlace = vertex.find(side); sidePlace != std::string::npos)
        {
            vertex.replace(sidePlace, side.size(), "#define eyeSide (gl_ViewID_OVR == 0u ? -1.0 : 1.0)");
        }
        text += vertex;
        text += "\n#undef main\n"
                "void main()\n"
                "{\n"
                "    drawBetweenEyes();\n"
                "    gl_Position = eyeMoves[gl_ViewID_OVR] * gl_Position;\n"
                "}\n";
        return text;
    }

    const char* getPlainVertex()
    {
        return shaders::SHAPE_VERT;
    }

    const char* getPlainFragment()
    {
        return shaders::SHAPE_FRAG;
    }

    unsigned int makeDepth(graphics::Part size)
    {
        if (!CORE_ASSERT(size.width > 0 && size.height > 0) || !CORE_ASSERT(isPossible()))
        {
            return 0;
        }
        GLuint depth = 0;
        glGenTextures(1, &depth);
        glBindTexture(GL_TEXTURE_2D_ARRAY, depth);
        glTexStorage3D(GL_TEXTURE_2D_ARRAY, 1, GL_DEPTH_COMPONENT24, size.width, size.height, NUM_EYES);
        glBindTexture(GL_TEXTURE_2D_ARRAY, 0);
        return depth;
    }

    void freeDepth(unsigned int depth)
    {
        glDeleteTextures(1, &depth); // Does nothing for 0
    }

    unsigned int wrapPictures(unsigned int texture, unsigned int depth, int samples)
    {
        if (!CORE_ASSERT(texture != 0 && depth != 0) || !CORE_ASSERT(samples >= 1))
        {
            return 0;
        }
        GLint most = 1;
        glGetIntegerv(GL_MAX_SAMPLES, &most);
        const GLsizei count = std::min(samples, std::max(most, 1));
        GLuint framebuffer = 0;
        glGenFramebuffers(1, &framebuffer);
        glBindFramebuffer(GL_DRAW_FRAMEBUFFER, framebuffer);
        attach(GL_COLOR_ATTACHMENT0, texture, count);
        attach(GL_DEPTH_ATTACHMENT, depth, count);
        const bool isComplete = glCheckFramebufferStatus(GL_DRAW_FRAMEBUFFER) == GL_FRAMEBUFFER_COMPLETE;
        glBindFramebuffer(GL_DRAW_FRAMEBUFFER, 0);
        if (!isComplete)
        {
            glDeleteFramebuffers(1, &framebuffer);
            framebuffer = 0;
        }
        return framebuffer;
    }

    void placeEyes(const std::array<Matrix, 2>& moves)
    {
        CORE_ASSERT(isPossible());
        std::array<float16, NUM_EYES> values{};
        for (std::size_t i = 0; i < values.size(); i++)
        {
            values[i] = MatrixToFloatV(moves[i]);
        }
        State& state = getState();
        if (state.eyes == 0)
        {
            glGenBuffers(1, &state.eyes);
        }
        glBindBufferBase(GL_UNIFORM_BUFFER, EYES_SLOT, state.eyes);
        glBufferData(GL_UNIFORM_BUFFER, sizeof(values), values.data(), GL_DYNAMIC_DRAW);
        CORE_ASSERT(state.eyes != 0);
    }

    void sayNearness()
    {
        State& state = getState();
        if (!state.isNearnessKept)
        {
            return;
        }
        if (state.nearnessShader == 0)
        {
            state.nearnessShader = rlLoadShaderProgram(MOTION_VERTEX, NEARNESS_FRAGMENT);
        }
        CORE_ASSERT(state.nearnessShader != 0);
        rlDrawRenderBatchActive();
        glColorMask(GL_FALSE, GL_FALSE, GL_FALSE, GL_TRUE);
        glUseProgram(state.nearnessShader);
        sendNearness(state.nearnessShader);
        drawOverAll(false);
        glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
        CORE_ASSERT(glGetError() == GL_NO_ERROR);
    }

    void endEyes()
    {
        CORE_ASSERT(isPossible());
        const GLenum depth = GL_DEPTH_ATTACHMENT;
        glInvalidateFramebuffer(GL_DRAW_FRAMEBUFFER, 1, &depth);
        CORE_ASSERT(glGetError() == GL_NO_ERROR);
    }

    void keepNearness(bool isKept)
    {
        CORE_ASSERT(!isKept || getMotionKinds().moves != 0);
        getState().isNearnessKept = isKept;
    }

    MotionKinds getMotionKinds()
    {
        const bool canCopy = isPossible() && SDL_GL_ExtensionSupported("GL_ARM_shader_framebuffer_fetch_depth_stencil");
        return canCopy ? MotionKinds{ GL_RGBA16F, GL_DEPTH_COMPONENT24 } : MotionKinds{};
    }

    bool drawMotion(const Motion& motion)
    {
        if (!CORE_ASSERT(motion.eyes != 0 && motion.moves != 0 && motion.movesDepth != 0) || !CORE_ASSERT(motion.size.width > 0 && motion.size.height > 0))
        {
            return false;
        }
        rlDrawRenderBatchActive();
        State& state = getState();
        if (state.motionShader == 0)
        {
            state.motionShader = rlLoadShaderProgram(MOTION_VERTEX, MOTION_FRAGMENT);
            glGenFramebuffers(1, &state.motionTarget);
        }
        if (state.motionShader == 0 || state.motionShader == rlGetShaderIdDefault())
        {
            return false;
        }
        std::array<GLint, 4> viewport{};
        glGetIntegerv(GL_VIEWPORT, viewport.data());
        glBindFramebuffer(GL_DRAW_FRAMEBUFFER, state.motionTarget);
        attach(GL_COLOR_ATTACHMENT0, motion.moves, 1);
        attach(GL_DEPTH_ATTACHMENT, motion.movesDepth, 1);
        const bool isComplete = glCheckFramebufferStatus(GL_DRAW_FRAMEBUFFER) == GL_FRAMEBUFFER_COMPLETE;
        if (isComplete)
        {
            drawMoved(state.motionShader, motion);
        }
        glBindFramebuffer(GL_DRAW_FRAMEBUFFER, 0);
        glViewport(viewport[0], viewport[1], viewport[2], viewport[3]);
        return isComplete;
    }
}
