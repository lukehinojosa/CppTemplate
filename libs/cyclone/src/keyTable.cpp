#include "keyTable.h"
#include <algorithm>
#include <bit>
#include <utility>
#include "core/Assert.h"

using namespace cyclone;

static const std::size_t kFirstSize = 64;

// Where a key is, or the empty slot where it would go
std::size_t KeyTable::slotFor(std::uint64_t key) const
{
    if (!CORE_ASSERT(!slots.empty()))
    {
        return 0;
    }
    const std::size_t mask = slots.size() - 1;
    std::uint64_t hash = (key ^ (key >> 32)) * 0x9E3779B97F4A7C15ull;
    hash ^= hash >> 29;
    std::size_t at = (std::size_t)hash & mask;
    for (std::size_t i = 0; i < slots.size() && slots[at].value != NONE && slots[at].key != key; i++)
    {
        at = (at + 1) & mask;
    }
    CORE_ASSERT(slots[at].value == NONE || slots[at].key == key);
    return at;
}

int KeyTable::find(std::uint64_t key) const
{
    return slots.empty() ? NONE : slots[slotFor(key)].value;
}

void KeyTable::set(std::uint64_t key, int value)
{
    if (!CORE_ASSERT(value != NONE))
    {
        return;
    }
    if ((std::size_t)(count + 1) * 2 > slots.size())
    {
        resizeTo(slots.empty() ? kFirstSize : slots.size() * 2);
    }
    Slot& slot = slots[slotFor(key)];
    count += slot.value == NONE ? 1 : 0;
    slot.key = key;
    slot.value = value;
    CORE_ASSERT((std::size_t)count * 2 <= slots.size());
}

void KeyTable::erase(std::uint64_t key)
{
    if (slots.empty())
    {
        return;
    }
    std::size_t hole = slotFor(key);
    if (slots[hole].value == NONE)
    {
        return;
    }
    slots[hole].value = NONE;
    count--;
    CORE_ASSERT(count >= 0);

    // Anything after it in the same run may have been pushed along by it, so put the run back in
    const std::size_t mask = slots.size() - 1;
    std::size_t at = (hole + 1) & mask;
    for (std::size_t i = 0; i < slots.size() && slots[at].value != NONE; i++)
    {
        const Slot moved = slots[at];
        slots[at].value = NONE;
        slots[slotFor(moved.key)] = moved;
        at = (at + 1) & mask;
    }
    CORE_ASSERT(slots[slotFor(key)].value == NONE);
}

void KeyTable::clear()
{
    if (count == 0)
    {
        return;
    }
    for (Slot& slot : slots)
    {
        slot.value = NONE;
    }
    count = 0;
}

void KeyTable::reserve(int keys)
{
    if (!CORE_ASSERT(keys >= 0))
    {
        return;
    }
    const std::size_t size = std::bit_ceil(std::max((std::size_t)keys * 2, kFirstSize));
    if (size > slots.size())
    {
        resizeTo(size);
    }
    CORE_ASSERT((std::size_t)keys * 2 <= slots.size());
}

void KeyTable::resizeTo(std::size_t size)
{
    if (!CORE_ASSERT(std::has_single_bit(size)) || !CORE_ASSERT(size > slots.size()))
    {
        return;
    }
    std::swap(oldSlots, slots);
    slots.assign(size, Slot());
    for (const Slot& slot : oldSlots)
    {
        if (slot.value != NONE)
        {
            slots[slotFor(slot.key)] = slot;
        }
    }
    CORE_ASSERT((std::size_t)count * 2 <= slots.size());
    oldSlots.clear();
}
