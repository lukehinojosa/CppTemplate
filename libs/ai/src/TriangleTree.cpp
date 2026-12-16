#include "ai/TriangleTree.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <limits>
#include <utility>

#include "core/Assert.h"
#include "core/FixedVector.h"

namespace ai
{
    namespace
    {
        constexpr int MOST_IN_LEAF = 4;
        constexpr std::size_t MOST_OPEN = 64; // Halving each time, this is more triangles than fit in memory
        constexpr float SMALL = 1e-9f;

        using OpenNodes = core::FixedVector<int, MOST_OPEN>;

        void openBoth(OpenNodes& open, int first)
        {
            const bool hasRoom = open.push(first) && open.push(first + 1);
            CORE_ASSERT(hasRoom);
        }

        float getPart(const Vec3& v, int axis)
        {
            CORE_ASSERT(axis >= 0 && axis < 3);
            return axis == 0 ? v.x : axis == 1 ? v.y : v.z;
        }

        Vec3 getMiddle(const Triangle& triangle)
        {
            return (triangle.a + triangle.b + triangle.c) / 3.0f;
        }

        Vec3 getLow(const Vec3& a, const Vec3& b)
        {
            return { std::min(a.x, b.x), std::min(a.y, b.y), std::min(a.z, b.z) };
        }

        Vec3 getHigh(const Vec3& a, const Vec3& b)
        {
            return { std::max(a.x, b.x), std::max(a.y, b.y), std::max(a.z, b.z) };
        }

        // Whether a line goes through a box before this much of its way
        [[nodiscard]] bool isCrossing(const Vec3& from, const Vec3& step, const Vec3& lowest, const Vec3& highest, float most)
        {
            float enter = 0.0f;
            float leave = most;
            for (int axis = 0; axis < 3; axis++)
            {
                const float start = getPart(from, axis);
                const float along = getPart(step, axis);
                const float low = getPart(lowest, axis);
                const float high = getPart(highest, axis);
                if (std::abs(along) < SMALL)
                {
                    if (start < low || start > high)
                    {
                        return false;
                    }
                    continue;
                }
                const float a = (low - start) / along;
                const float b = (high - start) / along;
                enter = std::max(enter, std::min(a, b));
                leave = std::min(leave, std::max(a, b));
            }
            return enter <= leave;
        }

        // How far along the line it goes through the triangle, or more than 1 when it doesn't
        float findCrossing(const Vec3& from, const Vec3& step, const Triangle& triangle)
        {
            constexpr float NEVER = 2.0f;
            constexpr float EDGE = 1e-5f; // So nothing slips through between neighbours
            const Vec3 ab = triangle.b - triangle.a;
            const Vec3 ac = triangle.c - triangle.a;
            const Vec3 p = cross(step, ac);
            const float area = dot(ab, p);
            if (std::abs(area) < SMALL * SMALL)
            {
                return NEVER;
            }
            const Vec3 start = from - triangle.a;
            const float u = dot(start, p) / area;
            const Vec3 q = cross(start, ab);
            const float v = dot(step, q) / area;
            const float part = dot(ac, q) / area;
            const bool isInside = u >= -EDGE && v >= -EDGE && u + v <= 1.0f + EDGE;
            return isInside && part >= 0.0f && part <= 1.0f ? part : NEVER;
        }

        Vec3 findNearest(const Vec3& point, const Triangle& triangle)
        {
            const Vec3 ab = triangle.b - triangle.a;
            const Vec3 ac = triangle.c - triangle.a;
            const Vec3 normal = cross(ab, ac);
            const float size = normal.lengthSquared();
            if (size > SMALL * SMALL)
            {
                const Vec3 start = point - triangle.a;
                const float v = dot(cross(start, ac), normal) / size;
                const float w = dot(cross(ab, start), normal) / size;
                if (v >= 0.0f && w >= 0.0f && v + w <= 1.0f)
                {
                    return triangle.a + ab * v + ac * w;
                }
            }
            Vec3 nearest = triangle.a;
            for (const std::pair<Vec3, Vec3>& edge : { std::pair{ triangle.a, triangle.b }, { triangle.b, triangle.c }, { triangle.c, triangle.a } })
            {
                const Vec3 along = edge.second - edge.first;
                const float part = std::clamp(dot(point - edge.first, along) / std::max(along.lengthSquared(), SMALL), 0.0f, 1.0f);
                const Vec3 place = edge.first + along * part;
                nearest = (place - point).lengthSquared() < (nearest - point).lengthSquared() ? place : nearest;
            }
            return nearest;
        }

        float getDistanceSquared(const Vec3& a, const Vec3& b, const Vec3& c, const Vec3& d)
        {
            const Vec3 ab = b - a;
            const Vec3 cd = d - c;
            const Vec3 ca = a - c;
            const float abSize = std::max(ab.lengthSquared(), SMALL);
            const float cdSize = std::max(cd.lengthSquared(), SMALL);
            const float both = dot(ab, cd);
            const float abStart = dot(ab, ca);
            const float cdStart = dot(cd, ca);
            const float spread = abSize * cdSize - both * both;
            float s = spread > SMALL ? std::clamp((both * cdStart - abStart * cdSize) / spread, 0.0f, 1.0f) : 0.0f;
            const float t = std::clamp((both * s + cdStart) / cdSize, 0.0f, 1.0f);
            s = std::clamp((both * t - abStart) / abSize, 0.0f, 1.0f);
            CORE_ASSERT(std::isfinite(s) && std::isfinite(t));
            return (a + ab * s - c - cd * t).lengthSquared();
        }
    }

