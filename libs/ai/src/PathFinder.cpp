#include "ai/PathFinder.h"

#include <algorithm>
#include <cmath>

#include "core/Assert.h"

namespace ai
{
    float Path::getLength() const
    {
        float length = 0.0f;
        for (std::size_t i = 1; i < points.size(); i++)
        {
            length += (points[i].place - points[i - 1].place).length();
        }
        CORE_ASSERT(length >= 0.0f);
        return length;
    }

    bool PathFinder::find(const NavMap& map, Vec3 from, Vec3 to, Path& path, const PathWish& wish)
    {
        path.points.clear();
        path.isWhole = false;
        mLooked = 0;
        const int start = map.findPlace(from, wish.reach);
        const int goal = map.findPlace(to, wish.reach);
        if (start < 0)
        {
            return false;
        }
        mLeastCost = map.getShortcut();
        for (const float cost : wish.areaCosts)
        {
            CORE_ASSERT(cost >= 0.0f);
            mLeastCost = cost > 0.0f ? std::min(mLeastCost, cost * map.getShortcut()) : mLeastCost;
        }
        // Without a place to end, it still gets nearer to whatever is nearest
        const int wanted = goal >= 0 ? goal : map.findPlace(to, wish.reach * 8.0f);
        const int end = search(map, start, wanted >= 0 ? wanted : start, wish);
        CORE_ASSERT(end >= 0 && end < map.getPlaceCount());
        path.isWhole = goal >= 0 && end == goal;
        listStops(map, end, to, path.isWhole);
        makePath(map, from, path);
        return path.isWhole;
    }

    void PathFinder::open(int place, const Visit& visit, float left)
    {
        Visit& known = mVisits[(std::size_t)place];
        CORE_ASSERT(visit.cost >= 0.0f);
        CORE_ASSERT(left >= 0.0f);
        if (known.search == mSearch && (known.isDone || known.cost <= visit.cost))
        {
            return;
        }
        known = visit;
        known.search = mSearch;
        mOpen.push_back({ visit.cost + left * mLeastCost, place });
        std::push_heap(mOpen.begin(), mOpen.end(), [](const Open& a, const Open& b) { return a.total > b.total; });
    }

    int PathFinder::search(const NavMap& map, int start, int goal, const PathWish& wish)
    {
        if (mVisits.size() != (std::size_t)map.getPlaceCount())
        {
            mVisits.assign((std::size_t)map.getPlaceCount(), {});
            mSearch = 0;
        }
        mSearch++;
        mOpen.clear();
        const Vec3 aim = map.getPlace(goal);
        int nearest = start;
        float least = (map.getPlace(start) - aim).length();
        open(start, {}, least);
        // Bounded: by the places it may look at, and one more entry for each better way to one
        while (!mOpen.empty() && mLooked < wish.mostPlaces)
        {
            std::pop_heap(mOpen.begin(), mOpen.end(), [](const Open& a, const Open& b) { return a.total > b.total; });
            const int place = mOpen.back().place;
            mOpen.pop_back();
            Visit& visit = mVisits[(std::size_t)place];
            CORE_ASSERT(visit.search == mSearch);
            if (visit.isDone)
            {
                continue;
            }
            visit.isDone = true;
            mLooked++;
            const float left = (map.getPlace(place) - aim).length();
            if (left < least)
            {
                nearest = place;
                least = left;
            }
            if (place == goal)
            {
                return goal;
            }
            openLinks(map, place, goal, wish);
        }
        CORE_ASSERT(nearest >= 0);
        return nearest;
    }

    void PathFinder::openLinks(const NavMap& map, int place, int goal, const PathWish& wish)
    {
        const float sofar = mVisits[(std::size_t)place].cost;
        const Vec3 aim = map.getPlace(goal);
        CORE_ASSERT(sofar >= 0.0f);
        mLinks.clear();
        map.listLinks(place, mLinks);
        for (const NavLink& link : mLinks)
        {
            CORE_ASSERT(link.to >= 0 && link.to < map.getPlaceCount());
            const float cost = wish.areaCosts[(std::size_t)map.getArea(link.to)];
            if (cost > 0.0f && !map.isBlocked(link.to))
            {
                open(link.to, { sofar + link.length * cost, place, link.jump, mSearch, false }, (map.getPlace(link.to) - aim).length());
            }
        }
    }

    void PathFinder::listStops(const NavMap& map, int end, Vec3 to, bool isWhole)
    {
        mStops.clear();
        const int most = map.getPlaceCount();
        int place = end;
        for (int i = 0; i < most && place >= 0; i++)
        {
            const Visit& visit = mVisits[(std::size_t)place];
            CORE_ASSERT(visit.search == mSearch);
            mStops.push_back({ { map.getPlace(place), map.getUp(place), true }, place, visit.jump });
            place = visit.from;
        }
        std::reverse(mStops.begin(), mStops.end());
        CORE_ASSERT(!mStops.empty() && mStops.back().place == end);
        const Footing last = map.findFooting(to, map.getUp(end));
        if (isWhole && last.isThere && map.hasRoom(last))
        {
            mStops.push_back({ last, end, -1 });
        }
        CORE_ASSERT(mStops.front().jump < 0);
    }

    bool PathFinder::canStep(const NavMap& map, int from, int to)
    {
        CORE_ASSERT(from >= 0);
        if (to < 0 || map.isBlocked(to) || map.getArea(to) != map.getArea(from))
        {
            return false;
        }
        mLinks.clear();
        map.listLinks(from, mLinks);
        return from == to || std::any_of(mLinks.begin(), mLinks.end(), [to](const NavLink& link) { return link.to == to && link.jump < 0; });
    }

