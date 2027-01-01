#include "engine/LooseSand.h"

#include <algorithm>
#include <cmath>
#include <numbers>

#include <core/Assert.h>

#include "LooseSandWork.h"

namespace engine
{
    namespace
    {
        constexpr float LEAST_SAND = 0.5f; // Of a square's paint, for it to be loose
        constexpr int ALL_DAMP = 255;
        constexpr std::int32_t ROOM = 6000; // Units that have to be free under something for sand to be pushed there
        constexpr std::int32_t NOTICED = 200; // Units that what's over it moves before sand beside it may slide again
        constexpr std::int32_t UNNOTICED = 100; // Units that something may be too deep without pushing, or a heap of things never rests
        constexpr std::int32_t PART = 1200; // Units of pushed sand that come down in one place
        constexpr int MOST_PARTS = 8;
        constexpr int FURTHEST_PUSH = 160; // Points

        int divideDown(int number, int by)
        {
            CORE_ASSERT(by > 0);
            return number >= 0 ? number / by : -((by - 1 - number) / by);
        }

        float findSlope(float dryDegrees, float dampDegrees, float damp)
        {
            constexpr float TO_RADIANS = std::numbers::pi_v<float> / 180.0f;
            CORE_ASSERT(dampDegrees < 90.0f);
            return std::lerp(std::tan(dryDegrees * TO_RADIANS), std::tan(dampDegrees * TO_RADIANS), damp);
        }
    }

    LooseSand::LooseSand() = default;
    LooseSand::~LooseSand() = default;

    void LooseSand::clear()
    {
        mTiles.clear();
        mSoaked.clear();
        std::fill(mPlaces.begin(), mPlaces.end(), -1);
        mCoversUsed = 0;
        mMoved = 0.0;
        mAdded = 0.0;
        mVersion++;
        CORE_ASSERT(mTiles.empty());
    }

    void LooseSand::lieOn(const PaintedGround& ground, const SandSettings& settings)
    {
        CORE_ASSERT(settings.apart > 0.0f);
        const bool isSame = mpGround != nullptr && settings == mSettings && ground.getAcross() == mpGround->getAcross();
        mpGround = &ground;
        if (isSame)
        {
            return;
        }
        clear();
        mSettings = settings;
        mPerSquare = std::clamp(1 << std::clamp((int)std::lround(std::log2(settings.apart * (float)TILE)), 0, 16), 8, TILE * 2);
        mTogether = std::max(1, mPerSquare / TILE);
        mCell = settings.apart / (float)mPerSquare;
        for (std::size_t i = 0; i < mStill.size(); i++)
        {
            const float damp = (float)i / (float)ALL_DAMP;
            mStill[i] = (std::int32_t)(findSlope(35.0f, 65.0f, damp) * mCell / (float)UNIT);
            mSliding[i] = (std::int32_t)(findSlope(31.0f, 60.0f, damp) * mCell / (float)UNIT);
        }
        mSoakedStill = (std::int32_t)(findSlope(25.0f, 25.0f, 0.0f) * mCell / (float)UNIT);
        mSoakedSliding = (std::int32_t)(findSlope(20.0f, 20.0f, 0.0f) * mCell / (float)UNIT);
        mFurthest = ground.getAcross() / 2 * mPerSquare / TILE + 2;
        mPlaces.assign((std::size_t)mFurthest * 2 * (std::size_t)mFurthest * 2, -1);
        CORE_ASSERT(mCell > 0.0f && mSliding[0] > 0);
    }

    void LooseSand::smoothen(const GroundArea& area)
    {
        const GroundArea points = { { area.lowest.x * mPerSquare, area.lowest.z * mPerSquare }, { area.highest.x * mPerSquare, area.highest.z * mPerSquare } };
        const auto isIn = [&points](const Slot& slot)
        {
            const GroundPoint low = { slot.place.x * TILE, slot.place.z * TILE };
            return points.touches({ low, { low.x + TILE, low.z + TILE } });
        };
        CORE_ASSERT(mPerSquare > 0);
        if (std::erase_if(mTiles, isIn) > 0)
        {
            mSoaked.clear();
            indexAll();
            mVersion++;
        }
        CORE_ASSERT(mPlaces.size() >= mTiles.size());
    }

