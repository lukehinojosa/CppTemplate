#include <algorithm>
#include <cstring>
#include <iterator>

#include <SDL3/SDL_log.h>
#include <SDL3/SDL_stdinc.h>
#include <SDL3/SDL_vulkan.h>

#include <core/Assert.h>
#include <core/Platform.h>

#include "Device.h"

namespace renderer
{
    namespace
    {
        constexpr const char* CHECKING_LAYER = "VK_LAYER_KHRONOS_validation";

        // Older AMD drivers add a layer to Vulkan that can freeze every program using it
        constexpr const char* BROKEN_LAYER = "DISABLE_LAYER_AMD_SWITCHABLE_GRAPHICS_1";

        // What headsets' software shares pictures through. OpenXR says which of them it needs, but only after this has to
        // be decided, so a game gets every one that's here.
        constexpr std::array<const char*, 6> SHARING_INSTANCE = { VK_KHR_GET_PHYSICAL_DEVICE_PROPERTIES_2_EXTENSION_NAME,
                                                                  VK_KHR_GET_SURFACE_CAPABILITIES_2_EXTENSION_NAME,
                                                                  VK_KHR_SURFACE_PROTECTED_CAPABILITIES_EXTENSION_NAME,
                                                                  VK_KHR_EXTERNAL_MEMORY_CAPABILITIES_EXTENSION_NAME,
                                                                  VK_KHR_EXTERNAL_SEMAPHORE_CAPABILITIES_EXTENSION_NAME,
                                                                  VK_KHR_EXTERNAL_FENCE_CAPABILITIES_EXTENSION_NAME };
        constexpr std::array<const char*, 20> SHARING_DEVICE = { VK_KHR_EXTERNAL_MEMORY_EXTENSION_NAME,
                                                                 "VK_KHR_external_memory_fd",
                                                                 "VK_KHR_external_memory_win32",
                                                                 VK_KHR_EXTERNAL_SEMAPHORE_EXTENSION_NAME,
                                                                 "VK_KHR_external_semaphore_fd",
                                                                 "VK_KHR_external_semaphore_win32",
                                                                 VK_KHR_EXTERNAL_FENCE_EXTENSION_NAME,
                                                                 "VK_KHR_external_fence_fd",
                                                                 "VK_KHR_external_fence_win32",
                                                                 "VK_ANDROID_external_memory_android_hardware_buffer",
                                                                 VK_EXT_QUEUE_FAMILY_FOREIGN_EXTENSION_NAME,
                                                                 VK_KHR_GET_MEMORY_REQUIREMENTS_2_EXTENSION_NAME,
                                                                 VK_KHR_DEDICATED_ALLOCATION_EXTENSION_NAME,
                                                                 VK_KHR_BIND_MEMORY_2_EXTENSION_NAME,
                                                                 VK_KHR_MAINTENANCE_1_EXTENSION_NAME,
                                                                 VK_KHR_MAINTENANCE_3_EXTENSION_NAME,
                                                                 VK_KHR_IMAGE_FORMAT_LIST_EXTENSION_NAME,
                                                                 VK_KHR_SAMPLER_YCBCR_CONVERSION_EXTENSION_NAME,
                                                                 VK_KHR_TIMELINE_SEMAPHORE_EXTENSION_NAME,
                                                                 "VK_KHR_win32_keyed_mutex" };

        // For keeping the depth of a smoothed picture with one sample each
        constexpr std::array<const char*, 3> KEEPING_DEPTH = { VK_KHR_MAINTENANCE_2_EXTENSION_NAME, VK_KHR_CREATE_RENDERPASS_2_EXTENSION_NAME,
                                                               VK_KHR_DEPTH_STENCIL_RESOLVE_EXTENSION_NAME };

