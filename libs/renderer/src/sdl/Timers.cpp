#include <core/Assert.h>

#include "renderer/Graphics.h"

// SDL can't time the graphics card, so nothing asks for the rest of these
namespace renderer
{
    bool hasTimers()
    {
        return false;
    }

    unsigned int makeTimer()
    {
        return 0;
    }

    void freeTimer(unsigned int timer)
    {
        CORE_ASSERT(timer == 0);
    }

    void beginTimer(unsigned int)
    {
        CORE_ASSERT(hasTimers());
    }

    void endTimer()
    {
        CORE_ASSERT(hasTimers());
    }

    bool readTimer(unsigned int, double&)
    {
        return false;
    }
}