    float getDistanceSquared(Vec3 from, Vec3 to, const Triangle& triangle)
    {
        if (findCrossing(from, to - from, triangle) <= 1.0f)
        {
            return 0.0f;
        }
        const float start = (findNearest(from, triangle) - from).lengthSquared();
        const float end = (findNearest(to, triangle) - to).lengthSquared();
        const float edges = std::min({ getDistanceSquared(from, to, triangle.a, triangle.b), getDistanceSquared(from, to, triangle.b, triangle.c),
                                       getDistanceSquared(from, to, triangle.c, triangle.a) });
        CORE_ASSERT(start >= 0.0f && end >= 0.0f);
        return std::min({ start, end, edges });
    }

    TriangleTree::TriangleTree(std::vector<Triangle> triangles) : mTriangles(std::move(triangles))
    {
        if (mTriangles.empty() || !CORE_ASSERT(mTriangles.size() < (std::size_t)std::numeric_limits<int>::max() / 2))
        {
            return;
        }
        mNodes.reserve(mTriangles.size());
        mNodes.push_back({ {}, {}, 0, (int)mTriangles.size() });
        // Goes on as it adds more to the end. Each holds at least one triangle, so there are fewer than twice as many.
        for (std::size_t i = 0; i < mNodes.size() && i < mTriangles.size() * 2; i++)
        {
            measure(mNodes[i]);
            const Node node = mNodes[i];
            const int middle = node.count > MOST_IN_LEAF ? sort(node) : node.first;
            if (middle == node.first)
            {
                continue;
            }
            mNodes[i].first = (int)mNodes.size();
            mNodes[i].count = 0;
            mNodes.push_back({ {}, {}, node.first, middle - node.first });
            mNodes.push_back({ {}, {}, middle, node.first + node.count - middle });
        }
        CORE_ASSERT(mNodes.size() < mTriangles.size() * 2);
    }

    void TriangleTree::measure(Node& node) const
    {
        CORE_ASSERT(node.count > 0);
        CORE_ASSERT((std::size_t)(node.first + node.count) <= mTriangles.size());
        node.lowest = mTriangles[(std::size_t)node.first].a;
        node.highest = node.lowest;
        for (int i = node.first; i < node.first + node.count; i++)
        {
            const Triangle& triangle = mTriangles[(std::size_t)i];
            node.lowest = getLow(getLow(node.lowest, triangle.a), getLow(triangle.b, triangle.c));
            node.highest = getHigh(getHigh(node.highest, triangle.a), getHigh(triangle.b, triangle.c));
        }
    }

    int TriangleTree::sort(const Node& node)
    {
        const Vec3 size = node.highest - node.lowest;
        const int axis = size.x >= size.y && size.x >= size.z ? 0 : size.y >= size.z ? 1 : 2;
        const int half = node.count / 2;
        const std::span<Triangle> some = std::span(mTriangles).subspan((std::size_t)node.first, (std::size_t)node.count);
        CORE_ASSERT(half > 0);
        CORE_ASSERT(size.x >= 0.0f && size.y >= 0.0f && size.z >= 0.0f);
        std::nth_element(some.begin(), some.begin() + half, some.end(),
                         [axis](const Triangle& a, const Triangle& b) { return getPart(getMiddle(a), axis) < getPart(getMiddle(b), axis); });
        return node.first + half;
    }

    TriangleTree::Hit TriangleTree::cast(Vec3 from, Vec3 to) const
    {
        Hit hit;
        const Vec3 step = to - from;
        CORE_ASSERT(std::isfinite(from.lengthSquared() + step.lengthSquared()));
        OpenNodes open;
        if (mNodes.empty() || !open.push(0))
        {
            return hit;
        }
        // Bounded: each node is looked at once at most
        while (!open.empty())
        {
            const Node& node = mNodes[(std::size_t)open.pop()];
            if (!isCrossing(from, step, node.lowest, node.highest, hit.part))
            {
                continue;
            }
            if (node.count == 0)
            {
                openBoth(open, node.first);
                continue;
            }
            for (int i = node.first; i < node.first + node.count; i++)
            {
                const float part = findCrossing(from, step, mTriangles[(std::size_t)i]);
                if (part <= hit.part)
                {
                    hit = { i, part, from + step * part };
                }
            }
        }
        return hit;
    }

    bool TriangleTree::isTouched(Vec3 from, Vec3 to, float radius) const
    {
        OpenNodes open;
        if (mNodes.empty() || !CORE_ASSERT(radius >= 0.0f) || !open.push(0))
        {
            return false;
        }
        CORE_ASSERT(std::isfinite(from.lengthSquared() + to.lengthSquared()));
        const Vec3 around = { radius, radius, radius };
        const Vec3 low = getLow(from, to) - around;
        const Vec3 high = getHigh(from, to) + around;
        // Bounded: each node is looked at once at most
        while (!open.empty())
        {
            const Node& node = mNodes[(std::size_t)open.pop()];
            const bool isNear = low.x <= node.highest.x && low.y <= node.highest.y && low.z <= node.highest.z && high.x >= node.lowest.x &&
                                high.y >= node.lowest.y && high.z >= node.lowest.z;
            if (!isNear)
            {
                continue;
            }
            if (node.count == 0)
            {
                openBoth(open, node.first);
                continue;
            }
            for (int i = node.first; i < node.first + node.count; i++)
            {
                if (getDistanceSquared(from, to, mTriangles[(std::size_t)i]) < radius * radius)
                {
                    return true;
                }
            }
        }
        return false;
    }
}
