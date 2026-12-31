#include "engine/WetSand.h"

#include "shaders/water_sand.comp.h"

#include <cmath>

#include <core/Assert.h>

#include "engine/FrameCosts.h"
#include "engine/SandMap.h"
#include "engine/WaterSurface.h"

namespace engine
{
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
        const bool isWhole = mTurn == 0 || mPixel != apart;
        mPixel = apart;
        mMiddle = { std::round(eye.x / apart), std::round(eye.z / apart) };
        const bool hasMap = sand.map.id != 0;
        constexpr int ROWS = SIDE / TURNS;
        water.tell(mMix);
        mMix.set("side", SIDE);
        mMix.set("first", isWhole ? 0 : mTurn % TURNS * ROWS);
        mMix.set("mapSide", hasMap ? (int)std::lround(sand.size / apart) : 0);
        mMix.set("pixel", apart);
        mMix.set("eye", mMiddle);
        mMix.set("mapMiddle", Vector2{ sand.covers.x / apart, sand.covers.y / apart });
        mMix.set("waterMiddle", waterMiddle);
        mMix.set("moved", hasMap ? sand.map : mNothing.getHandle());
        mMix.set("result", mPicture);
        mMix.run(SIDE, isWhole ? SIDE : ROWS);
        mTurn = isWhole ? TURNS : mTurn + 1;
        CORE_ASSERT(mTurn >= TURNS);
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
