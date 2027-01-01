#include "engine/WetSand.h"

#include "shaders/water_sand.comp.h"

#include <algorithm>
#include <cmath>

#include <core/Assert.h>

#include "engine/FrameCosts.h"
#include "engine/SandMap.h"
#include "engine/WaterSurface.h"

namespace engine
{
    int WetSand::chooseTurns(const WaterSurface& water, int changes, float went)
    {
        constexpr float MOST = 48.0f; // Pixels that the eye goes until all is done again, as those come new at the edges
        CORE_ASSERT(went >= 0.0f);
        mQuick = changes != mChanges ? ASLEEP_TURNS : std::max(mQuick - 1, 0);
        mChanges = changes;
        if (mQuick > 0 || (water.getSettings().isSea && !water.isAsleep()))
        {
            return TURNS;
        }
        const int turns = water.isAsleep() ? ASLEEP_TURNS : CALM_TURNS;
        return went * (float)ASLEEP_TURNS < MOST ? turns : went * (float)CALM_TURNS < MOST ? std::min(turns, CALM_TURNS) : TURNS;
    }

    void WetSand::follow(const PaintedSurfaces::Sand& sand, const WaterSurface& water, Vector2 waterMiddle, float apart, Vector3 eye)
    {
        CORE_ASSERT(water.isStarted());
        CORE_ASSERT(apart > 0.0f);
        if (!mPicture.isLoaded())
        {
            mMix = ComputeShader(shaders::WATER_SAND_COMP);
            mPicture = ComputePicture(SIDE, SIDE);
            mPicture.setRepeating(true);
            mNothing = Texture(1, 1, PixelKind::COLOR);
        }
        if (!mMix.isLoaded() || !mPicture.isLoaded())
        {
            return;
        }
        const CostPart part("Wet sand");
        const bool isWhole = !mIsDone || mPixel != apart;
        const Vector2 middle = { std::round(eye.x / apart), std::round(eye.z / apart) };
        const int rows = isWhole ? SIDE : SIDE / chooseTurns(water, sand.changes, distance(middle, mMiddle));
        mPixel = apart;
        mMiddle = middle;
        const bool hasMap = sand.map.id != 0;
        water.tell(mMix);
        mMix.set("side", SIDE);
        mMix.set("first", isWhole ? 0 : mRow);
        mMix.set("mapSide", hasMap ? (int)std::lround(sand.size / apart) : 0);
        mMix.set("pixel", apart);
        mMix.set("eye", mMiddle);
        mMix.set("mapMiddle", Vector2{ sand.covers.x / apart, sand.covers.y / apart });
        mMix.set("waterMiddle", waterMiddle);
        mMix.set("moved", hasMap ? sand.map : mNothing.getHandle());
        mMix.set("result", mPicture);
        mMix.run(SIDE, rows);
        mRow = !isWhole && mRow + rows < SIDE ? mRow + rows : 0;
        mIsDone = true;
        CORE_ASSERT(mRow < SIDE);
    }

    void WetSand::addTo(PaintedSurfaces::Sand& sand) const
    {
        CORE_ASSERT(isReady());
        sand.map = mPicture.getHandle();
        sand.size = mPixel * (float)SIDE;
        sand.covers = mMiddle * mPixel;
        CORE_ASSERT(sand.size > 0.0f);
    }
}
