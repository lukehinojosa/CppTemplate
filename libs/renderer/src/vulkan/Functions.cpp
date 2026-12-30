#include "Functions.h"

#include <SDL3/SDL_vulkan.h>

#include <core/Assert.h>

#include "../Warn.h"

namespace renderer
{
    namespace
    {
        // Asks for functions of the device when there is one, as those are quicker to call
        struct Finder
        {
            const Functions& vk;
            VkInstance instance = VK_NULL_HANDLE;
            VkDevice device = VK_NULL_HANDLE;

            template <typename Function>
            [[nodiscard]] bool find(Function& pFunction, const char* pName) const
            {
                CORE_ASSERT(pName != nullptr);
                pFunction = device != VK_NULL_HANDLE ? reinterpret_cast<Function>(vk.getDeviceProcAddr(device, pName))
                                                     : reinterpret_cast<Function>(vk.getInstanceProcAddr(instance, pName));
                if (pFunction == nullptr)
                {
                    warn("Vulkan is missing a function");
                }
                return pFunction != nullptr;
            }
        };

        bool findMakers(const Finder& finder, Functions& vk)
        {
            CORE_ASSERT(finder.device != VK_NULL_HANDLE);
            return finder.find(vk.destroyDevice, "vkDestroyDevice") &&
                   finder.find(vk.deviceWaitIdle, "vkDeviceWaitIdle") &&
                   finder.find(vk.getDeviceQueue, "vkGetDeviceQueue") &&
                   finder.find(vk.queueSubmit, "vkQueueSubmit") &&
                   finder.find(vk.queuePresentKHR, "vkQueuePresentKHR") &&
                   finder.find(vk.allocateMemory, "vkAllocateMemory") &&
                   finder.find(vk.freeMemory, "vkFreeMemory") &&
                   finder.find(vk.mapMemory, "vkMapMemory") &&
                   finder.find(vk.createBuffer, "vkCreateBuffer") &&
                   finder.find(vk.destroyBuffer, "vkDestroyBuffer") &&
                   finder.find(vk.getBufferMemoryRequirements, "vkGetBufferMemoryRequirements") &&
                   finder.find(vk.bindBufferMemory, "vkBindBufferMemory") &&
                   finder.find(vk.createImage, "vkCreateImage") &&
                   finder.find(vk.destroyImage, "vkDestroyImage") &&
                   finder.find(vk.getImageMemoryRequirements, "vkGetImageMemoryRequirements") &&
                   finder.find(vk.bindImageMemory, "vkBindImageMemory") &&
                   finder.find(vk.createImageView, "vkCreateImageView") &&
                   finder.find(vk.destroyImageView, "vkDestroyImageView") &&
                   finder.find(vk.createSampler, "vkCreateSampler") &&
                   finder.find(vk.destroySampler, "vkDestroySampler") &&
                   finder.find(vk.createShaderModule, "vkCreateShaderModule") &&
                   finder.find(vk.destroyShaderModule, "vkDestroyShaderModule") &&
                   finder.find(vk.createDescriptorSetLayout, "vkCreateDescriptorSetLayout") &&
                   finder.find(vk.destroyDescriptorSetLayout, "vkDestroyDescriptorSetLayout") &&
                   finder.find(vk.createPipelineLayout, "vkCreatePipelineLayout") &&
                   finder.find(vk.destroyPipelineLayout, "vkDestroyPipelineLayout") &&
                   finder.find(vk.createPipelineCache, "vkCreatePipelineCache") &&
                   finder.find(vk.destroyPipelineCache, "vkDestroyPipelineCache") &&
                   finder.find(vk.createGraphicsPipelines, "vkCreateGraphicsPipelines") &&
                   finder.find(vk.createComputePipelines, "vkCreateComputePipelines") &&
                   finder.find(vk.destroyPipeline, "vkDestroyPipeline") &&
                   finder.find(vk.createDescriptorPool, "vkCreateDescriptorPool") &&
                   finder.find(vk.destroyDescriptorPool, "vkDestroyDescriptorPool") &&
                   finder.find(vk.resetDescriptorPool, "vkResetDescriptorPool") &&
                   finder.find(vk.allocateDescriptorSets, "vkAllocateDescriptorSets") &&
                   finder.find(vk.updateDescriptorSets, "vkUpdateDescriptorSets");
        }