    void LooseSand::indexAll()
    {
        std::fill(mPlaces.begin(), mPlaces.end(), -1);
        for (std::size_t i = 0; i < mTiles.size(); i++)
        {
            mPlaces[findInPlaces(mTiles[i].place)] = (int)i;
        }
        CORE_ASSERT(mPlaces.size() >= mTiles.size());
    }

    GroundPoint LooseSand::findTile(GroundPoint point)
    {
        return { divideDown(point.x, TILE), divideDown(point.z, TILE) };
    }

    std::size_t LooseSand::findIn(GroundPoint point)
    {
        const GroundPoint tile = findTile(point);
        const std::size_t in = (std::size_t)((point.z - tile.z * TILE) * TILE + point.x - tile.x * TILE);
        CORE_ASSERT(in < (std::size_t)TILE * TILE);
        return in;
    }

    std::size_t LooseSand::findInPlaces(GroundPoint tile) const
    {
        CORE_ASSERT(std::abs(tile.x) <= mFurthest && std::abs(tile.z) <= mFurthest);
        return findPlace(tile.x + mFurthest, tile.z + mFurthest, mFurthest * 2);
    }

    int LooseSand::findSlot(GroundPoint tile) const
    {
        const bool isIn = tile.x >= -mFurthest && tile.z >= -mFurthest && tile.x < mFurthest && tile.z < mFurthest;
        const int found = isIn ? mPlaces[findInPlaces(tile)] : -1;
        CORE_ASSERT(found < 0 || mTiles[(std::size_t)found].place == tile);
        return found;
    }

    bool LooseSand::isInside(GroundPoint tile) const
    {
        CORE_ASSERT(mpGround != nullptr);
        const int half = mpGround->getAcross() / 2 * mPerSquare;
        const int wide = mTogether * TILE;
        const GroundPoint low = { divideDown(tile.x, mTogether) * wide, divideDown(tile.z, mTogether) * wide };
        return low.x >= -half && low.z >= -half && low.x + wide <= half && low.z + wide <= half;
    }

    bool LooseSand::isLooseSquare(GroundPoint square) const
    {
        if (mpGround == nullptr || !isInside(findTile({ square.x * mPerSquare, square.z * mPerSquare })))
        {
            return false;
        }
        float least = 1.0f;
        for (int i = 0; i < 4; i++)
        {
            least = std::min(least, mpGround->getShares({ square.x + i % 2, square.z + i / 2 })[(std::size_t)GroundSurface::SAND]);
        }
        CORE_ASSERT(least >= 0.0f);
        return least >= LEAST_SAND;
    }

    bool LooseSand::isFirm(GroundPoint point) const
    {
        const GroundPoint square = { divideDown(point.x, mPerSquare), divideDown(point.z, mPerSquare) };
        const bool isOnX = square.x * mPerSquare == point.x;
        const bool isOnZ = square.z * mPerSquare == point.z;
        CORE_ASSERT(mPerSquare > 1);
        return !isLooseSquare(square) || (isOnX && !isLooseSquare({ square.x - 1, square.z })) || (isOnZ && !isLooseSquare({ square.x, square.z - 1 }))
            || (isOnX && isOnZ && !isLooseSquare({ square.x - 1, square.z - 1 }));
    }

    bool LooseSand::isLoose(GroundPoint point) const
    {
        const int slot = findSlot(findTile(point));
        if (slot < 0)
        {
            return !isFirm(point);
        }
        const Slot& found = mTiles[(std::size_t)slot];
        const std::size_t at = findPlace(point.x - found.place.x * TILE + 1, point.z - found.place.z * TILE + 1, AROUND);
        CORE_ASSERT(found.pBed != nullptr);
        return !found.pBed->firm[at];
    }

    GroundPoint LooseSand::findPoint(float x, float z) const
    {
        CORE_ASSERT(std::isfinite(x + z));
        return { (int)std::lround(x / mCell), (int)std::lround(z / mCell) };
    }

