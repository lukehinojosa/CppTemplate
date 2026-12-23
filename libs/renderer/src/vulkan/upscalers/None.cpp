#include "Upscalers.h"

#include "../../UpscalerNone.h"

namespace renderer
{
    std::span<const char* const> getUpscalerExtensions()
    {
        return {};
    }

    void stopUpscalers()
    {
    }
}