    bool PathFinder::walk(const NavMap& map, const Stop& from, const Stop& to)
    {
        mWalk.clear();
        Footing at = from.footing;
        int place = from.place;
        const float stride = map.getSpacing() * 0.5f;
        float left = (to.footing.place - at.place).length();
        const int most = (int)(left / stride * 2.0f) + 4;
        CORE_ASSERT(stride > 0.0f);
        for (int i = 0; i < most; i++)
        {
            if (left <= stride)
            {
                mWalk.push_back({ to.footing.place, to.footing.up, -1 });
                return canStep(map, place, to.place);
            }
            const Vec3 way = map.keepToGround(to.footing.place - at.place, at.up).normalized();
            at = map.findFooting(at.place + way * stride, at.up);
            const int next = at.isThere ? map.findPlace(at.place, map.getSpacing()) : -1;
            if (!canStep(map, place, next) || !map.hasRoom(at))
            {
                return false;
            }
            const float before = left;
            left = (to.footing.place - at.place).length();
            if (left >= before)
            {
                return false;
            }
            place = next;
            mWalk.push_back({ at.place, at.up, -1 });
        }
        CORE_ASSERT(std::isfinite(left));
        return false;
    }

    std::size_t PathFinder::findFurthest(const NavMap& map, const Stop& start, std::size_t first)
    {
        CORE_ASSERT(first < mStops.size());
        std::size_t end = first;
        // Bounded: by how many stops there are
        while (end < mStops.size() && mStops[end].jump < 0)
        {
            end++;
        }
        mBestWalk.clear();
        if (!walk(map, start, mStops[first]))
        {
            return first;
        }
        mBestWalk = mWalk;
        std::size_t best = first;
        std::size_t stride = 1;
        bool isGrowing = true;
        // Bounded: strides double until one is too long, then halve down to nothing
        while (stride > 0 && best + 1 < end)
        {
            const std::size_t at = std::min(best + stride, end - 1);
            const bool isClear = walk(map, start, mStops[at]);
            if (isClear)
            {
                best = at;
                mBestWalk = mWalk;
            }
            isGrowing = isGrowing && isClear;
            stride = isGrowing ? stride * 2 : stride / 2;
        }
        CORE_ASSERT(best >= first);
        return best;
    }

    void PathFinder::addCorner(const PathPoint& last, const Footing& next, Path& path)
    {
        const float alike = dot(last.up, next.up);
        if (alike > 0.8f || alike < -0.99f)
        {
            return;
        }
        // Round the outside of an edge rather than through it
        const Vec3 middle = mix(last.place, next.place, 0.5f);
        const float offLast = dot(last.place - middle, last.up);
        const float offNext = dot(next.place - middle, next.up);
        const float spread = 1.0f - alike * alike;
        CORE_ASSERT(spread > 0.0f);
        if (offLast + offNext > 0.0f)
        {
            const Vec3 place = middle + last.up * ((offLast - alike * offNext) / spread) + next.up * ((offNext - alike * offLast) / spread);
            CORE_ASSERT(std::isfinite(place.x + place.y + place.z));
            path.points.push_back({ place, (last.up + next.up).normalized(), -1 });
        }
    }

    void PathFinder::makePath(const NavMap& map, Vec3 from, Path& path)
    {
        const Footing begin = map.findFooting(from, mStops.front().footing.up);
        Stop at = mStops.front();
        at.footing = begin.isThere ? begin : at.footing;
        path.points.push_back({ at.footing.place, at.footing.up, -1 });
        CORE_ASSERT(!mStops.empty());
        std::size_t next = 0;
        // Bounded: each pass goes at least one stop further
        while (next < mStops.size())
        {
            const Stop& stop = mStops[next];
            if (stop.jump >= 0)
            {
                path.points.push_back({ stop.footing.place, stop.footing.up, stop.jump });
                at = stop;
                next++;
                continue;
            }
            const std::size_t furthest = findFurthest(map, at, next);
            if (mBestWalk.empty())
            {
                const PathPoint last = path.points.back();
                addCorner(last, stop.footing, path);
                path.points.push_back({ stop.footing.place, stop.footing.up, -1 });
            }
            path.points.insert(path.points.end(), mBestWalk.begin(), mBestWalk.end());
            at = mStops[furthest];
            next = furthest + 1;
        }
        dropNeedless(path);
        CORE_ASSERT(!path.points.empty());
    }

    void PathFinder::dropNeedless(Path& path)
    {
        constexpr float OFF_LINE = 0.01f;
        std::vector<PathPoint>& points = path.points;
        std::size_t kept = 1;
        CORE_ASSERT(!points.empty());
        for (std::size_t i = 1; i < points.size(); i++)
        {
            const PathPoint& last = points[kept - 1];
            const PathPoint point = points[i];
            const bool isSame = point.jump < 0 && (point.place - last.place).length() < 0.001f;
            if (isSame)
            {
                continue;
            }
            bool isNeeded = true;
            if (i + 1 < points.size() && point.jump < 0 && points[i + 1].jump < 0)
            {
                const Vec3 line = points[i + 1].place - last.place;
                const float off = cross(point.place - last.place, line).length() / std::max(line.length(), 0.001f);
                isNeeded = off > OFF_LINE || dot(line, point.place - last.place) < 0.0f || dot(points[i + 1].up, last.up) < 0.999f;
            }
            if (isNeeded)
            {
                points[kept] = point;
                kept++;
            }
        }
        CORE_ASSERT(kept <= points.size());
        points.resize(kept);
    }
}
