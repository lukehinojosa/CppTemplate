#include "core/MemoryPool.h"

#include <bit>

#include "core/Assert.h"

namespace core
{
    MemoryPool::MemoryPool(unsigned int maxNumObjects, unsigned int objectSize)
        : mMaxNumObjects(maxNumObjects)
        , mObjectSize(std::bit_ceil(objectSize < 1u ? 1u : objectSize))
    {
        CORE_ASSERT(maxNumObjects > 0);
        mMemory.resize((std::size_t)mObjectSize * mMaxNumObjects);
        reset();
    }

    Byte* MemoryPool::allocateObject(unsigned int requestedSize)
    {
        if (mFreeList.empty() || !CORE_ASSERT(requestedSize <= mObjectSize))
        {
            return nullptr;
        }
        Byte* ptr = mFreeList.back();
        if (!CORE_ASSERT(contains(ptr)))
        {
            return nullptr;
        }
        mFreeList.pop_back();
        const unsigned int size = requestedSize > 0 ? requestedSize : mObjectSize;
        mRequestedSizes[(std::size_t)(ptr - mMemory.data()) / mObjectSize] = size;
        mTotalRequested += size;
        return ptr;
    }

    bool MemoryPool::freeObject(Byte* ptr)
    {
        if (ptr == nullptr || !CORE_ASSERT(contains(ptr)))
        {
            return false;
        }
        const std::size_t offset = (std::size_t)(ptr - mMemory.data());
        unsigned int& requested = mRequestedSizes[offset / mObjectSize];
        if (!CORE_ASSERT(offset % mObjectSize == 0) || !CORE_ASSERT(requested > 0))
        {
            return false; // Not the start of a slot, or freed already
        }
        mTotalRequested -= requested;
        requested = 0;
        mFreeList.push_back(ptr);
        return true;
    }

    void MemoryPool::reset()
    {
        mTotalRequested = 0;
        mRequestedSizes.assign(mMaxNumObjects, 0);
        mFreeList.clear();
        mFreeList.reserve(mMaxNumObjects);
        // Pushed in reverse so the first allocation gets the lowest address
        for (unsigned int i = mMaxNumObjects; i > 0; i--)
        {
            mFreeList.push_back(mMemory.data() + (std::size_t)(i - 1) * mObjectSize);
        }
        CORE_ASSERT(mFreeList.size() == mMaxNumObjects);
    }

    bool MemoryPool::contains(const Byte* ptr) const
    {
        return ptr >= mMemory.data() && ptr < mMemory.data() + mMemory.size();
    }
}
