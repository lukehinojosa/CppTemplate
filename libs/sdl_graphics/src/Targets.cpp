#include "Device.h"

#include <algorithm>
#include <cstring>
#include <vector>

#include <SDL3/SDL_video.h>

#include <core/Assert.h>

namespace sdl_graphics
{
    namespace
    {
        constexpr std::size_t BYTES_PER_PIXEL = 4;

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

        SDL_GPUDepthStencilTargetInfo describeDepth(Texture& depth, Contents contents)
        {
            CORE_ASSERT(depth.pTexture != nullptr);
            SDL_GPUDepthStencilTargetInfo info{};
            info.texture = depth.pTexture;
            info.clear_depth = FURTHEST;
            info.load_op = contents == Contents::CLEAR || depth.isBlank ? SDL_GPU_LOADOP_CLEAR : SDL_GPU_LOADOP_LOAD;
            info.store_op = SDL_GPU_STOREOP_STORE;
            info.stencil_load_op = SDL_GPU_LOADOP_DONT_CARE;
            info.stencil_store_op = SDL_GPU_STOREOP_DONT_CARE;
            depth.isBlank = false;
            depth.lastUse = device().batch;
            return info;
        }

        SDL_GPUColorTargetInfo describeColor(Texture& texture, Contents contents, const Color& color)
        {
            CORE_ASSERT(texture.pTexture != nullptr);
            SDL_GPUColorTargetInfo info{};
            info.texture = texture.pTexture;
            if (contents == Contents::CLEAR)
            {
                info.clear_color = { color[0], color[1], color[2], color[3] };
            }
            info.load_op = contents == Contents::CLEAR || texture.isBlank ? SDL_GPU_LOADOP_CLEAR : SDL_GPU_LOADOP_LOAD;
            info.store_op = SDL_GPU_STOREOP_STORE;
            texture.isBlank = false;
            texture.lastUse = device().batch;
            return info;
        }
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
        if (gpu.target == target || !CORE_ASSERT(findTarget(target) != nullptr))
        {
            return;
        }
        endPass();
        gpu.target = target;
    }

    unsigned int getTarget()
    {
        return device().target;
    }

    void endPass()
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

    SDL_GPURenderPass* beginPass(Contents contents, const Color& color)
    {
        Device& gpu = device();
        endPass();
        if (gpu.target == WINDOW)
        {
            fitWindowTarget();
        }
        const Target* pTarget = findTarget(gpu.target);
        SDL_GPUCommandBuffer* pCommands = commands();
        if (pCommands == nullptr || !CORE_ASSERT(pTarget != nullptr))
        {
            return nullptr;
        }
        Texture* pColor = findTexture(pTarget->color);
        Texture* pDepth = findTexture(pTarget->depth);
        if (pColor == nullptr && pDepth == nullptr)
        {
            return nullptr;
        }
        SDL_GPUColorTargetInfo colorInfo{};
        SDL_GPUDepthStencilTargetInfo depthInfo{};
        if (pColor != nullptr)
        {
            colorInfo = describeColor(*pColor, contents, color);
        }
        if (pDepth != nullptr)
        {
            // Depth that's protected from being drawn over is protected from this too
            depthInfo = describeDepth(*pDepth, gpu.state.writesDepth ? contents : Contents::KEEP);
        }
        gpu.pPass = SDL_BeginGPURenderPass(pCommands, &colorInfo, pColor != nullptr ? 1 : 0, pDepth != nullptr ? &depthInfo : nullptr);
        if (gpu.pPass == nullptr)
        {
            warn("Couldn't draw to a target");
        }
        return gpu.pPass;
    }

    SDL_GPURenderPass* pass()
    {
        SDL_GPURenderPass* pPass = device().pPass;
        return pPass != nullptr ? pPass : beginPass(Contents::KEEP, {});
    }

    unsigned int resolve(unsigned int target)
    {
        Device& gpu = device();
        if (target == WINDOW)
        {
            fitWindowTarget();
        }
        Target* pTarget = findTarget(target);
        Texture* pColor = pTarget != nullptr ? findTexture(pTarget->color) : nullptr;
        SDL_GPUCommandBuffer* pCommands = commands();
        if (pColor == nullptr || pCommands == nullptr)
        {
            return 0;
        }
        endPass();
        if (pColor->shape.samples == 1)
        {
            return pTarget->color;
        }
        const unsigned int many = pTarget->color;
        if (pTarget->resolved == 0)
        {
            pTarget->resolved = makeTexture({ pColor->shape.width, pColor->shape.height, pColor->shape.format });
            pColor = findTexture(many);
        }
        Texture* pResolved = findTexture(pTarget->resolved);
        if (!CORE_ASSERT(pResolved != nullptr) || !CORE_ASSERT(pColor != nullptr))
        {
            return 0;
        }
        SDL_GPUColorTargetInfo info = describeColor(*pColor, Contents::KEEP, {});
        info.store_op = SDL_GPU_STOREOP_RESOLVE_AND_STORE;
        info.resolve_texture = pResolved->pTexture;
        SDL_EndGPURenderPass(SDL_BeginGPURenderPass(pCommands, &info, 1, nullptr));
        pResolved->isBlank = false;
        pResolved->lastUse = gpu.batch;
        return pTarget->resolved;
    }

    void copyTarget(unsigned int from, unsigned int to, const Region& place)
    {
        Device& gpu = device();
        CORE_ASSERT(from != to);
        CORE_ASSERT(place.width > 0 && place.height > 0);
        const Target* pTo = findTarget(to);
        const Texture* pSource = findTexture(resolve(from));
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
