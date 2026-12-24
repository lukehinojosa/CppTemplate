#include "Upscalers.h"

#include <array>
#include <atomic>
#include <mutex>
#include <thread>
#include <unordered_map>
#include <utility>

#include <SDL3/SDL_log.h>

#include <core/Assert.h>

namespace renderer
{
    namespace
    {
        // Whatever isn't among the card's is left out
        constexpr std::array<const char*, 12> EXTENSIONS = { "VK_NVX_binary_import",
                                                             "VK_NVX_image_view_handle",
                                                             VK_KHR_PUSH_DESCRIPTOR_EXTENSION_NAME,
                                                             VK_KHR_BUFFER_DEVICE_ADDRESS_EXTENSION_NAME,
                                                             VK_EXT_MUTABLE_DESCRIPTOR_TYPE_EXTENSION_NAME,
                                                             VK_EXT_SUBGROUP_SIZE_CONTROL_EXTENSION_NAME,
                                                             VK_KHR_SHADER_FLOAT16_INT8_EXTENSION_NAME,
                                                             VK_KHR_SYNCHRONIZATION_2_EXTENSION_NAME,
                                                             VK_EXT_DESCRIPTOR_INDEXING_EXTENSION_NAME,
                                                             VK_KHR_COOPERATIVE_MATRIX_EXTENSION_NAME,
                                                             VK_AMD_BUFFER_MARKER_EXTENSION_NAME,
                                                             VK_KHR_SHADER_INTEGER_DOT_PRODUCT_EXTENSION_NAME };

        constexpr std::uint32_t INTEL = 0x8086;

        // Something done in the background, and whether that worked out
        class Job
        {
        public:
            ~Job() { finish(); }

            template <typename Work>
            void run(Work work)
            {
                finish();
                mState = UpscalerState::STARTING;
                mThread = std::thread([this, work] { mState = work() ? UpscalerState::READY : UpscalerState::NONE; });
            }

            void finish()
            {
                if (mThread.joinable())
                {
                    mThread.join();
                }
                CORE_ASSERT(!mThread.joinable());
                CORE_ASSERT(mState != UpscalerState::STARTING);
            }

            [[nodiscard]] UpscalerState getState() const { return mState; }

        private:
            std::thread mThread;
            std::atomic<UpscalerState> mState = UpscalerState::NONE;
        };

        struct MadeView
        {
            UpscalerKind kind = UpscalerKind::DLSS;
            UpscalerShape shape;
            std::unique_ptr<ViewUpscaler> pUpscaler; // Only looked at once the job is done
            bool hasFailed = false;
            Job job;
        };

        struct Maker
        {
            std::unique_ptr<UpscalerMaker> pMaker;
            bool isAsked = false;
            std::mutex makingOne; // Two at a time are more than they're all built for
            Job job;
        };

        struct Known
        {
            std::array<Maker, UPSCALER_KINDS> makers;
            std::unordered_map<unsigned int, std::unique_ptr<MadeView>> views;
        };

        Known& known()
        {
            static Known instance;
            return instance;
        }

        Maker& getMaker(UpscalerKind kind)
        {
            CORE_ASSERT((std::size_t)kind < UPSCALER_KINDS);
            return known().makers[(std::size_t)kind];
        }

        // Its shaders aren't the kind that draw, so what comes before and after has to wait for them by name
        void waitAround(VkCommandBuffer commands, bool isBefore)
        {
            constexpr VkPipelineStageFlags DRAWN = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT | VK_PIPELINE_STAGE_LATE_FRAGMENT_TESTS_BIT |
                                                   VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT | VK_PIPELINE_STAGE_TRANSFER_BIT;
            constexpr VkPipelineStageFlags WORKED = VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT | VK_PIPELINE_STAGE_TRANSFER_BIT;
            constexpr VkAccessFlags WRITTEN = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT | VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT | VK_ACCESS_TRANSFER_WRITE_BIT;
            constexpr VkAccessFlags USED = VK_ACCESS_SHADER_READ_BIT | VK_ACCESS_SHADER_WRITE_BIT;
            const VkMemoryBarrier barrier{ VK_STRUCTURE_TYPE_MEMORY_BARRIER, nullptr, isBefore ? WRITTEN : USED, USED | VK_ACCESS_TRANSFER_READ_BIT };
            CORE_ASSERT(commands != VK_NULL_HANDLE);
            device().vk.cmdPipelineBarrier(commands, isBefore ? DRAWN : WORKED, isBefore ? WORKED : DRAWN, 0, 1, &barrier, 0, nullptr, 0, nullptr);
        }

