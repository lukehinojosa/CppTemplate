#pragma once

#include <engine/Math.h>
#include <engine/Tilemap.h>

namespace creatures2d
{
    struct Point;

    // What can be held, found by looking along a line or round a place
    struct Hold
    {
        engine::Vector2 at{};
        engine::Vector2 out = { 0.0f, -1.0f }; // Away from the surface, or along a pole for one
        engine::Pole pole = engine::Pole::NONE;
    };

    enum class Platforms
    {
        PASS, // Gone through, as from below
        STAND // Met from above
    };

    // Whether that spot is inside something solid: blocks, under a slope, and the top of a platform if asked
    [[nodiscard]] bool isSolidAt(const engine::Tilemap& map, engine::Vector2 at, Platforms platforms = Platforms::PASS);
    // The first solid thing between two places
    [[nodiscard]] bool castLine(const engine::Tilemap& map, engine::Vector2 from, engine::Vector2 to, Platforms platforms, Hold& hit);
    // The nearest pole within reach of a place
    [[nodiscard]] bool findPole(const engine::Tilemap& map, engine::Vector2 near, float reach, Hold& hit);
    // Out of whatever solid tiles it's in, losing some of its speed along them and all of it into them
    void touchTiles(const engine::Tilemap& map, Point& point, float grip);
    // Back to where it was before going into something, if it went so far in one step that it could have gone through
    void stopTunnelling(const engine::Tilemap& map, Point& point);
}
