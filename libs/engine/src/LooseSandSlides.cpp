#include "engine/LooseSand.h"

#include <algorithm>
#include <cmath>
#include <utility>

#include <core/Assert.h>

#include "LooseSandWork.h"
#include "engine/Parallel.h"

// How sand slides: each point gives what's too high to the lower ones around it, all at once
namespace engine
{
    namespace
    {
        constexpr int ROUNDS = 2; // In each step
        constexpr int WORTH_SPLITTING = 2; // Tiles, as waking the other threads takes as long as several of them
        constexpr int LEAST = 8; // Units, as less isn't worth moving
        constexpr int DRY_EVERY = 340; // Steps
        constexpr int DRIES_BY = 16; // Of 255
        constexpr std::int32_t WALL = 1 << 30; // How high firm ground looks, so that nothing slides there
        constexpr int ONLY_RECEIVES = -2; // For Slot::work
        constexpr std::array<GroundPoint, 8> BESIDE = { { { 1, 0 }, { -1, 0 }, { 0, 1 }, { 0, -1 }, { 1, 1 }, { 1, -1 }, { -1, 1 }, { -1, -1 } } };

        // Sand isn't the same everywhere, and the same limit would slide in straight lines
        std::int32_t vary(std::int32_t limit, GroundPoint point)
        {
            const std::uint32_t mixed = ((std::uint32_t)point.x * 73856093u) ^ ((std::uint32_t)point.z * 19349663u);
            const std::int32_t by = 241 + (std::int32_t)(((mixed * 2654435761u) >> 20) & 31u);
            CORE_ASSERT(limit >= 0);
            return (std::int32_t)((std::int64_t)limit * by / 256);
        }

        // The way across a square is longer
        std::int32_t lengthen(std::int32_t limit, std::size_t way)
        {
            return way < 4 ? limit : (std::int32_t)((std::int64_t)limit * 92682 / 65536);
        }

        // Which of the nine tiles around one a place is in, counted from its own corner
        int findSide(GroundPoint place)
        {
            constexpr int WIDE = LooseSand::TILE;
            return (place.z < 0 ? 0 : place.z < WIDE ? 3 : 6) + (place.x < 0 ? 0 : place.x < WIDE ? 1 : 2);
        }

        struct Steepness
        {
            std::int32_t drop = 0; // Over one point, straight down whichever way that is
            float along = 1.0f; // How much of that the steepest of the eight ways has
        };

        // Straight down is mostly between two of the ways, and looking at only those would make every heap eight-sided
        Steepness findSteepness(const std::array<std::int32_t, BESIDE.size()>& drops)
        {
            constexpr std::array<std::array<std::size_t, 2>, 8> BETWEEN = { { { 0, 4 }, { 0, 5 }, { 1, 6 }, { 1, 7 }, { 2, 4 }, { 2, 6 }, { 3, 5 }, { 3, 7 } } };
            float steepest = 0.0f;
            float straight = 0.0f;
            for (const std::array<std::size_t, 2>& ways : BETWEEN)
            {
                const float ahead = (float)drops[ways[0]];
                const float across = (float)drops[ways[1]];
                const float aside = std::clamp(across - ahead, 0.0f, ahead);
                straight = std::max({ straight, ahead, across * 0.70711f });
                steepest = std::max({ steepest, ahead * ahead + aside * aside, across * across * 0.5f });
            }
            steepest = std::sqrt(steepest);
            CORE_ASSERT(steepest >= 0.0f);
            return { (std::int32_t)steepest, steepest > 0.0f ? std::min(straight / steepest, 1.0f) : 1.0f };
        }
    }

    void LooseSand::step()
    {
        CORE_ASSERT(mpGround != nullptr);
        for (Slot& slot : mTiles)
        {
            slot.quiet = slot.coverMark != slot.lastMark ? 0 : slot.quiet; // As what leaned on something may slide now
            slot.coversSeen += slot.coverMark != slot.lastMark ? 1u : 0u;
            slot.quiet = slot.washed > 0 && noteMoved(slot, slot.washed) ? 0 : slot.quiet; // It got steeper by enough
            slot.washed = 0;
        }
        for (int i = 0; i < ROUNDS; i++)
        {
            slide();
        }
        mSteps++;
        if (mSteps % DRY_EVERY == 0)
        {
            dry();
        }
        CORE_ASSERT(mPlaces.size() >= mTiles.size());
    }

