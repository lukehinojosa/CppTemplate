#include <algorithm>

#include <core/Assert.h>
#include <sdl_graphics/Graphics.h>

#include "engine/Graphics.h"

namespace engine::graphics
{
    bool makeSmoothTarget(SmoothTarget& target, Part size, int samples, Colors colors)
    {
        if (!CORE_ASSERT(target.framebuffer == 0) || !CORE_ASSERT(samples >= 1))
        {
            return false;
        }
        const sdl_graphics::Format format = colors == Colors::SRGB ? sdl_graphics::Format::SRGB8 : sdl_graphics::Format::RGBA8;
        target.color = sdl_graphics::makeTexture({ size.width, size.height, format, 1, samples });
        target.depth = sdl_graphics::makeTexture({ size.width, size.height, sdl_graphics::Format::DEPTH, 1, samples });
        target.framebuffer = sdl_graphics::makeTarget();
        sdl_graphics::attachColor(target.framebuffer, target.color);
        sdl_graphics::attachDepth(target.framebuffer, target.depth);
        const bool isComplete = target.color != 0 && target.depth != 0 && sdl_graphics::isComplete(target.framebuffer);
        if (!isComplete)
        {
            freeSmoothTarget(target);
        }
        return isComplete;
    }

    void freeSmoothTarget(SmoothTarget& target)
    {
        CORE_ASSERT(target.framebuffer != 0 || (target.color == 0 && target.depth == 0));
        sdl_graphics::freeTarget(target.framebuffer);
        sdl_graphics::freeTexture(target.color);
        sdl_graphics::freeTexture(target.depth);
        target = {};
        CORE_ASSERT(target.framebuffer == 0);
    }

    void copySmoothTarget(const SmoothTarget& from, unsigned int framebuffer, Part size, int x, int y)
    {
        CORE_ASSERT(from.framebuffer != 0 && framebuffer != 0);
        CORE_ASSERT(size.width > 0 && size.height > 0);
        sdl_graphics::copyTarget(from.framebuffer, framebuffer, { x, y, size.width, size.height });
        sdl_graphics::useTarget(sdl_graphics::WINDOW);
    }

    void compareDepthWhenRead(unsigned int depthTexture)
    {
        CORE_ASSERT(depthTexture != 0);
        sdl_graphics::Sampling sampling = sdl_graphics::getSampling(depthTexture);
        sampling.comparesDepth = true;
        sampling.shrink = sdl_graphics::Filter::LINEAR;
        sampling.grow = sdl_graphics::Filter::LINEAR;
        sdl_graphics::setSampling(depthTexture, sampling);
    }

    // Only headsets' panels need it, and there are none here yet
    void smoothWhenShrunk(unsigned int texture)
    {
        CORE_ASSERT(texture != 0);
    }

    // Also only for headsets
    void allowOpacity(bool) {}

    // Headsets need a later version of SDL, so there's none to wrap a texture of yet
    unsigned int wrapHeadsetTexture(unsigned int texture)
    {
        CORE_ASSERT(texture != 0);
        return 0;
    }

    void freeFramebuffers(const unsigned int* pFramebuffers, std::size_t count)
    {
        CORE_ASSERT(pFramebuffers != nullptr);
        std::for_each(pFramebuffers, pFramebuffers + count, sdl_graphics::freeTarget);
    }

    // SDL can't time the graphics card, so nothing asks for the rest of these
    bool hasTimers()
    {
        return false;
    }

    bool makeTimers(unsigned int*, std::size_t)
    {
        return false;
    }

    void freeTimers(const unsigned int*, std::size_t)
    {
        CORE_ASSERT(hasTimers());
    }

    void beginTimer(unsigned int)
    {
        CORE_ASSERT(hasTimers());
    }

    void endTimer()
    {
        CORE_ASSERT(hasTimers());
    }

    bool readTimer(unsigned int, double&)
    {
        return false;
    }
}