        // For following rays, with what those need in turn
        constexpr std::array<const char*, 7> RAYS = { VK_KHR_ACCELERATION_STRUCTURE_EXTENSION_NAME,   VK_KHR_RAY_QUERY_EXTENSION_NAME,
                                                      VK_KHR_BUFFER_DEVICE_ADDRESS_EXTENSION_NAME,    VK_KHR_DEFERRED_HOST_OPERATIONS_EXTENSION_NAME,
                                                      VK_EXT_DESCRIPTOR_INDEXING_EXTENSION_NAME,      VK_KHR_SPIRV_1_4_EXTENSION_NAME,
                                                      VK_KHR_SHADER_FLOAT_CONTROLS_EXTENSION_NAME };

        // What the card says it can do for them, each pointing at the next
        struct RayFeatures
        {
            VkPhysicalDeviceRayQueryFeaturesKHR queries{};
            VkPhysicalDeviceAccelerationStructureFeaturesKHR structures{};
            VkPhysicalDeviceDescriptorIndexingFeatures textures{};
            VkPhysicalDeviceBufferDeviceAddressFeatures addresses{};

            RayFeatures()
            {
                queries.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_RAY_QUERY_FEATURES_KHR;
                queries.pNext = &structures;
                structures.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_ACCELERATION_STRUCTURE_FEATURES_KHR;
                structures.pNext = &textures;
                textures.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DESCRIPTOR_INDEXING_FEATURES;
                textures.pNext = &addresses;
                addresses.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_BUFFER_DEVICE_ADDRESS_FEATURES;
            }
            RayFeatures(const RayFeatures&) = delete;
            RayFeatures& operator=(const RayFeatures&) = delete;

            [[nodiscard]] bool areEnough() const
            {
                return queries.rayQuery == VK_TRUE && structures.accelerationStructure == VK_TRUE && addresses.bufferDeviceAddress == VK_TRUE &&
                       textures.descriptorBindingPartiallyBound == VK_TRUE && textures.shaderSampledImageArrayNonUniformIndexing == VK_TRUE;
            }

            // Only what's used here
            void trim()
            {
                structures.accelerationStructureCaptureReplay = VK_FALSE;
                structures.accelerationStructureIndirectBuild = VK_FALSE;
                structures.accelerationStructureHostCommands = VK_FALSE;
                structures.descriptorBindingAccelerationStructureUpdateAfterBind = VK_FALSE;
                textures = {};
                textures.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DESCRIPTOR_INDEXING_FEATURES;
                textures.pNext = &addresses;
                textures.descriptorBindingPartiallyBound = VK_TRUE;
                textures.shaderSampledImageArrayNonUniformIndexing = VK_TRUE;
                addresses.bufferDeviceAddressCaptureReplay = VK_FALSE;
                addresses.bufferDeviceAddressMultiDevice = VK_FALSE;
            }
        };

        bool isListed(const std::vector<VkExtensionProperties>& found, const char* pName)
        {
            CORE_ASSERT(pName != nullptr);
            return std::any_of(found.begin(), found.end(), [pName](const VkExtensionProperties& extension) { return std::strcmp(extension.extensionName, pName) == 0; });
        }

        VKAPI_ATTR VkBool32 VKAPI_CALL passOnMistake(VkDebugUtilsMessageSeverityFlagBitsEXT, VkDebugUtilsMessageTypeFlagsEXT,
                                                     const VkDebugUtilsMessengerCallbackDataEXT* pData, void*)
        {
            SDL_LogError(SDL_LOG_CATEGORY_GPU, "GRAPHICS CHECK: %s", pData->pMessage);
            return VK_FALSE;
        }

        // Checks every call, with the tools for it installed. Slow.
        bool hasChecks()
        {
            const Functions& vk = device().vk;
            std::uint32_t count = 0;
            CORE_ASSERT(vk.enumerateInstanceLayerProperties != nullptr);
            if (SDL_getenv("TEMPLATE_GRAPHICS_CHECKS") == nullptr || vk.enumerateInstanceLayerProperties(&count, nullptr) != VK_SUCCESS)
            {
                return false;
            }
            std::vector<VkLayerProperties> layers(count);
            const bool isRead = worked(vk.enumerateInstanceLayerProperties(&count, layers.data()), "Couldn't list Vulkan's layers");
            const bool isThere = isRead && std::any_of(layers.begin(), layers.end(), [](const VkLayerProperties& layer)
            {
                return std::strcmp(layer.layerName, CHECKING_LAYER) == 0;
            });
            SDL_LogInfo(SDL_LOG_CATEGORY_GPU, "GRAPHICS: %s", isThere ? "Checking every call" : "The tools for checking calls aren't installed");
            return isThere;
        }

