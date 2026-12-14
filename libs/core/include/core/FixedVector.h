#pragma once

#include <array>
#include <cstddef>

#include "Assert.h"

namespace core
{
    // A list with room for Capacity items inside itself, so filling it never allocates. For short lists made every frame.
    template<typename T, std::size_t Capacity>
    class FixedVector
    {
    public:
        static_assert(Capacity > 0, "A FixedVector needs room for something");

        // False, adding nothing, when it's full
        [[nodiscard]] bool push(const T& item)
        {
            if (!CORE_ASSERT(mSize < Capacity))
            {
                return false;
            }
            mItems[mSize] = item;
            mSize++;
            return true;
        }

        // Takes the last item off and returns it
        T pop()
        {
            if (!CORE_ASSERT(mSize > 0))
            {
                return T{};
            }
            mSize--;
            return mItems[mSize];
        }

        void clear() { mSize = 0; }

        // An index past the end gives the last slot rather than reading outside the list
        T& operator[](std::size_t index) { return mItems[CORE_ASSERT(index < mSize) ? index : Capacity - 1]; }
        const T& operator[](std::size_t index) const { return mItems[CORE_ASSERT(index < mSize) ? index : Capacity - 1]; }

        [[nodiscard]] std::size_t size() const { return mSize; }
        [[nodiscard]] bool empty() const { return mSize == 0; }
        [[nodiscard]] bool isFull() const { return mSize == Capacity; }
        static constexpr std::size_t capacity() { return Capacity; }

        [[nodiscard]] T* data() { return mItems.data(); }
        [[nodiscard]] const T* data() const { return mItems.data(); }
        [[nodiscard]] T* begin() { return mItems.data(); }
        [[nodiscard]] T* end() { return mItems.data() + mSize; }
        [[nodiscard]] const T* begin() const { return mItems.data(); }
        [[nodiscard]] const T* end() const { return mItems.data() + mSize; }

    private:
        std::array<T, Capacity> mItems{};
        std::size_t mSize = 0;
    };
}
