#include "Device.h"

#include <algorithm>
#include <cstring>
#include <vector>

#include <SDL3/SDL_video.h>

#include <core/Assert.h>

namespace renderer
{
    namespace
    {
        constexpr std::size_t BYTES_PER_PIXEL = 4;

        SDL_GPUDepthStencilTargetInfo describeDepth(Texture& depth, bool isCleared)
        {
            CORE_ASSERT(depth.pTexture != nullptr);
            SDL_GPUDepthStencilTargetInfo info{};
            info.texture = depth.pTexture;
            info.clear_depth = FURTHEST;
            info.load_op = isCleared || depth.isBlank ? SDL_GPU_LOADOP_CLEAR : SDL_GPU_LOADOP_LOAD;
            info.store_op = SDL_GPU_STOREOP_STORE;
            info.stencil_load_op = SDL_GPU_LOADOP_DONT_CARE;
            info.stencil_store_op = SDL_GPU_STOREOP_DONT_CARE;
            depth.isBlank = false;
            depth.lastUse = device().batch;
            return info;
        }

        // Smooths the colours as the pass ends. Some phones leave out a pass that only does that.
        void addSmoothing(Target& target, SDL_GPUColorTargetInfo& info)
        {
            const TextureShape shape = getShape(target.color);
            CORE_ASSERT(info.texture != nullptr);
            CORE_ASSERT(shape.samples > 1);
            if (target.resolved == 0)
            {
                target.resolved = makeTexture({ shape.width, shape.height, shape.format });
            }
            Texture* pResolved = findTexture(target.resolved);
            if (pResolved == nullptr)
            {
                return;
            }
            info.store_op = SDL_GPU_STOREOP_RESOLVE_AND_STORE;
            info.resolve_texture = pResolved->pTexture;
            pResolved->isBlank = false;
            pResolved->lastUse = device().batch;
        }

        SDL_GPUColorTargetInfo describeColor(Target& target, Texture& texture)
        {
            CORE_ASSERT(texture.pTexture != nullptr);
            const Color& color = target.clearColor;
            SDL_GPUColorTargetInfo info{};
            info.texture = texture.pTexture;
            if (target.clearsColor)
            {
                info.clear_color = { color[0], color[1], color[2], color[3] };
            }
            info.load_op = target.clearsColor || texture.isBlank ? SDL_GPU_LOADOP_CLEAR : SDL_GPU_LOADOP_LOAD;
            info.store_op = SDL_GPU_STOREOP_STORE;
            texture.isBlank = false;
            texture.lastUse = device().batch;
            if (texture.shape.samples > 1)
            {
                addSmoothing(target, info);
            }
            return info;
        }

        void closePass()
        {
            Device& gpu = device();
            if (gpu.pPass != nullptr)
            {
                CORE_ASSERT(gpu.pCommands != nullptr);
                SDL_EndGPURenderPass(gpu.pPass);
                gpu.pPass = nullptr;
                gpu.pPipelineInUse = nullptr;
            }
        }

        void openPass(unsigned int id)
        {
            Device& gpu = device();
            CORE_ASSERT(gpu.pPass == nullptr);
            if (id == WINDOW)
            {
                fitWindowTarget();
            }
            Target* pTarget = findTarget(id);
            SDL_GPUCommandBuffer* pCommands = commands();
            if (pCommands == nullptr || !CORE_ASSERT(pTarget != nullptr))
            {
                return;
            }
            Texture* pColor = findTexture(pTarget->color);
            Texture* pDepth = findTexture(pTarget->depth);
            SDL_GPUColorTargetInfo colorInfo{};
            SDL_GPUDepthStencilTargetInfo depthInfo{};
            if (pColor != nullptr)
            {
                colorInfo = describeColor(*pTarget, *pColor);
            }
            if (pDepth != nullptr)
            {
                depthInfo = describeDepth(*pDepth, pTarget->clearsDepth);
            }
            pTarget->clearsColor = false;
            pTarget->clearsDepth = false;
            if (pColor == nullptr && pDepth == nullptr)
            {
                return;
            }
            gpu.pPass = SDL_BeginGPURenderPass(pCommands, &colorInfo, pColor != nullptr ? 1 : 0, pDepth != nullptr ? &depthInfo : nullptr);
            if (gpu.pPass == nullptr)
            {
                warn("Couldn't draw to a target");
            }
        }

        // Draws to the window's own target after all
        void drawWaiting()
        {
            Device& gpu = device();
            CORE_ASSERT(!gpu.calls.empty());
            openPass(WINDOW);
            gpu.pushedShader = 0;
            if (gpu.pPass != nullptr)
            {
                drawCalls();
            }
            closePass();
            gpu.calls.clear();
            gpu.values.clear();
            CORE_ASSERT(gpu.pPass == nullptr);
        }
    }

