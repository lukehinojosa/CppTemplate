#pragma once

#include <cstddef>
#include <vector>

#include "Trackable.h"

namespace core
{
    using Byte = unsigned char;

    // A fixed number of equal-sized slots carved out of one block, handed out and returned in O(1)
    class MemoryPool : public Trackable
    {
    public:
        // objectSize is rounded up to a power of two so every slot stays aligned
        MemoryPool(unsigned int maxNumObjects, unsigned int objectSize);

        MemoryPool(const MemoryPool&) = delete;
        MemoryPool& operator=(const MemoryPool&) = delete;

        // Returns nullptr when every slot is in use
        // requestedSize is what the caller needs, for working out the waste; 0 means the whole slot
        [[nodiscard]] Byte* allocateObject(unsigned int requestedSize = 0);
        // Returns false, freeing nothing, unless ptr is a slot of this pool that is in use
        [[nodiscard]] bool freeObject(Byte* ptr);

        // Marks every slot free again without releasing the block
        void reset();

        [[nodiscard]] bool contains(const Byte* ptr) const;

        unsigned int getMaxObjectSize() const { return mObjectSize; }
        unsigned int getMaxNumObjects() const { return mMaxNumObjects; }
        unsigned int getNumFreeObjects() const { return (unsigned int)mFreeList.size(); }
        unsigned int getTotalMemory() const { return mObjectSize * mMaxNumObjects; }
        unsigned int getTotalRequested() const { return mTotalRequested; } // By the slots in use

    private:
        unsigned int mMaxNumObjects = 0;
        unsigned int mObjectSize = 0;
        unsigned int mTotalRequested = 0;
        std::vector<Byte> mMemory;
        std::vector<Byte*> mFreeList;
        std::vector<unsigned int> mRequestedSizes; // One per slot, 0 while it is free
    };
}
