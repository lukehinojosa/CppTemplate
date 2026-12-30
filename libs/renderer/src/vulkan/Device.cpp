#include "Device.h"

#include <algorithm>

#include <core/Assert.h>

#include "upscalers/Upscalers.h"

namespace renderer
{
    namespace
    {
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
            updateTexture(depth, { 0, 0, 1, 1 }, &FURTHEST);
            gpu.fallbacks[(std::size_t)TextureKind::COMPARED] = depth;
            Sampling sampling;
            sampling.comparesDepth = true;
            setSampling(depth, sampling);
            CORE_ASSERT(gpu.lastId >= gpu.fallbacks.size());
            return std::none_of(gpu.fallbacks.begin(), gpu.fallbacks.end(), [](unsigned int id) { return id == 0; });
        }

        void freeEverything()
        {
            Device& gpu = device();
            CORE_ASSERT(gpu.device != VK_NULL_HANDLE);
            // Bounded: each round of these takes one off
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
                freeReader(gpu.readers.begin()->first);
            }
            // Bounded: as above
            while (!gpu.videos.empty())
            {
                freeVideo(gpu.videos.begin()->first);
            }
            // Bounded: as above
            while (!gpu.timers.empty())
            {
                freeTimer(gpu.timers.begin()->first);
            }
            for (const std::pair<const unsigned int, Texture>& texture : gpu.textures)
            {
                release(texture.second);
            }
            freePipelines(0);
            freeRays();
            freeBatches();
            for (const std::pair<const unsigned int, Buffer>& buffer : gpu.buffers)
            {
                gpu.vk.destroyBuffer(gpu.device, buffer.second.buffer, nullptr);
            }
            for (const std::pair<Sampling, VkSampler>& sampler : gpu.samplers)
            {
                gpu.vk.destroySampler(gpu.device, sampler.second, nullptr);
            }
            for (const Pass& pass : gpu.passes)
            {
                gpu.vk.destroyRenderPass(gpu.device, pass.pass, nullptr);
            }
            for (VkDescriptorSetLayout layout : gpu.setLayouts)
            {
                gpu.vk.destroyDescriptorSetLayout(gpu.device, layout, nullptr);
            }
            gpu.vk.destroyPipelineLayout(gpu.device, gpu.pipelineLayout, nullptr);
            gpu.vk.destroyPipelineCache(gpu.device, gpu.pipelineCache, nullptr);
            freeAllMemory();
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
        if (!CORE_ASSERT(pWindow != nullptr && samples >= 1) || !CORE_ASSERT(gpu.device == VK_NULL_HANDLE))
        {
            return false;
        }
        gpu.pWindow = pWindow;
        gpu.samples = samples;
        gpu.constantInputs.fill({ 0.0f, 0.0f, 0.0f, 1.0f });
        gpu.targets[WINDOW] = {};
        if (!startVulkan())
        {
            stopVulkan();
            return false;
        }
        return makeLayouts() && makeFallbacks();
    }

    void close()
    {
        Device& gpu = device();
        if (gpu.device == VK_NULL_HANDLE)
        {
            return;
        }
        submit(Wait::FOR_CARD);
        (void)worked(gpu.vk.deviceWaitIdle(gpu.device), "Couldn't wait for the graphics card"); // It's let go of either way
        stopUpscalers();
        // Bounded: each round takes one off
        while (!gpu.otherScreens.empty())
        {
            closeWindow(gpu.otherScreens.begin()->first);
        }
        closeScreen(gpu.screen);
        freeEverything();
        stopVulkan();
        CORE_ASSERT(!isOpen());
    }

    bool isOpen()
    {
        return device().device != VK_NULL_HANDLE;
    }
}
