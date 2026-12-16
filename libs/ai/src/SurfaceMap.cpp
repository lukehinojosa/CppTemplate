#include "ai/SurfaceMap.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <utility>

#include "core/Assert.h"

namespace ai
{
    namespace
    {
        constexpr float TO_RADIANS = 3.14159265f / 180.0f;
        constexpr float SAME_WAY = 0.8f; // Surfaces that face this much alike have no corner between them
        constexpr float NEIGHBOUR = 1.5f; // How far apart linked places are, in spacings: enough for diagonals
        constexpr float SMALL_GAP = 0.02f;

        struct Sample
        {
            int grid = 0; // Which of the six ways its surface faces most
            int u = 0;
            int v = 0;
            float height = 0.0f;
            Vec3 place;
            Vec3 normal;
        };

        // The same vector with the axis last
        Vec3 turn(const Vec3& v, int axis)
        {
            CORE_ASSERT(axis >= 0 && axis < 3);
            return axis == 0 ? Vec3{ v.y, v.z, v.x } : axis == 1 ? Vec3{ v.z, v.x, v.y } : v;
        }

        Vec3 turnBack(const Vec3& v, int axis)
        {
            CORE_ASSERT(axis >= 0 && axis < 3);
            return axis == 0 ? Vec3{ v.z, v.x, v.y } : axis == 1 ? Vec3{ v.y, v.z, v.x } : v;
        }

        // Every point of a regular grid that's on the triangle
        void addSamples(const Triangle& triangle, float spacing, std::vector<Sample>& samples)
        {
            const Vec3 normal = triangle.getNormal();
            const Vec3 size = { std::abs(normal.x), std::abs(normal.y), std::abs(normal.z) };
            if (!CORE_ASSERT(spacing > 0.0f) || normal.lengthSquared() < 0.5f)
            {
                return; // It has no size
            }
            const int axis = size.x > size.y && size.x > size.z ? 0 : size.y > size.z ? 1 : 2;
            const int grid = turn(normal, axis).z < 0.0f ? axis + 3 : axis;
            const std::array<Vec3, 3> corners = { turn(triangle.a, axis), turn(triangle.b, axis), turn(triangle.c, axis) };
            const std::pair<float, float> us = std::minmax({ corners[0].x, corners[1].x, corners[2].x });
            const std::pair<float, float> vs = std::minmax({ corners[0].y, corners[1].y, corners[2].y });
            const Vec3 ab = corners[1] - corners[0];
            const Vec3 ac = corners[2] - corners[0];
            const float area = ab.x * ac.y - ab.y * ac.x;
            constexpr float EDGE = 1e-4f;
            for (int u = (int)std::ceil(us.first / spacing); (float)u * spacing <= us.second; u++)
            {
                for (int v = (int)std::ceil(vs.first / spacing); (float)v * spacing <= vs.second; v++)
                {
                    const float x = (float)u * spacing - corners[0].x;
                    const float y = (float)v * spacing - corners[0].y;
                    const float b = (x * ac.y - y * ac.x) / area;
                    const float c = (ab.x * y - ab.y * x) / area;
                    if (b >= -EDGE && c >= -EDGE && b + c <= 1.0f + EDGE)
                    {
                        const Vec3 place = corners[0] + ab * b + ac * c;
                        samples.push_back({ grid, u, v, place.z, turnBack(place, axis), normal });
                    }
                }
            }
        }

        [[nodiscard]] bool isBefore(const Sample& a, const Sample& b)
        {
            if (a.grid != b.grid || a.u != b.u)
            {
                return a.grid != b.grid ? a.grid < b.grid : a.u < b.u;
            }
            return a.v != b.v ? a.v < b.v : a.height < b.height;
        }
    }

    UpRule UpRule::custom(std::function<Vec3(Vec3)> findUp)
    {
        UpRule rule;
        CORE_ASSERT(findUp != nullptr);
        rule.mFindUp = std::move(findUp);
        return rule;
    }

    UpRule UpRule::oneWay(Vec3 up)
    {
        CORE_ASSERT(up.length() > 0.0f);
        return custom([up](Vec3) { return up; });
    }

    UpRule UpRule::awayFrom(Vec3 point)
    {
        return custom([point](Vec3 place) { return place - point; });
    }

    UpRule UpRule::towards(Vec3 point)
    {
        return custom([point](Vec3 place) { return point - place; });
    }

    UpRule UpRule::towardsLine(Vec3 point, Vec3 direction)
    {
        const Vec3 along = direction.normalized();
        return custom([point, along](Vec3 place) { return flatten(point - place, along); });
    }

