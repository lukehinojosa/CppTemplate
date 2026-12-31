#include "engine/WaterShade.h"

#include <algorithm>

#include <core/Assert.h>

#include "shaders/water_tile.comp.h"

namespace engine
{
    Vector4 WaterShade::findTile(int which) const
    {
        const One& one = all[(std::size_t)std::clamp(which, 0, MOST - 1)];
        CORE_ASSERT(which >= 0 && which < MOST);
        if (shared.id == 0 || shared.width <= 0)
        {
            return { 0.0f, 0.0f, 1.0f, 0.5f / (float)std::max(one.light.width, 1) };
        }
        const float pixel = 1.0f / (float)shared.width;
        const int row = which / 2;
        return { (float)(which % 2) * 0.5f, (float)row * 0.5f, (float)one.light.width * pixel, 0.5f * pixel };
    }

    bool WaterTiles::prepare(int wide)
    {
        CORE_ASSERT(wide > 0);
        if (mHasFailed || !ComputeShader::isPossible())
        {
            return false;
        }
        if (mWide < wide)
        {
            mCopy.isLoaded() ? void() : void(mCopy = ComputeShader(shaders::WATER_TILE_COMP));
            mPicture = ComputePicture(wide * 2, wide * 2, true);
            mWide = wide;
            mHasFailed = !mCopy.isLoaded() || !mPicture.isLoaded();
        }
        return !mHasFailed;
    }

    void WaterTiles::gather(WaterShade& shade)
    {
        if (shade.count < 2)
        {
            return;
        }
        int wide = 0;
        std::for_each(shade.all.begin(), shade.all.begin() + shade.count, [&wide](const WaterShade::One& one) { wide = std::max(wide, one.light.width); });
        const bool isWhole = wide > mWide || shade.count == 2;
        if (!prepare(wide))
        {
            shade.count = 1; // The others have none
            return;
        }
        for (int i = isWhole ? 0 : shade.count - 1; i < shade.count; i++)
        {
            const TextureHandle& from = shade.all[(std::size_t)i].light;
            mCopy.set("wide", from.width);
            mCopy.set("right", i % 2 * mWide);
            mCopy.set("down", i / 2 * mWide);
            mCopy.set("from", from);
            mCopy.set("result", mPicture);
            mCopy.run(from.width, from.width);
        }
        shade.shared = mPicture.getHandle();
        CORE_ASSERT(shade.shared.width == mWide * 2);
    }
}