    std::int32_t LooseSand::readGroundHeight(GroundPoint point) const
    {
        CORE_ASSERT(mpGround != nullptr);
        return (std::int32_t)std::lround((double)mpGround->getHeightAt((float)point.x / (float)mPerSquare, (float)point.z / (float)mPerSquare) / UNIT);
    }

    std::int32_t LooseSand::readHeight(GroundPoint point) const
    {
        const int slot = findSlot(findTile(point));
        CORE_ASSERT(slot < (int)mTiles.size());
        return slot >= 0 ? mTiles[(std::size_t)slot].pTile->grains[findIn(point)].height : readGroundHeight(point);
    }

    std::int32_t LooseSand::readCover(GroundPoint point) const
    {
        const int slot = findSlot(findTile(point));
        const int covers = slot >= 0 ? mTiles[(std::size_t)slot].covers : -1;
        CORE_ASSERT(covers < (int)mCoversUsed);
        return covers >= 0 ? (*mCovers[(std::size_t)covers])[findIn(point)] : OPEN;
    }

    float LooseSand::getHeightAt(float x, float z) const
    {
        const float px = x / mCell;
        const float pz = z / mCell;
        const GroundPoint low = { (int)std::floor(px), (int)std::floor(pz) };
        if (findSlot(findTile(low)) < 0)
        {
            return mpGround->getHeightAt(px / (float)mPerSquare, pz / (float)mPerSquare);
        }
        const float inX = px - (float)low.x;
        const float inZ = pz - (float)low.z;
        const float right = getHeight({ low.x + 1, low.z });
        const float below = getHeight({ low.x, low.z + 1 });
        CORE_ASSERT(inX >= 0.0f && inZ >= 0.0f);
        if (inX + inZ <= 1.0f)
        {
            const float corner = getHeight(low);
            return corner + (right - corner) * inX + (below - corner) * inZ;
        }
        const float corner = getHeight({ low.x + 1, low.z + 1 });
        return corner + (below - corner) * (1.0f - inX) + (right - corner) * (1.0f - inZ);
    }

    float LooseSand::getDamp(GroundPoint point) const
    {
        const int slot = findSlot(findTile(point));
        if (slot < 0)
        {
            return 0.0f;
        }
        return findDamp(mTiles[(std::size_t)slot].pTile->grains[findIn(point)]);
    }

    float LooseSand::findDamp(const Grain& grain)
    {
        CORE_ASSERT(grain.damp <= ALL_DAMP);
        return grain.loose > THIN_LAYER ? (float)grain.damp / (float)ALL_DAMP : 1.0f;
    }

    int LooseSand::openTile(GroundPoint tile)
    {
        CORE_ASSERT(isInside(tile));
        if (findSlot(tile) < 0)
        {
            const GroundPoint first = { divideDown(tile.x, mTogether) * mTogether, divideDown(tile.z, mTogether) * mTogether };
            for (int i = 0; i < mTogether * mTogether; i++)
            {
                addTile({ first.x + i % mTogether, first.z + i / mTogether });
            }
        }
        const int slot = findSlot(tile);
        CORE_ASSERT(slot >= 0);
        return slot;
    }

    void LooseSand::addTile(GroundPoint tile)
    {
        CORE_ASSERT(findSlot(tile) < 0);
        const std::shared_ptr<Bed> pBed = std::make_shared<Bed>();
        const std::shared_ptr<Tile> pTile = std::make_shared<Tile>();
        const std::uint16_t layer = (std::uint16_t)std::clamp((int)std::lround((double)mSettings.dampFrom / (UNIT * LAYER)), 0, (int)UINT16_MAX);
        for (int i = 0; i < AROUND * AROUND; i++)
        {
            const GroundPoint point = { tile.x * TILE + i % AROUND - 1, tile.z * TILE + i / AROUND - 1 };
            pBed->heights[(std::size_t)i] = readGroundHeight(point);
            pBed->firm[(std::size_t)i] = isFirm(point);
            if (findTile(point) == tile)
            {
                pTile->grains[findIn(point)] = { .height = pBed->heights[(std::size_t)i], .loose = layer };
            }
        }
        mPlaces[findInPlaces(tile)] = (int)mTiles.size();
        mTiles.push_back({ .place = tile, .pBed = pBed, .pTile = pTile, .version = mVersion + 1, .noticed = { .looks = mVersion + 1, .looksFar = mVersion + 1 } });
        CORE_ASSERT(mPlaces.size() >= mTiles.size());
    }

