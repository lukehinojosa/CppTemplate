#include "BothEyes.h"

#include <algorithm>

#include <EGL/egl.h>
#include <GLES3/gl3.h>
#include <GLES2/gl2ext.h>

#include <raylib.h>
#include <raymath.h>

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

        struct State
        {
            bool isAllowed = false;
            bool isChecked = false;
            bool isPossible = false;
            Functions functions;
            GLuint eyes = 0; // The buffer shaders read the eyes' places from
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
        text += pVertex;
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

    void forgetDepth()
    {
        const GLenum depth = GL_DEPTH_ATTACHMENT;
        glInvalidateFramebuffer(GL_DRAW_FRAMEBUFFER, 1, &depth);
    }
}
