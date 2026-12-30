#pragma once

#include <vulkan/vulkan_core.h>

namespace renderer
{
    // Vulkan's own functions, which are asked for by name, so a game still starts on a computer without Vulkan
    struct Functions
    {
        PFN_vkGetInstanceProcAddr getInstanceProcAddr = nullptr;
        PFN_vkEnumerateInstanceLayerProperties enumerateInstanceLayerProperties = nullptr;
        PFN_vkEnumerateInstanceExtensionProperties enumerateInstanceExtensionProperties = nullptr;
        PFN_vkCreateInstance createInstance = nullptr;
        PFN_vkDestroyInstance destroyInstance = nullptr;
        PFN_vkEnumeratePhysicalDevices enumeratePhysicalDevices = nullptr;
        PFN_vkGetPhysicalDeviceProperties getPhysicalDeviceProperties = nullptr;
        PFN_vkGetPhysicalDeviceFeatures2 getPhysicalDeviceFeatures2 = nullptr;
        PFN_vkGetPhysicalDeviceMemoryProperties getPhysicalDeviceMemoryProperties = nullptr;
        PFN_vkGetPhysicalDeviceQueueFamilyProperties getPhysicalDeviceQueueFamilyProperties = nullptr;
        PFN_vkGetPhysicalDeviceFormatProperties getPhysicalDeviceFormatProperties = nullptr;
        PFN_vkGetPhysicalDeviceImageFormatProperties getPhysicalDeviceImageFormatProperties = nullptr;
        PFN_vkEnumerateDeviceExtensionProperties enumerateDeviceExtensionProperties = nullptr;
        PFN_vkCreateDevice createDevice = nullptr;
        PFN_vkGetDeviceProcAddr getDeviceProcAddr = nullptr;
        PFN_vkDestroySurfaceKHR destroySurfaceKHR = nullptr;
        PFN_vkGetPhysicalDeviceSurfaceSupportKHR getPhysicalDeviceSurfaceSupportKHR = nullptr;
        PFN_vkGetPhysicalDeviceSurfaceCapabilitiesKHR getPhysicalDeviceSurfaceCapabilitiesKHR = nullptr;
        PFN_vkGetPhysicalDeviceSurfaceFormatsKHR getPhysicalDeviceSurfaceFormatsKHR = nullptr;
        PFN_vkGetPhysicalDeviceSurfacePresentModesKHR getPhysicalDeviceSurfacePresentModesKHR = nullptr;
        PFN_vkDestroyDevice destroyDevice = nullptr;
        PFN_vkDeviceWaitIdle deviceWaitIdle = nullptr;
        PFN_vkGetDeviceQueue getDeviceQueue = nullptr;
        PFN_vkQueueSubmit queueSubmit = nullptr;
        PFN_vkQueuePresentKHR queuePresentKHR = nullptr;
        PFN_vkAllocateMemory allocateMemory = nullptr;
        PFN_vkFreeMemory freeMemory = nullptr;
        PFN_vkMapMemory mapMemory = nullptr;
        PFN_vkCreateBuffer createBuffer = nullptr;
        PFN_vkDestroyBuffer destroyBuffer = nullptr;
        PFN_vkGetBufferMemoryRequirements getBufferMemoryRequirements = nullptr;
        PFN_vkBindBufferMemory bindBufferMemory = nullptr;
        PFN_vkCreateImage createImage = nullptr;
        PFN_vkDestroyImage destroyImage = nullptr;
        PFN_vkGetImageMemoryRequirements getImageMemoryRequirements = nullptr;
        PFN_vkBindImageMemory bindImageMemory = nullptr;
        PFN_vkCreateImageView createImageView = nullptr;
        PFN_vkDestroyImageView destroyImageView = nullptr;
        PFN_vkCreateSampler createSampler = nullptr;
        PFN_vkDestroySampler destroySampler = nullptr;
        PFN_vkCreateShaderModule createShaderModule = nullptr;
        PFN_vkDestroyShaderModule destroyShaderModule = nullptr;
        PFN_vkCreateDescriptorSetLayout createDescriptorSetLayout = nullptr;
        PFN_vkDestroyDescriptorSetLayout destroyDescriptorSetLayout = nullptr;
        PFN_vkCreatePipelineLayout createPipelineLayout = nullptr;
        PFN_vkDestroyPipelineLayout destroyPipelineLayout = nullptr;
        PFN_vkCreatePipelineCache createPipelineCache = nullptr;
        PFN_vkDestroyPipelineCache destroyPipelineCache = nullptr;
        PFN_vkCreateGraphicsPipelines createGraphicsPipelines = nullptr;
        PFN_vkCreateComputePipelines createComputePipelines = nullptr;
        PFN_vkDestroyPipeline destroyPipeline = nullptr;
        PFN_vkCreateDescriptorPool createDescriptorPool = nullptr;
        PFN_vkDestroyDescriptorPool destroyDescriptorPool = nullptr;
        PFN_vkResetDescriptorPool resetDescriptorPool = nullptr;
        PFN_vkAllocateDescriptorSets allocateDescriptorSets = nullptr;
        PFN_vkUpdateDescriptorSets updateDescriptorSets = nullptr;
        PFN_vkCreateRenderPass createRenderPass = nullptr;
        PFN_vkDestroyRenderPass destroyRenderPass = nullptr;
        PFN_vkCreateFramebuffer createFramebuffer = nullptr;
        PFN_vkDestroyFramebuffer destroyFramebuffer = nullptr;
        PFN_vkCreateFence createFence = nullptr;
        PFN_vkDestroyFence destroyFence = nullptr;
        PFN_vkResetFences resetFences = nullptr;
        PFN_vkWaitForFences waitForFences = nullptr;
        PFN_vkCreateSemaphore createSemaphore = nullptr;
        PFN_vkDestroySemaphore destroySemaphore = nullptr;
        PFN_vkCreateSwapchainKHR createSwapchainKHR = nullptr;
        PFN_vkDestroySwapchainKHR destroySwapchainKHR = nullptr;
        PFN_vkGetSwapchainImagesKHR getSwapchainImagesKHR = nullptr;
        PFN_vkAcquireNextImageKHR acquireNextImageKHR = nullptr;
        PFN_vkCreateQueryPool createQueryPool = nullptr;
        PFN_vkDestroyQueryPool destroyQueryPool = nullptr;
        PFN_vkGetQueryPoolResults getQueryPoolResults = nullptr;
        PFN_vkCreateCommandPool createCommandPool = nullptr;
        PFN_vkDestroyCommandPool destroyCommandPool = nullptr;
        PFN_vkResetCommandPool resetCommandPool = nullptr;
        PFN_vkAllocateCommandBuffers allocateCommandBuffers = nullptr;
        PFN_vkBeginCommandBuffer beginCommandBuffer = nullptr;
        PFN_vkEndCommandBuffer endCommandBuffer = nullptr;
        PFN_vkCmdBeginRenderPass cmdBeginRenderPass = nullptr;
        PFN_vkCmdEndRenderPass cmdEndRenderPass = nullptr;
        PFN_vkCmdBindPipeline cmdBindPipeline = nullptr;
        PFN_vkCmdBindDescriptorSets cmdBindDescriptorSets = nullptr;
        PFN_vkCmdBindVertexBuffers cmdBindVertexBuffers = nullptr;
        PFN_vkCmdBindIndexBuffer cmdBindIndexBuffer = nullptr;
        PFN_vkCmdDraw cmdDraw = nullptr;
        PFN_vkCmdDrawIndexed cmdDrawIndexed = nullptr;
        PFN_vkCmdDrawIndirect cmdDrawIndirect = nullptr;
        PFN_vkCmdDispatch cmdDispatch = nullptr;
        PFN_vkCmdSetViewport cmdSetViewport = nullptr;
        PFN_vkCmdSetScissor cmdSetScissor = nullptr;
        PFN_vkCmdPipelineBarrier cmdPipelineBarrier = nullptr;
        PFN_vkCmdCopyBuffer cmdCopyBuffer = nullptr;
        PFN_vkCmdCopyBufferToImage cmdCopyBufferToImage = nullptr;
        PFN_vkCmdCopyImageToBuffer cmdCopyImageToBuffer = nullptr;
        PFN_vkCmdCopyImage cmdCopyImage = nullptr;
        PFN_vkCmdBlitImage cmdBlitImage = nullptr;
        PFN_vkCmdResetQueryPool cmdResetQueryPool = nullptr;
        PFN_vkCmdWriteTimestamp cmdWriteTimestamp = nullptr;