    LooseSand::Tile& LooseSand::change(Slot& slot) const
    {
        CORE_ASSERT(slot.pTile != nullptr);
        if (slot.pTile.use_count() > 1)
        {
            slot.pTile = std::make_shared<Tile>(*slot.pTile);
        }
        slot.version = mVersion + 1;
        slot.quiet = 0;
        slot.isDrying = true;
        CORE_ASSERT(slot.pTile.use_count() == 1);
        return *slot.pTile;
    }

    void LooseSand::noteChanged(Slot& slot) const
    {
        CORE_ASSERT(slot.pTile != nullptr);
        slot.noticed = { .looks = mVersion + 1, .looksFar = mVersion + 1 };
    }

    bool LooseSand::noteMoved(Slot& slot, std::int32_t units) const
    {
        CORE_ASSERT(units >= 0);
        Noticed& noticed = slot.noticed;
        noticed.since += std::min(units, SHOWS);
        noticed.sinceFar += std::min(units, SHOWS_FAR);
        const bool isShown = noticed.since >= SHOWS;
        const bool isShownFar = noticed.sinceFar >= SHOWS_FAR;
        noticed = { isShown ? mVersion + 1 : noticed.looks, isShownFar ? mVersion + 1 : noticed.looksFar, isShown ? 0 : noticed.since, isShownFar ? 0 : noticed.sinceFar };
        return isShown;
    }

    // From the layer first, and then from below it, which is all damp
    LooseSand::Load LooseSand::take(Grain& grain, std::int32_t amount)
    {
        CORE_ASSERT(amount >= 0);
        const std::int32_t layer = (std::int32_t)grain.loose * LAYER;
        const std::int32_t fromLayer = std::min(amount, layer);
        const std::int64_t damp = (std::int64_t)fromLayer * grain.damp + (std::int64_t)(amount - fromLayer) * ALL_DAMP;
        grain.height -= amount;
        grain.loose = (std::uint16_t)((layer - fromLayer) / LAYER);
        grain.moved = (std::uint8_t)std::min(ALL_DAMP, grain.moved + amount / 4);
        CORE_ASSERT(damp >= 0);
        return { amount, amount > 0 ? (std::int32_t)(damp / amount) : 0 };
    }

    void LooseSand::put(Grain& grain, Load load)
    {
        CORE_ASSERT(load.amount >= 0 && load.damp <= ALL_DAMP);
        const std::int64_t layer = (std::int64_t)grain.loose * LAYER;
        const std::int64_t thick = layer + load.amount;
        grain.damp = thick > 0 ? (std::uint8_t)((layer * grain.damp + (std::int64_t)load.amount * load.damp) / thick) : grain.damp;
        grain.height += load.amount;
        grain.loose = (std::uint16_t)std::min<std::int64_t>((thick + LAYER / 2) / LAYER, UINT16_MAX);
        grain.moved = (std::uint8_t)std::min(ALL_DAMP, grain.moved + load.amount / 4);
        CORE_ASSERT(thick >= 0);
    }

    void LooseSand::openBeside(GroundPoint point)
    {
        const GroundPoint tile = findTile(point);
        const bool isOnX = point.x == tile.x * TILE;
        const bool isOnZ = point.z == tile.z * TILE;
        CORE_ASSERT(isInside(tile));
        for (int i = 1; i < 4; i++)
        {
            const int left = i % 2;
            const int up = i / 2;
            if ((left == 0 || isOnX) && (up == 0 || isOnZ) && isInside({ tile.x - left, tile.z - up }))
            {
                openTile({ tile.x - left, tile.z - up });
            }
        }
    }