    UpRule UpRule::awayFromLine(Vec3 point, Vec3 direction)
    {
        const Vec3 along = direction.normalized();
        return custom([point, along](Vec3 place) { return flatten(place - point, along); });
    }

    UpRule UpRule::anySurface()
    {
        return {};
    }

    SurfaceMap::SurfaceMap(std::vector<Triangle> triangles, const Walker& walker, const UpRule& upRule, float spacing)
        : mTree(std::move(triangles)), mWalker(walker), mUpRule(upRule)
    {
        if (!CORE_ASSERT(spacing > 0.0f) || !CORE_ASSERT(walker.radius > 0.0f && walker.height > 0.0f && walker.step >= 0.0f))
        {
            return;
        }
        mSpacing = spacing;
        mRadius = walker.radius;
        mHeight = walker.height;
        mSteepestRise = std::tan(std::clamp(walker.steepest, 1.0f, 85.0f) * TO_RADIANS);
        samplePlaces();
        mGrid = PlaceGrid(mPlaces, spacing * 2.0f);
        linkPlaces();
        startAreas();
        findRegions();
    }

    void SurfaceMap::samplePlaces()
    {
        std::vector<Sample> samples;
        for (const Triangle& triangle : mTree.getTriangles())
        {
            addSamples(triangle, mSpacing, samples);
        }
        std::sort(samples.begin(), samples.end(), isBefore);
        // Triangles that share an edge both have what's on it
        const float same = mSpacing * 0.05f;
        for (std::size_t i = 0; i < samples.size(); i++)
        {
            const Sample& sample = samples[i];
            const bool isFirst = i == 0 || samples[i - 1].grid != sample.grid || samples[i - 1].u != sample.u || samples[i - 1].v != sample.v;
            if (isFirst || sample.height - samples[i - 1].height > same)
            {
                addPlace(sample.place, sample.normal);
            }
        }
        CORE_ASSERT(mPlaces.size() == mUps.size());
    }

    void SurfaceMap::addPlace(Vec3 place, Vec3 normal)
    {
        const Vec3 up = mUpRule.findUp(place, normal);
        const Footing footing = { place, up, true, dot(normal, up) };
        CORE_ASSERT(std::abs(normal.length() - 1.0f) < 0.01f);
        const bool isFlat = footing.slope >= std::cos(std::clamp(mWalker.steepest, 1.0f, 85.0f) * TO_RADIANS);
        if (isFlat && hasRoom(footing) && hasGroundAround(footing))
        {
            mPlaces.push_back(footing.place);
            mUps.push_back(footing.up);
        }
    }

    bool SurfaceMap::hasRoom(const Footing& footing) const
    {
        CORE_ASSERT(footing.isThere);
        // What's lower than a step is walked over, so only what's above it is in the way
        const float low = std::max(mWalker.step + mWalker.radius, mWalker.radius / std::max(footing.slope, 0.1f)) + SMALL_GAP;
        const float high = std::max(mWalker.height - mWalker.radius, low);
        return !mTree.isTouched(footing.place + footing.up * low, footing.place + footing.up * high, mWalker.radius);
    }

    bool SurfaceMap::hasGroundAround(const Footing& footing) const
    {
        if (mWalker.ledgeRoom <= 0.0f)
        {
            return true;
        }
        CORE_ASSERT(footing.isThere);
        const Vec3 aside = std::abs(footing.up.x) < 0.7f ? Vec3{ 1.0f, 0.0f, 0.0f } : Vec3{ 0.0f, 1.0f, 0.0f };
        const Vec3 right = cross(footing.up, aside).normalized() * mWalker.ledgeRoom;
        const Vec3 forward = cross(footing.up, right);
        const Vec3 reach = footing.up * (mWalker.step + mWalker.ledgeRoom * mSteepestRise + SMALL_GAP);
        for (const Vec3& way : { right, -right, forward, -forward })
        {
            const Vec3 place = footing.place + way;
            if (mTree.cast(place + reach, place - reach).triangle < 0)
            {
                return false;
            }
        }
        return true;
    }