    void LooseSand::slide()
    {
        mBusy.clear();
        for (std::size_t i = 0; i < mTiles.size(); i++)
        {
            Slot& slot = mTiles[i];
            slot.work = slot.quiet < QUIET ? (int)mBusy.size() : -1;
            slot.quiet < QUIET ? mBusy.push_back((int)i) : void();
        }
        if (mBusy.empty())
        {
            return;
        }
        while (mWork.size() < mBusy.size()) // Bounded: one more each time
        {
            mWork.push_back(std::make_unique<Work>());
        }
        parallelFor((int)mBusy.size(), [this](int first, int end)
        {
            for (int i = first; i < end; i++)
            {
                const std::size_t which = (std::size_t)mBusy[(std::size_t)i];
                const Slot& slot = mTiles[which];
                mWork[(std::size_t)i]->pSoaked = which < mSoaked.size() && mSoaked[which].any() ? &mSoaked[which] : nullptr;
                gatherAround(slot, *mWork[(std::size_t)i]);
                giveAway(slot, *mWork[(std::size_t)i]);
            }
        }, WORTH_SPLITTING);
        findReached();
        parallelFor((int)mReached.size(), [this](int first, int end)
        {
            for (int i = first; i < end; i++)
            {
                receive(mTiles[(std::size_t)mReached[(std::size_t)i]]);
            }
        }, WORTH_SPLITTING);
        std::int64_t moved = 0;
        for (const int which : mReached)
        {
            moved += std::exchange(mTiles[(std::size_t)which].moved, 0);
        }
        if (moved > 0)
        {
            mVersion++;
            mMoved += (double)moved * UNIT * (double)mCell * (double)mCell;
            openEdges();
        }
        CORE_ASSERT(mReached.size() >= mBusy.size());
    }

    void LooseSand::gatherAround(const Slot& slot, Work& work) const
    {
        work.arriving.fill(0);
        work.dampArriving.fill(0);
        work.leaving.fill({});
        work.covers.fill(OPEN);
        work.slips.reset();
        work.reached = 0;
        work.wakes = 0;
        for (int i = 0; i < REACH * REACH; i++)
        {
            const std::size_t bed = findPlace(i % REACH, i / REACH, AROUND);
            work.heights[(std::size_t)i] = slot.pBed->heights[bed];
            work.firm[(std::size_t)i] = slot.pBed->firm[bed];
        }
        for (int i = 0; i < 9; i++)
        {
            const GroundPoint aside = { i % 3 - 1, i / 3 - 1 };
            const int found = findSlot({ slot.place.x + aside.x, slot.place.z + aside.z });
            if (found < 0)
            {
                continue;
            }
            const Slot& other = mTiles[(std::size_t)found];
            const Covers* pCovers = other.covers >= 0 ? mCovers[(std::size_t)other.covers].get() : nullptr;
            for (int z = std::max(aside.z * TILE, -1); z < std::min((aside.z + 1) * TILE, REACH - 1); z++)
            {
                for (int x = std::max(aside.x * TILE, -1); x < std::min((aside.x + 1) * TILE, REACH - 1); x++)
                {
                    const std::size_t from = (std::size_t)((z - aside.z * TILE) * TILE + x - aside.x * TILE);
                    const std::size_t to = findPlace(x + 1, z + 1, REACH);
                    work.heights[to] = other.pTile->grains[from].height;
                    work.covers[to] = pCovers != nullptr ? (*pCovers)[from] : OPEN;
                }
            }
        }
        for (std::size_t i = 0; i < work.heights.size(); i++)
        {
            work.heights[i] = work.firm[i] ? WALL : work.heights[i];
        }
        CORE_ASSERT(slot.pBed != nullptr);
    }

