#include "core/MemoryTracker.h"

#include <algorithm>
#include <vector>

#include "core/Assert.h"

namespace core
{
    MemoryTracker& MemoryTracker::getInstance()
    {
        static MemoryTracker instance;
        return instance;
    }

    void MemoryTracker::addAllocation(void* ptr, std::size_t size)
    {
        std::lock_guard<std::mutex> lock(mMutex);
        CORE_ASSERT(ptr != nullptr);
        mAllocations[ptr] = AllocationRecord{ size, mNextOrder++ };
    }

    void MemoryTracker::removeAllocation(void* ptr)
    {
        std::lock_guard<std::mutex> lock(mMutex);
        mAllocations.erase(ptr);
    }

    std::size_t MemoryTracker::getNumAllocations() const
    {
        std::lock_guard<std::mutex> lock(mMutex);
        return mAllocations.size();
    }

    std::size_t MemoryTracker::getTotalBytes() const
    {
        std::lock_guard<std::mutex> lock(mMutex);
        std::size_t total = 0;
        for (const std::pair<void* const, AllocationRecord>& entry : mAllocations)
        {
            CORE_ASSERT(entry.first != nullptr);
            total += entry.second.size;
        }
        return total;
    }

    void MemoryTracker::reportAllocations(std::FILE* pFile) const
    {
        if (!CORE_ASSERT(pFile != nullptr))
        {
            return;
        }
        std::lock_guard<std::mutex> lock(mMutex);

        std::vector<std::pair<void*, AllocationRecord>> sorted(mAllocations.begin(), mAllocations.end());
        std::sort(sorted.begin(), sorted.end(), [](const std::pair<void*, AllocationRecord>& a, const std::pair<void*, AllocationRecord>& b)
        {
            return a.second.order < b.second.order;
        });

        CORE_ASSERT(sorted.size() <= mNextOrder);
        std::fprintf(pFile, "Tracked allocations still alive: %zu\n", sorted.size());
        for (const std::pair<void*, AllocationRecord>& entry : sorted)
        {
            std::fprintf(pFile, "  #%zu at %p, %zu bytes\n", entry.second.order, entry.first, entry.second.size);
        }
    }
}
