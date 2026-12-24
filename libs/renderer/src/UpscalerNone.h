#pragma once

#include "renderer/Upscaler.h"

// The answers of a build with no upscalers, for the one file that gives them
namespace renderer
{
    UpscalerState startUpscaler(UpscalerKind)
    {
        return UpscalerState::NONE;
    }

    const char* getName(UpscalerKind)
    {
        return "";
    }

    [[nodiscard]] bool maySuit(UpscalerKind)
    {
        return false;
    }

    [[nodiscard]] bool canCleanRays(UpscalerKind)
    {
        return false;
    }

    UpscalerKind findOwnUpscaler()
    {
        return UpscalerKind::FSR;
    }

    unsigned int makeUpscaler(UpscalerKind, const UpscalerShape&)
    {
        return 0;
    }

    void freeUpscaler(unsigned int)
    {
    }

    UpscalerState getState(unsigned int)
    {
        return UpscalerState::NONE;
    }

    [[nodiscard]] bool upscale(unsigned int, const UpscalerInput&)
    {
        return false;
    }
}
