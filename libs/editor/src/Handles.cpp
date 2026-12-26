#include "editor/Handles.h"

#include <algorithm>
#include <cmath>
#include <numbers>

#include <core/Assert.h>

namespace editor
{
    using engine::Vector2;
    using engine::Vector3;

    namespace
    {
        constexpr float NEAR_ENOUGH = 8.0f; // To a line, in units of the picture
        constexpr float MIDDLE = 11.0f; // The size of what's in the middle of the arrows
        constexpr float SQUARE_FROM = 0.2f; // Of an arrow's length
        constexpr float SQUARE_TO = 0.42f;
        constexpr float END_ON = 0.985f; // Any more along the way it's looked at and an arrow is hidden
        constexpr float EDGE_ON = 0.12f;
        constexpr float LEAST_SCALE = 0.001f;
        constexpr int RING_PARTS = 64;

        float findDistance(Vector2 spot, Vector2 from, Vector2 to)
        {
            const Vector2 along = to - from;
            const float squared = dot(along, along);
            const float part = squared > 0.0f ? std::clamp(dot(spot - from, along) / squared, 0.0f, 1.0f) : 0.0f;
            CORE_ASSERT(part >= 0.0f && part <= 1.0f);
            return distance(spot, from + along * part);
        }

        float roundTo(float value, float step)
        {
            CORE_ASSERT(step > 0.0f);
            return std::round(value / step) * step;
        }

        [[nodiscard]] bool isInside(Vector2 spot, const std::array<Vector2, 4>& corners)
        {
            int left = 0;
            for (std::size_t i = 0; i < corners.size(); i++)
            {
                const Vector2 side = corners[(i + 1) % corners.size()] - corners[i];
                const Vector2 to = spot - corners[i];
                left += side.x * to.y - side.y * to.x > 0.0f ? 1 : 0;
            }
            CORE_ASSERT(left <= 4);
            return left == 0 || left == 4;
        }

        // Two ways across an axis, each one long
        std::array<Vector3, 2> findAcross(Vector3 axis)
        {
            const Vector3 other = std::abs(axis.y) < 0.9f ? Vector3{ 0.0f, 1.0f, 0.0f } : Vector3{ 1.0f, 0.0f, 0.0f };
            const Vector3 first = normalize(cross(axis, other));
            CORE_ASSERT(length(first) > 0.5f);
            return { first, cross(axis, first) };
        }
    }

    void Handles::put(Tool tool, const Place& place, const SceneSight& sight, bool is2D)
    {
        CORE_ASSERT(std::isfinite(place.middle.x) && std::isfinite(place.middle.y) && std::isfinite(place.middle.z));
        if (mHeld == Grip::NONE)
        {
            mPlace = place;
            mTool = tool;
            mIs2D = is2D;
        }
        mSize = sight.findUnit(place.middle) * LENGTH;
        CORE_ASSERT(mSize > 0.0f);
    }

    Vector3 Handles::getAxis(int axis) const
    {
        CORE_ASSERT(axis >= 0 && axis < 3);
        return rotate({ axis == 0 ? 1.0f : 0.0f, axis == 1 ? 1.0f : 0.0f, axis == 2 ? 1.0f : 0.0f }, mPlace.turn);
    }

    Vector3 Handles::getAxis(Grip grip, const SceneSight& sight) const
    {
        CORE_ASSERT(grip != Grip::NONE);
        if (grip == Grip::ALL)
        {
            return -sight.findWay(mPlace.middle);
        }
        const bool isSquare = grip >= Grip::YZ;
        return getAxis((int)grip - (int)(isSquare ? Grip::YZ : Grip::X));
    }

    bool Handles::canUse(int axis, const SceneSight& sight) const
    {
        return std::abs(dot(getAxis(axis), sight.findWay(mPlace.middle))) < END_ON;
    }