        void moveOutput(VkCommandBuffer commands, const Texture& output, bool isBefore)
        {
            VkImageMemoryBarrier barrier{};
            barrier.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER;
            barrier.srcAccessMask = isBefore ? VK_ACCESS_SHADER_READ_BIT : VK_ACCESS_SHADER_WRITE_BIT;
            barrier.dstAccessMask = isBefore ? VK_ACCESS_SHADER_WRITE_BIT : VK_ACCESS_SHADER_READ_BIT;
            barrier.oldLayout = isBefore ? output.rest : VK_IMAGE_LAYOUT_GENERAL;
            barrier.newLayout = isBefore ? VK_IMAGE_LAYOUT_GENERAL : output.rest;
            barrier.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
            barrier.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
            barrier.image = output.image;
            barrier.subresourceRange = { VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1 };
            constexpr VkPipelineStageFlags READ = VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT | VK_PIPELINE_STAGE_TRANSFER_BIT;
            constexpr VkPipelineStageFlags WRITTEN = VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT | VK_PIPELINE_STAGE_TRANSFER_BIT;
            CORE_ASSERT(output.rest == VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
            CORE_ASSERT(output.shape.isWritten);
            device().vk.cmdPipelineBarrier(commands, isBefore ? READ : WRITTEN, isBefore ? WRITTEN : READ, 0, 0, nullptr, 0, nullptr, 1, &barrier);
        }
    }

    std::span<const char* const> getUpscalerExtensions()
    {
        return EXTENSIONS;
    }

    UpscalerState startUpscaler(UpscalerKind kind)
    {
        Maker& maker = getMaker(kind);
        if (!isOpen())
        {
            return UpscalerState::NONE;
        }
        if (!maker.isAsked)
        {
            maker.isAsked = true;
            maker.pMaker = kind == UpscalerKind::DLSS ? makeDlss() : kind == UpscalerKind::XESS ? makeXess() : makeFsr();
            UpscalerMaker* pMaker = maker.pMaker.get();
            maker.job.run([pMaker] { return pMaker->start(); });
        }
        CORE_ASSERT(maker.pMaker != nullptr);
        return maker.job.getState();
    }

    const char* getName(UpscalerKind kind)
    {
        const Maker& maker = getMaker(kind);
        CORE_ASSERT(maker.isAsked || maker.pMaker == nullptr);
        return maker.job.getState() == UpscalerState::READY ? maker.pMaker->getName() : "";
    }

    bool maySuit(UpscalerKind kind)
    {
        const Device& gpu = device();
        CORE_ASSERT(isOpen());
        CORE_ASSERT((std::size_t)kind < UPSCALER_KINDS);
        // NVIDIA's cards that it's for are those that can follow rays
        return kind != UpscalerKind::DLSS || (gpu.properties.vendorID == NVIDIA && gpu.hasRays);
    }

    bool canCleanRays(UpscalerKind kind)
    {
        const Maker& maker = getMaker(kind);
        CORE_ASSERT(isOpen());
        CORE_ASSERT(maker.isAsked || maker.pMaker == nullptr);
        return maker.job.getState() == UpscalerState::READY && maker.pMaker->canCleanRays();
    }

    UpscalerKind findOwnUpscaler()
    {
        const std::uint32_t maker = device().properties.vendorID;
        CORE_ASSERT(isOpen());
        return maker == NVIDIA ? UpscalerKind::DLSS : maker == INTEL ? UpscalerKind::XESS : UpscalerKind::FSR;
    }

