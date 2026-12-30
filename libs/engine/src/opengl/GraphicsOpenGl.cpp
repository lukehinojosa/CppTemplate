#include <algorithm>
#include <array>

#include <OpenGl.h>

#include <core/Assert.h>

#include "../Platform.h"
#include "engine/Graphics.h"

namespace engine::graphics
{
    namespace
    {
        constexpr GLenum TIME_ELAPSED = 0x88BF; // Missing from the browser's header, where it's an extension
        constexpr double SECONDS_PER_TICK = 1e-9;

        // From EXT_texture_sRGB_decode, which raylib's header leaves out
        constexpr GLenum TEXTURE_SRGB_DECODE = 0x8A48;
        constexpr GLint SKIP_DECODE = 0x8A4A;

        unsigned int makeBuffer(GLenum format, Part size, GLsizei samples)
        {
            CORE_ASSERT(size.width > 0 && size.height > 0);
            CORE_ASSERT(samples >= 0);
            unsigned int buffer = 0;
            glGenRenderbuffers(1, &buffer);
            glBindRenderbuffer(GL_RENDERBUFFER, buffer);
            glRenderbufferStorageMultisample(GL_RENDERBUFFER, samples, format, size.width, size.height);
            glBindRenderbuffer(GL_RENDERBUFFER, 0);
            return buffer;
        }
    }

