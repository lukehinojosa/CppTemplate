#include "engine/SandMap.h"

#include <algorithm>
#include <cmath>
#include <utility>

#include <core/Assert.h>

#include "WaterGrid.h"
#include "engine/FrameCosts.h"
#include "engine/WaterSurface.h"

namespace engine
{
    namespace
    {
        constexpr int RAGGED = 128; // Points until its edge is the same again
        constexpr int LOOKS_APART = LooseSand::TILE / 8; // Points between looks at the water

        // Sand soaks water up unevenly, so its edge is ragged. In points, and the same again a few metres on.
        Vector2 findRagged(int x, int z)
        {
            constexpr float TURN = 6.2831853f / (float)RAGGED;
            const float u = (float)x * TURN;
            const float v = (float)z * TURN;
            CORE_ASSERT(std::isfinite(u + v));
            return { 1.5f * std::sin(v * 6.0f + 2.0f * std::sin(u * 3.0f)) + 0.7f * std::sin(v * 20.0f + 3.0f * std::sin(u * 11.0f)),
                     1.5f * std::sin(u * 7.0f + 2.0f * std::sin(v * 4.0f)) + 0.7f * std::sin(u * 23.0f + 3.0f * std::sin(v * 12.0f)) };
        }

        // How damp the ground is, how much it shines, and how much foam lies there with hardly any water
        Vector3 findWetness(Vector2 wet, float deep, float foam)
        {
            CORE_ASSERT(deep >= 0.0f);
            const auto fade = [deep](float from, float to) { return 1.0f - std::clamp((deep - from) / (to - from), 0.0f, 1.0f); };
            return { wet.x, wet.y * fade(0.005f, 0.05f), std::min(foam, 1.0f) * fade(0.001f, 0.004f) };
        }

        // The same between cells
        Vector3 readWet(const WaterGrid& grid, int across, float x, float z)
        {
            const float last = (float)(across - 1) - 0.001f;
            if (x < 0.0f || z < 0.0f || x > last || z > last)
            {
                return {};
            }
            const int lowX = (int)x;
            const int lowZ = (int)z;
            Vector2 wet{};
            float deep = 0.0f;
            float foam = 0.0f;
            for (int i = 0; i < 4; i++)
            {
                const int atX = lowX + i % 2;
                const int atZ = lowZ + i / 2;
                const float share = (i % 2 == 0 ? 1.0f - (x - (float)lowX) : x - (float)lowX) * (i / 2 == 0 ? 1.0f - (z - (float)lowZ) : z - (float)lowZ);
                wet += grid.getWet(atX, atZ) * share;
                deep += grid.getDepth(atX, atZ) * share;
                foam += grid.getFoam(atX, atZ) * share;
            }
            return findWetness(wet, deep, foam);
        }
    }

    void SandMap::begin()
    {
        CORE_ASSERT(mCell > 0.0f);
        mPicture = Texture(SIZE, SIZE, PixelKind::COLOR);
        mPicture.updatePart(0, 0, SIZE, SIZE, std::vector<Color>((std::size_t)SIZE * SIZE, Color{ 0, 0, 0, 0 })); // Or all of it would be under foam
        mPicture.setSmoothing(Smoothing::SMOOTH);
        mPicture.setRepeating(true);
        mBlocks.assign((std::size_t)ACROSS * ACROSS, {});
        mRagged.resize((std::size_t)RAGGED * RAGGED);
        for (std::size_t i = 0; i < mRagged.size(); i++)
        {
            mRagged[i] = findRagged((int)i % RAGGED, (int)i / RAGGED);
        }
    }

    int SandMap::lookAt(const WaterSurface& water, Vector2 corner) const
    {
        const WaterGrid& grid = *water.getGrid();
        const float half = 0.5f * (float)(water.getAcross() - 1);
        const float apart = (float)LOOKS_APART * mCell;
        int mixed = 0;
        bool isAny = false;
        CORE_ASSERT(water.getCell() > 0.0f);
        for (std::size_t i = 0; i < mWet.size(); i++)
        {
            const int row = (int)i / LOOKS - 1;
            const float x = corner.x + (float)((int)i % LOOKS - 1) * apart;
            const float z = corner.y + (float)row * apart;
            const int cellX = (int)std::floor(x / water.getCell() + half + 0.5f);
            const int cellZ = (int)std::floor(z / water.getCell() + half + 0.5f);
            if (cellX < 0 || cellZ < 0 || cellX >= water.getAcross() || cellZ >= water.getAcross())
            {
                continue;
            }
            const Vector3 wet = findWetness(grid.getWet(cellX, cellZ), grid.getDepth(cellX, cellZ), grid.getFoam(cellX, cellZ));
            const int look = (int)(wet.x * 24.0f) + (int)(wet.y * 16.0f) * 32 + (int)(wet.z * 12.0f) * 1024;
            isAny = isAny || look != 0;
            mixed = (mixed * 31 + look) & 0xffffff;
        }
        return isAny ? mixed + 1 : 0;
    }

