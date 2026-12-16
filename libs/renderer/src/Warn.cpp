#include "Warn.h"

#include <SDL3/SDL_error.h>
#include <SDL3/SDL_log.h>

#include <core/Assert.h>

namespace renderer
{
    void warn(const char* pWhat)
    {
        CORE_ASSERT(pWhat != nullptr);
        SDL_LogWarn(SDL_LOG_CATEGORY_GPU, "GRAPHICS: %s. %s", pWhat, SDL_GetError());
        SDL_ClearError(); // So it isn't blamed for what goes wrong next
    }
}
