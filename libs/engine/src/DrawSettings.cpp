#include "engine/DrawSettings.h"

#include <raylib.h>
#include <rlgl.h>

#include "core/Assert.h"

// Shapes wait in a batch, so those already asked for have to be drawn before anything changes
namespace engine
{
    void setBlend(Blend blend)
    {
        rlDrawRenderBatchActive();
        if (blend == Blend::NONE)
        {
            rlDisableColorBlend();
            return;
        }
        rlEnableColorBlend();
        switch (blend)
        {
        case Blend::NONE:
            break;
        case Blend::NORMAL:
            EndBlendMode();
            break;
        case Blend::ADD:
            BeginBlendMode(BLEND_ADDITIVE);
            break;
        case Blend::MULTIPLY:
            BeginBlendMode(BLEND_MULTIPLIED);
            break;
        case Blend::PREMULTIPLIED:
            BeginBlendMode(BLEND_ALPHA_PREMULTIPLY);
            break;
        }
    }

    void setDepthTest(bool isOn)
    {
        rlDrawRenderBatchActive();
        if (isOn)
        {
            rlEnableDepthTest();
        }
        else
        {
            rlDisableDepthTest();
        }
    }

    void setDepthWrite(bool isOn)
    {
        rlDrawRenderBatchActive();
        if (isOn)
        {
            rlEnableDepthMask();
        }
        else
        {
            rlDisableDepthMask();
        }
    }

    void setBothSides(bool isOn)
    {
        rlDrawRenderBatchActive();
        if (isOn)
        {
            rlDisableBackfaceCulling();
        }
        else
        {
            rlEnableBackfaceCulling();
        }
    }

    void setViewDistance(double nearest, double furthest)
    {
        if (CORE_ASSERT(nearest > 0.0) && CORE_ASSERT(furthest > nearest))
        {
            rlSetClipPlanes(nearest, furthest);
        }
    }
}
