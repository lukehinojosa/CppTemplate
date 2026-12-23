#include "Upscalers.h"

#include <string>

#include <nvsdk_ngx_vk.h>
#include <nvsdk_ngx_helpers.h>
#include <nvsdk_ngx_helpers_vk.h>

#include <SDL3/SDL_filesystem.h>
#include <SDL3/SDL_stdinc.h>

#include <core/Assert.h>

namespace renderer
{
    namespace
    {
        // NVIDIA asks each engine to make one up
        constexpr const char* PROJECT = "6c8f3b0e-9a41-4a7d-8f5e-2b1d7c90e3a4";

        NVSDK_NGX_Resource_VK describe(const Texture& texture, bool isWritten)
        {
            const bool isDepth = texture.shape.format == Format::DEPTH;
            const VkImageSubresourceRange range{ (VkImageAspectFlags)(isDepth ? VK_IMAGE_ASPECT_DEPTH_BIT : VK_IMAGE_ASPECT_COLOR_BIT), 0, 1, 0, 1 };
            CORE_ASSERT(texture.whole != VK_NULL_HANDLE);
            CORE_ASSERT(texture.shape.levels == 1);
            return NVSDK_NGX_Create_ImageView_Resource_VK(texture.whole, texture.image, range, texture.format, (unsigned int)texture.shape.width,
                                                          (unsigned int)texture.shape.height, isWritten);
        }

        class DlssView : public ViewUpscaler
        {
        public:
            explicit DlssView(const UpscalerShape& shape) : mShape(shape) {}
            DlssView(const DlssView&) = delete;
            DlssView& operator=(const DlssView&) = delete;

            ~DlssView() override
            {
                if (mpFeature != nullptr)
                {
                    (void)NVSDK_NGX_VULKAN_ReleaseFeature(mpFeature); // Nothing more can be done when it won't
                }
                if (mpValues != nullptr)
                {
                    (void)NVSDK_NGX_VULKAN_DestroyParameters(mpValues);
                }
            }

            [[nodiscard]] bool run(VkCommandBuffer commands, const Pictures& pictures, const UpscalerInput& input) override
            {
                if (mpFeature == nullptr && !make(commands))
                {
                    return false;
                }
                NVSDK_NGX_Resource_VK color = describe(pictures.color, false);
                NVSDK_NGX_Resource_VK depth = describe(pictures.depth, false);
                NVSDK_NGX_Resource_VK motion = describe(pictures.motion, false);
                NVSDK_NGX_Resource_VK output = describe(pictures.output, true);
                NVSDK_NGX_VK_DLSS_Eval_Params values{};
                values.Feature.pInColor = &color;
                values.Feature.pInOutput = &output;
                values.pInDepth = &depth;
                values.pInMotionVectors = &motion;
                values.InJitterOffsetX = input.shiftX;
                values.InJitterOffsetY = input.shiftY;
                values.InRenderSubrectDimensions = { (unsigned int)input.width, (unsigned int)input.height };
                values.InMVScaleX = (float)input.width;
                values.InMVScaleY = (float)input.height;
                values.InReset = input.isNew ? 1 : 0;
                values.InFrameTimeDeltaInMsec = input.seconds * 1000.0f;
                CORE_ASSERT(mpValues != nullptr);
                CORE_ASSERT(input.width > 0 && input.height > 0);
                return NVSDK_NGX_SUCCEED(NGX_VULKAN_EVALUATE_DLSS_EXT(commands, mpFeature, mpValues, &values));
            }

        private:
            [[nodiscard]] bool make(VkCommandBuffer commands)
            {
                CORE_ASSERT(mpFeature == nullptr);
                CORE_ASSERT(mShape.width > 0 && mShape.height > 0);
                if (mpValues == nullptr && NVSDK_NGX_FAILED(NVSDK_NGX_VULKAN_GetCapabilityParameters(&mpValues)))
                {
                    return false;
                }
                if (device().hasSmallNumbers)
                {
                    // Keeps thin things sharper as the camera moves past them, but takes several times as long on cards without those
                    NVSDK_NGX_Parameter_SetUI(mpValues, NVSDK_NGX_Parameter_DLSS_Hint_Render_Preset_Quality, NVSDK_NGX_DLSS_Hint_Render_Preset_M);
                }
                NVSDK_NGX_DLSS_Create_Params values{};
                values.Feature.InWidth = (unsigned int)mShape.width; // The most it will be given
                values.Feature.InHeight = (unsigned int)mShape.height;
                values.Feature.InTargetWidth = (unsigned int)mShape.width;
                values.Feature.InTargetHeight = (unsigned int)mShape.height;
                values.Feature.InPerfQualityValue = NVSDK_NGX_PerfQuality_Value_MaxQuality; // Which takes any size from half
                values.InFeatureCreateFlags = NVSDK_NGX_DLSS_Feature_Flags_MVLowRes;
                if (mShape.isUnbounded)
                {
                    values.InFeatureCreateFlags |= NVSDK_NGX_DLSS_Feature_Flags_IsHDR | NVSDK_NGX_DLSS_Feature_Flags_AutoExposure;
                }
                return NVSDK_NGX_SUCCEED(NGX_VULKAN_CREATE_DLSS_EXT1(device().device, commands, 1, 1, &mpFeature, mpValues, &values));
            }