    // Follows the window's size, once a frame. Like OpenGL's, its picture is lost when that changes.
    void fitWindowTarget()
    {
        Device& gpu = device();
        Target& window = gpu.targets[WINDOW];
        int width = 0;
        int height = 0;
        if (gpu.isWindowChecked || !SDL_GetWindowSizeInPixels(gpu.pWindow, &width, &height))
        {
            return;
        }
        gpu.isWindowChecked = true;
        const TextureShape now = getShape(window.color);
        if (width <= 0 || height <= 0 || (now.width == width && now.height == height))
        {
            return;
        }
        gpu.isWindowResized = true;
        freeTexture(window.color);
        freeTexture(window.depth);
        freeTexture(window.resolved);
        window.color = makeTexture({ width, height, Format::RGBA8, 1, gpu.samples });
        window.depth = makeTexture({ width, height, Format::DEPTH, 1, gpu.samples });
        window.resolved = 0;
        CORE_ASSERT(window.color != 0);
        CORE_ASSERT(window.depth != 0);
    }

    Target* findTarget(unsigned int id)
    {
        std::unordered_map<unsigned int, Target>& targets = device().targets;
        const auto it = targets.find(id);
        return it == targets.end() ? nullptr : &it->second;
    }

    unsigned int makeTarget()
    {
        if (!CORE_ASSERT(isOpen()))
        {
            return 0;
        }
        const unsigned int id = nextId();
        CORE_ASSERT(id != WINDOW);
        device().targets[id] = {};
        return id;
    }

    void freeTarget(unsigned int target)
    {
        const Target* pTarget = target != WINDOW ? findTarget(target) : nullptr;
        if (pTarget == nullptr)
        {
            return;
        }
        CORE_ASSERT(isOpen());
        if (device().target == target)
        {
            useTarget(WINDOW);
        }
        freeTexture(pTarget->resolved);
        device().targets.erase(target);
    }

    void attachColor(unsigned int target, unsigned int texture)
    {
        Target* pTarget = findTarget(target);
        if (pTarget == nullptr || !CORE_ASSERT(target != WINDOW))
        {
            return;
        }
        endPass();
        freeTexture(pTarget->resolved);
        pTarget->resolved = 0;
        pTarget->color = texture;
    }

    void attachDepth(unsigned int target, unsigned int texture)
    {
        Target* pTarget = findTarget(target);
        if (pTarget == nullptr || !CORE_ASSERT(target != WINDOW))
        {
            return;
        }
        endPass();
        pTarget->depth = texture;
    }

    unsigned int getDepth(unsigned int target)
    {
        const Target* pTarget = findTarget(target);
        return pTarget != nullptr ? pTarget->depth : 0;
    }

    bool isComplete(unsigned int target)
    {
        const Target* pTarget = findTarget(target);
        if (pTarget == nullptr)
        {
            return false;
        }
        const Texture* pColor = findTexture(pTarget->color);
        const Texture* pDepth = findTexture(pTarget->depth);
        if (pColor == nullptr || pDepth == nullptr)
        {
            return pColor != nullptr || pDepth != nullptr;
        }
        return pColor->shape.samples == pDepth->shape.samples;
    }

    void useTarget(unsigned int target)
    {
        Device& gpu = device();
        target = target == WINDOW ? gpu.windowStandIn : target;
        if (gpu.target == target || !CORE_ASSERT(findTarget(target) != nullptr))
        {
            return;
        }
        endPass();
        gpu.target = target;
    }

    void setWindowStandIn(unsigned int target)
    {
        Device& gpu = device();
        if (!CORE_ASSERT(findTarget(target) != nullptr))
        {
            return;
        }
        const bool isInUse = gpu.target == gpu.windowStandIn;
        gpu.windowStandIn = target;
        if (isInUse)
        {
            useTarget(target);
        }
        CORE_ASSERT(gpu.windowStandIn == target);
    }

    unsigned int getTarget()
    {
        return device().target;
    }

    void clear(const Color& color)
    {
        Target* pTarget = findTarget(device().target);
        if (!CORE_ASSERT(pTarget != nullptr))
        {
            return;
        }
        endPass();
        pTarget->clearsColor = true;
        // Depth that's protected from being drawn over is protected from this too
        pTarget->clearsDepth = pTarget->clearsDepth || getState().writesDepth;
        pTarget->clearColor = color;
    }

    void endPass()
    {
        Device& gpu = device();
        const unsigned int id = gpu.target;
        const Target* pTarget = findTarget(id);
        if (!gpu.calls.empty())
        {
            CORE_ASSERT(id == WINDOW);
            drawWaiting();
            return;
        }
        // The window's clear can wait longer, as nothing reads the window without resolve()
        if (id != WINDOW && pTarget != nullptr && pTarget->clearsColor)
        {
            openPass(id);
        }
        closePass();
    }

    SDL_GPURenderPass* pass()
    {
        if (device().pPass == nullptr)
        {
            openPass(device().target);
        }
        return device().pPass;
    }

    unsigned int resolve(unsigned int target)
    {
        if (target == WINDOW)
        {
            fitWindowTarget();
        }
        const Target* pTarget = findTarget(target);
        if (pTarget == nullptr || findTexture(pTarget->color) == nullptr)
        {
            return 0;
        }
        endPass();
        const bool isSmoothed = getShape(pTarget->color).samples > 1;
        if (pTarget->clearsColor || (isSmoothed && pTarget->resolved == 0))
        {
            openPass(target);
            closePass();
        }
        CORE_ASSERT(!pTarget->clearsColor);
        return isSmoothed ? pTarget->resolved : pTarget->color;
    }

