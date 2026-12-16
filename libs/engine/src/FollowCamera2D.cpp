#include "engine/FollowCamera2D.h"

#include <algorithm>
#include <cmath>

#include "core/Assert.h"

namespace engine
{
    namespace
    {
        constexpr float AHEAD_SECONDS = 0.4f; // To get used to a new direction

        float findShare(float dt, float seconds)
        {
            return seconds > 0.0f ? 1.0f - std::exp(-dt / seconds) : 1.0f;
        }

        // Moves only as far as it's pulled by something at the edge of its room
        float pull(float anchor, float focus, float room)
        {
            return std::clamp(anchor, focus - room / 2.0f, focus + room / 2.0f);
        }

        float keepBetween(float middle, float start, float length, float seen)
        {
            CORE_ASSERT(seen > 0.0f);
            return length <= seen ? start + length / 2.0f : std::clamp(middle, start + seen / 2.0f, start + length - seen / 2.0f);
        }
    }

    Vector2 FollowCamera2D::keepInside(Vector2 middle) const
    {
        if (bounds.width <= 0.0f || bounds.height <= 0.0f)
        {
            return middle;
        }
        return { keepBetween(middle.x, bounds.x, bounds.width, size.x / zoom), keepBetween(middle.y, bounds.y, bounds.height, size.y / zoom) };
    }

    void FollowCamera2D::update(Vector2 focus, float dt)
    {
        if (!CORE_ASSERT(dt >= 0.0f) || !CORE_ASSERT(zoom > 0.0f && size.x > 0.0f && size.y > 0.0f))
        {
            return;
        }
        shake.update(dt);
        if (!mHasFocus)
        {
            mAnchor = focus;
            mLast = focus;
            mAhead = {};
            mMiddle = keepInside(focus);
            mHasFocus = true;
            return;
        }
        mAnchor = { pull(mAnchor.x, focus.x, deadZone.x), pull(mAnchor.y, focus.y, deadZone.y) };
        const Vector2 speed = dt > 0.0f ? (focus - mLast) / dt : Vector2{};
        mLast = focus;
        const Vector2 ahead = { std::clamp(speed.x * lookAhead.x, -mostAhead, mostAhead), std::clamp(speed.y * lookAhead.y, -mostAhead, mostAhead) };
        mAhead = lerp(mAhead, ahead, findShare(dt, AHEAD_SECONDS));
        mMiddle = lerp(mMiddle, keepInside(mAnchor + mAhead), findShare(dt, smoothing));
    }

    Camera2D FollowCamera2D::getView() const
    {
        Camera2D view = { size / 2.0f, mMiddle, 0.0f, zoom };
        shake.apply(view);
        view.target = keepInside(view.target);
        if (isOnPixels)
        {
            // Half the view can be half a pixel, so it's the corner that's kept to whole ones
            const Vector2 corner = view.target * zoom - view.offset;
            view.target = (Vector2{ std::round(corner.x), std::round(corner.y) } + view.offset) / zoom;
        }
        CORE_ASSERT(std::isfinite(view.target.x) && std::isfinite(view.target.y));
        CORE_ASSERT(view.zoom > 0.0f);
        return view;
    }

    Rectangle FollowCamera2D::getSeen() const
    {
        const Vector2 corner = toWorld({});
        return { corner.x, corner.y, size.x / zoom, size.y / zoom };
    }

    Vector2 FollowCamera2D::toWorld(Vector2 point) const
    {
        const Camera2D view = getView();
        return (point - view.offset) / view.zoom + view.target;
    }

    Vector2 FollowCamera2D::toScreen(Vector2 point) const
    {
        const Camera2D view = getView();
        return (point - view.target) * view.zoom + view.offset;
    }
}
