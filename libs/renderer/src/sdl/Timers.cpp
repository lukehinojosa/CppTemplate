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

    void endTimer(bool)
    {
        CORE_ASSERT(hasTimers());
    }

    void splitTimer(std::size_t)
    {
        CORE_ASSERT(hasTimers());
    }

    bool readTimer(unsigned int, double&, std::span<double>)
    {
        return false;
    }
}