        // Only there on cards that can follow rays
        PFN_vkCreateRenderPass2KHR createRenderPass2KHR = nullptr; // Only where depth can be kept
        PFN_vkGetBufferDeviceAddressKHR getBufferDeviceAddressKHR = nullptr;
        PFN_vkCreateAccelerationStructureKHR createAccelerationStructureKHR = nullptr;
        PFN_vkDestroyAccelerationStructureKHR destroyAccelerationStructureKHR = nullptr;
        PFN_vkGetAccelerationStructureBuildSizesKHR getAccelerationStructureBuildSizesKHR = nullptr;
        PFN_vkGetAccelerationStructureDeviceAddressKHR getAccelerationStructureDeviceAddressKHR = nullptr;
        PFN_vkCmdBuildAccelerationStructuresKHR cmdBuildAccelerationStructuresKHR = nullptr;

        // Only there on cards that can make video
        PFN_vkGetPhysicalDeviceVideoCapabilitiesKHR getPhysicalDeviceVideoCapabilitiesKHR = nullptr;
        PFN_vkGetPhysicalDeviceVideoFormatPropertiesKHR getPhysicalDeviceVideoFormatPropertiesKHR = nullptr;
        PFN_vkCreateVideoSessionKHR createVideoSessionKHR = nullptr;
        PFN_vkDestroyVideoSessionKHR destroyVideoSessionKHR = nullptr;
        PFN_vkGetVideoSessionMemoryRequirementsKHR getVideoSessionMemoryRequirementsKHR = nullptr;
        PFN_vkBindVideoSessionMemoryKHR bindVideoSessionMemoryKHR = nullptr;
        PFN_vkCreateVideoSessionParametersKHR createVideoSessionParametersKHR = nullptr;
        PFN_vkDestroyVideoSessionParametersKHR destroyVideoSessionParametersKHR = nullptr;
        PFN_vkGetEncodedVideoSessionParametersKHR getEncodedVideoSessionParametersKHR = nullptr;
        PFN_vkCmdBeginVideoCodingKHR cmdBeginVideoCodingKHR = nullptr;
        PFN_vkCmdControlVideoCodingKHR cmdControlVideoCodingKHR = nullptr;
        PFN_vkCmdEncodeVideoKHR cmdEncodeVideoKHR = nullptr;
        PFN_vkCmdEndVideoCodingKHR cmdEndVideoCodingKHR = nullptr;
        PFN_vkCmdBeginQuery cmdBeginQuery = nullptr;
        PFN_vkCmdEndQuery cmdEndQuery = nullptr;
    };

    // Each gives false when one is missing. First those that need nothing, then the instance's, then the device's.
    [[nodiscard]] bool findFirstFunctions(Functions& vk);
    [[nodiscard]] bool findFunctions(Functions& vk, VkInstance instance);
    [[nodiscard]] bool findFunctions(Functions& vk, VkDevice device);
    // For a card that can follow rays
    [[nodiscard]] bool findPassFunctions(Functions& vk, VkDevice device);
    [[nodiscard]] bool findRayFunctions(Functions& vk, VkDevice device);
    // For a card that can make video
    [[nodiscard]] bool findVideoFunctions(Functions& vk, VkInstance instance, VkDevice device);
}