    std::optional<std::array<Vector3, 4>> Handles::findSquare(int without, const SceneSight& sight) const
    {
        CORE_ASSERT(without >= 0 && without < 3);
        const Vector3 way = sight.findWay(mPlace.middle);
        if (std::abs(dot(getAxis(without), way)) < EDGE_ON)
        {
            return std::nullopt;
        }
        Vector3 first = getAxis((without + 1) % 3);
        Vector3 second = getAxis((without + 2) % 3);
        first = dot(first, way) > 0.0f ? -first : first;
        second = dot(second, way) > 0.0f ? -second : second;
        const float from = mSize * SQUARE_FROM;
        const float to = mSize * SQUARE_TO;
        const Vector3 middle = mPlace.middle;
        CORE_ASSERT(from < to);
        return std::array<Vector3, 4>{ middle + first * from + second * from, middle + first * to + second * from, middle + first * to + second * to, middle + first * from + second * to };
    }

    bool Handles::isRingUnder(Vector2 spot, Vector3 axis, float radius, bool isHalf, const SceneSight& sight, float& nearest) const
    {
        const std::array<Vector3, 2> across = findAcross(axis);
        const Vector3 way = sight.findWay(mPlace.middle);
        CORE_ASSERT(radius > 0.0f);
        bool isFound = false;
        std::optional<Vector2> before;
        for (int i = 0; i <= RING_PARTS; i++)
        {
            const float angle = 2.0f * std::numbers::pi_v<float> * (float)i / (float)RING_PARTS;
            const Vector3 out = across[0] * std::cos(angle) + across[1] * std::sin(angle);
            const bool isSeen = !isHalf || dot(out, way) < 0.05f; // The far half is behind
            const std::optional<Vector2> now = isSeen ? sight.find(mPlace.middle + out * radius) : std::nullopt;
            if (now.has_value() && before.has_value())
            {
                const float away = findDistance(spot, *before, *now);
                isFound = isFound || away < nearest;
                nearest = std::min(nearest, away);
            }
            before = now;
        }
        CORE_ASSERT(nearest >= 0.0f);
        return isFound;
    }

    Handles::Grip Handles::findRing(Vector2 spot, const SceneSight& sight) const
    {
        Grip found = Grip::NONE;
        float nearest = NEAR_ENOUGH;
        CORE_ASSERT(mTool == Tool::TURN);
        for (int axis = mIs2D ? 2 : 0; axis < 3; axis++)
        {
            if (isRingUnder(spot, getAxis(axis), mSize, true, sight, nearest))
            {
                found = (Grip)((int)Grip::X + axis);
            }
        }
        CORE_ASSERT(nearest <= NEAR_ENOUGH);
        return !mIs2D && isRingUnder(spot, getAxis(Grip::ALL, sight), mSize * RING, false, sight, nearest) ? Grip::ALL : found;
    }

    Handles::Grip Handles::findArrow(Vector2 spot, const SceneSight& sight) const
    {
        const std::optional<Vector2> middle = sight.find(mPlace.middle);
        CORE_ASSERT(mTool == Tool::MOVE || mTool == Tool::SCALE);
        if (!middle.has_value())
        {
            return Grip::NONE;
        }
        if (std::max(std::abs(spot.x - middle->x), std::abs(spot.y - middle->y)) < MIDDLE)
        {
            return Grip::ALL;
        }
        Grip found = Grip::NONE;
        float nearest = NEAR_ENOUGH;
        for (int axis = 0; axis < 3; axis++)
        {
            const std::optional<Vector2> end = canUse(axis, sight) ? sight.find(mPlace.middle + getAxis(axis) * mSize) : std::nullopt;
            const float away = end.has_value() ? findDistance(spot, *middle, *end) : nearest;
            found = away < nearest ? (Grip)((int)Grip::X + axis) : found;
            nearest = std::min(nearest, away);
        }
        for (int axis = 0; axis < 3 && mTool == Tool::MOVE && found == Grip::NONE; axis++)
        {
            const std::optional<std::array<Vector3, 4>> square = findSquare(axis, sight);
            std::array<Vector2, 4> corners{};
            bool isSeen = square.has_value();
            for (std::size_t i = 0; isSeen && i < corners.size(); i++)
            {
                const std::optional<Vector2> corner = sight.find((*square)[i]);
                isSeen = corner.has_value();
                corners[i] = corner.value_or(Vector2{});
            }
            found = isSeen && isInside(spot, corners) ? (Grip)((int)Grip::YZ + axis) : found;
        }
        CORE_ASSERT(nearest <= NEAR_ENOUGH);
        return found;
    }

