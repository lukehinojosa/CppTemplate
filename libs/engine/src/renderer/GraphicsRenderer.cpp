#include <algorithm>
#include <array>
#include <iterator>
#include <vector>

#include <core/Assert.h>
#include <core/Platform.h>
#include <renderer/Graphics.h>
#include <renderer/Rays.h>
#include <renderer/Upscaler.h>
#include <renderer/Video.h>

#include "engine/Graphics.h"

namespace engine::graphics
{
    namespace
    {
        constexpr std::array<renderer::Format, 3> FORMATS = { renderer::Format::RGBA8, renderer::Format::SRGB8, renderer::Format::RGBA16F };

        Readiness fromRenderer(renderer::UpscalerState state)
        {
            CORE_ASSERT(state <= renderer::UpscalerState::READY);
            return state == renderer::UpscalerState::READY ? Readiness::READY : state == renderer::UpscalerState::STARTING ? Readiness::SOON : Readiness::NEVER;
        }

        // Column by column
        std::array<float, 16> flatten(const Matrix& m)
        {
            return { m.m0, m.m1, m.m2, m.m3, m.m4, m.m5, m.m6, m.m7, m.m8, m.m9, m.m10, m.m11, m.m12, m.m13, m.m14, m.m15 };
        }

        // The card keeps depths from 0 to 1, and takes a picture's first row for its top, where ours is its bottom
        std::array<float, 16> flattenLens(const Matrix& m)
        {
            std::array<float, 16> lens = flatten(m);
            CORE_ASSERT(m.m11 != 0.0f);
            for (std::size_t i = 0; i < lens.size(); i += 4)
            {
                lens[i + 1] = -lens[i + 1];
                lens[i + 2] = 0.5f * (lens[i + 2] + lens[i + 3]);
            }
            CORE_ASSERT(lens[3] == m.m3);
            return lens;
        }
    }

