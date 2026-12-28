#include "renderer/Rays.h"

// SDL3 has no way to follow rays
namespace renderer
{
    bool hasRays()
    {
        return false;
    }

    unsigned int makeRayShape(const Geometry&, const Draw&, bool)
    {
        return 0;
    }

    void freeRayShape(unsigned int)
    {
    }

    void updateRayShape(unsigned int)
    {
    }

    void setRayScene(std::span<const RaySolid>)
    {
    }

    void setRayBuffers(std::span<const unsigned int>)
    {
    }
}
