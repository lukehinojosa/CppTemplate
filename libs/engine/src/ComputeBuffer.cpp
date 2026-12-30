#include "engine/ComputeBuffer.h"

#include <algorithm>
#include <cstring>
#include <utility>

#include <raylib.h>

#include "core/Assert.h"
#include "engine/Graphics.h"
#include "engine/Parallel.h"

namespace engine
{
    ComputeBuffer::ComputeBuffer(std::size_t count, std::size_t itemSize, const void* pData) : mCount(count), mItemSize(itemSize)
    {
        if (!CORE_ASSERT(IsWindowReady()) || !CORE_ASSERT(count > 0 && itemSize > 0) || !graphics::hasCompute())
        {
            return;
        }
        CORE_ASSERT(itemSize % 4 == 0);
        mId = graphics::makeSharedBuffer(pData, count * itemSize);
    }

    ComputeBuffer::~ComputeBuffer()
    {
        if (mId != 0 && IsWindowReady())
        {
            graphics::freeBufferReader(mReader);
            graphics::freeSharedBuffer(mId);
        }
    }

    ComputeBuffer::ComputeBuffer(ComputeBuffer&& other) noexcept
    {
        *this = std::move(other);
    }

    ComputeBuffer& ComputeBuffer::operator=(ComputeBuffer&& other) noexcept
    {
        std::swap(mId, other.mId);
        std::swap(mReader, other.mReader);
        std::swap(mReaderSize, other.mReaderSize);
        std::swap(mAsked, other.mAsked);
        std::swap(mCount, other.mCount);
        std::swap(mItemSize, other.mItemSize);
        return *this;
    }

    void ComputeBuffer::write(const void* pData, std::size_t count, std::size_t itemSize, std::size_t first)
    {
        if (mId == 0 || count == 0 || !CORE_ASSERT(itemSize == mItemSize) || !CORE_ASSERT(first + count <= mCount))
        {
            return;
        }
        graphics::updateSharedBuffer(mId, pData, first * mItemSize, count * mItemSize);
    }

    void ComputeBuffer::ask(std::size_t first, std::size_t count)
    {
        const std::size_t size = count * mItemSize;
        if (mId == 0 || mAsked > 0 || !CORE_ASSERT(count > 0) || !CORE_ASSERT(first + count <= mCount))
        {
            return;
        }
        if (mReaderSize < size)
        {
            graphics::freeBufferReader(mReader);
            mReader = graphics::makeBufferReader(size);
            mReaderSize = size;
        }
        mAsked = graphics::startReadingBuffer(mReader, mId, first * mItemSize, size) ? size : 0;
    }

    bool ComputeBuffer::finish(void* pData, std::size_t size, bool waits)
    {
        constexpr std::size_t PART = 256 * 1024; // Bytes
        const auto take = [pData, size](const void* pFound)
        {
            parallelFor((int)((size + PART - 1) / PART), [pData, pFound, size](int first, int end)
            {
                const std::size_t from = (std::size_t)first * PART;
                std::memcpy(static_cast<unsigned char*>(pData) + from, static_cast<const unsigned char*>(pFound) + from, std::min((std::size_t)end * PART, size) - from);
            }, 4);
        };
        if (mAsked == 0 || !CORE_ASSERT(size <= mAsked) || !CORE_ASSERT(pData != nullptr) || !graphics::finishReadingBuffer(mReader, size, waits, take))
        {
            return false;
        }
        mAsked = 0;
        return true;
    }
}
