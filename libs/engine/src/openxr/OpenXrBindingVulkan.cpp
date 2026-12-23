#include "OpenXrBinding.h"

#include <algorithm>
#include <array>
#include <string>
#include <string_view>

#include <raylib.h>

#include <renderer/Graphics.h>
#include <renderer/Vulkan.h>

#include <core/Assert.h>
#include <core/Platform.h>

#define XR_USE_GRAPHICS_API_VULKAN
#include <openxr/openxr_platform.h>

#include "OpenXrSystem.h"
#include "OpenXrTools.h"

namespace engine::openxr
{
    namespace
    {
        using ListFunction = PFN_xrGetVulkanInstanceExtensionsKHR; // The one for the device is the same

        // Whether Vulkan was started with everything the headset's software needs of it
        bool hasExtensions(XrInstance instance, XrSystemId system, const char* pFunctionName)
        {
            ListFunction list = nullptr;
            uint32_t size = 0;
            if (XR_FAILED(findFunction(instance, pFunctionName, list)) || !worked(list(instance, system, 0, &size, nullptr), "Asking what it needs of Vulkan"))
            {
                return false;
            }
            std::string names(size, '\0');
            if (!worked(list(instance, system, size, &size, names.data()), "Asking what it needs of Vulkan"))
            {
                return false;
            }
            bool hasAll = true;
            std::string_view left = names.c_str();
            CORE_ASSERT(left.size() <= names.size());
            // Bounded: each round takes a name off
            while (!left.empty())
            {
                const std::size_t end = std::min(left.find(' '), left.size());
                const std::string name(left.substr(0, end));
                left.remove_prefix(std::min(end + 1, left.size()));
                if (!name.empty() && !renderer::hasExtension(name.c_str()))
                {
                    TraceLog(LOG_WARNING, "HEADSET: it needs %s from Vulkan, which wasn't asked for", name.c_str());
                    hasAll = false;
                }
            }
            return hasAll;
        }

        // What the renderer calls a kind of picture that the headset made
        renderer::Format findFormat(int64_t format)
        {
            CORE_ASSERT(format == VK_FORMAT_R8G8B8A8_SRGB || format == VK_FORMAT_R16G16B16A16_SFLOAT || format == VK_FORMAT_D32_SFLOAT);
            return format == VK_FORMAT_D32_SFLOAT             ? renderer::Format::DEPTH
                   : format == VK_FORMAT_R16G16B16A16_SFLOAT ? renderer::Format::RGBA16F
                                                             : renderer::Format::RGBA8;
        }

        // Asked in the order OpenXR insists on before it will make a session
        bool isSuited(XrInstance instance, XrSystemId system)
        {
            PFN_xrGetVulkanGraphicsRequirementsKHR getRequirements = nullptr;
            PFN_xrGetVulkanGraphicsDeviceKHR findCard = nullptr;
            CORE_ASSERT(renderer::isOpen());
            if (XR_FAILED(findFunction(instance, "xrGetVulkanGraphicsRequirementsKHR", getRequirements)) ||
                XR_FAILED(findFunction(instance, "xrGetVulkanGraphicsDeviceKHR", findCard)))
            {
                return false;
            }
            XrGraphicsRequirementsVulkanKHR requirements{};
            requirements.type = XR_TYPE_GRAPHICS_REQUIREMENTS_VULKAN_KHR;
            const renderer::VulkanHandles vulkan = renderer::getVulkan();
            VkPhysicalDevice card = VK_NULL_HANDLE;
            if (!worked(getRequirements(instance, system, &requirements), "Asking which Vulkan it needs") ||
                !hasExtensions(instance, system, "xrGetVulkanInstanceExtensionsKHR") || !hasExtensions(instance, system, "xrGetVulkanDeviceExtensionsKHR") ||
                !worked(findCard(instance, system, vulkan.instance, &card), "Asking which graphics card it's on"))
            {
                return false;
            }
            if (card != vulkan.card)
            {
                TraceLog(LOG_WARNING, "HEADSET: it's on another graphics card than the game");
            }
            return card == vulkan.card;
        }
    }

    bool prepareInstance(InstanceNeeds& needs)
    {
        if (!prepareSystem(needs))
        {
            return false;
        }
        if (core::IS_ANDROID) // They add to what only a headset by itself is asked for
        {
            CORE_ASSERT(!needs.wishes.empty());
            (void)needs.wishes.push(XR_FB_FOVEATION_VULKAN_EXTENSION_NAME);
            (void)needs.wishes.push(XR_FB_COMPOSITION_LAYER_IMAGE_LAYOUT_EXTENSION_NAME);
        }
        return CORE_ASSERT(needs.extensions.push(XR_KHR_VULKAN_ENABLE_EXTENSION_NAME));
    }

