#pragma once

#include <array>
#include <cstddef>

#include "Around.h"
#include "Material.h"
#include "Scene.h"

namespace acoustics
{
    constexpr std::size_t MOST_MIRRORS = 12; // Separate echoes of one sound
    constexpr std::size_t GRAPH_STEPS = 200;
    constexpr float GRAPH_STEP = 0.005f; // Seconds

    // How a sound gets to the ears without bouncing. Energy is against hearing it from as far away in the open.
    struct Direct
    {
        Vec3 from{}; // Where it seems to be, such as the doorway it comes through
        Bands left = { 1.0f, 1.0f, 1.0f }; // Of its energy, after whatever is in the way
        float further = 0.0f; // Metres more than the straight way that it comes
        Vec3 opening{}; // The way round it was last found by
        bool hasOpening = false;
    };

    // An echo off something flat, or off a few of them in turn. It sounds just like another source, as far away as it seems to be.
    struct Mirror
    {
        Vec3 from{};
        Bands energy{}; // Against hearing the source from a metre away, as for everything that has bounced
        float missing = 0.0f; // Seconds since it was last found
        unsigned int id = 0; // 0 is none
    };

    // What one source sounds like where the ears are
    struct Heard
    {
        unsigned int id = 0; // 0 is none
        Vec3 position{};
        Direct direct;
        std::array<Mirror, MOST_MIRRORS> mirrors{};
        Bands late{}; // Energy of everything that has bounced about too much to tell apart
        Around around = EVENLY; // Where that comes from, as shares of it
        float lateAfter = 0.0f; // Metres further than the straight way that it starts
    };

    // What the place itself sounds like
    struct Room
    {
        Bands seconds = { 0.2f, 0.2f, 0.2f }; // Until an echo is a millionth as strong
        float openness = 1.0f; // How much of what's around is open, from 0 to 1
        std::array<float, GRAPH_STEPS> graph{}; // Echoes over time after a clap at the first source, middle band, unsmoothed
    };

    // Straight, through walls, or round one corner. Remembers the way round in before, which is for the same source.
    Direct findDirect(const Scene& scene, Vec3 ears, Vec3 source, const Direct& before, unsigned int seed);
}
