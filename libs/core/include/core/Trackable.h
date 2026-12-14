#pragma once

#include <cstddef>
#include <new>

namespace core
{
    // Inherit from this to have every heap allocation of the class recorded by MemoryTracker
    class Trackable
    {
    public:
        static void* operator new(std::size_t size);
        static void* operator new[](std::size_t size);
        static void operator delete(void* ptr);
        static void operator delete[](void* ptr);

        // Placement new is untracked, since the memory belongs to someone else (a MemoryManager, say)
        static void* operator new(std::size_t, void* where)
        {
            return where;
        }

        static void operator delete(void*, void*)
        {
        }
    };
}
