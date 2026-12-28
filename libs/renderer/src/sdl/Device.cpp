#include "Device.h"

#include <algorithm>

#include <SDL3/SDL.h>

#include <core/Assert.h>
#include <core/Platform.h>

namespace renderer
{
    namespace
    {
        constexpr std::size_t CHUNK_SIZE = 4 * 1024 * 1024;
        constexpr std::size_t MOST_SPARES = 8;
        // With SDL's usual two, Android games run at half the screen's rate
        constexpr Uint32 MOST_FRAMES_QUEUED = core::IS_ANDROID ? 3 : 2;

        // Older AMD drivers add a layer to Vulkan that can freeze every program using it
        constexpr const char* BROKEN_LAYER = "DISABLE_LAYER_AMD_SWITCHABLE_GRAPHICS_1";

        void applySync(SDL_Window* pWindow, ScreenSync sync)
        {
            const Device& gpu = device();
            CORE_ASSERT(gpu.pDevice != nullptr && pWindow != nullptr);
            SDL_GPUPresentMode mode = SDL_GPU_PRESENTMODE_VSYNC;
            if (sync == ScreenSync::IGNORE)
            {
                for (SDL_GPUPresentMode wanted : { SDL_GPU_PRESENTMODE_MAILBOX, SDL_GPU_PRESENTMODE_IMMEDIATE })
                {
                    mode = SDL_WindowSupportsGPUPresentMode(gpu.pDevice, pWindow, wanted) ? wanted : mode;
                }
            }
            if (!SDL_SetGPUSwapchainParameters(gpu.pDevice, pWindow, SDL_GPU_SWAPCHAINCOMPOSITION_SDR, mode))
            {
                warn("Couldn't choose whether to wait for the screen");
            }
        }

        void copyToScreen(SDL_GPUCommandBuffer* pCommands, const Texture& picture, SDL_GPUTexture* pScreen, Uint32 width, Uint32 height)
        {
            CORE_ASSERT(pCommands != nullptr && pScreen != nullptr);
            CORE_ASSERT(width > 0 && height > 0);
            SDL_GPUBlitInfo blit{};
            blit.source = { picture.pTexture, 0, 0, 0, 0, (Uint32)picture.shape.width, (Uint32)picture.shape.height };
            blit.destination = { pScreen, 0, 0, 0, 0, width, height };
            blit.load_op = SDL_GPU_LOADOP_DONT_CARE;
            blit.flip_mode = SDL_FLIP_VERTICAL;
            blit.filter = SDL_GPU_FILTER_NEAREST;
            SDL_BlitGPUTexture(pCommands, &blit);
        }

        // For shaders that are told to read a texture that isn't there. White, as raylib's is, and the furthest depth.
        bool makeFallbacks()
        {
            Device& gpu = device();
            constexpr std::array<unsigned char, 4> WHITE = { 255, 255, 255, 255 };
            TextureShape shape{ 1, 1 };
            gpu.fallbacks[(std::size_t)TextureKind::PLAIN] = makeTexture(shape);
            updateTexture(gpu.fallbacks[(std::size_t)TextureKind::PLAIN], { 0, 0, 1, 1 }, WHITE.data());
            shape.isCube = true;
            gpu.fallbacks[(std::size_t)TextureKind::CUBE] = makeTexture(shape);
            for (int face = 0; face < 6; face++)
            {
                updateTexture(gpu.fallbacks[(std::size_t)TextureKind::CUBE], { 0, 0, 1, 1, 0, face }, WHITE.data());
            }
            const unsigned int depth = makeTexture({ 1, 1, Format::DEPTH });
            gpu.fallbacks[(std::size_t)TextureKind::COMPARED] = depth;
            Sampling sampling;
            sampling.comparesDepth = true;
            setSampling(depth, sampling);
            CORE_ASSERT(gpu.lastId >= gpu.fallbacks.size());
            return std::none_of(gpu.fallbacks.begin(), gpu.fallbacks.end(), [](unsigned int id) { return id == 0; });
        }