    LooseSand::Load LooseSand::takeFrom(GroundPoint point, std::int32_t amount)
    {
        if (!isLoose(point))
        {
            return {};
        }
        Slot& slot = mTiles[(std::size_t)openTile(findTile(point))];
        const std::size_t at = findIn(point);
        const GroundPoint in = { point.x - slot.place.x * TILE, point.z - slot.place.z * TILE };
        const std::int32_t height = slot.pTile->grains[at].height;
        const std::int32_t floor = slot.pBed->heights[findPlace(in.x + 1, in.z + 1, AROUND)] - (std::int32_t)std::lround((double)mSettings.depth / UNIT);
        const std::int32_t most = std::min(amount, height - floor);
        if (most <= 0)
        {
            return {};
        }
        const Load load = take(change(slot).grains[at], most);
        (void)noteMoved(slot, most);
        openBeside(point);
        CORE_ASSERT(load.amount == most);
        return load;
    }

    void LooseSand::putOn(GroundPoint point, Load load)
    {
        if (load.amount <= 0 || !CORE_ASSERT(isLoose(point)))
        {
            return;
        }
        Slot& slot = mTiles[(std::size_t)openTile(findTile(point))];
        put(change(slot).grains[findIn(point)], load);
        (void)noteMoved(slot, load.amount);
        openBeside(point);
    }

    void LooseSand::startCovers()
    {
        for (Slot& slot : mTiles)
        {
            slot.covers = -1;
            slot.lastMark = slot.coverMark;
            slot.coverMark = 0;
        }
        mCoversUsed = 0;
        CORE_ASSERT(mpGround != nullptr);
    }

    void LooseSand::keepCovers()
    {
        std::for_each(mTiles.begin(), mTiles.end(), [](Slot& slot) { slot.lastMark = slot.coverMark; });
        CORE_ASSERT(mpGround != nullptr);
    }

    void LooseSand::cover(GroundPoint point, float underside)
    {
        const std::int32_t height = (std::int32_t)std::lround(std::clamp((double)underside, -5000.0, 5000.0) / UNIT);
        int found = findSlot(findTile(point));
        if (!isLoose(point) || (found < 0 && height >= readGroundHeight(point)))
        {
            return; // Nothing's there to hold back or push out
        }
        found = openTile(findTile(point));
        Slot& slot = mTiles[(std::size_t)found];
        if (slot.covers < 0)
        {
            if (mCoversUsed == mCovers.size())
            {
                mCovers.push_back(std::make_unique<Covers>());
            }
            slot.covers = (int)mCoversUsed++;
            mCovers[(std::size_t)slot.covers]->fill(OPEN);
        }
        std::int32_t& lowest = (*mCovers[(std::size_t)slot.covers])[findIn(point)];
        lowest = std::min(lowest, height);
        slot.coverMark += ((std::uint32_t)findIn(point) * 2654435761u) ^ ((std::uint32_t)(height / NOTICED) * 40503u);
        CORE_ASSERT(slot.covers < (int)mCovers.size());
    }

    bool LooseSand::hasRoom(GroundPoint point) const
    {
        const GroundPoint tile = findTile(point);
        const int found = findSlot(tile);
        if (found < 0)
        {
            return !isFirm(point);
        }
        const Slot& slot = mTiles[(std::size_t)found];
        const GroundPoint in = { point.x - tile.x * TILE, point.z - tile.z * TILE };
        const std::size_t at = findPlace(in.x, in.z, TILE);
        const std::int32_t cover = slot.covers >= 0 ? (*mCovers[(std::size_t)slot.covers])[at] : OPEN;
        CORE_ASSERT(slot.pTile != nullptr);
        return !slot.pBed->firm[findPlace(in.x + 1, in.z + 1, AROUND)] && (std::int64_t)cover - slot.pTile->grains[at].height >= ROOM;
    }

    void LooseSand::spread(GroundPoint point, Load load)
    {
        std::int32_t left = load.amount;
        CORE_ASSERT(left >= 0);
        for (int i = 0; i < 4; i++)
        {
            const GroundPoint beside = { point.x + (i < 2 ? i * 2 - 1 : 0), point.z + (i < 2 ? 0 : i * 2 - 5) };
            if (hasRoom(beside))
            {
                putOn(beside, { load.amount / 6, load.damp });
                left -= load.amount / 6;
            }
        }
        putOn(point, { left, load.damp });
        CORE_ASSERT(left >= 0);
    }