    void LooseSand::giveAway(const Slot& slot, Work& work) const
    {
        const std::int32_t least = (work.pSoaked != nullptr ? mSoakedSliding : std::min(mSliding.front(), mSliding.back())) / 5 * 4; // No sand slides on less than this
        const std::int32_t leastAcross = lengthen(least, 4);
        for (int i = 0; i < TILE * TILE; i++)
        {
            const int here = (i / TILE + 1) * REACH + i % TILE + 1;
            const std::int32_t* pHere = &work.heights[(std::size_t)here];
            const std::int32_t beside = *pHere - std::min(std::min(pHere[1], pHere[-1]), std::min(pHere[REACH], pHere[-REACH]));
            const std::int32_t across = *pHere - std::min(std::min(pHere[REACH + 1], pHere[REACH - 1]), std::min(pHere[1 - REACH], pHere[-1 - REACH]));
            if ((beside > least || across > leastAcross) && !work.firm[(std::size_t)here])
            {
                giveAwayAt(i, std::max(beside, across / 4 * 3), slot, work);
            }
        }
        if (slot.quiet == 0) // One that was only woken doesn't, or two would keep each other awake
        {
            lookBeside(work);
        }
        CORE_ASSERT(work.reached < 512 && work.wakes < 512);
    }

    // Those in other tiles that lean on something that has gone
    void LooseSand::lookBeside(Work& work) const
    {
        const std::int32_t least = vary(mStill.front(), {}) / 5 * 4;
        for (int i = 0; i < TILE * 4; i++)
        {
            const int along = i % TILE;
            const int side = i / TILE;
            const GroundPoint place = { side == 0 ? 0 : side == 1 ? TILE - 1 : along, side == 2 ? 0 : side == 3 ? TILE - 1 : along };
            const std::size_t here = findPlace(place.x + 1, place.z + 1, REACH);
            for (std::size_t j = 0; j < BESIDE.size(); j++)
            {
                const GroundPoint to = { place.x + BESIDE[j].x, place.z + BESIDE[j].z };
                const std::size_t there = findPlace(place.x + 1 + BESIDE[j].x, place.z + 1 + BESIDE[j].z, REACH);
                const bool isLeaning = work.heights[there] - work.heights[here] > least && !work.firm[there] && !work.firm[here];
                work.wakes |= isLeaning ? 1u << (unsigned)findSide(to) : 0u;
            }
        }
        CORE_ASSERT(least >= 0);
    }

    void LooseSand::giveAwayAt(int point, std::int32_t most, const Slot& slot, Work& work) const
    {
        const GroundPoint place = { point % TILE, point / TILE };
        const std::size_t here = findPlace(place.x + 1, place.z + 1, REACH);
        const Grain& grain = slot.pTile->grains[(std::size_t)point];
        const bool hasLayer = grain.loose > THIN_LAYER;
        const std::size_t damp = hasLayer ? grain.damp : 255;
        const GroundPoint whole = { slot.place.x * TILE + place.x, slot.place.z * TILE + place.z };
        const bool isSoaked = work.pSoaked != nullptr && (*work.pSoaked)[(std::size_t)point];
        const std::int32_t sliding = vary(isSoaked ? mSoakedSliding : mSliding[damp], whole);
        const std::int32_t limit = slot.pTile->slips[(std::size_t)point] ? sliding : vary(isSoaked ? mSoakedStill : mStill[damp], whole);
        if (most + most / 12 <= limit) // As it can't be steeper than that whichever way it goes
        {
            return;
        }
        std::array<std::int32_t, BESIDE.size()> drops{};
        for (std::size_t i = 0; i < BESIDE.size(); i++)
        {
            const std::size_t there = findPlace(place.x + 1 + BESIDE[i].x, place.z + 1 + BESIDE[i].z, REACH);
            drops[i] = std::max(0, work.heights[here] - work.heights[there]);
        }
        const Steepness steepness = findSteepness(drops);
        if (steepness.drop <= limit)
        {
            return;
        }
        work.slips[(std::size_t)point] = true;
        const std::int32_t allowed = (std::int32_t)((float)sliding * steepness.along);
        const std::int32_t allowedAcross = lengthen(allowed, 4);
        std::array<std::int32_t, BESIDE.size()> over{};
        std::int64_t sum = 0;
        most = 0;
        for (std::size_t i = 0; i < BESIDE.size(); i++)
        {
            const std::size_t there = findPlace(place.x + 1 + BESIDE[i].x, place.z + 1 + BESIDE[i].z, REACH);
            const std::int32_t room = work.covers[there] == OPEN ? OPEN : std::max(0, (work.covers[there] - work.heights[there]) / 4);
            over[i] = std::clamp(drops[i] - (i < 4 ? allowed : allowedAcross), 0, room);
            sum += over[i];
            most = std::max(most, over[i]);
        }
        const std::int32_t floor = slot.pBed->heights[findPlace(place.x + 1, place.z + 1, AROUND)] - (std::int32_t)((double)mSettings.depth / UNIT);
        std::int32_t gives = std::min(most / 10 * 7, work.heights[here] - floor);
        const bool isWallSteady = !isSoaked && hasLayer && steepness.drop <= mSliding[255];
        gives = isWallSteady ? std::min(gives, (std::int32_t)grain.loose * LAYER) : gives; // What's under it stays
        if (gives >= LEAST)
        {
            share(point, gives, over, sum, work, grain);
        }
    }

