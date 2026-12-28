#pragma once

#include <string>
#include <vector>

#include "LooseSand.h"
#include "Math.h"

namespace engine
{
    class Skeleton;

    // One foot as it comes down, or anything else with a sole
    struct Sole
    {
        Vector2 middle{}; // From the ground's middle, in metres along x and z
        Vector2 ahead = { 0.0f, 1.0f }; // Where its toes point
        float length = 0.27f; // Metres
        float deep = 1.0f; // Next to how far in someone usually treads
    };

    // Leaves its print. Sand under it goes aside, as a small rim.
    void pressSole(LooseSand& sand, const Sole& sole);
    // A round hollow, with what was in it all around
    void pressHollow(LooseSand& sand, Vector2 middle, float radius, float depth);

    // The bones that feet are on, by their names, or none
    std::vector<int> findFeet(const Skeleton& skeleton);
}
