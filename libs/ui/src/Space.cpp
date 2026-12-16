#include "ui/Space.h"

#include <algorithm>
#include <cmath>

#include <core/Assert.h>

namespace ui
{
    namespace
    {
        // Turns and scales one by the other
        Vector2 twist(Vector2 point, Vector2 turn)
        {
            return { point.x * turn.x - point.y * turn.y, point.x * turn.y + point.y * turn.x };
        }
    }

    Space makeSpace(const Pose& pose, Vector2 about)
    {
        CORE_ASSERT(std::isfinite(pose.turn) && std::isfinite(pose.scale));
        CORE_ASSERT(pose.opacity >= 0.0f);
        const float angle = engine::toRadians(pose.turn);
        Space space;
        space.turn = { std::cos(angle) * pose.scale, std::sin(angle) * pose.scale };
        space.move = about + pose.shift - twist(about, space.turn);
        space.opacity = std::min(pose.opacity, 1.0f);
        space.isMoving = pose.scale != 1.0f || pose.turn != 0.0f || pose.shift.x != 0.0f || pose.shift.y != 0.0f;
        return space;
    }

    Space nest(const Space& outer, const Space& inner)
    {
        return { twist(inner.turn, outer.turn), toScreen(outer, inner.move), outer.opacity * inner.opacity, outer.isMoving || inner.isMoving };
    }

    float getScale(const Space& space)
    {
        return engine::length(space.turn);
    }

    Vector2 toScreen(const Space& space, Vector2 point)
    {
        return twist(point, space.turn) + space.move;
    }

    Vector2 fromScreen(const Space& space, Vector2 point)
    {
        const float squared = engine::dot(space.turn, space.turn);
        if (squared <= 0.0f)
        {
            return {};
        }
        return twist(point - space.move, { space.turn.x / squared, -space.turn.y / squared });
    }

    Rectangle grow(const Rectangle& area, float amount)
    {
        return { area.x - amount, area.y - amount, std::max(area.width + 2.0f * amount, 0.0f), std::max(area.height + 2.0f * amount, 0.0f) };
    }

    Rectangle overlap(const Rectangle& a, const Rectangle& b)
    {
        const float left = std::max(a.x, b.x);
        const float top = std::max(a.y, b.y);
        return { left, top, std::max(std::min(a.x + a.width, b.x + b.width) - left, 0.0f),
                 std::max(std::min(a.y + a.height, b.y + b.height) - top, 0.0f) };
    }
}
