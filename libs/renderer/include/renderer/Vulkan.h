#pragma once

#include <cstdint>

#include <vulkan/vulkan_core.h>

#include "renderer/Graphics.h"

// What a headset's software needs to know of the Vulkan renderer, to share pictures with it
namespace renderer
{
    struct VulkanHandles
    {
        VkInstance instance = VK_NULL_HANDLE;
        VkPhysicalDevice card = VK_NULL_HANDLE;
        VkDevice device = VK_NULL_HANDLE;
        std::uint32_t queueFamily = 0; // Whose first queue everything goes to
    };
    [[nodiscard]] VulkanHandles getVulkan();
    // Whether the instance or device was made with it
    [[nodiscard]] bool hasExtension(const char* pName);

    // One that belongs to the headset's software
    struct HeadsetPicture
    {
        VkImage image = VK_NULL_HANDLE;
        VkImage density = VK_NULL_HANDLE; // How finely each part of it is to be drawn, when there's one
        int width = 0;
        int height = 0;
        int levels = 1; // Counting itself
        int pictures = 1; // One for each eye, or just one
        Format format = Format::RGBA8;
    };
    // Makes it a texture like any other until that's freed. 0 when it can't be.
    [[nodiscard]] unsigned int adoptPicture(const HeadsetPicture& picture);
    // Whether to go by how finely each part is to be drawn. Not to begin with, as it takes longer even when all are the same.
    void useDensity(unsigned int texture, bool isUsed);
    // Has a target of ours keep its top row first from now on, as headsets' pictures do, so it can be copied to one
    void storeTopFirst(unsigned int target);
    // Sends off what was drawn into it, so the headset can have it. What's in it is forgotten.
    void handOver(unsigned int texture);
    // Until everything that was sent is done
    void waitForCard();
}