        void releaseChunk(const Chunk& chunk)
        {
            CORE_ASSERT(chunk.pTransfer != nullptr);
            SDL_ReleaseGPUTransferBuffer(device().pDevice, chunk.pTransfer);
            freeBuffer(chunk.buffer);
        }

        // Keeps what a finished batch used for the next ones
        void recycle(const std::vector<Chunk>& chunks)
        {
            Device& gpu = device();
            for (Chunk chunk : chunks)
            {
                CORE_ASSERT(chunk.pData == nullptr);
                std::vector<Chunk>& spares = chunk.buffer != 0 ? gpu.spareStreams : gpu.spareUploads;
                if (chunk.size > CHUNK_SIZE || spares.size() >= MOST_SPARES)
                {
                    releaseChunk(chunk);
                    continue;
                }
                chunk.used = 0;
                spares.push_back(chunk);
            }
        }

        void collectFinished(Wait wait)
        {
            Device& gpu = device();
            // Bounded: each round takes one off
            while (!gpu.submissions.empty())
            {
                Submission& oldest = gpu.submissions.front();
                if (wait == Wait::FOR_CARD && !SDL_WaitForGPUFences(gpu.pDevice, true, &oldest.pFence, 1))
                {
                    warn("Couldn't wait for the graphics card");
                }
                else if (wait == Wait::NO && !SDL_QueryGPUFence(gpu.pDevice, oldest.pFence))
                {
                    return;
                }
                SDL_ReleaseGPUFence(gpu.pDevice, oldest.pFence);
                recycle(oldest.chunks);
                gpu.submissions.pop_front();
            }
        }

        void unmap(std::vector<Chunk>& chunks, std::vector<Chunk>& sent)
        {
            Device& gpu = device();
            for (Chunk& chunk : chunks)
            {
                CORE_ASSERT(chunk.pData != nullptr);
                SDL_UnmapGPUTransferBuffer(gpu.pDevice, chunk.pTransfer);
                chunk.pData = nullptr;
                const Buffer* pBuffer = findBuffer(chunk.buffer);
                if (pBuffer != nullptr && chunk.used > 0)
                {
                    gpu.bufferCopies.push_back({ { chunk.pTransfer, 0 }, { pBuffer->pBuffer, 0, (Uint32)chunk.used } });
                }
                sent.push_back(chunk);
            }
            chunks.clear();
        }

        // Everything written for this batch, sent ahead of the draws that need it
        void sendCopies()
        {
            Device& gpu = device();
            if (gpu.bufferCopies.empty() && gpu.textureCopies.empty())
            {
                return;
            }
            SDL_GPUCommandBuffer* pCommands = SDL_AcquireGPUCommandBuffer(gpu.pDevice);
            SDL_GPUCopyPass* pPass = pCommands != nullptr ? SDL_BeginGPUCopyPass(pCommands) : nullptr;
            if (pPass == nullptr)
            {
                warn("Couldn't send data to the graphics card");
                return;
            }
            for (const BufferCopy& copy : gpu.bufferCopies)
            {
                SDL_UploadToGPUBuffer(pPass, &copy.from, &copy.to, false);
            }
            for (const TextureCopy& copy : gpu.textureCopies)
            {
                SDL_UploadToGPUTexture(pPass, &copy.from, &copy.to, false);
            }
            SDL_EndGPUCopyPass(pPass);
            if (!SDL_SubmitGPUCommandBuffer(pCommands))
            {
                warn("Couldn't send data to the graphics card");
            }
            gpu.bufferCopies.clear();
            gpu.textureCopies.clear();
        }

        // SDL waits for the card to be done with these
        void releaseOld()
        {
            Device& gpu = device();
            CORE_ASSERT(gpu.bufferCopies.empty());
            CORE_ASSERT(gpu.textureCopies.empty());
            for (SDL_GPUBuffer* pBuffer : gpu.oldBuffers)
            {
                SDL_ReleaseGPUBuffer(gpu.pDevice, pBuffer);
            }
            for (SDL_GPUTexture* pTexture : gpu.oldTextures)
            {
                SDL_ReleaseGPUTexture(gpu.pDevice, pTexture);
            }
            gpu.oldBuffers.clear();
            gpu.oldTextures.clear();
        }

