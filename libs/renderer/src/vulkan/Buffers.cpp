#include <cstring>

#include <core/Assert.h>

#include "Device.h"

namespace renderer
{
    namespace
    {
        constexpr std::size_t ALIGNMENT = 16;

        // Holds back what's copied into buffers until earlier draws and copies are done with them
        void waitForReaders(VkCommandBuffer commands)
        {
            constexpr VkPipelineStageFlags DRAWS = VK_PIPELINE_STAGE_VERTEX_INPUT_BIT | VK_PIPELINE_STAGE_TRANSFER_BIT;
            constexpr VkPipelineStageFlags RAYS = VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT | VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT | VK_PIPELINE_STAGE_ACCELERATION_STRUCTURE_BUILD_BIT_KHR;
            const VkPipelineStageFlags earlier = device().hasRays ? DRAWS | RAYS : DRAWS;
            const VkMemoryBarrier barrier{ VK_STRUCTURE_TYPE_MEMORY_BARRIER, nullptr, VK_ACCESS_TRANSFER_WRITE_BIT, VK_ACCESS_TRANSFER_WRITE_BIT | VK_ACCESS_TRANSFER_READ_BIT };
            CORE_ASSERT(commands != VK_NULL_HANDLE);
            device().vk.cmdPipelineBarrier(commands, earlier, VK_PIPELINE_STAGE_TRANSFER_BIT, 0, 1, &barrier, 0, nullptr, 0, nullptr);
        }

        // Among the draws, where compute shaders run, rather than ahead of them all
        void copyInTurn(const Room& room, Buffer& buffer, std::size_t offset, std::size_t size)
        {
            endPass();
            VkCommandBuffer commands = draws();
            CORE_ASSERT(buffer.isShared);
            if (!CORE_ASSERT(commands != VK_NULL_HANDLE))
            {
                return;
            }
            const VkBufferCopy part{ room.offset, offset, size };
            waitForAll(commands);
            device().vk.cmdCopyBuffer(commands, room.buffer, buffer.buffer, 1, &part);
            waitForAll(commands);
            buffer.lastUpdate = device().batch;
        }

        // Draws waiting in this batch keep the old one, and whatever comes next gets a new one with the same in it
        bool renew(Buffer& buffer, VkCommandBuffer commands)
        {
            Buffer renewed;
            renewed.size = buffer.size;
            CORE_ASSERT(buffer.size > 0);
            if (!makeHandle(renewed, MemoryUse::CARD))
            {
                return false;
            }
            const VkBufferCopy whole{ 0, 0, buffer.size };
            waitForReaders(commands);
            device().vk.cmdCopyBuffer(commands, buffer.buffer, renewed.buffer, 1, &whole);
            renewed.lastUpdate = device().batch;
            release(buffer);
            buffer = renewed;
            return true;
        }
    }

    Buffer* findBuffer(unsigned int id)
    {
        std::unordered_map<unsigned int, Buffer>& buffers = device().buffers;
        const auto it = buffers.find(id);
        return it == buffers.end() ? nullptr : &it->second;
    }

    void release(const Buffer& buffer)
    {
        Garbage& garbage = getGarbage();
        CORE_ASSERT(buffer.buffer != VK_NULL_HANDLE);
        garbage.buffers.push_back(buffer.buffer);
        garbage.memory.push_back(buffer.memory);
    }

