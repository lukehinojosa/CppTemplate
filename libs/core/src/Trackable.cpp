#include "core/Trackable.h"

#include "core/MemoryTracker.h"

namespace core
{
    void* Trackable::operator new(std::size_t size)
    {
        void* ptr = ::operator new(size);
        MemoryTracker::getInstance().addAllocation(ptr, size);
        return ptr;
    }

    void* Trackable::operator new[](std::size_t size)
    {
        void* ptr = ::operator new[](size);
        MemoryTracker::getInstance().addAllocation(ptr, size);
        return ptr;
    }

    void Trackable::operator delete(void* ptr)
    {
        MemoryTracker::getInstance().removeAllocation(ptr);
        ::operator delete(ptr);
    }

    void Trackable::operator delete[](void* ptr)
    {
        MemoryTracker::getInstance().removeAllocation(ptr);
        ::operator delete[](ptr);
    }
}
