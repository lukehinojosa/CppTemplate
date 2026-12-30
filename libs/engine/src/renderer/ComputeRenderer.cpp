#include <array>
#include <vector>

#include <core/Assert.h>
#include <renderer/Graphics.h>

#include "engine/Graphics.h"

namespace engine::graphics
{
    bool hasCompute()
    {
        return renderer::isOpen();
    }

    unsigned int makeComputeShader(const char* pText)
    {
        return renderer::makeComputeShader(pText);
    }

    void freeComputeShader(unsigned int shader)
    {
        renderer::freeComputeShader(shader);
    }

    bool setComputeValue(unsigned int shader, const char* pName, const void* pItems, std::size_t itemSize, int count)
    {
        return renderer::setComputeValue(shader, pName, pItems, itemSize, count);
    }

    bool giveBuffer(unsigned int shader, const char* pName, unsigned int buffer)
    {
        return renderer::giveBuffer(shader, pName, buffer);
    }

    bool giveTexture(unsigned int shader, const char* pName, unsigned int texture)
    {
        return renderer::giveTexture(shader, pName, texture);
    }

    bool givePicture(unsigned int shader, const char* pName, unsigned int picture)
    {
        return renderer::givePicture(shader, pName, picture);
    }

    void compute(unsigned int shader, const std::array<std::uint32_t, 3>& threads)
    {
        renderer::compute(shader, threads);
    }

    unsigned int makeSharedBuffer(const void* pData, std::size_t size)
    {
        if (!CORE_ASSERT(size > 0) || !CORE_ASSERT(renderer::isOpen()))
        {
            return 0;
        }
        const std::vector<unsigned char> zeros(pData == nullptr ? size : 0);
        return renderer::makeBuffer(renderer::BufferUse::SHARED, pData != nullptr ? pData : zeros.data(), size);
    }

    void updateSharedBuffer(unsigned int buffer, const void* pData, std::size_t offset, std::size_t size)
    {
        renderer::updateBuffer(buffer, pData, size, offset);
    }

    void freeSharedBuffer(unsigned int buffer)
    {
        renderer::freeBuffer(buffer);
    }

    unsigned int makeComputePicture(Part size, Colors colors)
    {
        return makeUpscaled(size, colors);
    }

    void freeComputePicture(unsigned int picture)
    {
        renderer::freeTexture(picture);
    }

    unsigned int makeBufferReader(std::size_t size)
    {
        return renderer::makeBufferReader(size);
    }

    void freeBufferReader(unsigned int reader)
    {
        renderer::freeBufferReader(reader);
    }

    bool startReadingBuffer(unsigned int reader, unsigned int buffer, std::size_t offset, std::size_t size)
    {
        return renderer::startReadingBuffer(reader, buffer, offset, size);
    }

    bool finishReadingBuffer(unsigned int reader, std::size_t size, bool waits, const std::function<void(const void* pFound)>& take)
    {
        return renderer::finishReadingBuffer(reader, size, waits, take);
    }

    void drawCounted(unsigned int vertexArray, unsigned int counts, std::size_t offset)
    {
        renderer::drawCounted(vertexArray, counts, offset);
    }
}