        void listenForMistakes()
        {
            Device& gpu = device();
            VkDebugUtilsMessengerCreateInfoEXT info{};
            info.sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_MESSENGER_CREATE_INFO_EXT;
            info.messageSeverity = VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT | VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT;
            info.messageType = VK_DEBUG_UTILS_MESSAGE_TYPE_VALIDATION_BIT_EXT | VK_DEBUG_UTILS_MESSAGE_TYPE_PERFORMANCE_BIT_EXT;
            info.pfnUserCallback = passOnMistake;
            const PFN_vkCreateDebugUtilsMessengerEXT create =
                reinterpret_cast<PFN_vkCreateDebugUtilsMessengerEXT>(gpu.vk.getInstanceProcAddr(gpu.instance, "vkCreateDebugUtilsMessengerEXT"));
            CORE_ASSERT(gpu.instance != VK_NULL_HANDLE);
            CORE_ASSERT(gpu.messenger == VK_NULL_HANDLE);
            if (create == nullptr || !worked(create(gpu.instance, &info, nullptr, &gpu.messenger), "Couldn't listen for mistakes"))
            {
                gpu.messenger = VK_NULL_HANDLE;
            }
        }

        bool listInstanceExtensions(bool isChecking, std::vector<const char*>& names)
        {
            Uint32 needed = 0;
            const char* const* pNeeded = SDL_Vulkan_GetInstanceExtensions(&needed);
            std::uint32_t count = 0;
            if (pNeeded == nullptr || !worked(device().vk.enumerateInstanceExtensionProperties(nullptr, &count, nullptr), "Couldn't list Vulkan's extensions"))
            {
                return false;
            }
            std::vector<VkExtensionProperties> found(count);
            if (!worked(device().vk.enumerateInstanceExtensionProperties(nullptr, &count, found.data()), "Couldn't list Vulkan's extensions"))
            {
                return false;
            }
            CORE_ASSERT(names.empty());
            CORE_ASSERT(needed > 0);
            names.assign(pNeeded, pNeeded + needed);
            std::copy_if(SHARING_INSTANCE.begin(), SHARING_INSTANCE.end(), std::back_inserter(names), [&found](const char* pName) { return isListed(found, pName); });
            if (isChecking)
            {
                names.push_back(VK_EXT_DEBUG_UTILS_EXTENSION_NAME);
            }
            return true;
        }

        bool makeInstance()
        {
            Device& gpu = device();
            const bool isChecking = hasChecks();
            std::vector<const char*> names;
            if (!listInstanceExtensions(isChecking, names))
            {
                return false;
            }
            VkApplicationInfo app{};
            app.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
            app.pEngineName = "CppTemplate";
            app.apiVersion = VK_API_VERSION_1_1;
            VkInstanceCreateInfo info{};
            info.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
            info.pApplicationInfo = &app;
            info.enabledExtensionCount = (std::uint32_t)names.size();
            info.ppEnabledExtensionNames = names.data();
            info.enabledLayerCount = isChecking ? 1 : 0;
            info.ppEnabledLayerNames = &CHECKING_LAYER;
            CORE_ASSERT(gpu.vk.createInstance != nullptr);
            CORE_ASSERT(gpu.instance == VK_NULL_HANDLE);
            if (!worked(gpu.vk.createInstance(&info, nullptr, &gpu.instance), "Couldn't start Vulkan") || !findFunctions(gpu.vk, gpu.instance))
            {
                return false;
            }
            gpu.extensions.assign(names.begin(), names.end());
            if (isChecking)
            {
                listenForMistakes();
            }
            return true;
        }