        bool findMoreMakers(const Finder& finder, Functions& vk)
        {
            CORE_ASSERT(finder.device != VK_NULL_HANDLE);
            return finder.find(vk.createRenderPass, "vkCreateRenderPass") &&
                   finder.find(vk.destroyRenderPass, "vkDestroyRenderPass") &&
                   finder.find(vk.createFramebuffer, "vkCreateFramebuffer") &&
                   finder.find(vk.destroyFramebuffer, "vkDestroyFramebuffer") &&
                   finder.find(vk.createFence, "vkCreateFence") &&
                   finder.find(vk.destroyFence, "vkDestroyFence") &&
                   finder.find(vk.resetFences, "vkResetFences") &&
                   finder.find(vk.waitForFences, "vkWaitForFences") &&
                   finder.find(vk.createSemaphore, "vkCreateSemaphore") &&
                   finder.find(vk.destroySemaphore, "vkDestroySemaphore") &&
                   finder.find(vk.createSwapchainKHR, "vkCreateSwapchainKHR") &&
                   finder.find(vk.destroySwapchainKHR, "vkDestroySwapchainKHR") &&
                   finder.find(vk.getSwapchainImagesKHR, "vkGetSwapchainImagesKHR") &&
                   finder.find(vk.acquireNextImageKHR, "vkAcquireNextImageKHR") &&
                   finder.find(vk.createQueryPool, "vkCreateQueryPool") &&
                   finder.find(vk.destroyQueryPool, "vkDestroyQueryPool") &&
                   finder.find(vk.getQueryPoolResults, "vkGetQueryPoolResults") &&
                   finder.find(vk.createCommandPool, "vkCreateCommandPool") &&
                   finder.find(vk.destroyCommandPool, "vkDestroyCommandPool") &&
                   finder.find(vk.resetCommandPool, "vkResetCommandPool") &&
                   finder.find(vk.allocateCommandBuffers, "vkAllocateCommandBuffers") &&
                   finder.find(vk.beginCommandBuffer, "vkBeginCommandBuffer") &&
                   finder.find(vk.endCommandBuffer, "vkEndCommandBuffer");
        }

        bool findCommands(const Finder& finder, Functions& vk)
        {
            CORE_ASSERT(finder.device != VK_NULL_HANDLE);
            return finder.find(vk.cmdBeginRenderPass, "vkCmdBeginRenderPass") &&
                   finder.find(vk.cmdEndRenderPass, "vkCmdEndRenderPass") &&
                   finder.find(vk.cmdBindPipeline, "vkCmdBindPipeline") &&
                   finder.find(vk.cmdBindDescriptorSets, "vkCmdBindDescriptorSets") &&
                   finder.find(vk.cmdBindVertexBuffers, "vkCmdBindVertexBuffers") &&
                   finder.find(vk.cmdBindIndexBuffer, "vkCmdBindIndexBuffer") &&
                   finder.find(vk.cmdDraw, "vkCmdDraw") &&
                   finder.find(vk.cmdDrawIndexed, "vkCmdDrawIndexed") &&
                   finder.find(vk.cmdDrawIndirect, "vkCmdDrawIndirect") &&
                   finder.find(vk.cmdDispatch, "vkCmdDispatch") &&
                   finder.find(vk.cmdSetViewport, "vkCmdSetViewport") &&
                   finder.find(vk.cmdSetScissor, "vkCmdSetScissor") &&
                   finder.find(vk.cmdPipelineBarrier, "vkCmdPipelineBarrier") &&
                   finder.find(vk.cmdCopyBuffer, "vkCmdCopyBuffer") &&
                   finder.find(vk.cmdCopyBufferToImage, "vkCmdCopyBufferToImage") &&
                   finder.find(vk.cmdCopyImageToBuffer, "vkCmdCopyImageToBuffer") &&
                   finder.find(vk.cmdCopyImage, "vkCmdCopyImage") &&
                   finder.find(vk.cmdBlitImage, "vkCmdBlitImage") &&
                   finder.find(vk.cmdResetQueryPool, "vkCmdResetQueryPool") &&
                   finder.find(vk.cmdWriteTimestamp, "vkCmdWriteTimestamp");
        }
    }

    bool findFirstFunctions(Functions& vk)
    {
        vk.getInstanceProcAddr = reinterpret_cast<PFN_vkGetInstanceProcAddr>(SDL_Vulkan_GetVkGetInstanceProcAddr());
        if (vk.getInstanceProcAddr == nullptr)
        {
            return false;
        }
        const Finder finder{ vk };
        return finder.find(vk.enumerateInstanceLayerProperties, "vkEnumerateInstanceLayerProperties") &&
               finder.find(vk.enumerateInstanceExtensionProperties, "vkEnumerateInstanceExtensionProperties") &&
               finder.find(vk.createInstance, "vkCreateInstance");
    }

