#include "Upscalers.h"

#include <string>

#include <vk/ffx_api_vk.h>
#include <ffx_upscale.h>

#include <SDL3/SDL_filesystem.h>
#include <SDL3/SDL_loadso.h>

#include <core/Assert.h>

namespace renderer
{
    namespace
    {
        // What's used of its library, which is only looked for here so that games still start without it
        struct FsrFunctions
        {
            PfnFfxCreateContext pCreate = nullptr;
            PfnFfxDestroyContext pDestroy = nullptr;
            PfnFfxQuery pQuery = nullptr;
            PfnFfxDispatch pDispatch = nullptr;
        };

        VkDeviceContext describeDevice()
        {
            const Device& gpu = device();
            CORE_ASSERT(gpu.device != VK_NULL_HANDLE);
            return { gpu.device, gpu.card, gpu.vk.getDeviceProcAddr };
        }

        FfxApiResource describe(const Texture& texture, FfxApiResourceState state)
        {
            FfxApiResource resource{};
            CORE_ASSERT(texture.image != VK_NULL_HANDLE);
            CORE_ASSERT(texture.shape.levels == 1);
            resource.resource = (void*)texture.image;
            resource.state = state;
            resource.description.type = FFX_API_RESOURCE_TYPE_TEXTURE2D;
            resource.description.format = ffxApiGetSurfaceFormatVK(texture.format);
            resource.description.width = (std::uint32_t)texture.shape.width;
            resource.description.height = (std::uint32_t)texture.shape.height;
            resource.description.depth = 1;
            resource.description.mipCount = 1;
            resource.description.flags = FFX_API_RESOURCE_FLAGS_NONE;
            const std::uint32_t depth = texture.shape.format == Format::DEPTH ? FFX_API_RESOURCE_USAGE_DEPTHTARGET : 0;
            const std::uint32_t written = texture.shape.isWritten ? FFX_API_RESOURCE_USAGE_UAV : 0;
            resource.description.usage = FFX_API_RESOURCE_USAGE_READ_ONLY | depth | written;
            return resource;
        }

        class FsrView : public ViewUpscaler
        {
        public:
            explicit FsrView(const FsrFunctions& functions) : mFsr(functions) {}
            FsrView(const FsrView&) = delete;
            FsrView& operator=(const FsrView&) = delete;

            ~FsrView() override
            {
                if (mpContext != nullptr)
                {
                    (void)mFsr.pDestroy(&mpContext, nullptr); // Nothing more can be done when it won't
                }
            }

            [[nodiscard]] bool make(const UpscalerShape& shape)
            {
                CORE_ASSERT(mpContext == nullptr);
                CORE_ASSERT(shape.width > 0 && shape.height > 0);
                ffxCreateBackendVKDesc card{};
                card.header.type = FFX_API_CREATE_CONTEXT_DESC_TYPE_BACKEND_VK;
                card.deviceContext = describeDevice();
                ffxCreateContextDescUpscaleVersion version{};
                version.header.type = FFX_API_CREATE_CONTEXT_DESC_TYPE_UPSCALE_VERSION;
                version.header.pNext = &card.header;
                version.version = FFX_UPSCALER_VERSION;
                ffxCreateContextDescUpscale values{};
                values.header.type = FFX_API_CREATE_CONTEXT_DESC_TYPE_UPSCALE;
                values.header.pNext = &version.header;
                values.flags = FFX_UPSCALE_ENABLE_DYNAMIC_RESOLUTION;
                values.flags |= shape.isUnbounded ? FFX_UPSCALE_ENABLE_HIGH_DYNAMIC_RANGE | FFX_UPSCALE_ENABLE_AUTO_EXPOSURE : FFX_UPSCALE_ENABLE_NON_LINEAR_COLORSPACE;
                values.maxUpscaleSize = { (std::uint32_t)shape.width, (std::uint32_t)shape.height };
                values.maxRenderSize = values.maxUpscaleSize;
                mIsUnbounded = shape.isUnbounded;
                return mFsr.pCreate(&mpContext, &values.header, nullptr) == FFX_API_RETURN_OK;
            }