        SDL_GPUDevice* makeDevice()
        {
            const SDL_PropertiesID properties = SDL_CreateProperties();
            SDL_SetBooleanProperty(properties, SDL_PROP_GPU_DEVICE_CREATE_SHADERS_SPIRV_BOOLEAN, true);
            SDL_SetBooleanProperty(properties, SDL_PROP_GPU_DEVICE_CREATE_SHADERS_DXIL_BOOLEAN, true);
            // Never used here, and phones without them would otherwise be turned away
            for (const char* pFeature : { SDL_PROP_GPU_DEVICE_CREATE_FEATURE_CLIP_DISTANCE_BOOLEAN,
                                          SDL_PROP_GPU_DEVICE_CREATE_FEATURE_DEPTH_CLAMPING_BOOLEAN,
                                          SDL_PROP_GPU_DEVICE_CREATE_FEATURE_INDIRECT_DRAW_FIRST_INSTANCE_BOOLEAN })
            {
                SDL_SetBooleanProperty(properties, pFeature, false);
            }
            // Checks every call, with the tools for it installed. Slow.
            const bool isChecking = SDL_getenv("TEMPLATE_GRAPHICS_CHECKS") != nullptr;
            SDL_SetBooleanProperty(properties, SDL_PROP_GPU_DEVICE_CREATE_DEBUGMODE_BOOLEAN, isChecking);
            // SDL warns about a missing debugging tool that only its own developers would want
            const SDL_LogPriority priority = SDL_GetLogPriority(SDL_LOG_CATEGORY_GPU);
            SDL_SetLogPriority(SDL_LOG_CATEGORY_GPU, isChecking ? priority : SDL_LOG_PRIORITY_ERROR);
            SDL_GPUDevice* pDevice = SDL_CreateGPUDeviceWithProperties(properties);
            SDL_SetLogPriority(SDL_LOG_CATEGORY_GPU, priority);
            SDL_DestroyProperties(properties);
            CORE_ASSERT(pDevice != nullptr);
            return pDevice;
        }
    }

    Device& device()
    {
        static Device instance;
        return instance;
    }

    unsigned int nextId()
    {
        return ++device().lastId;
    }

    bool open(SDL_Window* pWindow, int samples)
    {
        Device& gpu = device();
        if (!CORE_ASSERT(pWindow != nullptr && samples >= 1) || !CORE_ASSERT(gpu.pDevice == nullptr))
        {
            return false;
        }
        if (SDL_setenv_unsafe(BROKEN_LAYER, "1", 1) != 0)
        {
            warn("Couldn't turn off AMD's Vulkan layer");
        }
        gpu.pDevice = makeDevice();
        if (gpu.pDevice == nullptr || !SDL_ClaimWindowForGPUDevice(gpu.pDevice, pWindow))
        {
            warn("Couldn't start Direct3D 12 or Vulkan");
            SDL_DestroyGPUDevice(gpu.pDevice);
            gpu.pDevice = nullptr;
            return false;
        }
        if (!SDL_SetGPUAllowedFramesInFlight(gpu.pDevice, MOST_FRAMES_QUEUED))
        {
            warn("Couldn't queue more frames");
        }
        gpu.pWindow = pWindow;
        gpu.samples = samples;
        gpu.constantInputs.fill({ 0.0f, 0.0f, 0.0f, 1.0f });
        gpu.targets[WINDOW] = {};
        applySync(gpu.pWindow, gpu.sync);
        // Phones' chips draw much faster when they needn't keep or copy anything, and their screens have the window's format
        gpu.isWindowDrawnLate = core::IS_ANDROID && SDL_GetGPUSwapchainTextureFormat(gpu.pDevice, pWindow) == toSdl(Format::RGBA8);
        SDL_LogInfo(SDL_LOG_CATEGORY_GPU, "GRAPHICS: Drawing with SDL3 through %s", SDL_GetGPUDeviceDriver(gpu.pDevice));
        return makeFallbacks();
    }

