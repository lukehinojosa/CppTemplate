#include "editor/SceneSight.h"

#include <algorithm>
#include <cmath>

#include <core/Assert.h>

namespace editor
{
    using engine::Vector2;
    using engine::Vector3;

    namespace
    {
        constexpr float NEAREST = 0.02f; // Metres
        constexpr float BEHIND = 1000.0f; // How far back a flat view still sees, as what's behind the eye is in it too
    }

    SceneSight::SceneSight(const engine::Camera3D& camera, engine::Rectangle area) : mArea(area), mPosition(camera.position), mForward(normalize(camera.target - camera.position)), mRight(normalize(cross(mForward, camera.up))), mUp(cross(mRight, mForward))
    {
        CORE_ASSERT(area.width > 0.0f && area.height > 0.0f);
        CORE_ASSERT(length(mRight) > 0.5f);
        mIsFlat = camera.projection == engine::Projection::ORTHOGRAPHIC;
        mUnit = (mIsFlat ? camera.fovy : 2.0f * std::tan(engine::toRadians(camera.fovy) * 0.5f)) / area.height;
    }

    std::optional<Vector2> SceneSight::find(Vector3 place) const
    {
        const float depth = findDepth(place);
        if (!mIsFlat && depth < NEAREST * 0.99f)
        {
            return std::nullopt;
        }
        const float unit = mUnit * (mIsFlat ? 1.0f : depth);
        CORE_ASSERT(unit > 0.0f);
        const Vector3 away = place - mPosition;
        return Vector2{ mArea.x + mArea.width * 0.5f + dot(away, mRight) / unit, mArea.y + mArea.height * 0.5f - dot(away, mUp) / unit };
    }

    engine::Ray SceneSight::makeRay(Vector2 spot) const
    {
        const float right = (spot.x - mArea.x - mArea.width * 0.5f) * mUnit;
        const float up = (mArea.y + mArea.height * 0.5f - spot.y) * mUnit;
        const Vector3 aside = mRight * right + mUp * up;
        CORE_ASSERT(std::isfinite(right) && std::isfinite(up));
        return mIsFlat ? engine::Ray{ mPosition + aside - mForward * BEHIND, mForward } : engine::Ray{ mPosition, normalize(mForward + aside) };
    }

    float SceneSight::findUnit(Vector3 place) const
    {
        return mUnit * (mIsFlat ? 1.0f : std::max(findDepth(place), NEAREST));
    }

    Vector3 SceneSight::findWay(Vector3 place) const
    {
        const Vector3 away = place - mPosition;
        return mIsFlat || length(away) < NEAREST ? mForward : normalize(away);
    }

    bool SceneSight::clip(Vector3& from, Vector3& to) const
    {
        const float first = findDepth(from);
        const float second = findDepth(to);
        if (mIsFlat || (first >= NEAREST && second >= NEAREST))
        {
            return true;
        }
        if (first < NEAREST && second < NEAREST)
        {
            return false;
        }
        CORE_ASSERT(first != second);
        const Vector3 between = lerp(from, to, (NEAREST - first) / (second - first));
        (first < NEAREST ? from : to) = between;
        return true;
    }
}
