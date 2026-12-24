#pragma once

#include <cstdint>
#include <vector>

#include <vulkan/vulkan_core.h>

// The card's memory. Vulkan only gives out a few thousand pieces, so small things share large blocks.
namespace renderer
{
    enum class MemoryUse
    {
        CARD, // Only the card touches it
        SENDING, // We write, and the card reads
        READING_BACK, // The card writes, and we read
        PASSING // For pictures that never leave the card's chip, where it can do without memory
    };

    // Pictures and buffers mustn't share a block
    enum class MemoryKind
    {
        BUFFER,
        PICTURE
    };

    struct Allocation
    {
        std::size_t block = 0; // Counted from 1, and 0 when there's none
        VkDeviceSize offset = 0;
        VkDeviceSize size = 0;
        unsigned char* pData = nullptr; // Only when it's shared with us
    };

    struct MemoryBlock
    {
        struct Gap
        {
            VkDeviceSize offset;
            VkDeviceSize size;
        };
        VkDeviceMemory memory = VK_NULL_HANDLE;
        VkDeviceSize size = 0;
        unsigned char* pData = nullptr;
        std::uint32_t type = 0;
        MemoryKind kind = MemoryKind::BUFFER;
        bool isAlone = false; // Made for one thing, and freed along with it
        std::vector<Gap> gaps; // In order
    };

    [[nodiscard]] bool allocate(const VkMemoryRequirements& needs, MemoryUse use, MemoryKind kind, Allocation& given);
    [[nodiscard]] VkDeviceMemory getMemory(const Allocation& allocation);
    void giveBack(const Allocation& allocation);
    void freeAllMemory();
}
