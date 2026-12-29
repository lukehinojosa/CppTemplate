#include "engine/FoamPicture.h"

#include "shaders/water_foam.comp.h"

#include <utility>

#include <core/Assert.h>

#include "engine/Graphics.h"

namespace engine
{
    bool FoamPicture::prepare()
    {
        if (isReady() || mHasFailed)
        {
            return isReady();
        }
        ComputeShader draw(shaders::WATER_FOAM_COMP);
        ComputePicture picture(SIDE, SIDE);
        mHasFailed = !draw.isLoaded() || !picture.isLoaded();
        if (!CORE_ASSERT(!mHasFailed))
        {
            return false;
        }
        picture.setRepeating(true);
        draw.set("side", SIDE);
        draw.set("result", picture);
        draw.run(SIDE, SIDE);
        graphics::smoothWhenShrunk(picture.getHandle().id);
        mPicture = std::move(picture);
        CORE_ASSERT(isReady());
        return true;
    }
}