    Handles::Grip Handles::find(Vector2 spot, const SceneSight& sight) const
    {
        if (mTool == Tool::NONE || !sight.find(mPlace.middle).has_value())
        {
            return Grip::NONE;
        }
        CORE_ASSERT(mSize > 0.0f);
        return mTool == Tool::TURN ? findRing(spot, sight) : findArrow(spot, sight);
    }

    std::optional<float> Handles::findAlong(Vector2 spot, Vector3 axis, const SceneSight& sight) const
    {
        const engine::Ray ray = sight.makeRay(spot);
        const Vector3 between = mPlace.middle - ray.origin;
        const float facing = dot(axis, ray.direction);
        const float spread = 1.0f - facing * facing;
        CORE_ASSERT(std::abs(length(axis) - 1.0f) < 0.01f);
        if (spread < 0.0005f)
        {
            return std::nullopt; // It goes off to nowhere there
        }
        const float along = (facing * dot(between, ray.direction) - dot(between, axis)) / spread;
        const float away = dot(between + axis * along, ray.direction);
        return away > 0.0f ? std::optional<float>(along) : std::nullopt;
    }

    std::optional<Vector3> Handles::findOnPlane(Vector2 spot, Vector3 normal, const SceneSight& sight) const
    {
        const engine::Ray ray = sight.makeRay(spot);
        const float facing = dot(normal, ray.direction);
        CORE_ASSERT(length(normal) > 0.5f);
        if (std::abs(facing) < 0.01f)
        {
            return std::nullopt;
        }
        const float away = dot(mPlace.middle - ray.origin, normal) / facing;
        return away > 0.0f ? std::optional<Vector3>(ray.origin + ray.direction * away) : std::nullopt;
    }

    void Handles::grab(Grip grip, Vector2 spot, const SceneSight& sight)
    {
        CORE_ASSERT(mHeld == Grip::NONE);
        CORE_ASSERT(mTool != Tool::NONE || grip == Grip::NONE);
        if (grip == Grip::NONE)
        {
            return;
        }
        mHeld = grip;
        mChange = {};
        mStartSpot = spot;
        mLastSpot = spot;
        mAxis = getAxis(grip, sight);
        mStart = findOnPlane(spot, mAxis, sight).value_or(mPlace.middle);
        mStartAlong = findAlong(spot, mAxis, sight).value_or(0.0f);
        mStartWay = normalize(mStart - mPlace.middle);
        mAngle = 0.0f;
        mStartSize = mSize;
    }

    const Handles::Change& Handles::drag(Vector2 spot, const SceneSight& sight, const Snap& snap)
    {
        CORE_ASSERT(mHeld != Grip::NONE);
        CORE_ASSERT(snap.move > 0.0f && snap.turn > 0.0f && snap.scale > 0.0f);
        switch (mTool)
        {
        case Tool::MOVE: move(spot, sight, snap); break;
        case Tool::TURN: turn(spot, sight, snap); break;
        case Tool::SCALE: scale(spot, sight, snap); break;
        case Tool::NONE: break;
        }
        mLastSpot = spot;
        return mChange;
    }

