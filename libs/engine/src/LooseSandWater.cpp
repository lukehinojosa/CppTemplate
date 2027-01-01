#include "engine/LooseSand.h"

#include <algorithm>
#include <cmath>

#include <core/Assert.h>

// What water does to sand: it slides far more easily under it, and goes along with what flows over it
namespace engine
{
    namespace
    {
        constexpr std::uint8_t WET = 255;
        constexpr int LEAST = 4; // Units, as less isn't worth carrying
        constexpr float MOST = 0.0025f; // Metres at once, as more would swing up and down
        constexpr float LOOSE = 100.0f; // How much further than LEAST_MOVED sand is moved until all of it goes along
        constexpr int FADES = 8; // How much less the next point is
    }

    void LooseSand::soak(std::size_t which, const Spots& under)
    {
        CORE_ASSERT(which < mTiles.size());
        mSoaked.resize(mTiles.size());
        const Spots fresh = under & ~mSoaked[which];
        mSoaked[which] = under;
        if (fresh.none())
        {
            return;
        }
        Slot& slot = mTiles[which];
        const Grains& grains = slot.pTile->grains;
        const auto isDry = [&grains, &fresh](std::size_t i) { return fresh[i] && grains[i].loose > 0 && grains[i].damp < WET; };
        bool isAnyDry = false;
        for (std::size_t i = 0; i < grains.size() && !isAnyDry; i++)
        {
            isAnyDry = isDry(i);
        }
        if (isAnyDry)
        {
            Tile& tile = change(slot);
            for (std::size_t i = 0; i < tile.grains.size(); i++)
            {
                tile.grains[i].damp = fresh[i] ? WET : tile.grains[i].damp;
            }
            noteChanged(slot);
            mVersion++;
        }
        slot.quiet = std::min(slot.quiet, 1); // As what held may slide now
        CORE_ASSERT(mSoaked.size() == mTiles.size());
    }

    // Those that share a corner with it on the lower sides are drawn along with it, so they'd have to be made
    bool LooseSand::isAmongTiles(GroundPoint point) const
    {
        const GroundPoint tile = findTile(point);
        const int left = point.x == tile.x * TILE ? 1 : 0;
        const int up = point.z == tile.z * TILE ? 1 : 0;
        CORE_ASSERT(mpGround != nullptr);
        return findSlot(tile) >= 0 && findSlot({ tile.x - left, tile.z }) >= 0 && findSlot({ tile.x, tile.z - up }) >= 0 && findSlot({ tile.x - left, tile.z - up }) >= 0;
    }

    LooseSand::Grain& LooseSand::readGrain(GroundPoint point)
    {
        const int slot = findSlot(findTile(point));
        CORE_ASSERT(slot >= 0);
        CORE_ASSERT(mTiles[(std::size_t)slot].pTile != nullptr);
        return mTiles[(std::size_t)slot].pTile->grains[findIn(point)];
    }

    // As little as this takes along each time, sliding and drawing wait until it's enough to matter
    LooseSand::Load LooseSand::washOver(GroundPoint from, GroundPoint to, std::int32_t amount)
    {
        const std::array<int, 2> slots = { findSlot(findTile(from)), findSlot(findTile(to)) };
        CORE_ASSERT(slots[0] >= 0 && slots[1] >= 0);
        const std::array<Noticed, 2> before = { mTiles[(std::size_t)slots[0]].noticed, mTiles[(std::size_t)slots[1]].noticed };
        const std::array<int, 2> quiet = { mTiles[(std::size_t)slots[0]].quiet, mTiles[(std::size_t)slots[1]].quiet };
        Load load = takeFrom(from, amount);
        load.damp = WET;
        putOn(to, load);
        for (std::size_t i = 0; i < slots.size(); i++)
        {
            Slot& slot = mTiles[(std::size_t)slots[i]];
            slot.noticed = before[i];
            slot.quiet = quiet[i];
            slot.washed = std::max(slot.washed, load.amount);
        }
        CORE_ASSERT(load.amount <= amount);
        return load;
    }

    float LooseSand::wash(GroundPoint point, Vector2 heights)
    {
        CORE_ASSERT(std::isfinite(heights.x + heights.y));
        if (!isAmongTiles(point) || !isLoose(point))
        {
            return 0.0f;
        }
        const Slot& slot = mTiles[(std::size_t)findSlot(findTile(point))];
        const int moved = slot.pTile->grains[findIn(point)].moved;
        const float loose = std::clamp((float)(moved - LEAST_MOVED) / LOOSE, 0.0f, 1.0f);
        const std::array<float, 2> each = { heights.x * loose, heights.y * loose };
        std::int64_t went = 0;
        for (std::size_t i = 0; i < each.size(); i++)
        {
            const std::int32_t amount = (std::int32_t)((double)std::min(std::abs(each[i]), MOST) / UNIT);
            const int way = each[i] > 0.0f ? 1 : -1;
            const GroundPoint to = { point.x + (i == 0 ? way : 0), point.z + (i == 1 ? way : 0) };
            if (amount >= LEAST && isAmongTiles(to) && isLoose(to) && hasRoom(to))
            {
                const int before = readGrain(to).moved;
                const Load load = washOver(point, to, amount);
                readGrain(to).moved = (std::uint8_t)std::max(before, moved - FADES);
                readGrain(point).moved = (std::uint8_t)moved;
                went += load.amount;
            }
        }
        mVersion += went > 0 ? 1 : 0;
        const double metres = (double)went * UNIT * (double)mCell * (double)mCell;
        mMoved += metres;
        CORE_ASSERT(went >= 0);
        return (float)metres;
    }
}