            UpscalerShape mShape;
            NVSDK_NGX_Handle* mpFeature = nullptr;
            NVSDK_NGX_Parameter* mpValues = nullptr;
        };

        void ignoreLog(const char* /*pMessage*/, NVSDK_NGX_Logging_Level /*level*/, NVSDK_NGX_Feature /*source*/)
        {
        }

        std::wstring widen(const char* pText)
        {
            std::wstring wide;
            CORE_ASSERT(pText != nullptr);
            // Bounded: each round reads a letter, up to the end of the text
            for (Uint32 letter = SDL_StepUTF8(&pText, nullptr); letter != 0; letter = SDL_StepUTF8(&pText, nullptr))
            {
                if (letter > 0xffff)
                {
                    wide.push_back((wchar_t)(0xd800 + ((letter - 0x10000) >> 10)));
                    wide.push_back((wchar_t)(0xdc00 + ((letter - 0x10000) & 0x3ff)));
                    continue;
                }
                wide.push_back((wchar_t)letter);
            }
            CORE_ASSERT(wide.empty() || wide.back() != L'\0');
            return wide;
        }

        class DlssMaker : public UpscalerMaker
        {
        public:
            [[nodiscard]] bool start() override
            {
                const Device& gpu = device();
                const char* pFolder = SDL_GetBasePath();
                CORE_ASSERT(gpu.device != VK_NULL_HANDLE);
                CORE_ASSERT(!mHasStarted);
                if (gpu.properties.vendorID != NVIDIA || pFolder == nullptr)
                {
                    return false;
                }
                const std::wstring folder = widen(pFolder);
                const wchar_t* pWide = folder.c_str();
                NVSDK_NGX_FeatureCommonInfo info{};
                info.PathListInfo.Path = &pWide;
                info.PathListInfo.Length = 1;
                info.LoggingInfo.MinimumLoggingLevel = NVSDK_NGX_LOGGING_LEVEL_OFF;
                info.LoggingInfo.DisableOtherLoggingSinks = true;
                info.LoggingInfo.LoggingCallback = &ignoreLog; // It won't start without one to go with that
                const NVSDK_NGX_Result result =
                    NVSDK_NGX_VULKAN_Init_with_ProjectID(PROJECT, NVSDK_NGX_ENGINE_TYPE_CUSTOM, "1.0", pWide, gpu.instance, gpu.card, gpu.device,
                                                         gpu.vk.getInstanceProcAddr, gpu.vk.getDeviceProcAddr, &info);
                mHasStarted = NVSDK_NGX_SUCCEED(result);
                return mHasStarted && isPossible();
            }

            [[nodiscard]] std::unique_ptr<ViewUpscaler> make(const UpscalerShape& shape) override
            {
                CORE_ASSERT(mHasStarted);
                return std::make_unique<DlssView>(shape); // The rest needs a frame's commands
            }

            void stop() override
            {
                CORE_ASSERT(mHasStarted);
                (void)NVSDK_NGX_VULKAN_Shutdown1(device().device); // The card is let go of either way
                mHasStarted = false;
            }

            [[nodiscard]] const char* getName() const override { return "DLSS"; }

        private:
            [[nodiscard]] static bool isPossible()
            {
                NVSDK_NGX_Parameter* pValues = nullptr;
                if (NVSDK_NGX_FAILED(NVSDK_NGX_VULKAN_GetCapabilityParameters(&pValues)) || !CORE_ASSERT(pValues != nullptr))
                {
                    return false;
                }
                int isAvailable = 0;
                const bool isKnown = NVSDK_NGX_SUCCEED(pValues->Get(NVSDK_NGX_Parameter_SuperSampling_Available, &isAvailable));
                (void)NVSDK_NGX_VULKAN_DestroyParameters(pValues);
                return isKnown && isAvailable != 0;
            }

            bool mHasStarted = false;
        };
    }

    std::unique_ptr<UpscalerMaker> makeDlss()
    {
        return std::make_unique<DlssMaker>();
    }
}
