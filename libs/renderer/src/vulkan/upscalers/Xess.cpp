#include "Upscalers.h"

#include <string>

#include <xess/xess_vk.h>

#include <SDL3/SDL_filesystem.h>
#include <SDL3/SDL_loadso.h>

#include <core/Assert.h>

namespace renderer
{
    namespace
    {
        // What's used of its library, which is only looked for here so that games still start without it
        struct XessFunctions
        {
            decltype(&xessGetVersion) pGetVersion = nullptr;
            decltype(&xessVKCreateContext) pCreate = nullptr;
            decltype(&xessDestroyContext) pDestroy = nullptr;
            decltype(&xessVKInit) pInit = nullptr;
            decltype(&xessVKExecute) pExecute = nullptr;
            decltype(&xessSetVelocityScale) pSetMotionScale = nullptr;

            template <typename Function>
            [[nodiscard]] static bool find(SDL_SharedObject* pLibrary, Function& pFunction, const char* pName)
            {
                CORE_ASSERT(pLibrary != nullptr && pName != nullptr);
                pFunction = reinterpret_cast<Function>(SDL_LoadFunction(pLibrary, pName));
                return pFunction != nullptr;
            }

            [[nodiscard]] bool findAll(SDL_SharedObject* pLibrary)
            {
                CORE_ASSERT(pLibrary != nullptr);
                CORE_ASSERT(pCreate == nullptr);
                return find(pLibrary, pGetVersion, "xessGetVersion") && find(pLibrary, pCreate, "xessVKCreateContext") &&
                       find(pLibrary, pDestroy, "xessDestroyContext") && find(pLibrary, pInit, "xessVKInit") &&
                       find(pLibrary, pExecute, "xessVKExecute") && find(pLibrary, pSetMotionScale, "xessSetVelocityScale");
            }
        };

        xess_vk_image_view_info describe(const Texture& texture)
        {
            const VkImageAspectFlags aspect = texture.shape.format == Format::DEPTH ? VK_IMAGE_ASPECT_DEPTH_BIT : VK_IMAGE_ASPECT_COLOR_BIT;
            CORE_ASSERT(texture.whole != VK_NULL_HANDLE);
            CORE_ASSERT(texture.shape.levels == 1);
            return { texture.whole, texture.image, { aspect, 0, 1, 0, 1 }, texture.format, (unsigned int)texture.shape.width, (unsigned int)texture.shape.height };
        }

        class XessView : public ViewUpscaler
        {
        public:
            explicit XessView(const XessFunctions& functions) : mXess(functions) {}
            XessView(const XessView&) = delete;
            XessView& operator=(const XessView&) = delete;

            ~XessView() override
            {
                if (mpContext != nullptr)
                {
                    (void)mXess.pDestroy(mpContext); // Nothing more can be done when it won't
                }
            }

            [[nodiscard]] bool make(const UpscalerShape& shape)
            {
                const Device& gpu = device();
                CORE_ASSERT(mpContext == nullptr);
                CORE_ASSERT(shape.width > 0 && shape.height > 0);
                if (mXess.pCreate(gpu.instance, gpu.card, gpu.device, &mpContext) < XESS_RESULT_SUCCESS)
                {
                    mpContext = nullptr;
                    return false;
                }
                xess_vk_init_params_t values{};
                values.outputResolution = { (std::uint32_t)shape.width, (std::uint32_t)shape.height };
                values.qualitySetting = XESS_QUALITY_SETTING_PERFORMANCE; // Which takes any size from a little less than half
                values.initFlags = shape.isUnbounded ? XESS_INIT_FLAG_ENABLE_AUTOEXPOSURE : XESS_INIT_FLAG_LDR_INPUT_COLOR;
                return mXess.pInit(mpContext, &values) >= XESS_RESULT_SUCCESS;
            }

            [[nodiscard]] bool run(VkCommandBuffer commands, const Pictures& pictures, const UpscalerInput& input) override
            {
                CORE_ASSERT(mpContext != nullptr);
                CORE_ASSERT(input.width > 0 && input.height > 0);
                xess_vk_execute_params_t values{};
                values.colorTexture = describe(pictures.color);
                values.velocityTexture = describe(pictures.motion);
                values.depthTexture = describe(pictures.depth);
                values.outputTexture = describe(pictures.output);
                values.jitterOffsetX = input.shiftX;
                values.jitterOffsetY = input.shiftY;
                values.exposureScale = 1.0f;
                values.resetHistory = input.isNew ? 1 : 0;
                values.inputWidth = (std::uint32_t)input.width;
                values.inputHeight = (std::uint32_t)input.height;
                return mXess.pSetMotionScale(mpContext, (float)input.width, (float)input.height) >= XESS_RESULT_SUCCESS &&
                       mXess.pExecute(mpContext, commands, &values) >= XESS_RESULT_SUCCESS;
            }

        private:
            const XessFunctions& mXess;
            xess_context_handle_t mpContext = nullptr;
        };

        class XessMaker : public UpscalerMaker
        {
        public:
            ~XessMaker() override
            {
                if (mpLibrary != nullptr)
                {
                    SDL_UnloadObject(mpLibrary);
                }
            }

            [[nodiscard]] bool start() override
            {
                const Device& gpu = device();
                const char* pFolder = SDL_GetBasePath();
                CORE_ASSERT(gpu.device != VK_NULL_HANDLE);
                CORE_ASSERT(mpLibrary == nullptr);
                mpLibrary = pFolder != nullptr ? SDL_LoadObject((std::string(pFolder) + "libxess.dll").c_str()) : nullptr;
                if (mpLibrary == nullptr || !mXess.findAll(mpLibrary))
                {
                    return false;
                }
                xess_context_handle_t pContext = nullptr;
                if (mXess.pCreate(gpu.instance, gpu.card, gpu.device, &pContext) < XESS_RESULT_SUCCESS)
                {
                    return false;
                }
                (void)mXess.pDestroy(pContext); // Only made to see whether the card will do
                xess_version_t version{};
                if (mXess.pGetVersion(&version) >= XESS_RESULT_SUCCESS)
                {
                    mName = "XeSS " + std::to_string(version.major) + "." + std::to_string(version.minor);
                }
                return true;
            }

            [[nodiscard]] std::unique_ptr<ViewUpscaler> make(const UpscalerShape& shape) override
            {
                std::unique_ptr<XessView> pView = std::make_unique<XessView>(mXess);
                CORE_ASSERT(mpLibrary != nullptr);
                return pView->make(shape) ? std::move(pView) : nullptr;
            }

            void stop() override { CORE_ASSERT(mpLibrary != nullptr); }
            [[nodiscard]] const char* getName() const override { return mName.c_str(); }

        private:
            SDL_SharedObject* mpLibrary = nullptr;
            XessFunctions mXess;
            std::string mName = "XeSS";
        };
    }

    std::unique_ptr<UpscalerMaker> makeXess()
    {
        return std::make_unique<XessMaker>();
    }
}