    void close()
    {
        Device& gpu = device();
        if (gpu.pDevice == nullptr)
        {
            return;
        }
        submit(Wait::FOR_CARD);
        CORE_ASSERT(gpu.submissions.empty());
        for (const std::vector<Chunk>* pSpares : { &gpu.spareStreams, &gpu.spareUploads })
        {
            std::for_each(pSpares->begin(), pSpares->end(), releaseChunk);
        }
        freePipelines(0);
        for (const std::pair<Sampling, SDL_GPUSampler*>& sampler : gpu.samplers)
        {
            SDL_ReleaseGPUSampler(gpu.pDevice, sampler.second);
        }
        // Bounded: each round takes one off
        while (!gpu.shaders.empty())
        {
            freeShader(gpu.shaders.begin()->first);
        }
        // Bounded: as above
        while (!gpu.computeShaders.empty())
        {
            freeComputeShader(gpu.computeShaders.begin()->first);
        }
        // Bounded: as above
        while (!gpu.readers.empty())
        {
            freeBufferReader(gpu.readers.begin()->first);
        }
        for (const std::pair<const unsigned int, Texture>& texture : gpu.textures)
        {
            SDL_ReleaseGPUTexture(gpu.pDevice, texture.second.pTexture);
        }
        for (const std::pair<const unsigned int, Buffer>& buffer : gpu.buffers)
        {
            SDL_ReleaseGPUBuffer(gpu.pDevice, buffer.second.pBuffer);
        }
        SDL_ReleaseWindowFromGPUDevice(gpu.pDevice, gpu.pWindow);
        SDL_DestroyGPUDevice(gpu.pDevice);
        gpu = {};
    }

    bool isOpen()
    {
        return device().pDevice != nullptr;
    }

    void setScreenSync(ScreenSync sync)
    {
        Device& gpu = device();
        const bool hasChanged = gpu.sync != sync;
        gpu.sync = sync;
        if (hasChanged && gpu.pDevice != nullptr)
        {
            submit(Wait::NO);
            applySync(gpu.pWindow, sync);
        }
    }

    SDL_GPUCommandBuffer* commands()
    {
        Device& gpu = device();
        if (gpu.pCommands == nullptr && CORE_ASSERT(gpu.pDevice != nullptr))
        {
            gpu.pCommands = SDL_AcquireGPUCommandBuffer(gpu.pDevice);
            gpu.pushedShader = 0;
            if (gpu.pCommands == nullptr)
            {
                warn("The graphics card isn't taking commands");
            }
        }
        return gpu.pCommands;
    }

    void submit(Wait wait)
    {
        Device& gpu = device();
        endPass();
        Submission submission;
        unmap(gpu.streams, submission.chunks);
        unmap(gpu.uploads, submission.chunks);
        sendCopies();
        SDL_GPUCommandBuffer* pCommands = commands();
        if (pCommands == nullptr)
        {
            recycle(submission.chunks);
            return;
        }
        releaseOld();
        submission.pFence = SDL_SubmitGPUCommandBufferAndAcquireFence(pCommands);
        gpu.pCommands = nullptr;
        gpu.batch++;
        CORE_ASSERT(gpu.batch > 1);
        if (submission.pFence == nullptr)
        {
            warn("The graphics card didn't take the commands");
            recycle(submission.chunks);
            return;
        }
        gpu.submissions.push_back(std::move(submission));
        collectFinished(wait);
    }