            [[nodiscard]] bool run(VkCommandBuffer commands, const Pictures& pictures, const UpscalerInput& input) override
            {
                CORE_ASSERT(mpContext != nullptr);
                CORE_ASSERT(input.farthest > input.nearest && input.nearest > 0.0f);
                ffxDispatchDescUpscale values{};
                values.header.type = FFX_API_DISPATCH_DESC_TYPE_UPSCALE;
                values.commandList = commands;
                values.color = describe(pictures.color, FFX_API_RESOURCE_STATE_COMPUTE_READ);
                values.depth = describe(pictures.depth, FFX_API_RESOURCE_STATE_COMPUTE_READ);
                values.motionVectors = describe(pictures.motion, FFX_API_RESOURCE_STATE_COMPUTE_READ);
                values.output = describe(pictures.output, FFX_API_RESOURCE_STATE_UNORDERED_ACCESS);
                values.jitterOffset = { input.shiftX, input.shiftY };
                values.motionVectorScale = { (float)input.width, (float)input.height };
                values.renderSize = { (std::uint32_t)input.width, (std::uint32_t)input.height };
                values.upscaleSize = { (std::uint32_t)pictures.output.shape.width, (std::uint32_t)pictures.output.shape.height };
                values.frameTimeDelta = input.seconds * 1000.0f;
                values.preExposure = 1.0f;
                values.reset = input.isNew;
                values.cameraNear = input.nearest;
                values.cameraFar = input.farthest;
                values.cameraFovAngleVertical = input.angle;
                values.viewSpaceToMetersFactor = 1.0f;
                values.flags = mIsUnbounded ? 0 : FFX_UPSCALE_FLAG_NON_LINEAR_COLOR_SRGB;
                return mFsr.pDispatch(&mpContext, &values.header) == FFX_API_RETURN_OK;
            }

        private:
            const FsrFunctions& mFsr;
            ffxContext mpContext = nullptr;
            bool mIsUnbounded = false;
        };

        class FsrMaker : public UpscalerMaker
        {
        public:
            ~FsrMaker() override
            {
                if (mpLibrary != nullptr)
                {
                    SDL_UnloadObject(mpLibrary);
                }
            }

            [[nodiscard]] bool start() override
            {
                const char* pFolder = SDL_GetBasePath();
                CORE_ASSERT(mpLibrary == nullptr);
                mpLibrary = pFolder != nullptr ? SDL_LoadObject((std::string(pFolder) + "amd_fidelityfx_loader_vk.dll").c_str()) : nullptr;
                if (mpLibrary == nullptr)
                {
                    return false;
                }
                mFsr.pCreate = reinterpret_cast<PfnFfxCreateContext>(SDL_LoadFunction(mpLibrary, "ffxCreateContext"));
                mFsr.pDestroy = reinterpret_cast<PfnFfxDestroyContext>(SDL_LoadFunction(mpLibrary, "ffxDestroyContext"));
                mFsr.pQuery = reinterpret_cast<PfnFfxQuery>(SDL_LoadFunction(mpLibrary, "ffxQuery"));
                mFsr.pDispatch = reinterpret_cast<PfnFfxDispatch>(SDL_LoadFunction(mpLibrary, "ffxDispatch"));
                if (mFsr.pCreate == nullptr || mFsr.pDestroy == nullptr || mFsr.pQuery == nullptr || mFsr.pDispatch == nullptr)
                {
                    return false;
                }
                return findVersion();
            }

            [[nodiscard]] std::unique_ptr<ViewUpscaler> make(const UpscalerShape& shape) override
            {
                std::unique_ptr<FsrView> pView = std::make_unique<FsrView>(mFsr);
                CORE_ASSERT(mpLibrary != nullptr);
                return pView->make(shape) ? std::move(pView) : nullptr;
            }

            void stop() override { CORE_ASSERT(mpLibrary != nullptr); }
            [[nodiscard]] const char* getName() const override { return mName.c_str(); }

        private:
            // The newest that this card can do, which is what it goes for by itself
            [[nodiscard]] bool findVersion()
            {
                VkDeviceContext card = describeDevice();
                std::uint64_t count = 1;
                std::uint64_t id = 0;
                const char* pName = nullptr;
                ffxQueryDescGetVersions query{};
                query.header.type = FFX_API_QUERY_DESC_TYPE_GET_VERSIONS;
                query.createDescType = FFX_API_CREATE_CONTEXT_DESC_TYPE_UPSCALE;
                query.device = &card;
                query.outputCount = &count;
                query.versionIds = &id;
                query.versionNames = &pName;
                CORE_ASSERT(mFsr.pQuery != nullptr);
                if (mFsr.pQuery(nullptr, &query.header) != FFX_API_RETURN_OK || count == 0)
                {
                    return false;
                }
                CORE_ASSERT(pName != nullptr);
                mName = pName != nullptr ? "FSR " + std::string(pName) : "FSR";
                return true;
            }

            SDL_SharedObject* mpLibrary = nullptr;
            FsrFunctions mFsr;
            std::string mName = "FSR";
        };
    }

    std::unique_ptr<UpscalerMaker> makeFsr()
    {
        return std::make_unique<FsrMaker>();
    }
}
