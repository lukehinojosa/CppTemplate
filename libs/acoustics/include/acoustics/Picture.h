#pragma once

#include <array>
#include <cstddef>
#include <vector>

#include <core/FixedVector.h>

#include "Scene.h"

namespace acoustics
{
    constexpr std::size_t MOST_SOURCES = 8; // Sounds with echoes of their own at once
    constexpr int MOST_REPEATS = 3; // Flat things in a row that one separate echo can come off

    struct Source
    {
        unsigned int id = 0;
        Vec3 position{};
    };

    // What to find out
    struct Request
    {
        Vec3 ears{};
        core::FixedVector<Source, MOST_SOURCES> sources;
        int rays = 192;
        int bounces = 10;
        unsigned int seed = 0; // Another one sends the rays other ways
    };

    // What rays from the ears found, as a picture with a column for each ray. A graphics card can draw the very same one,
    // so whatever reads it needn't know which made it. Each spot is a distance followed by low, middle and high energy.
    //
    // The first rows are each bounce: how far the ray had come, or below 0 when it left for good, and what was left of it.
    // Then come as many for each source: how far its sound came by way of that bounce, and how loud it is.
    // The last ones are pairs for each source: the place it seems to be in a mirror, with 1 after it if it's heard, and how
    // loud. The first pair is for one mirror, the next for a mirror seen in another, and so on.
    struct Picture
    {
        using Spot = std::array<float, 4>;

        Request request;
        std::vector<Spot> spots;

        static constexpr int countRows(int bounces, int sources) { return bounces * (1 + sources) + sources * MOST_REPEATS * 2; }
        void fit();
        int getWidth() const { return request.rays; }
        int getHeight() const { return countRows(request.bounces, (int)request.sources.size()); }
        Spot& at(int ray, int row);
        const Spot& at(int ray, int row) const;

        int getHeardRow(int source, int bounce) const { return request.bounces * (1 + source) + bounce; }
        int getMirrorRow(int source, int repeat) const
        {
            return request.bounces * (1 + (int)request.sources.size()) + (source * MOST_REPEATS + repeat) * 2;
        }
    };

    // Which way a ray leaves the ears, all of them evenly spread
    Vec3 findDirection(int ray, int rays, unsigned int seed);
    // Fills in the picture's columns from first up to end on this thread. Call fit() before the first.
    void traceColumns(const Scene& scene, Picture& picture, int first, int end);
}