    void present()
    {
        Device& gpu = device();
        SDL_GPUCommandBuffer* pCommands = commands();
        if (gpu.target != WINDOW || gpu.calls.empty())
        {
            endPass();
        }
        SDL_GPUTexture* pScreen = nullptr;
        Uint32 width = 0;
        Uint32 height = 0;
        if (pCommands != nullptr && !SDL_WaitAndAcquireGPUSwapchainTexture(pCommands, gpu.pWindow, &pScreen, &width, &height))
        {
            warn("Couldn't get the next frame from the screen");
        }
        // There's nothing to draw on while the window is minimized
        const bool isDrawn = pScreen != nullptr && drawToScreen(pScreen, (int)width, (int)height);
        const Texture* pPicture = isDrawn ? nullptr : findTexture(resolve(WINDOW));
        if (pScreen != nullptr && pPicture != nullptr)
        {
            copyToScreen(pCommands, *pPicture, pScreen, width, height);
        }
        submit(Wait::NO);
        gpu.isWindowChecked = false;
        gpu.isWindowResized = false;
    }

    bool openWindow(SDL_Window* pWindow)
    {
        const Device& gpu = device();
        CORE_ASSERT(pWindow != nullptr && pWindow != gpu.pWindow);
        if (!CORE_ASSERT(isOpen()) || !SDL_ClaimWindowForGPUDevice(gpu.pDevice, pWindow))
        {
            warn("The graphics card can't draw on another window");
            return false;
        }
        applySync(pWindow, ScreenSync::IGNORE);
        return true;
    }

    void closeWindow(SDL_Window* pWindow)
    {
        CORE_ASSERT(pWindow != nullptr);
        CORE_ASSERT(isOpen());
        submit(Wait::FOR_CARD);
        SDL_ReleaseWindowFromGPUDevice(device().pDevice, pWindow);
    }

    void showInWindow(SDL_Window* pWindow, unsigned int target)
    {
        CORE_ASSERT(pWindow != nullptr);
        CORE_ASSERT(target != WINDOW);
        const Texture* pPicture = findTexture(resolve(target));
        SDL_GPUCommandBuffer* pCommands = commands();
        SDL_GPUTexture* pScreen = nullptr;
        Uint32 width = 0;
        Uint32 height = 0;
        if (pCommands == nullptr || pPicture == nullptr || !SDL_WaitAndAcquireGPUSwapchainTexture(pCommands, pWindow, &pScreen, &width, &height))
        {
            return;
        }
        if (pScreen != nullptr)
        {
            copyToScreen(pCommands, *pPicture, pScreen, width, height);
        }
        submit(Wait::NO);
    }

    void finishWindows() // SDL sees to that
    {
    }

    Chunk* findRoom(std::vector<Chunk>& chunks, std::vector<Chunk>& spares, std::size_t size, std::size_t alignment)
    {
        Device& gpu = device();
        if (!CORE_ASSERT(size > 0 && alignment > 0))
        {
            return nullptr;
        }
        if (!chunks.empty())
        {
            Chunk& last = chunks.back();
            last.used = (last.used + alignment - 1) / alignment * alignment;
            if (last.used + size <= last.size)
            {
                return &last;
            }
        }
        Chunk chunk;
        if (size <= CHUNK_SIZE && !spares.empty())
        {
            chunk = spares.back();
            spares.pop_back();
        }
        else
        {
            chunk.size = std::max(size, CHUNK_SIZE);
            const SDL_GPUTransferBufferCreateInfo info{ SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD, (Uint32)chunk.size, 0 };
            chunk.pTransfer = SDL_CreateGPUTransferBuffer(gpu.pDevice, &info);
            chunk.buffer = &chunks == &gpu.streams ? makeBuffer(BufferUse::VERTICES, nullptr, chunk.size) : 0;
        }
        chunk.pData = chunk.pTransfer != nullptr ? (unsigned char*)SDL_MapGPUTransferBuffer(gpu.pDevice, chunk.pTransfer, false) : nullptr;
        if (chunk.pData == nullptr)
        {
            warn("Out of memory for the graphics card");
            return nullptr;
        }
        chunks.push_back(chunk);
        return &chunks.back();
    }
}