    bool SurfaceMap::canWalk(int a, int b) const
    {
        const Vec3 from = getPlace(a);
        const Vec3 way = getPlace(b) - from;
        const Vec3 up = (getUp(a) + getUp(b)).normalized();
        const float along = flatten(way, up).length();
        CORE_ASSERT(a != b);
        if (along > mSpacing * NEIGHBOUR || std::abs(dot(way, up)) > mWalker.step + along * mSteepestRise)
        {
            return false;
        }
        // All of the way between has to have ground, rising by no more than a step
        constexpr int PIECES = 4;
        const float most = mWalker.step + along / (float)PIECES * mSteepestRise + SMALL_GAP;
        const Vec3 reach = up * (mWalker.step + along * mSteepestRise / 2.0f + SMALL_GAP);
        float last = 0.0f;
        for (int i = 1; i <= PIECES; i++)
        {
            const Vec3 place = from + way * ((float)i / (float)PIECES);
            const TriangleTree::Hit hit = mTree.cast(place + reach, place - reach);
            const float height = dot(hit.place - from, up);
            if (hit.triangle < 0 || std::abs(height - last) > most)
            {
                return false;
            }
            last = height;
        }
        // And no wall too thin to touch from either end
        const Vec3 body = up * (mWalker.step + mWalker.radius);
        CORE_ASSERT(std::isfinite(last));
        return mTree.cast(from + body, from + way + body).triangle < 0;
    }

    float SurfaceMap::measureCorner(int a, int b) const
    {
        const Vec3 upA = getUp(a);
        const Vec3 upB = getUp(b);
        const float alike = dot(upA, upB);
        CORE_ASSERT(alike <= SAME_WAY);
        if (alike < -0.5f)
        {
            return 0.0f; // Nearly opposite, such as the two sides of a sheet
        }
        // Where the two surfaces would meet, nearest to both places
        const Vec3 middle = mix(getPlace(a), getPlace(b), 0.5f);
        const float offA = dot(getPlace(a) - middle, upA);
        const float offB = dot(getPlace(b) - middle, upB);
        const float spread = 1.0f - alike * alike;
        CORE_ASSERT(spread > 0.0f);
        const Vec3 place = middle + upA * ((offA - alike * offB) / spread) + upB * ((offB - alike * offA) / spread);
        const Corner corner = { place, offA + offB < 0.0f };
        const float most = mSpacing * NEIGHBOUR + (corner.isInner ? mWalker.radius : 0.0f);
        const float first = (getPlace(a) - place).length();
        const float second = (getPlace(b) - place).length();
        return first <= most && second <= most && isCornerOpen(a, b, corner) ? first + second : 0.0f;
    }

    bool SurfaceMap::isCornerOpen(int a, int b, const Corner& corner) const
    {
        // Both surfaces have to reach the corner
        const float near = mSpacing * 0.15f;
        for (const int place : { a, b })
        {
            const Vec3 toPlace = getPlace(place) - corner.place;
            const Vec3 beside = corner.place + toPlace.normalized() * std::min(near, toPlace.length());
            const Vec3 reach = getUp(place) * near;
            if (mTree.cast(beside + reach, beside - reach).triangle < 0)
            {
                return false;
            }
        }
        const float off = mWalker.step + mWalker.radius;
        const Vec3 from = getPlace(a) + getUp(a) * off;
        const Vec3 to = getPlace(b) + getUp(b) * off;
        CORE_ASSERT(off > 0.0f);
        if (corner.isInner)
        {
            return mTree.cast(from, to).triangle < 0;
        }
        const Vec3 around = corner.place + (getUp(a) + getUp(b)).normalized() * off;
        return mTree.cast(from, around).triangle < 0 && mTree.cast(around, to).triangle < 0;
    }

    void SurfaceMap::linkPlaces()
    {
        std::vector<LinkPair> pairs;
        const float along = mSpacing * NEIGHBOUR;
        const float rise = mWalker.step + along * mSteepestRise;
        const float reach = mUpRule.isAnySurface() ? 2.0f * along + mWalker.radius * 1.5f : std::sqrt(along * along + rise * rise);
        for (int a = 0; a < getPlaceCount(); a++)
        {
            const auto link = [this, a, &pairs, reach](int b)
            {
                const float length = (getPlace(b) - getPlace(a)).length();
                if (b <= a || length > reach)
                {
                    return; // Each pair is only looked at once
                }
                const bool hasCorner = dot(getUp(a), getUp(b)) <= SAME_WAY;
                const float walked = hasCorner ? (mUpRule.isAnySurface() ? measureCorner(a, b) : 0.0f) : (canWalk(a, b) ? length : 0.0f);
                if (walked > 0.0f)
                {
                    pairs.push_back({ a, { b, walked, -1 } });
                    pairs.push_back({ b, { a, walked, -1 } });
                }
            };
            mGrid.visitNear(getPlace(a), reach, link);
        }
        CORE_ASSERT(pairs.size() % 2 == 0);
        storeLinks(pairs);
    }