    bool SandMap::soakBlock(std::size_t which, const LooseSand* pSand, std::span<const Soaking> waters)
    {
        const float wide = mCell * (float)LooseSand::TILE;
        const auto unwrap = [](int at, int middle) { return at + ACROSS * (int)std::lround((float)(middle - at) / (float)ACROSS); };
        const GroundPoint place = { unwrap((int)which % ACROSS, mMiddle.x), unwrap((int)which / ACROSS, mMiddle.z) };
        Block& block = mBlocks[which];
        CORE_ASSERT(findBlock(place) == which);
        if (std::abs(place.x - mMiddle.x) >= ACROSS / 2 || std::abs(place.z - mMiddle.z) >= ACROSS / 2)
        {
            return false;
        }
        const Vector2 corner = { (float)place.x * wide, (float)place.z * wide };
        int wet = 0;
        for (const Soaking& each : waters)
        {
            const int look = lookAt(*each.pWater, corner - each.middle);
            wet = look != 0 ? (wet * 31 + look) & 0xffffff : wet;
        }
        if (wet == (block.isUsed ? block.wet : 0))
        {
            return false;
        }
        if (wet != 0)
        {
            mWet.fill({});
            std::for_each(waters.begin(), waters.end(), [this, corner](const Soaking& each) { readAround(*each.pWater, corner - each.middle); });
        }
        const int slot = pSand != nullptr ? pSand->findSlot(place) : -1;
        block = { place, slot >= 0 ? pSand->getTile((std::size_t)slot).looks : -1, slot >= 0 || wet != 0, wet };
        mHasWet = wet != 0;
        send(which, slot >= 0 ? pSand->getTile((std::size_t)slot).pGrains : nullptr);
        mHasWet = false;
        return true;
    }

    void SandMap::readAround(const WaterSurface& water, Vector2 corner)
    {
        const float half = 0.5f * (float)(water.getAcross() - 1);
        const float apart = (float)LOOKS_APART * mCell;
        CORE_ASSERT(water.getGrid() != nullptr && water.getCell() > 0.0f);
        for (std::size_t i = 0; i < mWet.size(); i++)
        {
            const int row = (int)i / LOOKS - 1;
            const float x = corner.x + (float)((int)i % LOOKS - 1) * apart;
            const float z = corner.y + (float)row * apart;
            const Vector3 wet = readWet(*water.getGrid(), water.getAcross(), x / water.getCell() + half, z / water.getCell() + half);
            mWet[i] = { std::max(mWet[i].x, wet.x), std::max(mWet[i].y, wet.y), std::max(mWet[i].z, wet.z) };
        }
    }

    void SandMap::soak(const LooseSand* pSand, std::span<const Soaking> waters)
    {
        constexpr int LOOKED_AT = 160; // Blocks in a frame
        constexpr int MOST_SENT = 12;
        const CostPart part("Wet sand", CostPart::Of::PROCESSOR);
        CORE_ASSERT(!waters.empty());
        mPicture.isLoaded() ? void() : begin();
        mIsSoaked = true;
        int sent = 0;
        for (std::size_t i = 0; i < mBlocks.size(); i++)
        {
            sent += mBlocks[i].wet == CHANGED && soakBlock(i, pSand, waters) ? 1 : 0;
        }
        for (int i = 0; i < LOOKED_AT && sent < MOST_SENT; i++)
        {
            mNext = (mNext + 1) % mBlocks.size();
            sent += soakBlock(mNext, pSand, waters) ? 1 : 0;
        }
        CORE_ASSERT(mNext < mBlocks.size());
    }

    // At a point of the block that was looked at last
    Vector3 SandMap::findWet(std::size_t block, int x, int z) const
    {
        const int alongX = ((int)block % ACROSS * LooseSand::TILE + x) % RAGGED;
        const int alongZ = ((int)block / ACROSS * LooseSand::TILE + z) % RAGGED;
        const Vector2 ragged = mRagged[(std::size_t)alongZ * RAGGED + (std::size_t)alongX];
        const float atX = std::clamp(((float)x + ragged.x) / (float)LOOKS_APART + 1.0f, 0.0f, (float)(LOOKS - 1) - 0.001f);
        const float atZ = std::clamp(((float)z + ragged.y) / (float)LOOKS_APART + 1.0f, 0.0f, (float)(LOOKS - 1) - 0.001f);
        const std::size_t low = (std::size_t)atZ * LOOKS + (std::size_t)atX;
        const float right = atX - std::floor(atX);
        const float down = atZ - std::floor(atZ);
        CORE_ASSERT(low + LOOKS + 1 < mWet.size());
        return (mWet[low] * (1.0f - right) + mWet[low + 1] * right) * (1.0f - down) + (mWet[low + LOOKS] * (1.0f - right) + mWet[low + LOOKS + 1] * right) * down;
    }

