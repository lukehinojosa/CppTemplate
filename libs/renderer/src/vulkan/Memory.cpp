#include "Memory.h"

#include <algorithm>
#include <array>

#include <core/Assert.h>

#include "Device.h"

namespace renderer
{
    namespace
    {
        constexpr VkDeviceSize BLOCK_SIZE = 32 * 1024 * 1024;
        constexpr VkDeviceSize SMALLEST = 256; // Everything takes up a whole number of these

        struct MemoryWish
        {
            VkMemoryPropertyFlags needed;
            VkMemoryPropertyFlags better;
        };

        MemoryWish describe(MemoryUse use)
        {
            switch (use)
            {
            case MemoryUse::SENDING:
                return { VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT };
            case MemoryUse::READING_BACK:
                return { VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT, VK_MEMORY_PROPERTY_HOST_CACHED_BIT };
            case MemoryUse::PASSING:
                return { VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT, VK_MEMORY_PROPERTY_LAZILY_ALLOCATED_BIT };
            case MemoryUse::CARD:
                break;
            }
            return { VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT, 0 };
        }

        bool findGap(const MemoryBlock& block, VkDeviceSize size, VkDeviceSize alignment, std::size_t& place)
        {
            CORE_ASSERT(alignment > 0 && size > 0);
            for (place = 0; place < block.gaps.size(); place++)
            {
                CORE_ASSERT(block.gaps[place].size > 0);
                const MemoryBlock::Gap& gap = block.gaps[place];
                const VkDeviceSize start = (gap.offset + alignment - 1) / alignment * alignment;
                if (start + size <= gap.offset + gap.size)
                {
                    return true;
                }
            }
            return false;
        }

        Allocation takeGap(std::size_t index, std::size_t place, VkDeviceSize size, VkDeviceSize alignment)
        {
            MemoryBlock& block = device().memory[index];
            CORE_ASSERT(place < block.gaps.size());
            const MemoryBlock::Gap gap = block.gaps[place];
            const VkDeviceSize start = (gap.offset + alignment - 1) / alignment * alignment;
            const VkDeviceSize end = start + size;
            CORE_ASSERT(end <= gap.offset + gap.size);
            block.gaps.erase(block.gaps.begin() + (std::ptrdiff_t)place);
            if (end < gap.offset + gap.size)
            {
                block.gaps.insert(block.gaps.begin() + (std::ptrdiff_t)place, { end, gap.offset + gap.size - end });
            }
            if (start > gap.offset)
            {
                block.gaps.insert(block.gaps.begin() + (std::ptrdiff_t)place, { gap.offset, start - gap.offset });
            }
            return { index + 1, start, size, block.pData != nullptr ? block.pData + start : nullptr };
        }

        // The number of the block, counted from 1, or 0 when this type of memory has run out
        std::size_t makeBlock(std::uint32_t type, MemoryKind kind, VkDeviceSize size, bool isShared)
        {
            Device& gpu = device();
            CORE_ASSERT(size > 0);
            MemoryBlock block;
            block.type = type;
            block.kind = kind;
            block.size = size;
            block.gaps.push_back({ 0, size });
            // Rays find their way to buffers by address
            const VkMemoryAllocateFlagsInfo flags{ VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_FLAGS_INFO, nullptr, VK_MEMORY_ALLOCATE_DEVICE_ADDRESS_BIT, 0 };
            const bool hasAddress = gpu.hasRays && kind == MemoryKind::BUFFER;
            const VkMemoryAllocateInfo info{ VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO, hasAddress ? &flags : nullptr, size, type };
            if (gpu.vk.allocateMemory(gpu.device, &info, nullptr, &block.memory) != VK_SUCCESS)
            {
                return 0;
            }
            void* pData = nullptr;
            if (isShared && !worked(gpu.vk.mapMemory(gpu.device, block.memory, 0, VK_WHOLE_SIZE, 0, &pData), "Couldn't share memory with the card"))
            {
                gpu.vk.freeMemory(gpu.device, block.memory, nullptr);
                return 0;
            }
            block.pData = (unsigned char*)pData;
            const auto unused = std::find_if(gpu.memory.begin(), gpu.memory.end(), [](const MemoryBlock& old) { return old.memory == VK_NULL_HANDLE; });
            const std::size_t index = (std::size_t)(unused - gpu.memory.begin());
            if (unused == gpu.memory.end())
            {
                gpu.memory.emplace_back();
            }
            gpu.memory[index] = std::move(block);
            CORE_ASSERT(gpu.memory[index].memory != VK_NULL_HANDLE);
            return index + 1;
        }