        // One that can draw, copy and show pictures in the window
        bool findQueue(VkPhysicalDevice card, std::uint32_t& family)
        {
            Device& gpu = device();
            std::uint32_t count = 0;
            CORE_ASSERT(card != VK_NULL_HANDLE);
            CORE_ASSERT(gpu.screen.surface != VK_NULL_HANDLE);
            gpu.vk.getPhysicalDeviceQueueFamilyProperties(card, &count, nullptr);
            std::vector<VkQueueFamilyProperties> families(count);
            gpu.vk.getPhysicalDeviceQueueFamilyProperties(card, &count, families.data());
            for (family = 0; family < count; family++)
            {
                VkBool32 canShow = VK_FALSE;
                const VkResult result = gpu.vk.getPhysicalDeviceSurfaceSupportKHR(card, family, gpu.screen.surface, &canShow);
                if ((families[family].queueFlags & VK_QUEUE_GRAPHICS_BIT) != 0 && result == VK_SUCCESS && canShow == VK_TRUE)
                {
                    gpu.canTime = families[family].timestampValidBits > 0;
                    return true;
                }
            }
            return false;
        }

        // Higher is better, and 0 won't do
        int rate(VkPhysicalDevice card)
        {
            VkPhysicalDeviceProperties properties{};
            std::uint32_t family = 0;
            CORE_ASSERT(card != VK_NULL_HANDLE);
            device().vk.getPhysicalDeviceProperties(card, &properties);
            if (properties.apiVersion < VK_API_VERSION_1_1 || !findQueue(card, family))
            {
                return 0;
            }
            switch (properties.deviceType)
            {
            case VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU:
                return 4;
            case VK_PHYSICAL_DEVICE_TYPE_INTEGRATED_GPU:
                return 3;
            case VK_PHYSICAL_DEVICE_TYPE_VIRTUAL_GPU:
                return 2;
            default:
                return 1;
            }
        }

        bool findCard()
        {
            Device& gpu = device();
            std::uint32_t count = 0;
            if (!worked(gpu.vk.enumeratePhysicalDevices(gpu.instance, &count, nullptr), "Couldn't list the graphics cards"))
            {
                return false;
            }
            std::vector<VkPhysicalDevice> cards(count);
            if (!worked(gpu.vk.enumeratePhysicalDevices(gpu.instance, &count, cards.data()), "Couldn't list the graphics cards"))
            {
                return false;
            }
            int best = 0;
            for (VkPhysicalDevice card : cards)
            {
                const int rating = rate(card);
                gpu.card = rating > best ? card : gpu.card;
                best = std::max(best, rating);
            }
            if (best == 0 || !findQueue(gpu.card, gpu.queueFamily))
            {
                warn("No graphics card has what's needed from Vulkan");
                return false;
            }
            gpu.vk.getPhysicalDeviceProperties(gpu.card, &gpu.properties);
            gpu.vk.getPhysicalDeviceMemoryProperties(gpu.card, &gpu.memoryTypes);
            CORE_ASSERT(gpu.card != VK_NULL_HANDLE);
            CORE_ASSERT(gpu.memoryTypes.memoryTypeCount > 0);
            return true;
        }