    void SurfaceMap::storeLinks(std::vector<LinkPair>& pairs)
    {
        const auto isEarlier = [](const LinkPair& a, const LinkPair& b) { return a.from != b.from ? a.from < b.from : a.link.to < b.link.to; };
        std::sort(pairs.begin(), pairs.end(), isEarlier);
        mFirstLinks.assign(mPlaces.size() + 1, 0);
        mLinks.clear();
        mLinks.reserve(pairs.size());
        for (const LinkPair& pair : pairs)
        {
            CORE_ASSERT(pair.from >= 0 && pair.from < getPlaceCount());
            mFirstLinks[(std::size_t)pair.from + 1]++;
            mLinks.push_back(pair.link);
        }
        for (std::size_t i = 1; i < mFirstLinks.size(); i++)
        {
            mFirstLinks[i] += mFirstLinks[i - 1];
        }
        CORE_ASSERT((std::size_t)mFirstLinks.back() == mLinks.size());
    }

    void SurfaceMap::findRegions()
    {
        mRegions.assign(mPlaces.size(), -1);
        std::vector<int> open;
        int regions = 0;
        for (int start = 0; start < getPlaceCount(); start++)
        {
            if (mRegions[(std::size_t)start] >= 0)
            {
                continue;
            }
            mRegions[(std::size_t)start] = regions;
            open.push_back(start);
            // Bounded: each place is opened once
            while (!open.empty())
            {
                const std::size_t place = (std::size_t)open.back();
                open.pop_back();
                for (int i = mFirstLinks[place]; i < mFirstLinks[place + 1]; i++)
                {
                    const std::size_t to = (std::size_t)mLinks[(std::size_t)i].to;
                    if (mRegions[to] < 0)
                    {
                        mRegions[to] = regions;
                        open.push_back((int)to);
                    }
                }
            }
            regions++;
        }
        CORE_ASSERT(regions <= getPlaceCount());
    }

    void SurfaceMap::listLinks(int place, std::vector<NavLink>& links) const
    {
        if (CORE_ASSERT(place >= 0 && place < getPlaceCount()))
        {
            links.insert(links.end(), mLinks.begin() + mFirstLinks[(std::size_t)place], mLinks.begin() + mFirstLinks[(std::size_t)place + 1]);
        }
    }

    int SurfaceMap::findPlace(Vec3 point, float reach) const
    {
        int nearest = -1;
        float least = reach * reach;
        CORE_ASSERT(reach >= 0.0f);
        const auto look = [this, point, &nearest, &least](int place)
        {
            const float away = (getPlace(place) - point).lengthSquared();
            if (away <= least)
            {
                nearest = place;
                least = away;
            }
        };
        mGrid.visitNear(point, reach, look);
        CORE_ASSERT(nearest < getPlaceCount());
        return nearest;
    }

    Footing SurfaceMap::findFooting(Vec3 point, Vec3 up) const
    {
        const Vec3 reach = up * (mWalker.step + mSpacing);
        const TriangleTree::Hit hit = mTree.cast(point + reach, point - reach);
        if (hit.triangle < 0)
        {
            return { point, up, false };
        }
        const Vec3 normal = mTree.getTriangles()[(std::size_t)hit.triangle].getNormal();
        const Vec3 newUp = mUpRule.findUp(hit.place, normal);
        CORE_ASSERT(newUp.lengthSquared() > 0.5f);
        return { hit.place, newUp, dot(newUp, normal) > 0.0f, dot(newUp, normal) };
    }

    void SurfaceMap::visitNear(Vec3 point, float distance, const std::function<void(int)>& visit) const
    {
        mGrid.visitNear(point, distance, std::cref(visit));
    }

    bool SurfaceMap::addJump(Vec3 from, Vec3 to, int number, float length)
    {
        const float reach = mSpacing * 2.0f + mWalker.step;
        const int start = findPlace(from, reach);
        const int end = findPlace(to, reach);
        if (!CORE_ASSERT(number >= 0) || !CORE_ASSERT(length > 0.0f) || start < 0 || end < 0 || start == end)
        {
            return false;
        }
        mLinks.insert(mLinks.begin() + mFirstLinks[(std::size_t)start + 1], { end, length, number });
        for (std::size_t i = (std::size_t)start + 1; i < mFirstLinks.size(); i++)
        {
            mFirstLinks[i]++;
        }
        mShortcut = std::min(mShortcut, length / (getPlace(end) - getPlace(start)).length());
        const int joined = mRegions[(std::size_t)end];
        const int newRegion = mRegions[(std::size_t)start];
        std::replace(mRegions.begin(), mRegions.end(), joined, newRegion);
        mVersion++;
        CORE_ASSERT((std::size_t)mFirstLinks.back() == mLinks.size());
        return true;
    }
}
