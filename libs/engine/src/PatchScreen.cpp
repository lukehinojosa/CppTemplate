#include "PatchScreen.h"

#include "shaders/patch_even.comp.h"
#include "shaders/patch_fill.comp.h"
#include "shaders/patch_show.comp.h"

#include <algorithm>

#include <raylib.h>

#include "core/Assert.h"
#include "engine/Rays.h"

namespace engine
{
    void PatchScreen::unload()
    {
        *this = {};
        CORE_ASSERT(!mShow.isLoaded());
        CORE_ASSERT(!mShown[0].isLoaded());
    }

    const TextureHandle& PatchScreen::get(std::size_t eye) const
    {
        CORE_ASSERT(eye < MOST_EYES);
        return mShown[std::min(eye, MOST_EYES - 1)].getHandle();
    }

    bool PatchScreen::fit(int width, int height, std::size_t eye)
    {
        CORE_ASSERT(width > 0 && height > 0);
        CORE_ASSERT(eye < MOST_EYES);
        if (!mShow.isLoaded())
        {
            mShow = ComputeShader(shaders::PATCH_SHOW_COMP);
            mEven = ComputeShader(shaders::PATCH_EVEN_COMP);
            mFill = ComputeShader(shaders::PATCH_FILL_COMP);
        }
        const TextureHandle& before = mShown[eye].getHandle();
        if (!mShown[eye].isLoaded() || before.width != width || before.height != height * 2)
        {
            mShown[eye] = {}; // Gives its memory back first
            mShown[eye] = ComputePicture(width, height * 2, true);
        }
        const int halfWidth = (width + 1) / 2;
        const int halfHeight = (height + 1) / 2;
        const std::array<ComputePicture*, 4> halves = { &mLight, &mShape, &mEvenLight, &mEvenShape };
        for (ComputePicture* pHalf : halves)
        {
            if (!pHalf->isLoaded() || pHalf->getHandle().width != halfWidth || pHalf->getHandle().height != halfHeight)
            {
                *pHalf = {};
                *pHalf = ComputePicture(halfWidth, halfHeight, true);
            }
        }
        return mShow.isLoaded() && mEven.isLoaded() && mFill.isLoaded() && mShown[eye].isLoaded() &&
               std::all_of(halves.begin(), halves.end(), [](const ComputePicture* pHalf) { return pHalf->isLoaded(); });
    }

    bool PatchScreen::run(const LightPatches& patches, const LightPatches::Sight& sight, std::size_t eye)
    {
        CORE_ASSERT(patches.areReady());
        const int width = sight.depth.width;
        const int height = sight.depth.height;
        if (mHasFailed || !CORE_ASSERT(eye < MOST_EYES))
        {
            return false;
        }
        if (!fit(width, height, eye))
        {
            TraceLog(LOG_WARNING, "LIGHTING: there's no room for the picture of bounced light, so there is none");
            unload();
            mHasFailed = true;
            return false;
        }
        for (ComputeShader* pShader : { &mShow, &mEven, &mFill })
        {
            uploadEye(*pShader, sight.view);
            patches.upload(*pShader);
            pShader->set("sightSize", Vector2{ (float)width, (float)height });
            pShader->set("depthMap", sight.depth);
            pShader->set("solidMap", sight.solids);
        }
        mShow.set("halfLight", mLight);
        mShow.set("halfShape", mShape);
        mEven.set("halfLight", mLight.getHandle());
        mEven.set("halfShape", mShape.getHandle());
        mEven.set("evenLight", mEvenLight);
        mEven.set("evenShape", mEvenShape);
        mFill.set("evenLight", mEvenLight.getHandle());
        mFill.set("evenShape", mEvenShape.getHandle());
        mFill.set("shownLight", mShown[eye]);
        const TextureHandle& half = mLight.getHandle();
        mShow.run(half.width, half.height);
        mEven.run(half.width, half.height);
        mFill.run(width, height);
        return true;
    }
}
