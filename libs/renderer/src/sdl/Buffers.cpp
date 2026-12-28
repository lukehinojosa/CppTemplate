#include "Device.h"

#include <algorithm>
#include <cstring>

#include <core/Assert.h>

namespace renderer
{
    namespace
    {
        constexpr std::size_t ALIGNMENT = 16;
    }

    Buffer* findBuffer(unsigned int id)
    {
        std::unordered_map<unsigned int, Buffer>& buffers = device().buffers;
        const auto it = buffers.find(id);
        return it == buffers.end() ? nullptr : &it->second;
    }

    unsigned int makeBuffer(BufferUse use, const void* pData, std::size_t size)
    {
        Device& gpu = device();
        if (gpu.pDevice == nullptr || !CORE_ASSERT(size > 0))
        {
            return 0;
        }
        constexpr SDL_GPUBufferUsageFlags SHARED = SDL_GPU_BUFFERUSAGE_VERTEX | SDL_GPU_BUFFERUSAGE_INDIRECT | SDL_GPU_BUFFERUSAGE_COMPUTE_STORAGE_READ | SDL_GPU_BUFFERUSAGE_COMPUTE_STORAGE_WRITE;
        const bool isShared = use == BufferUse::SHARED;
        const SDL_GPUBufferCreateInfo info{ isShared ? SHARED : use == BufferUse::INDICES ? SDL_GPU_BUFFERUSAGE_INDEX : SDL_GPU_BUFFERUSAGE_VERTEX, (Uint32)size, 0 };
        SDL_GPUBuffer* pBuffer = SDL_CreateGPUBuffer(gpu.pDevice, &info);
        if (pBuffer == nullptr)
        {
            warn("Couldn't make a buffer");
            return 0;
        }
        const unsigned int id = nextId();
        CORE_ASSERT(id != 0);
        gpu.buffers[id] = { pBuffer, size, 0, isShared };
        if (pData != nullptr)
        {
            updateBuffer(id, pData, size, 0);
        }
        return id;
    }

    void release(const Buffer& buffer)
    {
        Device& gpu = device();
        CORE_ASSERT(buffer.pBuffer != nullptr);
        CORE_ASSERT(gpu.pDevice != nullptr);
        if (buffer.lastUse == gpu.batch)
        {
            gpu.oldBuffers.push_back(buffer.pBuffer);
            return;
        }
        std::erase_if(gpu.bufferCopies, [&buffer](const BufferCopy& copy) { return copy.to.buffer == buffer.pBuffer; });
        SDL_ReleaseGPUBuffer(gpu.pDevice, buffer.pBuffer);
    }

    void freeBuffer(unsigned int id)
    {
        Device& gpu = device();
        const Buffer* pBuffer = findBuffer(id);
        if (pBuffer == nullptr)
        {
            return;
        }
        CORE_ASSERT(pBuffer->pBuffer != nullptr);
        release(*pBuffer);
        gpu.buffers.erase(id);
    }

    void updateBuffer(unsigned int id, const void* pData, std::size_t size, std::size_t offset)
    {
        Device& gpu = device();
        const Buffer* pBuffer = findBuffer(id);
        if (pBuffer == nullptr || pData == nullptr || size == 0 || !CORE_ASSERT(offset + size <= pBuffer->size))
        {
            return;
        }
        if (pBuffer->lastUse == gpu.batch)
        {
            // Something in this batch draws with the old data, so that goes to the card first
            submit(Wait::NO);
        }
        Chunk* pChunk = findRoom(gpu.uploads, gpu.spareUploads, size, ALIGNMENT);
        if (pChunk == nullptr)
        {
            return;
        }
        CORE_ASSERT(pChunk->pData != nullptr);
        std::memcpy(pChunk->pData + pChunk->used, pData, size);
        gpu.bufferCopies.push_back({ { pChunk->pTransfer, (Uint32)pChunk->used }, { pBuffer->pBuffer, (Uint32)offset, (Uint32)size } });
        pChunk->used += size;
    }

    Stream streamVertices(std::size_t size)
    {
        Device& gpu = device();
        if (gpu.pDevice == nullptr || !CORE_ASSERT(size > 0))
        {
            return {};
        }
        Chunk* pChunk = findRoom(gpu.streams, gpu.spareStreams, size, ALIGNMENT);
        if (pChunk == nullptr || !CORE_ASSERT(pChunk->buffer != 0))
        {
            return {};
        }
        const Stream stream{ pChunk->pData + pChunk->used, pChunk->buffer, pChunk->used };
        pChunk->used += size;
        return stream;
    }
}