    void LooseSand::share(int point, std::int32_t gives, const Ways& over, std::int64_t sum, Work& work, Grain left)
    {
        const GroundPoint place = { point % TILE, point / TILE };
        const std::int32_t mixed = take(left, gives).damp;
        std::int32_t given = 0;
        const float each = (float)gives / (float)sum;
        CORE_ASSERT(sum > 0);
        for (std::size_t i = 0; i < BESIDE.size(); i++)
        {
            const std::int32_t part = std::min((std::int32_t)((float)over[i] * each), gives - given);
            const GroundPoint to = { place.x + BESIDE[i].x, place.z + BESIDE[i].z };
            const std::size_t there = findPlace(to.x + 1, to.z + 1, REACH);
            work.arriving[there] += part;
            work.dampArriving[there] += (std::int64_t)part * mixed;
            work.reached |= part > 0 ? 1u << (unsigned)findSide(to) : 0u;
            given += part;
        }
        work.leaving[(std::size_t)point] = { given, mixed };
        CORE_ASSERT(given <= gives);
    }

    void LooseSand::findReached()
    {
        mReached = mBusy;
        for (std::size_t i = 0; i < mBusy.size(); i++)
        {
            const GroundPoint place = mTiles[(std::size_t)mBusy[i]].place;
            const unsigned reached = mWork[i]->reached;
            const unsigned wakes = mWork[i]->wakes & ~reached;
            for (int j = 0; j < 9 && (reached | wakes) != 0; j++)
            {
                const unsigned bit = 1u << (unsigned)j;
                if (j == 4 || ((reached | wakes) & bit) == 0)
                {
                    continue;
                }
                const int slot = openTile({ place.x + j % 3 - 1, place.z + j / 3 - 1 });
                if ((wakes & bit) != 0)
                {
                    int& quiet = mTiles[(std::size_t)slot].quiet;
                    quiet = quiet >= QUIET ? 1 : quiet;
                    continue;
                }
                if (mTiles[(std::size_t)slot].work == -1)
                {
                    mTiles[(std::size_t)slot].work = ONLY_RECEIVES;
                    mReached.push_back(slot);
                }
            }
        }
        CORE_ASSERT(mReached.size() <= mTiles.size());
    }

    void LooseSand::receiveFrom(const Work& work, GroundPoint from, std::array<Load, (std::size_t)TILE * TILE>& arrived) const
    {
        for (int z = std::max(from.z * TILE - 1, 0); z < std::min((from.z + 1) * TILE + 1, TILE); z++)
        {
            for (int x = std::max(from.x * TILE - 1, 0); x < std::min((from.x + 1) * TILE + 1, TILE); x++)
            {
                const std::size_t there = findPlace(x - from.x * TILE + 1, z - from.z * TILE + 1, REACH);
                Load& load = arrived[findPlace(x, z, TILE)];
                const std::int32_t both = load.amount + work.arriving[there];
                load.damp = both > 0 ? (std::int32_t)(((std::int64_t)load.amount * load.damp + work.dampArriving[there]) / both) : 0;
                load.amount = both;
            }
        }
        CORE_ASSERT(from.x >= -1 && from.x <= 1 && from.z >= -1 && from.z <= 1);
    }