    void SandMap::follow(const LooseSand* pSand, float apart, Vector3 eye)
    {
        CORE_ASSERT(apart > 0.0f);
        const std::size_t count = pSand != nullptr ? pSand->getTileCount() : 0;
        mCell = apart;
        const float wide = mCell * (float)LooseSand::TILE;
        mMiddle = { (int)std::floor(eye.x / wide), (int)std::floor(eye.z / wide) };
        if (!mPicture.isLoaded())
        {
            if (count == 0)
            {
                return; // Nothing has touched it so far
            }
            begin();
        }
        const bool isDrying = !std::exchange(mIsSoaked, false); // The water has gone
        const auto isNear = [this](GroundPoint tile) { return std::abs(tile.x - mMiddle.x) < ACROSS / 2 && std::abs(tile.z - mMiddle.z) < ACROSS / 2; };
        for (std::size_t i = 0; i < mBlocks.size(); i++)
        {
            if (mBlocks[i].isUsed && (!isNear(mBlocks[i].place) || ((pSand == nullptr || pSand->findSlot(mBlocks[i].place) < 0) && (mBlocks[i].wet == 0 || isDrying)) || (isDrying && mBlocks[i].wet != 0)))
            {
                mBlocks[i] = {};
                send(i, nullptr);
            }
        }
        for (std::size_t i = 0; i < count; i++)
        {
            const LooseSand::TileView tile = pSand->getTile(i);
            Block& block = mBlocks[findBlock(tile.place)];
            if (isNear(tile.place) && (!block.isUsed || block.version != tile.looks))
            {
                const bool isWet = block.isUsed && block.wet != 0 && !isDrying;
                block = { tile.place, tile.looks, true, isWet ? CHANGED : 0 };
                isWet ? void() : send(findBlock(tile.place), tile.pGrains); // Or it would look dry until soak() comes to it
            }
        }
        CORE_ASSERT(mBlocks.size() == (std::size_t)ACROSS * ACROSS);
    }

    void SandMap::clear()
    {
        mPicture = {};
        mBlocks.clear();
        CORE_ASSERT(!mPicture.isLoaded());
    }

    void SandMap::addTo(PaintedSurfaces::Sand& sand) const
    {
        const float wide = mCell * (float)LooseSand::TILE;
        CORE_ASSERT(!mPicture.isLoaded() || mCell > 0.0f);
        sand.map = mPicture.getHandle();
        sand.changes = mChanges;
        sand.size = mCell * (float)SIZE;
        sand.covers = { ((float)mMiddle.x + 0.5f) * wide, ((float)mMiddle.z + 0.5f) * wide };
    }

    std::size_t SandMap::findBlock(GroundPoint tile)
    {
        const auto wrap = [](int at) { return (at % ACROSS + ACROSS) % ACROSS; };
        CORE_ASSERT(wrap(tile.x) >= 0 && wrap(tile.z) >= 0);
        return LooseSand::findPlace(wrap(tile.x), wrap(tile.z), ACROSS);
    }

    void SandMap::send(std::size_t block, const LooseSand::Grains* pGrains)
    {
        constexpr int TILE = LooseSand::TILE;
        mChanges++;
        mPixels.assign((std::size_t)TILE * TILE, Color{ 0, 0, 0, 0 });
        for (std::size_t i = 0; pGrains != nullptr && i < mPixels.size(); i++)
        {
            const LooseSand::Grain& grain = (*pGrains)[i];
            mPixels[i] = { grain.moved, (unsigned char)std::lround(LooseSand::findDamp(grain) * 255.0f), 0, 0 };
        }
        for (std::size_t i = 0; mHasWet && i < mPixels.size(); i++)
        {
            const Vector3 wet = findWet(block, (int)i % TILE, (int)i / TILE);
            const auto toByte = [](float share) { return (unsigned char)std::lround(share * 255.0f); };
            mPixels[i] = { mPixels[i].r, std::max(mPixels[i].g, toByte(wet.x)), toByte(wet.y), toByte(wet.z) };
        }
        const int x = (int)block % ACROSS * TILE;
        const int y = (int)block / ACROSS * TILE;
        mPicture.updatePart(x, y, TILE, TILE, mPixels);
        mSent++;
        CORE_ASSERT(x < SIZE && y < SIZE);
    }
}