        bool listDeviceExtensions(std::vector<const char*>& names)
        {
            Device& gpu = device();
            std::uint32_t count = 0;
            if (!worked(gpu.vk.enumerateDeviceExtensionProperties(gpu.card, nullptr, &count, nullptr), "Couldn't list the graphics card's extensions"))
            {
                return false;
            }
            std::vector<VkExtensionProperties> found(count);
            if (!worked(gpu.vk.enumerateDeviceExtensionProperties(gpu.card, nullptr, &count, found.data()), "Couldn't list the graphics card's extensions"))
            {
                return false;
            }
            CORE_ASSERT(names.empty());
            CORE_ASSERT(count > 0);
            names.push_back(VK_KHR_SWAPCHAIN_EXTENSION_NAME);
            std::copy_if(SHARING_DEVICE.begin(), SHARING_DEVICE.end(), std::back_inserter(names), [&found](const char* pName) { return isListed(found, pName); });
            gpu.hasDensity = isListed(found, VK_EXT_FRAGMENT_DENSITY_MAP_EXTENSION_NAME);
            if (gpu.hasDensity)
            {
                names.push_back(VK_EXT_FRAGMENT_DENSITY_MAP_EXTENSION_NAME);
            }
            gpu.canKeepDepth = std::all_of(KEEPING_DEPTH.begin(), KEEPING_DEPTH.end(), [&found](const char* pName) { return isListed(found, pName); });
            if (gpu.canKeepDepth)
            {
                names.insert(names.end(), KEEPING_DEPTH.begin(), KEEPING_DEPTH.end());
            }
            // Phones and headsets that have them are still far too slow
            gpu.hasRays = !core::IS_ANDROID && std::all_of(RAYS.begin(), RAYS.end(), [&found](const char* pName) { return isListed(found, pName); });
            return true;
        }

        VkPhysicalDeviceFeatures keepUsed(const VkPhysicalDeviceFeatures& all, bool hasRays)
        {
            VkPhysicalDeviceFeatures used{};
            used.samplerAnisotropy = all.samplerAnisotropy;
            used.fillModeNonSolid = all.fillModeNonSolid;
            used.textureCompressionBC = all.textureCompressionBC;
            used.shaderInt64 = hasRays ? VK_TRUE : VK_FALSE;
            return used;
        }

        bool connect(const std::vector<const char*>& names, const VkPhysicalDeviceFeatures2& features)
        {
            Device& gpu = device();
            const float priority = 1.0f;
            const VkDeviceQueueCreateInfo queue{ VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO, nullptr, 0, gpu.queueFamily, 1, &priority };
            VkDeviceCreateInfo info{};
            info.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
            info.pNext = &features;
            info.queueCreateInfoCount = 1;
            info.pQueueCreateInfos = &queue;
            info.enabledExtensionCount = (std::uint32_t)names.size();
            info.ppEnabledExtensionNames = names.data();
            CORE_ASSERT(gpu.device == VK_NULL_HANDLE);
            CORE_ASSERT(!names.empty());
            return worked(gpu.vk.createDevice(gpu.card, &info, nullptr, &gpu.device), "Couldn't connect to the graphics card") &&
                   findFunctions(gpu.vk, gpu.device);
        }

        bool makeDevice()
        {
            Device& gpu = device();
            std::vector<const char*> names;
            if (!listDeviceExtensions(names))
            {
                return false;
            }
            VkPhysicalDeviceFragmentDensityMapFeaturesEXT density{};
            density.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FRAGMENT_DENSITY_MAP_FEATURES_EXT;
            VkPhysicalDeviceMultiviewFeatures multiview{};
            multiview.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MULTIVIEW_FEATURES;
            RayFeatures rays;
            density.pNext = gpu.hasRays ? &rays.queries : nullptr;
            multiview.pNext = gpu.hasDensity ? (void*)&density : density.pNext;
            VkPhysicalDeviceFeatures2 features{};
            features.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2;
            features.pNext = &multiview;
            VkPhysicalDeviceTimelineSemaphoreFeatures sharing{}; // Headsets' software waits for pictures with it
            sharing.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_TIMELINE_SEMAPHORE_FEATURES;
            if (std::any_of(names.begin(), names.end(), [](const char* pName) { return std::strcmp(pName, VK_KHR_TIMELINE_SEMAPHORE_EXTENSION_NAME) == 0; }))
            {
                sharing.pNext = &multiview;
                features.pNext = &sharing;
            }
            gpu.vk.getPhysicalDeviceFeatures2(gpu.card, &features);
            gpu.canDrawBothEyes = multiview.multiview == VK_TRUE;
            gpu.hasDensity = gpu.hasDensity && density.fragmentDensityMap == VK_TRUE && density.fragmentDensityMapNonSubsampledImages == VK_TRUE;
            multiview.multiviewGeometryShader = VK_FALSE;
            multiview.multiviewTessellationShader = VK_FALSE;
            density.fragmentDensityMapDynamic = VK_FALSE;
            gpu.hasRays = gpu.hasRays && rays.areEnough() && features.features.shaderInt64 == VK_TRUE;
            features.features = keepUsed(features.features, gpu.hasRays);
            if (gpu.hasRays)
            {
                rays.trim();
                names.insert(names.end(), RAYS.begin(), RAYS.end());
            }
            else
            {
                density.pNext = nullptr;
                multiview.pNext = gpu.hasDensity ? &density : nullptr;
            }
            if (!connect(names, features))
            {
                return false;
            }
            gpu.canKeepDepth = gpu.canKeepDepth && gpu.canDrawBothEyes && findPassFunctions(gpu.vk, gpu.device);
            gpu.hasRays = gpu.hasRays && findRayFunctions(gpu.vk, gpu.device);
            gpu.extensions.insert(gpu.extensions.end(), names.begin(), names.end());
            gpu.vk.getDeviceQueue(gpu.device, gpu.queueFamily, 0, &gpu.queue);
            CORE_ASSERT(gpu.queue != VK_NULL_HANDLE);
            return true;
        }
    }

