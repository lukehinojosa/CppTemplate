#include <algorithm>
#include <array>
#include <iterator>
#include <vector>

#include <core/Assert.h>
#include <core/Platform.h>
#include <renderer/Graphics.h>
#include <renderer/Rays.h>

#include "engine/Graphics.h"

namespace engine::graphics
{
    bool makeSmoothTarget(SmoothTarget& target, Part size, int samples, Colors colors)
    {
        if (!CORE_ASSERT(target.framebuffer == 0) || !CORE_ASSERT(samples >= 1))
        {
            return false;
        }
        constexpr std::array<renderer::Format, 3> FORMATS = { renderer::Format::RGBA8, renderer::Format::SRGB8, renderer::Format::RGBA16F };
        target.color = renderer::makeTexture({ size.width, size.height, FORMATS[(std::size_t)colors], 1, samples });
        target.depth = renderer::makeTexture({ size.width, size.height, renderer::Format::DEPTH, 1, samples });
        target.framebuffer = renderer::makeTarget();
        renderer::attachColor(target.framebuffer, target.color);
        renderer::attachDepth(target.framebuffer, target.depth);
        const bool isComplete = target.color != 0 && target.depth != 0 && renderer::isComplete(target.framebuffer);
        if (!isComplete)
        {
            freeSmoothTarget(target);
        }
        return isComplete;
    }

    void freeSmoothTarget(SmoothTarget& target)
    {
        CORE_ASSERT(target.framebuffer != 0 || (target.color == 0 && target.depth == 0));
        renderer::freeTarget(target.framebuffer);
        renderer::freeTexture(target.color);
        renderer::freeTexture(target.depth);
        target = {};
        CORE_ASSERT(target.framebuffer == 0);
    }

    void copySmoothTarget(const SmoothTarget& from, unsigned int framebuffer, Part size, int x, int y)
    {
        CORE_ASSERT(from.framebuffer != 0 && framebuffer != 0);
        CORE_ASSERT(size.width > 0 && size.height > 0);
        renderer::copyTarget(from.framebuffer, framebuffer, { x, y, size.width, size.height });
        renderer::useTarget(renderer::WINDOW);
    }

    void compareDepthWhenRead(unsigned int depthTexture)
    {
        CORE_ASSERT(depthTexture != 0);
        renderer::Sampling sampling = renderer::getSampling(depthTexture);
        sampling.comparesDepth = true;
        sampling.shrink = renderer::Filter::LINEAR;
        sampling.grow = renderer::Filter::LINEAR;
        renderer::setSampling(depthTexture, sampling);
    }

    void smoothWhenShrunk(unsigned int texture)
    {
        CORE_ASSERT(texture != 0);
        renderer::Sampling sampling = renderer::getSampling(texture);
        sampling.usesLevels = renderer::makeLevels(texture);
        sampling.shrink = renderer::Filter::LINEAR;
        sampling.betweenLevels = renderer::Filter::LINEAR;
        renderer::setSampling(texture, sampling);
    }

    void allowOpacity(bool isAllowed)
    {
        CORE_ASSERT(renderer::isOpen());
        renderer::getState().writesAlpha = isAllowed;
    }

    unsigned int wrapHeadsetTexture(unsigned int texture)
    {
        CORE_ASSERT(texture != 0);
        const unsigned int target = renderer::makeTarget();
        renderer::attachColor(target, texture);
        CORE_ASSERT(renderer::isComplete(target));
        return target;
    }

    void freeFramebuffers(const unsigned int* pFramebuffers, std::size_t count)
    {
        CORE_ASSERT(pFramebuffers != nullptr);
        std::for_each(pFramebuffers, pFramebuffers + count, renderer::freeTarget);
    }

    bool hasRays()
    {
        return renderer::hasRays();
    }

    unsigned int findRayShape(unsigned int vertexArray, int vertices, int indices, bool isMoving)
    {
        CORE_ASSERT(vertices > 0 && indices >= 0);
        return renderer::findRayShape(vertexArray, (std::uint32_t)vertices, (std::uint32_t)indices, isMoving);
    }

    void updateRayShape(unsigned int shape)
    {
        renderer::updateRayShape(shape);
    }

    void setRayScene(std::span<const RaySolid> solids)
    {
        static std::vector<renderer::RaySolid> scene; // Keeps its room from frame to frame
        scene.clear();
        std::transform(solids.begin(), solids.end(), std::back_inserter(scene), [](const RaySolid& solid)
        {
            return renderer::RaySolid{ solid.place, solid.shape, solid.marks, solid.groups, solid.hasHoles, solid.textures, solid.color, solid.numbers, solid.glow };
        });
        CORE_ASSERT(scene.size() == solids.size());
        renderer::setRayScene(scene);
    }

    void followRays(bool areFollowed)
    {
        CORE_ASSERT(renderer::isOpen());
        renderer::getState().followsRays = areFollowed;
    }

    unsigned int makeReader(std::size_t size)
    {
        return renderer::makeReader(size);
    }

    void freeReader(unsigned int reader)
    {
        renderer::freeReader(reader);
    }

    bool startReading(unsigned int reader, unsigned int texture)
    {
        return renderer::startReading(reader, texture);
    }

    bool finishReading(unsigned int reader, void* pPixels, std::size_t size)
    {
        return renderer::finishReading(reader, pPixels, size);
    }

    bool hasTimers()
    {
        return !core::IS_ANDROID && renderer::hasTimers(); // Phone chips work on two frames at once, so they'd say far too much
    }

    bool makeTimers(unsigned int* pTimers, std::size_t count)
    {
        CORE_ASSERT(pTimers != nullptr);
        CORE_ASSERT(count > 0);
        std::generate_n(pTimers, count, renderer::makeTimer);
        return std::none_of(pTimers, pTimers + count, [](unsigned int timer) { return timer == 0; });
    }

    void freeTimers(const unsigned int* pTimers, std::size_t count)
    {
        CORE_ASSERT(pTimers != nullptr);
        std::for_each(pTimers, pTimers + count, renderer::freeTimer);
    }

    void beginTimer(unsigned int timer)
    {
        renderer::beginTimer(timer);
    }

    void endTimer()
    {
        renderer::endTimer();
    }

    bool readTimer(unsigned int timer, double& seconds)
    {
        return renderer::readTimer(timer, seconds);
    }
}
