#include "ai/NavMap.h"

#include <algorithm>

#include "core/Assert.h"

namespace ai
{
    void NavMap::startAreas()
    {
        mAreas.assign((std::size_t)getPlaceCount(), 0);
        mObstaclesAt.assign((std::size_t)getPlaceCount(), 0);
    }

    void NavMap::setArea(Vec3 middle, float radius, int area)
    {
        if (!CORE_ASSERT(area >= 0 && area < MOST_AREAS) || !CORE_ASSERT(radius > 0.0f))
        {
            return;
        }
        const auto mark = [this, middle, radius, area](int place)
        {
            if ((getPlace(place) - middle).lengthSquared() <= radius * radius)
            {
                mAreas[(std::size_t)place] = (std::uint8_t)area;
            }
        };
        visitNear(middle, radius, std::cref(mark));
        mVersion++;
    }

    void NavMap::countObstacle(const Obstacle& obstacle, int change)
    {
        CORE_ASSERT(change == 1 || change == -1);
        const float reach = obstacle.radius + mRadius;
        const auto count = [this, &obstacle, change, reach](int place)
        {
            // Anywhere beside whoever would stand there
            const Vec3 up = getUp(place);
            const Vec3 toIt = obstacle.middle - getPlace(place);
            const Vec3 nearest = up * std::clamp(dot(toIt, up), 0.0f, mHeight);
            if ((toIt - nearest).lengthSquared() < reach * reach)
            {
                std::uint16_t& obstacles = mObstaclesAt[(std::size_t)place];
                CORE_ASSERT(change > 0 || obstacles > 0);
                obstacles = (std::uint16_t)(obstacles + change);
            }
        };
        visitNear(obstacle.middle, reach + mHeight, std::cref(count));
        mVersion++;
    }

    bool NavMap::isObstacle(int obstacle) const
    {
        return obstacle >= 0 && (std::size_t)obstacle < mObstacles.size() && mObstacles[(std::size_t)obstacle].isThere;
    }

    int NavMap::addObstacle(Vec3 middle, float radius)
    {
        CORE_ASSERT(radius > 0.0f);
        const auto it = std::find_if(mObstacles.begin(), mObstacles.end(), [](const Obstacle& obstacle) { return !obstacle.isThere; });
        const std::size_t index = (std::size_t)(it - mObstacles.begin());
        if (it == mObstacles.end())
        {
            mObstacles.emplace_back();
        }
        mObstacles[index] = { middle, radius, true };
        countObstacle(mObstacles[index], 1);
        CORE_ASSERT(isObstacle((int)index));
        return (int)index;
    }

    void NavMap::moveObstacle(int obstacle, Vec3 middle)
    {
        if (!CORE_ASSERT(isObstacle(obstacle)))
        {
            return;
        }
        Obstacle& moved = mObstacles[(std::size_t)obstacle];
        // A little makes no difference, and paths needn't be found again for it
        if ((moved.middle - middle).length() >= mSpacing * 0.25f)
        {
            countObstacle(moved, -1);
            moved.middle = middle;
            countObstacle(moved, 1);
        }
    }

    void NavMap::removeObstacle(int obstacle)
    {
        if (CORE_ASSERT(isObstacle(obstacle)))
        {
            countObstacle(mObstacles[(std::size_t)obstacle], -1);
            mObstacles[(std::size_t)obstacle].isThere = false;
        }
    }
}