    bool makeSmoothTarget(SmoothTarget& target, Part size, int samples, Colors colors)
    {
        if (!CORE_ASSERT(target.framebuffer == 0) || !CORE_ASSERT(samples >= 1))
        {
            return false;
        }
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

    bool setWindowStandIn(unsigned int framebuffer)
    {
        CORE_ASSERT(renderer::isOpen());
        renderer::setWindowStandIn(framebuffer);
        return true;
    }

    bool canOpenWindows()
    {
        return true;
    }

    bool openWindow(SDL_Window* pWindow)
    {
        CORE_ASSERT(renderer::isOpen());
        return renderer::openWindow(pWindow);
    }

    void closeWindow(SDL_Window* pWindow)
    {
        CORE_ASSERT(renderer::isOpen());
        renderer::closeWindow(pWindow);
    }

    void showInWindow(SDL_Window* pWindow, unsigned int framebuffer)
    {
        CORE_ASSERT(framebuffer != 0);
        renderer::showInWindow(pWindow, framebuffer);
    }

    void finishWindows()
    {
        renderer::finishWindows();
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

    void setRayBuffers(std::span<const unsigned int> buffers)
    {
        renderer::setRayBuffers(buffers);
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

    bool copyDepth(unsigned int from, unsigned int to, std::span<const DepthPart> parts)
    {
        std::vector<renderer::DepthPart> wanted(parts.size());
        CORE_ASSERT(renderer::isOpen());
        std::transform(parts.begin(), parts.end(), wanted.begin(),
                       [](const DepthPart& part) { return renderer::DepthPart{ { part.fromX, part.fromY, part.size, part.size }, part.x, part.y }; });
        return renderer::copyDepth(from, to, wanted);
    }

    void waitForReaders()
    {
        CORE_ASSERT(renderer::isOpen());
        renderer::waitForReaders();
    }

    bool finishReading(unsigned int reader, void* pPixels, std::size_t size)
    {
        return renderer::finishReading(reader, pPixels, size);
    }

    void setVideoWanted(bool isWanted)
    {
        renderer::setVideoWanted(isWanted);
    }

    bool hasVideo()
    {
        return renderer::hasVideo();
    }

    unsigned int makeVideo(const VideoShape& shape)
    {
        CORE_ASSERT(renderer::isOpen());
        return renderer::makeVideo({ shape.width, shape.height, shape.rate, shape.bitsPerSecond });
    }

    void freeVideo(unsigned int video)
    {
        renderer::freeVideo(video);
    }

    bool addPicture(unsigned int video, unsigned int buffer, bool isWhole)
    {
        return renderer::addPicture(video, buffer, isWhole);
    }

    bool takePicture(unsigned int video, std::vector<std::uint8_t>& bytes, bool& isWhole)
    {
        renderer::VideoPiece piece;
        piece.bytes.swap(bytes); // To use its room again
        const bool isThere = renderer::takePiece(video, piece);
        bytes.swap(piece.bytes);
        isWhole = piece.isWhole;
        return isThere;
    }

    Readiness startUpscaler(UpscalerKind kind)
    {
        return fromRenderer(renderer::startUpscaler((renderer::UpscalerKind)kind));
    }

    bool mayUpscale(UpscalerKind kind)
    {
        return renderer::maySuit((renderer::UpscalerKind)kind);
    }

    bool canCleanRays(UpscalerKind kind)
    {
        return renderer::canCleanRays((renderer::UpscalerKind)kind);
    }

    UpscalerKind findOwnUpscaler()
    {
        return (UpscalerKind)renderer::findOwnUpscaler();
    }

    const char* getUpscalerName(UpscalerKind kind)
    {
        return renderer::getName((renderer::UpscalerKind)kind);
    }

    unsigned int makeUpscaler(UpscalerKind kind, Part size, Colors colors)
    {
        CORE_ASSERT(size.width > 0 && size.height > 0);
        return renderer::makeUpscaler((renderer::UpscalerKind)kind, { size.width, size.height, colors == Colors::UNBOUNDED });
    }

    unsigned int makeRayCleaner(UpscalerKind kind, Part size, Part drawn)
    {
        CORE_ASSERT(size.width > 0 && size.height > 0);
        CORE_ASSERT(drawn.width > 0 && drawn.width <= size.width && drawn.height > 0 && drawn.height <= size.height);
        return renderer::makeUpscaler((renderer::UpscalerKind)kind, { size.width, size.height, true, true, drawn.width, drawn.height });
    }

    void freeUpscaler(unsigned int upscaler)
    {
        renderer::freeUpscaler(upscaler);
    }

    Readiness getUpscaler(unsigned int upscaler)
    {
        return fromRenderer(renderer::getState(upscaler));
    }

    unsigned int makeUpscaled(Part size, Colors colors)
    {
        CORE_ASSERT(colors != Colors::SRGB); // Cards can't write to those
        renderer::TextureShape shape{ size.width, size.height, FORMATS[(std::size_t)colors] };
        shape.isWritten = true;
        const unsigned int texture = renderer::makeTexture(shape);
        CORE_ASSERT(texture != 0);
        return texture;
    }

    bool upscale(unsigned int upscaler, const Upscale& what)
    {
        renderer::UpscalerInput input;
        input.color = what.color;
        input.depth = what.depth;
        input.motion = what.motion;
        input.output = what.output;
        input.width = what.size.width;
        input.height = what.size.height;
        input.shiftX = what.shift[0];
        input.shiftY = what.shift[1];
        input.seconds = what.seconds;
        input.nearest = what.nearest;
        input.farthest = what.farthest;
        input.angle = what.angle;
        input.isNew = what.isNew;
        if (what.surfaces.diffuse != 0)
        {
            const SurfacePictures& seen = what.surfaces;
            input.rays = { seen.diffuse, seen.mirror, seen.normals, seen.reflected, flatten(seen.toEye), flattenLens(seen.toPicture) };
        }
        CORE_ASSERT(input.width > 0 && input.height > 0);
        return renderer::upscale(upscaler, input);
    }

    void shiftDrawing(unsigned int framebuffer, float x, float y, float finer)
    {
        CORE_ASSERT(renderer::isOpen());
        renderer::getState().shift = { framebuffer, x, y, -finer };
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

    void endTimer(bool isHere)
    {
        renderer::endTimer(isHere);
    }

    bool canSplitTimers()
    {
        return hasTimers();
    }

    void splitTimer(std::size_t part)
    {
        static_assert(MOST_TIMER_PARTS == renderer::MOST_TIMER_PARTS);
        renderer::splitTimer(part);
    }

    bool readTimer(unsigned int timer, double& seconds, std::span<double> parts)
    {
        return renderer::readTimer(timer, seconds, parts);
    }
}