    void LooseSand::loosenAround(GroundPoint point)
    {
        const std::int32_t low = readHeight(point);
        for (int i = 0; i < 9; i++)
        {
            const GroundPoint beside = { point.x + i % 3 - 1, point.z + i / 3 - 1 };
            const std::int32_t deep = readHeight(beside) - low;
            if (deep <= 0 || !isLoose(beside))
            {
                continue;
            }
            Slot& slot = mTiles[(std::size_t)openTile(findTile(beside))];
            const Grain& grain = slot.pTile->grains[findIn(beside)];
            if ((std::int64_t)grain.loose * LAYER < deep || grain.damp > ALL_DAMP * BROKEN_UP / 100)
            {
                Load load = takeFrom(beside, deep);
                load.damp = std::min(load.damp, ALL_DAMP * BROKEN_UP / 100);
                putOn(beside, load);
            }
        }
        CORE_ASSERT(readHeight(point) == low);
    }

    float LooseSand::pushOut(GroundPoint point, Vector2 way, float thrown)
    {
        constexpr float SPREADS = 0.9f; // Radians to each side
        constexpr int STRIDE = 5; // Points
        const std::int64_t above = (std::int64_t)readHeight(point) - readCover(point); // Far below zero where nothing is over it
        if (above <= UNNOTICED || !isLoose(point))
        {
            return 0.0f;
        }
        const std::int32_t over = (std::int32_t)std::min<std::int64_t>(above, OPEN);
        const float length = std::hypot(way.x, way.y);
        const Vector2 along = length > 0.001f ? way / length : Vector2{ 1.0f, 0.0f };
        int far = 1;
        while (far < FURTHEST_PUSH && !hasRoom(goTo(point, along, (float)far))) // Bounded: goes on by a few each time
        {
            far += STRIDE;
        }
        while (far > 1 && hasRoom(goTo(point, along, (float)(far - 1)))) // Bounded: back by one each time, to where there was none
        {
            far--;
        }
        const GroundPoint nearest = goTo(point, along, (float)far);
        if (!hasRoom(nearest))
        {
            return 0.0f;
        }
        Load load = takeFrom(point, over);
        load.damp = load.damp * BROKEN_UP / 100;
        loosenAround(point);
        const float flies = std::max(thrown, 0.0f) / mCell;
        const int parts = std::clamp(load.amount / PART, flies >= 1.0f ? 4 : 1, MOST_PARTS);
        for (int i = 0; i < parts; i++)
        {
            const std::uint32_t mixed = (((std::uint32_t)point.x * 73856093u) ^ ((std::uint32_t)point.z * 19349663u) ^ (std::uint32_t)(over * MOST_PARTS + i)) * 2654435761u;
            const float turn = ((float)(mixed >> 24u) / 128.0f - 1.0f) * SPREADS;
            const Vector2 to = { along.x * std::cos(turn) - along.y * std::sin(turn), along.x * std::sin(turn) + along.y * std::cos(turn) };
            const float share = (float)((mixed >> 8u) & 65535u) / 65536.0f;
            const GroundPoint lands = findLowest(goTo(nearest, to, flies * share * share), to); // Most of it comes down close by
            const std::int32_t amount = i + 1 < parts ? load.amount / parts : load.amount - load.amount / parts * (parts - 1);
            spread(hasRoom(lands) ? lands : nearest, { amount, load.damp });
        }
        mVersion++;
        const double went = (double)load.amount * UNIT * (double)mCell * (double)mCell;
        mMoved += went;
        CORE_ASSERT(went >= 0.0);
        return (float)went;
    }

    GroundPoint LooseSand::goTo(GroundPoint from, Vector2 way, float far)
    {
        CORE_ASSERT(std::isfinite(far));
        return { from.x + (int)std::lround(way.x * far), from.z + (int)std::lround(way.y * far) };
    }