    unsigned int makeUpscaler(UpscalerKind kind, const UpscalerShape& shape)
    {
        const bool isWhole = !shape.cleansRays || (shape.drawnWidth > 0 && shape.drawnHeight > 0 && canCleanRays(kind));
        if (!CORE_ASSERT(shape.width > 0 && shape.height > 0) || !CORE_ASSERT(isWhole) || startUpscaler(kind) != UpscalerState::READY)
        {
            return 0;
        }
        std::unique_ptr<MadeView> pView = std::make_unique<MadeView>();
        MadeView* pMade = pView.get();
        Maker* pMaker = &getMaker(kind);
        pMade->kind = kind;
        pMade->shape = shape;
        pMade->job.run([pMade, pMaker]
        {
            const std::lock_guard<std::mutex> lock(pMaker->makingOne);
            pMade->pUpscaler = pMaker->pMaker->make(pMade->shape);
            return pMade->pUpscaler != nullptr;
        });
        const unsigned int id = nextId();
        known().views[id] = std::move(pView);
        CORE_ASSERT(id != 0);
        return id;
    }

    void freeUpscaler(unsigned int upscaler)
    {
        const auto it = known().views.find(upscaler);
        if (it == known().views.end())
        {
            return;
        }
        CORE_ASSERT(isOpen());
        CORE_ASSERT(it->second != nullptr);
        submit(Wait::FOR_CARD);
        it->second->job.finish();
        known().views.erase(it);
    }

    UpscalerState getState(unsigned int upscaler)
    {
        const auto it = known().views.find(upscaler);
        CORE_ASSERT(upscaler == 0 || it != known().views.end());
        return it == known().views.end() || it->second->hasFailed ? UpscalerState::NONE : it->second->job.getState();
    }

    bool upscale(unsigned int upscaler, const UpscalerInput& input)
    {
        if (!CORE_ASSERT(getState(upscaler) == UpscalerState::READY))
        {
            return false;
        }
        endPass();
        MadeView& view = *known().views[upscaler];
        const RayPictures& rays = input.rays;
        const std::array<unsigned int, 8> ids = { input.color, input.depth, input.motion, input.output, rays.diffuse, rays.mirror, rays.normals, rays.reflected };
        std::array<Texture*, 8> pictures{};
        for (std::size_t i = 0; i < (view.shape.cleansRays ? ids.size() : 4); i++)
        {
            pictures[i] = findTexture(ids[i]);
            if (!CORE_ASSERT(pictures[i] != nullptr) || !CORE_ASSERT(pictures[i]->shape.samples == 1))
            {
                return false;
            }
            pictures[i]->lastUse = device().batch;
        }
        VkCommandBuffer commands = draws();
        if (commands == VK_NULL_HANDLE || !CORE_ASSERT(input.width > 0 && input.width <= view.shape.width && input.height > 0 && input.height <= view.shape.height))
        {
            return false;
        }
        Texture& output = *pictures[3];
        waitAround(commands, true);
        moveOutput(commands, output, true);
        const bool isDone = view.pUpscaler->run(commands, { *pictures[0], *pictures[1], *pictures[2], output, pictures[4], pictures[5], pictures[6], pictures[7] }, input);
        moveOutput(commands, output, false);
        waitAround(commands, false);
        output.isBlank = !isDone && output.isBlank;
        output.lastDrawn = device().batch;
        if (!isDone)
        {
            SDL_LogWarn(SDL_LOG_CATEGORY_GPU, "GRAPHICS: %s couldn't make a picture larger", getName(view.kind));
            view.hasFailed = true;
        }
        return isDone;
    }

    void stopUpscalers()
    {
        CORE_ASSERT(isOpen());
        known().views.clear();
        for (Maker& maker : known().makers)
        {
            maker.job.finish();
            if (maker.job.getState() == UpscalerState::READY)
            {
                maker.pMaker->stop();
            }
            maker.pMaker = nullptr;
            maker.isAsked = false;
        }
        CORE_ASSERT(known().views.empty());
    }
}
