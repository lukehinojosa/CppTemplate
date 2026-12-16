#include "ai/PathFollower.h"

#include <algorithm>
#include <cmath>
#include <utility>

#include "core/Assert.h"

namespace ai
{
    void PathFollower::follow(Path path)
    {
        mPath = std::move(path);
        mAlong = 0.0f;
        mNext = 1;
        CORE_ASSERT(mNext > 0);
    }

    float PathFollower::getDistanceLeft() const
    {
        float left = -mAlong;
        for (std::size_t i = mNext; i < mPath.points.size(); i++)
        {
            left += (mPath.points[i].place - mPath.points[i - 1].place).length();
        }
        CORE_ASSERT(std::isfinite(left));
        return std::max(left, 0.0f);
    }

    void PathFollower::advance(float distance)
    {
        if (!CORE_ASSERT(distance >= 0.0f) || !isFollowing())
        {
            return;
        }
        mAlong += distance;
        // Bounded: each pass goes past one more point
        while (isFollowing() && !isAtJump())
        {
            const float length = (mPath.points[mNext].place - mPath.points[mNext - 1].place).length();
            if (mAlong < length)
            {
                return;
            }
            mAlong -= length;
            mNext++;
        }
        mAlong = 0.0f;
        CORE_ASSERT(mNext <= mPath.points.size());
    }

    Footing PathFollower::getFooting() const
    {
        if (mPath.points.empty())
        {
            return {};
        }
        CORE_ASSERT(mNext >= 1);
        const PathPoint& last = mPath.points[std::min(mNext, mPath.points.size()) - 1];
        if (!isFollowing())
        {
            return { last.place, last.up, true };
        }
        const PathPoint& next = mPath.points[mNext];
        const float length = (next.place - last.place).length();
        const float part = length > 0.0f ? std::clamp(mAlong / length, 0.0f, 1.0f) : 0.0f;
        const Vec3 up = mix(last.up, next.up, part).normalized();
        CORE_ASSERT(std::isfinite(part));
        return { mix(last.place, next.place, part), up, true };
    }

    Vec3 PathFollower::getForward() const
    {
        if (mPath.points.size() < 2)
        {
            return {};
        }
        const std::size_t next = std::min(mNext, mPath.points.size() - 1);
        CORE_ASSERT(next >= 1);
        const Vec3 way = mPath.points[next].place - mPath.points[next - 1].place;
        return flatten(way, getFooting().up).normalized();
    }

    Vec3 PathFollower::steer(Vec3 position, float lookAhead)
    {
        CORE_ASSERT(lookAhead > 0.0f);
        // Bounded: each pass goes past one more point
        while (isFollowing() && !isAtJump())
        {
            const Vec3 start = mPath.points[mNext - 1].place;
            const Vec3 line = mPath.points[mNext].place - start;
            const float length = line.length();
            mAlong = std::max(mAlong, dot(position - start, line.normalized()));
            const bool canCut = mNext + 1 < mPath.points.size() && mPath.points[mNext + 1].jump < 0 && mAlong > length - lookAhead;
            const bool isPastCorner = canCut && getDistanceTo(position, mNext + 1) < getDistanceTo(position, mNext);
            if (mAlong < length && !isPastCorner)
            {
                break;
            }
            mNext++;
            mAlong = 0.0f;
        }
        if (!isFollowing() || isAtJump())
        {
            return {};
        }
        const Footing at = getFooting();
        CORE_ASSERT(at.isThere);
        return flatten(findAhead(lookAhead) - position, at.up).normalized();
    }

    Vec3 PathFollower::findAhead(float distance) const
    {
        float left = mAlong + distance;
        std::size_t i = mNext;
        // Bounded: by how many points there are
        for (; i < mPath.points.size() && mPath.points[i].jump < 0; i++)
        {
            const Vec3 start = mPath.points[i - 1].place;
            const Vec3 line = mPath.points[i].place - start;
            const float length = line.length();
            if (left < length)
            {
                return start + line * (left / length);
            }
            left -= length;
        }
        CORE_ASSERT(i >= 1 && i <= mPath.points.size());
        CORE_ASSERT(left >= 0.0f);
        return mPath.points[i - 1].place;
    }

    float PathFollower::getDistanceOff(Vec3 position) const
    {
        if (mPath.points.empty())
        {
            return 0.0f;
        }
        CORE_ASSERT(mNext >= 1);
        return getDistanceTo(position, std::min(mNext, mPath.points.size() - 1));
    }

    float PathFollower::getDistanceTo(Vec3 position, std::size_t next) const
    {
        const Vec3 start = mPath.points[next > 0 ? next - 1 : 0].place;
        const Vec3 line = mPath.points[next].place - start;
        const float size = line.lengthSquared();
        const float part = size > 0.0f ? std::clamp(dot(position - start, line) / size, 0.0f, 1.0f) : 0.0f;
        CORE_ASSERT(std::isfinite(part));
        CORE_ASSERT(next < mPath.points.size());
        return (position - start - line * part).length();
    }

    int PathFollower::getJump() const
    {
        return isAtJump() ? mPath.points[mNext].jump : -1;
    }

    Footing PathFollower::getJumpEnd() const
    {
        if (!CORE_ASSERT(isAtJump()))
        {
            return getFooting();
        }
        const PathPoint& end = mPath.points[mNext];
        return { end.place, end.up, true };
    }

    void PathFollower::finishJump()
    {
        if (CORE_ASSERT(isAtJump()))
        {
            mNext++;
            mAlong = 0.0f;
        }
    }
}