        bool allocateFrom(std::uint32_t type, const VkMemoryRequirements& needs, MemoryUse use, MemoryKind kind, Allocation& given)
        {
            Device& gpu = device();
            const VkDeviceSize alignment = std::max(needs.alignment, SMALLEST);
            const VkDeviceSize size = (needs.size + SMALLEST - 1) / SMALLEST * SMALLEST;
            const bool isAlone = use == MemoryUse::PASSING || size > BLOCK_SIZE / 2;
            CORE_ASSERT(type < gpu.memoryTypes.memoryTypeCount);
            CORE_ASSERT(size > 0);
            const bool isShared = use == MemoryUse::SENDING || use == MemoryUse::READING_BACK;
            std::size_t place = 0;
            for (std::size_t i = 0; i < gpu.memory.size() && !isAlone; i++)
            {
                const MemoryBlock& block = gpu.memory[i];
                // Some cards have one type for everything, but the processor can only reach blocks that were made for it
                const bool canReach = !isShared || block.pData != nullptr;
                if (block.memory != VK_NULL_HANDLE && !block.isAlone && block.type == type && block.kind == kind && canReach && findGap(block, size, alignment, place))
                {
                    given = takeGap(i, place, size, alignment);
                    return true;
                }
            }
            const std::size_t block = makeBlock(type, kind, isAlone ? size : BLOCK_SIZE, isShared);
            if (block == 0)
            {
                return false;
            }
            gpu.memory[block - 1].isAlone = isAlone;
            given = takeGap(block - 1, 0, size, alignment);
            return true;
        }

        bool isEmpty(const MemoryBlock& block)
        {
            return block.memory != VK_NULL_HANDLE && block.gaps.size() == 1 && block.gaps[0].size == block.size;
        }

        // One empty block of each sort is kept, as whatever is freed is often made again at once
        bool isSpare(const MemoryBlock& block)
        {
            const std::vector<MemoryBlock>& blocks = device().memory;
            const auto isLikeIt = [&block](const MemoryBlock& other) { return &other != &block && other.type == block.type && other.kind == block.kind && (other.pData != nullptr) == (block.pData != nullptr) && !other.isAlone && isEmpty(other); };
            CORE_ASSERT(!blocks.empty());
            return std::any_of(blocks.begin(), blocks.end(), isLikeIt);
        }
    }

    bool allocate(const VkMemoryRequirements& needs, MemoryUse use, MemoryKind kind, Allocation& given)
    {
        const VkPhysicalDeviceMemoryProperties& types = device().memoryTypes;
        const MemoryWish wish = describe(use);
        CORE_ASSERT(given.block == 0);
        CORE_ASSERT(types.memoryTypeCount > 0);
        for (const VkMemoryPropertyFlags wanted : { wish.needed | wish.better, wish.needed })
        {
            for (std::uint32_t i = 0; i < types.memoryTypeCount; i++)
            {
                const VkMemoryPropertyFlags flags = types.memoryTypes[i].propertyFlags;
                const bool fits = (needs.memoryTypeBits & 1u << i) != 0 && (flags & wanted) == wanted;
                // Some memory only suits what it's meant for
                const bool isOdd = (flags & VK_MEMORY_PROPERTY_PROTECTED_BIT) != 0 ||
                                   ((flags & VK_MEMORY_PROPERTY_LAZILY_ALLOCATED_BIT) != 0 && use != MemoryUse::PASSING);
                if (fits && !isOdd && allocateFrom(i, needs, use, kind, given))
                {
                    return true;
                }
            }
        }
        warn("Out of memory for the graphics card");
        return false;
    }

    VkDeviceMemory getMemory(const Allocation& allocation)
    {
        const std::vector<MemoryBlock>& blocks = device().memory;
        return CORE_ASSERT(allocation.block > 0 && allocation.block <= blocks.size()) ? blocks[allocation.block - 1].memory : VK_NULL_HANDLE;
    }

    void giveBack(const Allocation& allocation)
    {
        Device& gpu = device();
        if (allocation.block == 0 || !CORE_ASSERT(allocation.block <= gpu.memory.size()))
        {
            return;
        }
        MemoryBlock& block = gpu.memory[allocation.block - 1];
        CORE_ASSERT(block.memory != VK_NULL_HANDLE);
        auto next = std::find_if(block.gaps.begin(), block.gaps.end(), [&allocation](const MemoryBlock::Gap& gap) { return gap.offset > allocation.offset; });
        next = block.gaps.insert(next, { allocation.offset, allocation.size });
        // Gaps beside each other become one
        if (next + 1 != block.gaps.end() && next->offset + next->size == (next + 1)->offset)
        {
            next->size += (next + 1)->size;
            block.gaps.erase(next + 1);
        }
        if (next != block.gaps.begin() && (next - 1)->offset + (next - 1)->size == next->offset)
        {
            (next - 1)->size += next->size;
            block.gaps.erase(next);
        }
        if (isEmpty(block) && (block.isAlone || isSpare(block)))
        {
            gpu.vk.freeMemory(gpu.device, block.memory, nullptr);
            block = {};
        }
    }

    void freeAllMemory()
    {
        Device& gpu = device();
        CORE_ASSERT(gpu.device != VK_NULL_HANDLE);
        for (const MemoryBlock& block : gpu.memory)
        {
            gpu.vk.freeMemory(gpu.device, block.memory, nullptr); // Does nothing for none
        }
        gpu.memory.clear();
        CORE_ASSERT(gpu.memory.empty());
    }
}
