#pragma once

#include <cstddef>
#include <cstdint>
#include <vector>

namespace cyclone
{
    // A small hash table from keys to numbers. Unlike std::unordered_map it keeps its memory when cleared, so one
    // that's refilled every frame stops allocating once it's big enough.
    class KeyTable
    {
    public:
        static constexpr int NONE = -1;

        // The number stored for key, or NONE
        [[nodiscard]] int find(std::uint64_t key) const;

        // Stores a number, replacing what was there. It can't be NONE.
        void set(std::uint64_t key, int value);

        // Does nothing if the key isn't there
        void erase(std::uint64_t key);

        void clear();

        // Makes room for this many keys, so adding up to that many never allocates
        void reserve(int keys);

        [[nodiscard]] int size() const { return count; }

    private:
        struct Slot
        {
            std::uint64_t key = 0;
            int value = NONE;
        };

        [[nodiscard]] std::size_t slotFor(std::uint64_t key) const;
        void resizeTo(std::size_t size);

        std::vector<Slot> slots; // A power of two of them, never more than half full
        std::vector<Slot> oldSlots; // Only used while growing
        int count = 0;
    };
}
