#pragma once

#include "Look.h"
#include "Motion.h"

namespace ui
{
    // Where things end up once everything they're inside has been moved, turned and scaled
    struct Space
    {
        Vector2 turn{ 1.0f, 0.0f }; // Which way the x axis points, as long as the scale
        Vector2 move{};
        float opacity = 1.0f;
        bool isMoving = false; // Edges line up with pixels only once it's still, or moving slowly would jerk
    };

    // Moved as the pose says about this point
    Space makeSpace(const Pose& pose, Vector2 about);
    Space nest(const Space& outer, const Space& inner);
    float getScale(const Space& space);
    Vector2 toScreen(const Space& space, Vector2 point);
    Vector2 fromScreen(const Space& space, Vector2 point);

    constexpr Vector2 getCenter(const Rectangle& area) { return { area.x + area.width / 2.0f, area.y + area.height / 2.0f }; }
    // With this much more on every side, or less when it's negative
    Rectangle grow(const Rectangle& area, float amount);
    Rectangle overlap(const Rectangle& a, const Rectangle& b);

    constexpr Rectangle EVERYWHERE = { -1.0e6f, -1.0e6f, 2.0e6f, 2.0e6f };
}
