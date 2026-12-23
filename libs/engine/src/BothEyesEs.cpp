#include "BothEyes.h"

#include <algorithm>
#include <string>
#include <string_view>

#include <EGL/egl.h>
#include <GLES3/gl3.h>
#include <GLES2/gl2ext.h>

#include <raylib.h>
#include <raymath.h>
#include <rlgl.h>

#include <SDL3/SDL_video.h>

#include "MotionValues.h"
#include "Platform.h"
#include "core/Assert.h"
#include "shaders/motion.frag.h"
#include "shaders/motion.vert.h"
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

        // What shaders for both eyes have at their top
        std::string makeHeader()
        {
            std::string text = platform::shaderHeader();
            const std::size_t firstLine = text.find('\n');
            CORE_ASSERT(firstLine != std::string::npos);
            text.insert(firstLine + 1, "#extension GL_OVR_multiview2 : require\n"); // Extensions have to be named before anything else
            return text;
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

        // A shader that covers both eyes' pictures, with what goes at the top of its halves
        GLuint loadCovering(const std::string& fragment)
        {
            CORE_ASSERT(!fragment.empty());
            const std::string header = makeHeader();
            const GLuint shader = rlLoadShaderProgram((header + "layout(num_views = 2) in;\n" + shaders::MOTION_VERT).c_str(), fragment.c_str());
            return shader == rlGetShaderIdDefault() ? 0 : shader;
        }

        void sendValues(GLuint shader, const char* pName, const float* pValues, int size, int count)
        {
            const GLint place = glGetUniformLocation(shader, pName);
            CORE_ASSERT(place >= 0);
            switch (size)
            {
            case 1:
                glUniform1fv(place, count, pValues);
                break;
            case 2:
                glUniform2fv(place, count, pValues);
                break;
            case 3:
                glUniform3fv(place, count, pValues);
                break;
            case 4:
                glUniform4fv(place, count, pValues);
                break;
            default:
                CORE_ASSERT(size == 16);
                glUniformMatrix4fv(place, count, GL_FALSE, pValues);
                break;
            }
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
            glUniform1i(glGetUniformLocation(shader, "eyes"), 0);
            glUniform1i(glGetUniformLocation(shader, "panelPicture"), 1);
            sendMotion(motion, [shader](const char* pName, const float* pValues, int size, int count) { sendValues(shader, pName, pValues, size, count); });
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
        std::string text = makeHeader();
        // The shader's own main becomes a step of this one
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
            state.nearnessShader = loadCovering(NEARNESS_FRAGMENT);
        }
        CORE_ASSERT(state.nearnessShader != 0);
        rlDrawRenderBatchActive();
        glColorMask(GL_FALSE, GL_FALSE, GL_FALSE, GL_TRUE);
        glUseProgram(state.nearnessShader);
        const Vector3 nearness = findNearness();
        sendValues(state.nearnessShader, "nearness", &nearness.x, 3, 1);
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
            state.motionShader = loadCovering(makeHeader() + shaders::MOTION_FRAG);
            glGenFramebuffers(1, &state.motionTarget);
        }
        if (state.motionShader == 0)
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