    XrResult createSession(XrInstance instance, XrSystemId system, XrSession& session)
    {
        if (!CORE_ASSERT(renderer::isOpen()) || !isSuited(instance, system))
        {
            return XR_ERROR_GRAPHICS_DEVICE_INVALID;
        }
        const renderer::VulkanHandles vulkan = renderer::getVulkan();
        XrGraphicsBindingVulkanKHR binding{};
        binding.type = XR_TYPE_GRAPHICS_BINDING_VULKAN_KHR;
        binding.instance = vulkan.instance;
        binding.physicalDevice = vulkan.card;
        binding.device = vulkan.device;
        binding.queueFamilyIndex = vulkan.queueFamily;
        XrSessionCreateInfo info{};
        info.type = XR_TYPE_SESSION_CREATE_INFO;
        info.next = &binding;
        info.systemId = system;
        CORE_ASSERT(binding.device != VK_NULL_HANDLE);
        return xrCreateSession(instance, &info, &session);
    }

    int64_t getSrgbFormat()
    {
        return VK_FORMAT_R8G8B8A8_SRGB;
    }

    XrResult listTextures(XrSwapchain swapchain, const XrSwapchainCreateInfo& made, TextureList& textures)
    {
        CORE_ASSERT(swapchain != XR_NULL_HANDLE);
        CORE_ASSERT(textures.empty());
        std::array<XrSwapchainImageVulkanKHR, MAX_IMAGES> images{};
        std::array<XrSwapchainImageFoveationVulkanFB, MAX_IMAGES> densities{};
        for (std::size_t i = 0; i < images.size(); i++)
        {
            densities[i].type = XR_TYPE_SWAPCHAIN_IMAGE_FOVEATION_VULKAN_FB;
            images[i].type = XR_TYPE_SWAPCHAIN_IMAGE_VULKAN_KHR;
            images[i].next = made.next != nullptr ? &densities[i] : nullptr; // Only foveation is ever asked for there
        }
        uint32_t count = 0;
        const XrResult result = xrEnumerateSwapchainImages(swapchain, (uint32_t)images.size(), &count,
                                                           reinterpret_cast<XrSwapchainImageBaseHeader*>(images.data()));
        if (XR_FAILED(result))
        {
            return result;
        }
        for (uint32_t i = 0; i < count && i < images.size(); i++)
        {
            const unsigned int texture = renderer::adoptPicture(
                { images[i].image, densities[i].image, (int)made.width, (int)made.height, (int)made.mipCount, (int)made.arraySize,
                  findFormat(made.format) });
            if (texture == 0)
            {
                return XR_ERROR_RUNTIME_FAILURE;
            }
            (void)textures.push(texture); // Both hold as many as were asked for
        }
        return result;
    }

    void forgetTextures(const TextureList& textures)
    {
        CORE_ASSERT(renderer::isOpen());
        std::for_each(textures.begin(), textures.end(), renderer::freeTexture);
        renderer::waitForCard();
    }

    void useFoveation(const TextureList& textures, bool isUsed)
    {
        CORE_ASSERT(renderer::isOpen());
        std::for_each(textures.begin(), textures.end(), [isUsed](unsigned int texture) { renderer::useDensity(texture, isUsed); });
    }

    void matchRows(unsigned int framebuffer)
    {
        CORE_ASSERT(framebuffer != 0);
        renderer::storeTopFirst(framebuffer);
    }

    void finishDrawing(unsigned int texture)
    {
        CORE_ASSERT(texture != 0);
        renderer::handOver(texture);
    }

    PictureRules getPictureRules()
    {
        PictureRules rules;
        // Ours are drawn as plain numbers but shown as sRGB, which Vulkan wants MUTABLE_FORMAT for. The Quest shows the
        // same picture without it, and takes a quarter longer with it.
        const XrSwapchainUsageFlags mutableFormat = core::IS_ANDROID ? 0 : XR_SWAPCHAIN_USAGE_MUTABLE_FORMAT_BIT;
        rules.extraUsage = XR_SWAPCHAIN_USAGE_TRANSFER_SRC_BIT | XR_SWAPCHAIN_USAGE_TRANSFER_DST_BIT | mutableFormat;
        rules.foveation = XR_SWAPCHAIN_CREATE_FOVEATION_FRAGMENT_DENSITY_MAP_BIT_FB;
        rules.startsAtTop = true;
        return rules;
    }
}