    bool worked(VkResult result, const char* pWhat)
    {
        CORE_ASSERT(pWhat != nullptr);
        if (result < VK_SUCCESS)
        {
            SDL_LogWarn(SDL_LOG_CATEGORY_GPU, "GRAPHICS: %s (Vulkan error %d)", pWhat, (int)result);
        }
        return result >= VK_SUCCESS;
    }

    bool startVulkan()
    {
        Device& gpu = device();
        CORE_ASSERT(gpu.pWindow != nullptr);
        CORE_ASSERT(gpu.instance == VK_NULL_HANDLE);
        if (core::IS_WINDOWS && SDL_setenv_unsafe(BROKEN_LAYER, "1", 1) != 0)
        {
            warn("Couldn't turn off AMD's Vulkan layer");
        }
        if (!SDL_Vulkan_LoadLibrary(nullptr) || !findFirstFunctions(gpu.vk))
        {
            warn("There's no Vulkan here");
            return false;
        }
        if (!makeInstance() || !makeSurface())
        {
            warn("Couldn't connect Vulkan to the window");
            return false;
        }
        if (!findCard() || !makeDevice())
        {
            return false;
        }
        SDL_LogInfo(SDL_LOG_CATEGORY_GPU, "GRAPHICS: Drawing with Vulkan on %s%s", gpu.properties.deviceName, gpu.hasRays ? ", which can follow rays" : "");
        return true;
    }

    void stopVulkan()
    {
        Device& gpu = device();
        if (gpu.device != VK_NULL_HANDLE && gpu.vk.destroyDevice != nullptr)
        {
            gpu.vk.destroyDevice(gpu.device, nullptr);
        }
        if (gpu.instance != VK_NULL_HANDLE && gpu.vk.destroyInstance != nullptr)
        {
            SDL_Vulkan_DestroySurface(gpu.instance, gpu.screen.surface, nullptr);
            const PFN_vkDestroyDebugUtilsMessengerEXT destroy =
                reinterpret_cast<PFN_vkDestroyDebugUtilsMessengerEXT>(gpu.vk.getInstanceProcAddr(gpu.instance, "vkDestroyDebugUtilsMessengerEXT"));
            if (destroy != nullptr && gpu.messenger != VK_NULL_HANDLE)
            {
                destroy(gpu.instance, gpu.messenger, nullptr);
            }
            gpu.vk.destroyInstance(gpu.instance, nullptr);
        }
        SDL_Vulkan_UnloadLibrary();
        gpu = {};
        CORE_ASSERT(gpu.instance == VK_NULL_HANDLE);
    }
}
