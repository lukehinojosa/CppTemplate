#include "engine/SandMap.h"

#include <algorithm>
#include <cmath>

#include <core/Assert.h>

namespace engine
{
    void SandMap::follow(const LooseSand& sand, Vector3 eye)
    {
        CORE_ASSERT(sand.getCell() > 0.0f);
        if (!mPicture.isLoaded())
        {
            if (sand.getTileCount() == 0)
            {
                return; // Nothing has touched it so far
            }
            mPicture = Texture(SIZE, SIZE, PixelKind::COLOR);
            mPicture.setSmoothing(Smoothing::SMOOTH);
            mPicture.setRepeating(true);
            mBlocks.assign((std::size_t)ACROSS * ACROSS, {});
        }
        mCell = sand.getCell();
        const float wide = mCell * (float)LooseSand::TILE;
        mMiddle = { (int)std::floor(eye.x / wide), (int)std::floor(eye.z / wide) };
        const auto isNear = [this](GroundPoint tile) { return std::abs(tile.x - mMiddle.x) < ACROSS / 2 && std::abs(tile.z - mMiddle.z) < ACROSS / 2; };
        for (std::size_t i = 0; i < mBlocks.size(); i++)
        {
            if (mBlocks[i].isUsed && (!isNear(mBlocks[i].place) || sand.findSlot(mBlocks[i].place) < 0))
            {
                mBlocks[i] = {};
                send(i, nullptr);
            }
        }
        for (std::size_t i = 0; i < sand.getTileCount(); i++)
        {
            const LooseSand::TileView tile = sand.getTile(i);
            Block& block = mBlocks[findBlock(tile.place)];
            if (isNear(tile.place) && (!block.isUsed || block.version != tile.version))
            {
                block = { tile.place, tile.version, true };
                send(findBlock(tile.place), tile.pGrains);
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
        mPixels.assign((std::size_t)TILE * TILE, Color{ 0, 0, 0, 0 });
        for (std::size_t i = 0; pGrains != nullptr && i < mPixels.size(); i++)
        {
            const LooseSand::Grain& grain = (*pGrains)[i];
            mPixels[i] = { grain.moved, (unsigned char)std::lround(LooseSand::findDamp(grain) * 255.0f), 0, 0 };
        }
        const int x = (int)block % ACROSS * TILE;
        const int y = (int)block / ACROSS * TILE;
        mPicture.updatePart(x, y, TILE, TILE, mPixels);
        mSent++;
        CORE_ASSERT(x < SIZE && y < SIZE);
    }
}