    void LooseSand::receive(Slot& slot) const
    {
        std::array<Load, (std::size_t)TILE * TILE> arrived{};
        for (int i = 0; i < 9; i++)
        {
            const GroundPoint aside = { i % 3 - 1, i / 3 - 1 };
            const int found = findSlot({ slot.place.x + aside.x, slot.place.z + aside.z });
            const int work = found >= 0 ? mTiles[(std::size_t)found].work : -1;
            if (work >= 0 && (i == 4 || (mWork[(std::size_t)work]->reached & (1u << (unsigned)(8 - i))) != 0))
            {
                receiveFrom(*mWork[(std::size_t)work], aside, arrived);
            }
        }
        const Work* pOwn = slot.work >= 0 ? mWork[(std::size_t)slot.work].get() : nullptr;
        std::int64_t moved = 0;
        std::int32_t most = 0;
        for (std::size_t i = 0; i < arrived.size(); i++)
        {
            const std::int32_t left = pOwn != nullptr ? pOwn->leaving[i].amount : 0;
            moved += arrived[i].amount + left;
            most = std::max(most, std::abs(arrived[i].amount - left));
        }
        const bool isSlipping = pOwn != nullptr && pOwn->slips != slot.pTile->slips;
        if (moved == 0 && !isSlipping)
        {
            slot.quiet++;
            return;
        }
        const int quiet = slot.quiet + 1;
        Tile& tile = change(slot);
        slot.quiet = moved > 0 ? 0 : quiet;
        (void)noteMoved(slot, most);
        for (std::size_t i = 0; i < arrived.size() && moved > 0; i++)
        {
            Grain& grain = tile.grains[i];
            pOwn != nullptr && pOwn->leaving[i].amount > 0 ? void(take(grain, pOwn->leaving[i].amount)) : void();
            arrived[i].amount > 0 ? put(grain, arrived[i]) : void();
        }
        tile.slips = pOwn != nullptr ? pOwn->slips : tile.slips;
        slot.moved = moved;
        CORE_ASSERT(moved >= 0);
    }

    // The tiles before it draw its first row and column as well, so they have to be there once those change
    void LooseSand::openEdges()
    {
        for (std::size_t i = 0; i < mReached.size(); i++)
        {
            const GroundPoint place = mTiles[(std::size_t)mReached[i]].place;
            const Slot& slot = mTiles[(std::size_t)mReached[i]];
            if (slot.version != mVersion)
            {
                continue;
            }
            const Tile& tile = *slot.pTile;
            const Bed& bed = *slot.pBed;
            const auto isOther = [&tile, &bed](int x, int z) { return tile.grains[findPlace(x, z, TILE)].height != bed.heights[findPlace(x + 1, z + 1, AROUND)]; };
            bool isLeft = false;
            bool isUp = false;
            for (int j = 0; j < TILE; j++)
            {
                isLeft = isLeft || isOther(0, j);
                isUp = isUp || isOther(j, 0);
            }
            const bool isCorner = isOther(0, 0);
            isLeft && isInside({ place.x - 1, place.z }) ? void(openTile({ place.x - 1, place.z })) : void();
            isUp && isInside({ place.x, place.z - 1 }) ? void(openTile({ place.x, place.z - 1 })) : void();
            isCorner && isInside({ place.x - 1, place.z - 1 }) ? void(openTile({ place.x - 1, place.z - 1 })) : void();
        }
        CORE_ASSERT(mPlaces.size() >= mTiles.size());
    }

    void LooseSand::dry()
    {
        for (Slot& slot : mTiles)
        {
            const bool isDamp = slot.isDrying && std::any_of(slot.pTile->grains.begin(), slot.pTile->grains.end(), [](const Grain& grain) { return grain.damp > 0; });
            slot.isDrying = false;
            if (!isDamp)
            {
                continue;
            }
            for (Grain& grain : change(slot).grains)
            {
                grain.damp = (std::uint8_t)std::max(0, grain.damp - DRIES_BY);
            }
            noteChanged(slot);
        }
        mVersion++;
        CORE_ASSERT(mSteps > 0);
    }
}