    bool drawToScreen(SDL_GPUTexture* pScreen, int width, int height)
    {
        Device& gpu = device();
        Target* pWindow = findTarget(WINDOW);
        Texture* pColor = pWindow != nullptr ? findTexture(pWindow->color) : nullptr;
        Texture* pDepth = pWindow != nullptr ? findTexture(pWindow->depth) : nullptr;
        const bool isWhole = !gpu.calls.empty() && pColor != nullptr && pDepth != nullptr && pWindow->clearsColor && pWindow->clearsDepth;
        if (!isWhole || pColor->shape.width != width || pColor->shape.height != height)
        {
            return false;
        }
        CORE_ASSERT(pScreen != nullptr);
        CORE_ASSERT(gpu.target == WINDOW && gpu.pPass == nullptr);
        const Color& color = pWindow->clearColor;
        SDL_GPUColorTargetInfo colorInfo{};
        colorInfo.texture = pColor->shape.samples > 1 ? pColor->pTexture : pScreen;
        colorInfo.clear_color = { color[0], color[1], color[2], color[3] };
        colorInfo.load_op = SDL_GPU_LOADOP_CLEAR;
        colorInfo.store_op = pColor->shape.samples > 1 ? SDL_GPU_STOREOP_RESOLVE : SDL_GPU_STOREOP_STORE;
        colorInfo.resolve_texture = pColor->shape.samples > 1 ? pScreen : nullptr;
        SDL_GPUDepthStencilTargetInfo depthInfo = describeDepth(*pDepth, true);
        depthInfo.store_op = SDL_GPU_STOREOP_DONT_CARE;
        gpu.pPass = SDL_BeginGPURenderPass(gpu.pCommands, &colorInfo, 1, &depthInfo);
        if (gpu.pPass == nullptr)
        {
            warn("Couldn't draw to the screen");
            return false;
        }
        drawCalls(height);
        closePass();
        // None of it was kept, as with OpenGL once a frame has been shown
        pColor->isBlank = true;
        pDepth->isBlank = true;
        pColor->lastUse = gpu.batch;
        gpu.pushedShader = 0;
        pWindow->clearsColor = false;
        pWindow->clearsDepth = false;
        return true;
    }

    void copyTarget(unsigned int from, unsigned int to, const Region& place)
    {
        Device& gpu = device();
        CORE_ASSERT(from != to);
        CORE_ASSERT(place.width > 0 && place.height > 0);
        const Target* pTo = findTarget(to);
        const Texture* pSource = findTexture(resolve(from));
        if (pTo != nullptr && pTo->clearsColor)
        {
            openPass(to);
            closePass();
        }
        Texture* pTarget = pTo != nullptr ? findTexture(pTo->color) : nullptr;
        if (pSource == nullptr || pTarget == nullptr || !CORE_ASSERT(pTarget->shape.samples == 1))
        {
            return;
        }
        SDL_GPUBlitInfo blit{};
        blit.source = { pSource->pTexture, 0, 0, 0, 0, (Uint32)place.width, (Uint32)place.height };
        blit.destination = { pTarget->pTexture, 0, 0, (Uint32)place.x, (Uint32)place.y, (Uint32)place.width, (Uint32)place.height };
        blit.load_op = pTarget->isBlank ? SDL_GPU_LOADOP_CLEAR : SDL_GPU_LOADOP_LOAD;
        blit.filter = SDL_GPU_FILTER_NEAREST;
        SDL_BlitGPUTexture(gpu.pCommands, &blit);
        pTarget->isBlank = false;
        pTarget->lastUse = gpu.batch;
    }

    bool copyDepth(unsigned int, unsigned int, std::span<const DepthPart>)
    {
        return false;
    }

    bool readTarget(int width, int height, unsigned char* pPixels)
    {
        if (!CORE_ASSERT(width > 0 && height > 0) || !CORE_ASSERT(pPixels != nullptr))
        {
            return false;
        }
        const unsigned int picture = resolve(getTarget());
        const TextureShape shape = getShape(picture);
        const std::size_t wholeRow = (std::size_t)shape.width * BYTES_PER_PIXEL;
        const std::size_t row = (std::size_t)width * BYTES_PER_PIXEL;
        std::vector<unsigned char> whole(wholeRow * (std::size_t)shape.height);
        std::fill_n(pPixels, row * (std::size_t)height, (unsigned char)0);
        if ((shape.format != Format::RGBA8 && shape.format != Format::SRGB8) || !readTexture(picture, whole.data()))
        {
            return false;
        }
        for (std::size_t y = 0; y < (std::size_t)std::min(height, shape.height); y++)
        {
            std::memcpy(pPixels + y * row, whole.data() + y * wholeRow, std::min(row, wholeRow));
        }
        return true;
    }
}