    // Where the next of a heap would come to rest, rather than on top of it
    GroundPoint LooseSand::findLowest(GroundPoint from, Vector2 way) const
    {
        constexpr float SLOPE = 0.5f; // Of a heap that's still being pushed
        constexpr float FURTHEST = 0.9f; // Metres
        const float rises = SLOPE * mCell / (float)UNIT;
        GroundPoint lowest = from;
        float least = hasRoom(from) ? (float)readHeight(from) : (float)OPEN;
        CORE_ASSERT(rises > 0.0f);
        for (int away = 1; (float)away * mCell < FURTHEST; away += (away + 6) / 4)
        {
            const float far = (float)away;
            const GroundPoint point = goTo(from, way, far);
            const float height = (float)readHeight(point) + far * rises;
            if (height < least && hasRoom(point))
            {
                least = height;
                lowest = point;
            }
        }
        return lowest;
    }

    float LooseSand::dig(GroundPoint point, float depth)
    {
        CORE_ASSERT(depth >= 0.0f);
        const Load load = takeFrom(point, (std::int32_t)std::lround(std::min((double)depth, 100.0) / UNIT));
        const double taken = (double)load.amount * UNIT * (double)mCell * (double)mCell;
        mAdded -= taken;
        mVersion++;
        CORE_ASSERT(taken >= 0.0);
        return (float)taken;
    }

    void LooseSand::pour(GroundPoint point, float cubicMetres, float damp)
    {
        CORE_ASSERT(cubicMetres >= 0.0f);
        if (!isLoose(point))
        {
            return;
        }
        const double height = std::min((double)cubicMetres / ((double)mCell * (double)mCell), 100.0);
        const std::int32_t amount = (std::int32_t)std::lround(height / UNIT);
        putOn(point, { amount, (std::int32_t)std::lround(std::clamp(damp, 0.0f, 1.0f) * (float)ALL_DAMP) });
        mAdded += (double)amount * UNIT * (double)mCell * (double)mCell;
        mVersion++;
        CORE_ASSERT(amount >= 0);
    }

    LooseSand::TileView LooseSand::getTile(std::size_t which) const
    {
        CORE_ASSERT(which < mTiles.size());
        const Slot& slot = mTiles[which];
        return { .place = slot.place, .version = slot.version, .looks = slot.noticed.looks, .looksFar = slot.noticed.looksFar, .isMoving = slot.quiet < QUIET, .pGrains = &slot.pTile->grains };
    }

    void LooseSand::readAround(std::size_t which, Heights& heights) const
    {
        CORE_ASSERT(which < mTiles.size());
        const Slot& slot = mTiles[which];
        readGround(which, heights);
        for (int i = 0; i < 9; i++)
        {
            const GroundPoint aside = { i % 3 - 1, i / 3 - 1 };
            const int other = i == 4 ? (int)which : findSlot({ slot.place.x + aside.x, slot.place.z + aside.z });
            if (other < 0)
            {
                continue;
            }
            const Grains& grains = mTiles[(std::size_t)other].pTile->grains;
            for (int z = std::max(aside.z * TILE, -1); z < std::min((aside.z + 1) * TILE, AROUND - 1); z++)
            {
                for (int x = std::max(aside.x * TILE, -1); x < std::min((aside.x + 1) * TILE, AROUND - 1); x++)
                {
                    const std::size_t from = (std::size_t)((z - aside.z * TILE) * TILE + x - aside.x * TILE);
                    heights[findPlace(x + 1, z + 1, AROUND)] = (float)((double)grains[from].height * UNIT);
                }
            }
        }
        CORE_ASSERT(std::isfinite(heights.back()));
    }

    float LooseSand::findSlideIn(GroundPoint point) const
    {
        constexpr int FAR = 4; // Cells, as what's drawn of a thing can be a little smaller than what the sand feels
        constexpr float STEEP = 0.65f;
        float weights = 0.0f;
        float height = 0.0f;
        for (int i = 0; i < (FAR * 2 + 1) * (FAR * 2 + 1); i++)
        {
            const GroundPoint aside = { i % (FAR * 2 + 1) - FAR, i / (FAR * 2 + 1) - FAR };
            const GroundPoint next = { point.x + aside.x, point.z + aside.z };
            const int far = aside.x * aside.x + aside.z * aside.z;
            if (far > FAR * FAR || readCover(next) != OPEN)
            {
                continue;
            }
            const float weight = 1.0f / (float)(far * far);
            height += ((float)((double)readHeight(next) * UNIT) - std::sqrt((float)far) * mCell * STEEP) * weight;
            weights += weight;
        }
        CORE_ASSERT(std::isfinite(height));
        return weights > 0.0f ? height / weights : -std::numeric_limits<float>::max();
    }