    Vector3 Handles::snapMove(Vector3 moved, float step) const
    {
        CORE_ASSERT(step > 0.0f);
        const bool isStraight = std::abs(mPlace.turn.w) > 0.99999f;
        const Vector3 from = isStraight ? mPlace.middle : Vector3{}; // Along the world's axes it lands on the grid's lines
        Vector3 snapped{};
        for (int axis = 0; axis < 3; axis++)
        {
            const Vector3 way = getAxis(axis);
            const float by = dot(moved, way);
            const bool isUsed = std::abs(by) > 0.0001f; // What isn't dragged stays as it is
            snapped += way * (isUsed ? roundTo(dot(from, way) + by, step) - dot(from, way) : 0.0f);
        }
        CORE_ASSERT(std::isfinite(snapped.x) && std::isfinite(snapped.y) && std::isfinite(snapped.z));
        return snapped;
    }

    void Handles::move(Vector2 spot, const SceneSight& sight, const Snap& snap)
    {
        Vector3 moved{};
        CORE_ASSERT(mTool == Tool::MOVE);
        if (mHeld <= Grip::Z)
        {
            const std::optional<float> along = findAlong(spot, mAxis, sight);
            if (!along.has_value())
            {
                return;
            }
            moved = mAxis * (*along - mStartAlong);
        }
        else
        {
            const std::optional<Vector3> place = findOnPlane(spot, mAxis, sight);
            if (!place.has_value())
            {
                return;
            }
            moved = *place - mStart;
        }
        mChange.moved = snap.isOn ? snapMove(moved, snap.move) : moved;
        CORE_ASSERT(std::isfinite(mChange.moved.x));
    }

    void Handles::turn(Vector2 spot, const SceneSight& sight, const Snap& snap)
    {
        const std::optional<Vector3> before = findOnPlane(mLastSpot, mAxis, sight);
        const std::optional<Vector3> now = findOnPlane(spot, mAxis, sight);
        const bool isEdgeOn = std::abs(dot(mAxis, sight.findWay(mPlace.middle))) < EDGE_ON;
        CORE_ASSERT(mTool == Tool::TURN);
        if (isEdgeOn || !before.has_value() || !now.has_value())
        {
            // Seen as a line, so it goes by how far the mouse goes along it
            const Vector3 along = cross(mAxis, -sight.findWay(mPlace.middle));
            const float by = dot(Vector2{ spot.x - mLastSpot.x, mLastSpot.y - spot.y }, Vector2{ dot(along, sight.getRight()), dot(along, sight.getUp()) });
            mAngle += engine::toDegrees(by / LENGTH);
        }
        else
        {
            const Vector3 from = *before - mPlace.middle;
            const Vector3 to = *now - mPlace.middle;
            mAngle += engine::toDegrees(std::atan2(dot(cross(from, to), mAxis), dot(from, to)));
        }
        mChange.angle = snap.isOn ? roundTo(mAngle, snap.turn) : mAngle;
        mChange.turned = engine::fromAxisAngle(mAxis, engine::toRadians(mChange.angle));
        CORE_ASSERT(std::isfinite(mChange.angle));
    }

    void Handles::scale(Vector2 spot, const SceneSight& sight, const Snap& snap)
    {
        float times = 1.0f;
        CORE_ASSERT(mTool == Tool::SCALE);
        CORE_ASSERT(mStartSize > 0.0f);
        if (mHeld == Grip::ALL)
        {
            times = std::exp((spot.x - mStartSpot.x + mStartSpot.y - spot.y) / LENGTH);
        }
        else
        {
            const std::optional<float> along = findAlong(spot, mAxis, sight);
            times = along.has_value() ? 1.0f + (*along - mStartAlong) / mStartSize : dot(mChange.scaled, Vector3{ mHeld == Grip::X ? 1.0f : 0.0f, mHeld == Grip::Y ? 1.0f : 0.0f, mHeld == Grip::Z ? 1.0f : 0.0f });
        }
        times = std::max(snap.isOn ? std::max(roundTo(times, snap.scale), snap.scale) : times, LEAST_SCALE);
        const bool isAll = mHeld == Grip::ALL;
        mChange.scaled = { isAll || mHeld == Grip::X ? times : 1.0f, isAll || mHeld == Grip::Y ? times : 1.0f, (isAll && !mIs2D) || mHeld == Grip::Z ? times : 1.0f };
    }
}