    bool makeHandle(Buffer& buffer, MemoryUse use, VkBufferUsageFlags more)
    {
        Device& gpu = device();
        VkBufferCreateInfo info{};
        info.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
        info.size = buffer.size;
        info.usage = VK_BUFFER_USAGE_TRANSFER_SRC_BIT | VK_BUFFER_USAGE_TRANSFER_DST_BIT | more;
        if (use != MemoryUse::READING_BACK)
        {
            info.usage |= VK_BUFFER_USAGE_VERTEX_BUFFER_BIT | VK_BUFFER_USAGE_INDEX_BUFFER_BIT;
        }
        if (gpu.hasRays && use != MemoryUse::READING_BACK)
        {
            info.usage |= VK_BUFFER_USAGE_SHADER_DEVICE_ADDRESS_BIT | VK_BUFFER_USAGE_STORAGE_BUFFER_BIT |
                          VK_BUFFER_USAGE_ACCELERATION_STRUCTURE_BUILD_INPUT_READ_ONLY_BIT_KHR;
        }
        if (use == MemoryUse::SENDING)
        {
            info.usage |= VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT;
        }
        CORE_ASSERT(buffer.size > 0);
        CORE_ASSERT(buffer.buffer == VK_NULL_HANDLE);
        if (!worked(gpu.vk.createBuffer(gpu.device, &info, nullptr, &buffer.buffer), "Couldn't make a buffer"))
        {
            return false;
        }
        VkMemoryRequirements needs{};
        gpu.vk.getBufferMemoryRequirements(gpu.device, buffer.buffer, &needs);
        if (!allocate(needs, use, MemoryKind::BUFFER, buffer.memory) ||
            !worked(gpu.vk.bindBufferMemory(gpu.device, buffer.buffer, getMemory(buffer.memory), buffer.memory.offset), "Couldn't give a buffer its memory"))
        {
            gpu.vk.destroyBuffer(gpu.device, buffer.buffer, nullptr);
            buffer.buffer = VK_NULL_HANDLE;
            return false;
        }
        return true;
    }

    unsigned int makeBuffer(BufferUse use, const void* pData, std::size_t size)
    {
        Device& gpu = device();
        if (gpu.device == VK_NULL_HANDLE || !CORE_ASSERT(size > 0))
        {
            return 0;
        }
        Buffer buffer;
        buffer.size = size;
        buffer.isShared = use == BufferUse::SHARED;
        if (!makeHandle(buffer, MemoryUse::CARD, buffer.isShared ? VK_BUFFER_USAGE_STORAGE_BUFFER_BIT | VK_BUFFER_USAGE_INDIRECT_BUFFER_BIT : 0))
        {
            return 0;
        }
        const unsigned int id = nextId();
        CORE_ASSERT(id != 0);
        gpu.buffers[id] = buffer;
        updateBuffer(id, pData, size, 0);
        return id;
    }

    void freeBuffer(unsigned int id)
    {
        const Buffer* pBuffer = findBuffer(id);
        if (pBuffer == nullptr)
        {
            return;
        }
        CORE_ASSERT(pBuffer->buffer != VK_NULL_HANDLE);
        release(*pBuffer);
        device().buffers.erase(id);
    }

    void updateBuffer(unsigned int id, const void* pData, std::size_t size, std::size_t offset)
    {
        Device& gpu = device();
        Buffer* pBuffer = findBuffer(id);
        if (pBuffer == nullptr || pData == nullptr || size == 0 || !CORE_ASSERT(offset + size <= pBuffer->size))
        {
            return;
        }
        Room room;
        if (!findRoom(size, ALIGNMENT, room))
        {
            return;
        }
        CORE_ASSERT(room.pData != nullptr);
        std::memcpy(room.pData, pData, size);
        if (pBuffer->isShared)
        {
            copyInTurn(room, *pBuffer, offset, size);
            return;
        }
        VkCommandBuffer commands = copies();
        if (commands == VK_NULL_HANDLE || (pBuffer->lastUse == gpu.batch && !renew(*pBuffer, commands)))
        {
            return;
        }
        // Nothing can be using one that was only just made
        if (pBuffer->lastUse != 0 || pBuffer->lastUpdate != 0)
        {
            waitForReaders(commands);
        }
        const VkBufferCopy part{ room.offset, offset, size };
        gpu.vk.cmdCopyBuffer(commands, room.buffer, pBuffer->buffer, 1, &part);
        pBuffer->lastUpdate = gpu.batch;
    }

    Stream streamVertices(std::size_t size)
    {
        Room room;
        if (!isOpen() || !CORE_ASSERT(size > 0) || !findRoom(size, ALIGNMENT, room))
        {
            return {};
        }
        CORE_ASSERT(room.id != 0);
        return { room.pData, room.id, room.offset };
    }
}