    void LooseSand::readSurface(std::size_t which, Heights& heights) const
    {
        readAround(which, heights);
        const GroundPoint place = mTiles[which].place;
        bool isCovered = false;
        for (int i = 0; i < 9; i++)
        {
            const int other = findSlot({ place.x + i % 3 - 1, place.z + i / 3 - 1 });
            isCovered = isCovered || (other >= 0 && mTiles[(std::size_t)other].covers >= 0);
        }
        for (int i = 0; i < AROUND * AROUND && isCovered; i++)
        {
            const GroundPoint point = { place.x * TILE + i % AROUND - 1, place.z * TILE + i / AROUND - 1 };
            const std::int32_t height = readHeight(point);
            if ((std::int64_t)readCover(point) - height >= ROOM)
            {
                continue;
            }
            heights[(std::size_t)i] = std::max(heights[(std::size_t)i], findSlideIn(point));
        }
        CORE_ASSERT(std::isfinite(heights.front()));
    }

    std::uint32_t LooseSand::getDrawn(std::size_t which, bool isFar) const
    {
        std::uint32_t drawn = 0;
        CORE_ASSERT(which < mTiles.size());
        for (int i = 0; i < 4; i++) // Those after it have its last corners
        {
            const int other = findSlot({ mTiles[which].place.x + i % 2, mTiles[which].place.z + i / 2 });
            const Slot* pSlot = other >= 0 ? &mTiles[(std::size_t)other] : nullptr;
            drawn += pSlot != nullptr ? (std::uint32_t)(isFar ? pSlot->noticed.looksFar : pSlot->noticed.looks) + pSlot->coversSeen : 0u;
        }
        return drawn;
    }

    void LooseSand::readGround(std::size_t which, Heights& heights) const
    {
        CORE_ASSERT(which < mTiles.size());
        const Bed& bed = *mTiles[which].pBed;
        std::transform(bed.heights.begin(), bed.heights.end(), heights.begin(), [](std::int32_t height) { return (float)((double)height * UNIT); });
        CORE_ASSERT(std::isfinite(heights.front()));
    }

    bool LooseSand::isTiled(GroundPoint square) const
    {
        CORE_ASSERT(mPerSquare > 0);
        return findSlot(findTile({ square.x * mPerSquare, square.z * mPerSquare })) >= 0;
    }

    int LooseSand::countMoving() const
    {
        const int count = (int)std::count_if(mTiles.begin(), mTiles.end(), [](const Slot& slot) { return slot.quiet < QUIET; });
        CORE_ASSERT(count <= (int)mTiles.size());
        return count;
    }

    double LooseSand::getCubicMetres() const
    {
        CORE_ASSERT(std::isfinite(mAdded));
        return mAdded;
    }

    std::size_t LooseSand::Kept::countOthers(const Kept& other) const
    {
        std::size_t others = 0;
        for (std::size_t i = 0; i < mSlots.size(); i++)
        {
            const bool isShared = i < other.mSlots.size() && other.mSlots[i].pTile == mSlots[i].pTile;
            others += isShared ? 0 : 1;
        }
        CORE_ASSERT(others <= mSlots.size());
        return others * sizeof(Tile);
    }

    LooseSand::Kept LooseSand::keep() const
    {
        Kept kept;
        kept.mSlots = mTiles;
        kept.mVersion = mVersion;
        kept.mSteps = mSteps;
        CORE_ASSERT(kept.getCount() == mTiles.size());
        return kept;
    }

    void LooseSand::putBack(const Kept& kept)
    {
        mTiles = kept.mSlots;
        mSoaked.clear();
        mSteps = kept.mSteps;
        for (Slot& slot : mTiles)
        {
            slot.covers = -1; // Those are of another step, and get found again in the next
            slot.work = -1;
        }
        mCoversUsed = 0;
        indexAll();
        mVersion++; // Never the same number twice, or what's drawn wouldn't notice
        CORE_ASSERT(mTiles.size() == kept.getCount());
    }
}