    bool makeSmoothTarget(SmoothTarget& target, Part size, int samples, Colors colors)
    {
        if (!CORE_ASSERT(target.framebuffer == 0) || !CORE_ASSERT(samples >= 1))
        {
            return false;
        }
        GLint most = 0;
        glGetIntegerv(GL_MAX_SAMPLES, &most);
        const GLsizei count = samples == 1 ? 0 : std::min(samples, most);
        constexpr std::array<GLenum, 3> FORMATS = { GL_RGBA8, GL_SRGB8_ALPHA8, GL_RGBA16F };
        target.color = makeBuffer(FORMATS[(std::size_t)colors], size, count);
        target.depth = makeBuffer(GL_DEPTH_COMPONENT24, size, count);

        glGenFramebuffers(1, &target.framebuffer);
        glBindFramebuffer(GL_FRAMEBUFFER, target.framebuffer);
        glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_RENDERBUFFER, target.color);
        glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, target.depth);
        const bool isComplete = glCheckFramebufferStatus(GL_FRAMEBUFFER) == GL_FRAMEBUFFER_COMPLETE;
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
        if (!isComplete)
        {
            freeSmoothTarget(target);
        }
        return isComplete;
    }

    void freeSmoothTarget(SmoothTarget& target)
    {
        CORE_ASSERT(target.framebuffer == 0 || target.color != 0);
        CORE_ASSERT(target.framebuffer == 0 || target.depth != 0);
        glDeleteFramebuffers(1, &target.framebuffer);
        glDeleteRenderbuffers(1, &target.color);
        glDeleteRenderbuffers(1, &target.depth);
        target = {};
    }

    void copySmoothTarget(const SmoothTarget& from, unsigned int framebuffer, Part size, int x, int y)
    {
        CORE_ASSERT(from.framebuffer != 0 && framebuffer != 0);
        CORE_ASSERT(size.width > 0 && size.height > 0);
        glBindFramebuffer(GL_READ_FRAMEBUFFER, from.framebuffer);
        glBindFramebuffer(GL_DRAW_FRAMEBUFFER, framebuffer);
        glBlitFramebuffer(0, 0, size.width, size.height, x, y, x + size.width, y + size.height, GL_COLOR_BUFFER_BIT, GL_NEAREST);
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
    }

    bool setWindowStandIn(unsigned int)
    {
        return false; // raylib draws to the window by itself here
    }

    bool canOpenWindows()
    {
        return false; // OpenGL is only connected to raylib's
    }

    bool openWindow(SDL_Window*)
    {
        return false;
    }

    void closeWindow(SDL_Window*)
    {
    }

    void showInWindow(SDL_Window*, unsigned int)
    {
    }

    void finishWindows()
    {
    }

    void compareDepthWhenRead(unsigned int depthTexture)
    {
        CORE_ASSERT(depthTexture != 0);
        glBindTexture(GL_TEXTURE_2D, depthTexture);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_COMPARE_MODE, GL_COMPARE_REF_TO_TEXTURE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_COMPARE_FUNC, GL_LEQUAL);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glBindTexture(GL_TEXTURE_2D, 0);
    }

    void smoothWhenShrunk(unsigned int texture)
    {
        CORE_ASSERT(texture != 0);
        glBindTexture(GL_TEXTURE_2D, texture);
        glGenerateMipmap(GL_TEXTURE_2D);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
        glBindTexture(GL_TEXTURE_2D, 0);
    }

    void allowOpacity(bool isAllowed)
    {
        CORE_ASSERT(IsWindowReady());
        glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, isAllowed ? GL_TRUE : GL_FALSE);
    }

    unsigned int wrapHeadsetTexture(unsigned int texture)
    {
        CORE_ASSERT(texture != 0);
        unsigned int framebuffer = 0;
        glGenFramebuffers(1, &framebuffer);
        glBindFramebuffer(GL_FRAMEBUFFER, framebuffer);
        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, texture, 0);
        const bool isComplete = glCheckFramebufferStatus(GL_FRAMEBUFFER) == GL_FRAMEBUFFER_COMPLETE;
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
        // Drawn in the window as it is, rather than converted to the kind of colours lighting is worked out in
        glBindTexture(GL_TEXTURE_2D, texture);
        glTexParameteri(GL_TEXTURE_2D, TEXTURE_SRGB_DECODE, SKIP_DECODE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glBindTexture(GL_TEXTURE_2D, 0);
        if (!isComplete)
        {
            glDeleteFramebuffers(1, &framebuffer);
            framebuffer = 0;
        }
        return framebuffer;
    }

    void freeFramebuffers(const unsigned int* pFramebuffers, std::size_t count)
    {
        CORE_ASSERT(pFramebuffers != nullptr);
        glDeleteFramebuffers((GLsizei)count, pFramebuffers);
    }

    bool hasRays()
    {
        return false; // OpenGL never got them
    }

    unsigned int findRayShape(unsigned int, int, int, bool)
    {
        return 0;
    }

    void updateRayShape(unsigned int)
    {
    }

    void setRayScene(std::span<const RaySolid>)
    {
    }

    void setRayBuffers(std::span<const unsigned int>)
    {
    }

    void followRays(bool)
    {
    }

    unsigned int makeReader(std::size_t)
    {
        return 0;
    }

    void freeReader(unsigned int)
    {
    }

    bool startReading(unsigned int, unsigned int)
    {
        return false;
    }

    bool copyDepth(unsigned int, unsigned int, std::span<const DepthPart>)
    {
        return false;
    }

    void waitForReaders()
    {
    }

    void setVideoWanted(bool)
    {
    }

    bool hasVideo()
    {
        return false;
    }

    unsigned int makeVideo(const VideoShape&)
    {
        return 0;
    }

    void freeVideo(unsigned int)
    {
    }

    bool addPicture(unsigned int, unsigned int, bool)
    {
        return false;
    }

    bool takePicture(unsigned int, std::vector<std::uint8_t>&, bool&)
    {
        return false;
    }

    bool finishReading(unsigned int, void*, std::size_t)
    {
        return false;
    }

    Readiness startUpscaler(UpscalerKind)
    {
        return Readiness::NEVER;
    }

    bool mayUpscale(UpscalerKind)
    {
        return false;
    }

    bool canCleanRays(UpscalerKind)
    {
        return false;
    }

    UpscalerKind findOwnUpscaler()
    {
        return UpscalerKind::FSR;
    }

    const char* getUpscalerName(UpscalerKind)
    {
        return "";
    }

    unsigned int makeUpscaler(UpscalerKind, Part, Colors)
    {
        return 0;
    }

    unsigned int makeRayCleaner(UpscalerKind, Part, Part)
    {
        return 0;
    }

    void freeUpscaler(unsigned int)
    {
    }

    Readiness getUpscaler(unsigned int)
    {
        return Readiness::NEVER;
    }

    unsigned int makeUpscaled(Part, Colors)
    {
        return 0;
    }

    bool upscale(unsigned int, const Upscale&)
    {
        return false;
    }

    void shiftDrawing(unsigned int, float, float, float)
    {
    }

    bool hasTimers()
    {
        return platform::hasGpuTimer();
    }

    bool makeTimers(unsigned int* pTimers, std::size_t count)
    {
        CORE_ASSERT(pTimers != nullptr);
        CORE_ASSERT(count > 0);
        glGenQueries((GLsizei)count, pTimers);
        return pTimers[0] != 0;
    }

    void freeTimers(const unsigned int* pTimers, std::size_t count)
    {
        CORE_ASSERT(pTimers != nullptr);
        glDeleteQueries((GLsizei)count, pTimers);
    }

    void beginTimer(unsigned int timer)
    {
        CORE_ASSERT(timer != 0);
        glBeginQuery(TIME_ELAPSED, timer);
    }

    void endTimer(bool)
    {
        glEndQuery(TIME_ELAPSED);
    }

    bool canSplitTimers()
    {
        return false;
    }

    void splitTimer(std::size_t part)
    {
        CORE_ASSERT(part < MOST_TIMER_PARTS);
    }

    bool readTimer(unsigned int timer, double& seconds, std::span<double> parts)
    {
        CORE_ASSERT(timer != 0);
        std::fill(parts.begin(), parts.end(), 0.0);
        GLuint isReady = 0;
        glGetQueryObjectuiv(timer, GL_QUERY_RESULT_AVAILABLE, &isReady);
        if (isReady == 0)
        {
            return false;
        }
        GLuint ticks = 0;
        glGetQueryObjectuiv(timer, GL_QUERY_RESULT, &ticks);
        seconds = (double)ticks * SECONDS_PER_TICK;
        CORE_ASSERT(seconds >= 0.0);
        return true;
    }
}
