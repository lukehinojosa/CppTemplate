#pragma once

#include "Math.h"

namespace engine
{
    // A place in a world too big for a Vector3, which is only exact to 12 cm by 2,000 km from where it starts.
    // Take two apart for a Vector3 between them, which is exact as long as they're near each other.
    struct WorldPlace
    {
        double x = 0.0;
        double y = 0.0;
        double z = 0.0;
    };

    constexpr WorldPlace operator+(const WorldPlace& from, Vector3 by)
    {
        return { from.x + (double)by.x, from.y + (double)by.y, from.z + (double)by.z };
    }

    constexpr Vector3 operator-(const WorldPlace& to, const WorldPlace& from)
    {
        return { (float)(to.x - from.x), (float)(to.y - from.y), (float)(to.z - from.z) };
    }

    // How far to move the start of everyone's numbers for this to be near it again, or nowhere while it's within reach.
    // It's in whole steps, which take nothing away from how exact anything is.
    Vector3 findOriginMove(const WorldPlace& place, float reach);
}
