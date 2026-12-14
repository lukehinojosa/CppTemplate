#include "core/MemoryManager.h"

#include <algorithm>

#include "core/Assert.h"

namespace core
{
    bool MemoryManager::init(const std::vector<unsigned int>& sizes, const std::vector<unsigned int>& numSlots)
    {
        if (!CORE_ASSERT(!sizes.empty()) || !CORE_ASSERT(sizes.size() == numSlots.size()))
        {
            return false;
        }
        cleanup();
        mPools.reserve(sizes.size());
        for (std::size_t i = 0; i < sizes.size(); i++)
        {
            mPools.push_back(std::make_unique<MemoryPool>(numSlots[i], sizes[i]));
        }
        // Smallest first, so allocate() can take the first pool that fits
        std::sort(mPools.begin(), mPools.end(), [](const std::unique_ptr<MemoryPool>& pA, const std::unique_ptr<MemoryPool>& pB)
        {
            return pA->getMaxObjectSize() < pB->getMaxObjectSize();
        });
        return true;
    }

    void MemoryManager::cleanup()
    {
        mPools.clear();
        mNumAllocations = 0;
        mPeakAllocated = 0;
        mNumFailedAllocations = 0;
    }

    void MemoryManager::reset()
    {
        for (std::unique_ptr<MemoryPool>& pPool : mPools)
        {
            pPool->reset();
        }
        mNumAllocations = 0;
    }

    Byte* MemoryManager::allocate(unsigned int size)
    {
        if (!CORE_ASSERT(size > 0) || !CORE_ASSERT(!mPools.empty()))
        {
            return nullptr;
        }
        for (std::unique_ptr<MemoryPool>& pPool : mPools)
        {
            if (pPool->getMaxObjectSize() < size)
            {
                continue;
            }
            Byte* ptr = pPool->allocateObject(size);
            if (ptr != nullptr)
            {
                mNumAllocations++;
                mPeakAllocated = std::max(mPeakAllocated, getTotalAllocated());
                return ptr;
            }
        }
        mNumFailedAllocations++;
        return nullptr;
    }

    void MemoryManager::deallocate(Byte* ptr)
    {
        if (ptr == nullptr || !CORE_ASSERT(mNumAllocations > 0))
        {
            return;
        }
        bool isFreed = false;
        for (std::unique_ptr<MemoryPool>& pPool : mPools)
        {
            if (pPool->contains(ptr))
            {
                isFreed = pPool->freeObject(ptr);
                break;
            }
        }
        if (CORE_ASSERT(isFreed)) // Fails for a pointer that didn't come from this MemoryManager
        {
            mNumAllocations--;
        }
    }

    unsigned int MemoryManager::getTotalAllocated() const
    {
        unsigned int total = 0;
        for (const std::unique_ptr<MemoryPool>& pPool : mPools)
        {
            unsigned int numInUse = pPool->getMaxNumObjects() - pPool->getNumFreeObjects();
            CORE_ASSERT(numInUse <= pPool->getMaxNumObjects());
            total += numInUse * pPool->getMaxObjectSize();
        }
        return total;
    }

    unsigned int MemoryManager::getTotalCapacity() const
    {
        unsigned int total = 0;
        for (const std::unique_ptr<MemoryPool>& pPool : mPools)
        {
            total += pPool->getTotalMemory();
        }
        return total;
    }

    unsigned int MemoryManager::getTotalRequested() const
    {
        unsigned int total = 0;
        for (const std::unique_ptr<MemoryPool>& pPool : mPools)
        {
            total += pPool->getTotalRequested();
        }
        return total;
    }

    unsigned int MemoryManager::getTotalWaste() const
    {
        return getTotalAllocated() - getTotalRequested();
    }

    void MemoryManager::reportStats(std::FILE* pFile) const
    {
        if (!CORE_ASSERT(pFile != nullptr) || !CORE_ASSERT(getTotalRequested() <= getTotalAllocated()))
        {
            return;
        }
        const unsigned int capacity = getTotalCapacity();
        const unsigned int allocated = getTotalAllocated();
        const double percentUsed = capacity > 0 ? 100.0 * allocated / capacity : 0.0;
        std::fprintf(pFile, "Allocs: %u | Allocated: %u/%u bytes (%.2f%%) | Requested: %u | Waste: %u | Peak: %u | Failed: %u\n",
                     getNumAllocations(), allocated, capacity, percentUsed, getTotalRequested(), getTotalWaste(), mPeakAllocated, mNumFailedAllocations);
    }
}