    bool findFunctions(Functions& vk, VkInstance instance)
    {
        CORE_ASSERT(instance != VK_NULL_HANDLE);
        CORE_ASSERT(vk.getInstanceProcAddr != nullptr);
        const Finder finder{ vk, instance };
        return finder.find(vk.destroyInstance, "vkDestroyInstance") &&
               finder.find(vk.enumeratePhysicalDevices, "vkEnumeratePhysicalDevices") &&
               finder.find(vk.getPhysicalDeviceProperties, "vkGetPhysicalDeviceProperties") &&
               finder.find(vk.getPhysicalDeviceFeatures2, "vkGetPhysicalDeviceFeatures2") &&
               finder.find(vk.getPhysicalDeviceMemoryProperties, "vkGetPhysicalDeviceMemoryProperties") &&
               finder.find(vk.getPhysicalDeviceQueueFamilyProperties, "vkGetPhysicalDeviceQueueFamilyProperties") &&
               finder.find(vk.getPhysicalDeviceFormatProperties, "vkGetPhysicalDeviceFormatProperties") &&
               finder.find(vk.getPhysicalDeviceImageFormatProperties, "vkGetPhysicalDeviceImageFormatProperties") &&
               finder.find(vk.enumerateDeviceExtensionProperties, "vkEnumerateDeviceExtensionProperties") &&
               finder.find(vk.createDevice, "vkCreateDevice") &&
               finder.find(vk.getDeviceProcAddr, "vkGetDeviceProcAddr") &&
               finder.find(vk.destroySurfaceKHR, "vkDestroySurfaceKHR") &&
               finder.find(vk.getPhysicalDeviceSurfaceSupportKHR, "vkGetPhysicalDeviceSurfaceSupportKHR") &&
               finder.find(vk.getPhysicalDeviceSurfaceCapabilitiesKHR, "vkGetPhysicalDeviceSurfaceCapabilitiesKHR") &&
               finder.find(vk.getPhysicalDeviceSurfaceFormatsKHR, "vkGetPhysicalDeviceSurfaceFormatsKHR") &&
               finder.find(vk.getPhysicalDeviceSurfacePresentModesKHR, "vkGetPhysicalDeviceSurfacePresentModesKHR");
    }

    bool findFunctions(Functions& vk, VkDevice device)
    {
        CORE_ASSERT(device != VK_NULL_HANDLE);
        CORE_ASSERT(vk.getDeviceProcAddr != nullptr);
        const Finder finder{ vk, VK_NULL_HANDLE, device };
        return findMakers(finder, vk) && findMoreMakers(finder, vk) && findCommands(finder, vk);
    }

    bool findPassFunctions(Functions& vk, VkDevice device)
    {
        CORE_ASSERT(device != VK_NULL_HANDLE);
        CORE_ASSERT(vk.getDeviceProcAddr != nullptr);
        const Finder finder{ vk, VK_NULL_HANDLE, device };
        return finder.find(vk.createRenderPass2KHR, "vkCreateRenderPass2KHR");
    }

    bool findRayFunctions(Functions& vk, VkDevice device)
    {
        CORE_ASSERT(device != VK_NULL_HANDLE);
        CORE_ASSERT(vk.getDeviceProcAddr != nullptr);
        const Finder finder{ vk, VK_NULL_HANDLE, device };
        return finder.find(vk.getBufferDeviceAddressKHR, "vkGetBufferDeviceAddressKHR") &&
               finder.find(vk.createAccelerationStructureKHR, "vkCreateAccelerationStructureKHR") &&
               finder.find(vk.destroyAccelerationStructureKHR, "vkDestroyAccelerationStructureKHR") &&
               finder.find(vk.getAccelerationStructureBuildSizesKHR, "vkGetAccelerationStructureBuildSizesKHR") &&
               finder.find(vk.getAccelerationStructureDeviceAddressKHR, "vkGetAccelerationStructureDeviceAddressKHR") &&
               finder.find(vk.cmdBuildAccelerationStructuresKHR, "vkCmdBuildAccelerationStructuresKHR");
    }

    bool findVideoFunctions(Functions& vk, VkInstance instance, VkDevice device)
    {
        CORE_ASSERT(instance != VK_NULL_HANDLE);
        CORE_ASSERT(device != VK_NULL_HANDLE);
        const Finder first{ vk, instance };
        const Finder finder{ vk, VK_NULL_HANDLE, device };
        return first.find(vk.getPhysicalDeviceVideoCapabilitiesKHR, "vkGetPhysicalDeviceVideoCapabilitiesKHR") &&
               first.find(vk.getPhysicalDeviceVideoFormatPropertiesKHR, "vkGetPhysicalDeviceVideoFormatPropertiesKHR") &&
               finder.find(vk.createVideoSessionKHR, "vkCreateVideoSessionKHR") &&
               finder.find(vk.destroyVideoSessionKHR, "vkDestroyVideoSessionKHR") &&
               finder.find(vk.getVideoSessionMemoryRequirementsKHR, "vkGetVideoSessionMemoryRequirementsKHR") &&
               finder.find(vk.bindVideoSessionMemoryKHR, "vkBindVideoSessionMemoryKHR") &&
               finder.find(vk.createVideoSessionParametersKHR, "vkCreateVideoSessionParametersKHR") &&
               finder.find(vk.destroyVideoSessionParametersKHR, "vkDestroyVideoSessionParametersKHR") &&
               finder.find(vk.getEncodedVideoSessionParametersKHR, "vkGetEncodedVideoSessionParametersKHR") &&
               finder.find(vk.cmdBeginVideoCodingKHR, "vkCmdBeginVideoCodingKHR") &&
               finder.find(vk.cmdControlVideoCodingKHR, "vkCmdControlVideoCodingKHR") &&
               finder.find(vk.cmdEncodeVideoKHR, "vkCmdEncodeVideoKHR") &&
               finder.find(vk.cmdEndVideoCodingKHR, "vkCmdEndVideoCodingKHR") &&
               finder.find(vk.cmdBeginQuery, "vkCmdBeginQuery") &&
               finder.find(vk.cmdEndQuery, "vkCmdEndQuery");
    }
}
