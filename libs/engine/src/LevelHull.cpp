#include <algorithm>
#include <cmath>
#include <iterator>
#include <vector>

#include "LevelReader.h"
#include "core/Assert.h"
#include "engine/Conversions.h"

// Turns a model into the few corners and flat sides that physics wants
namespace engine
{
    namespace
    {
        constexpr float SAME_PLACE = 0.0005f; // Metres
        constexpr float SAME_WAY = 0.9998f;
        constexpr float ON_SIDE = SAME_PLACE * 4.0f;
        constexpr std::size_t FEWEST_SIDES = 4;
        constexpr std::size_t MOST_CORNERS = 200; // Every pair of these is compared, so more is slow

        struct Side
        {
            Vector3 normal{};
            float offset = 0.0f;
        };

        // Models have a corner for each face that meets there, and a solid shape wants just one
        std::vector<Vector3> joinCorners(const std::vector<Vector3>& corners)
        {
            std::vector<Vector3> joined;
            for (const Vector3& corner : corners)
            {
                const bool isNew = std::none_of(joined.begin(), joined.end(), [&corner](const Vector3& other) { return distance(corner, other) < SAME_PLACE; });
                if (isNew && joined.size() <= MOST_CORNERS)
                {
                    joined.push_back(corner);
                }
            }
            CORE_ASSERT(joined.size() <= corners.size());
            return joined;
        }

        // The flat sides, each once however many triangles it's made of
        std::vector<Side> findSides(const GltfShape& shape)
        {
            std::vector<Side> sides;
            CORE_ASSERT(shape.indices.size() % 3 == 0);
            for (std::size_t i = 0; i + 2 < shape.indices.size(); i += 3)
            {
                const Vector3 a = shape.corners[(std::size_t)shape.indices[i]];
                const Vector3 b = shape.corners[(std::size_t)shape.indices[i + 1]];
                const Vector3 c = shape.corners[(std::size_t)shape.indices[i + 2]];
                const Vector3 across = cross(b - a, c - a);
                if (length(across) <= SAME_PLACE * SAME_PLACE)
                {
                    continue;
                }
                const Vector3 normal = normalize(across);
                const float offset = dot(normal, a);
                const auto isSame = [&normal, offset](const Side& side) { return dot(side.normal, normal) > SAME_WAY && std::abs(side.offset - offset) < ON_SIDE; };
                if (std::none_of(sides.begin(), sides.end(), isSame))
                {
                    sides.push_back({ normal, offset });
                }
            }
            return sides;
        }

        // The corners on a side, in order round it
        std::vector<int> findOutline(const Side& side, const std::vector<Vector3>& corners)
        {
            std::vector<int> outline;
            Vector3 middle{};
            for (std::size_t i = 0; i < corners.size(); i++)
            {
                if (std::abs(dot(side.normal, corners[i]) - side.offset) < ON_SIDE)
                {
                    outline.push_back((int)i);
                    middle += corners[i];
                }
            }
            if (outline.size() < 3)
            {
                return {};
            }
            middle = middle / (float)outline.size();
            const Vector3 right = normalize(corners[(std::size_t)outline.front()] - middle);
            const Vector3 up = cross(side.normal, right);
            const auto findAngle = [&corners, &middle, &up, &right](int corner)
            {
                const Vector3 out = corners[(std::size_t)corner] - middle;
                return std::atan2(dot(out, up), dot(out, right));
            };
            std::sort(outline.begin(), outline.end(), [&findAngle](int a, int b) { return findAngle(a) < findAngle(b); });
            CORE_ASSERT(length(right) > 0.5f);
            return outline;
        }

        [[nodiscard]] bool isBehind(const Side& side, const std::vector<Vector3>& corners)
        {
            CORE_ASSERT(!corners.empty());
            return std::all_of(corners.begin(), corners.end(),
                               [&side](const Vector3& corner) { return dot(side.normal, corner) <= side.offset + ON_SIDE * 2.0f; });
        }
    }

    bool makeHull(const GltfShape& shape, cyclone::ConvexCollider& hull, Vector3& middle)
    {
        const std::vector<Vector3> corners = joinCorners(shape.corners);
        const std::vector<Side> sides = findSides(shape);
        if (sides.size() < FEWEST_SIDES || corners.size() > MOST_CORNERS)
        {
            return false;
        }
        std::vector<std::vector<int>> faces;
        for (const Side& side : sides)
        {
            faces.push_back(findOutline(side, corners));
            if (faces.back().empty() || !isBehind(side, corners))
            {
                return false;
            }
        }
        std::vector<cyclone::Vector3> vertices;
        std::transform(corners.begin(), corners.end(), std::back_inserter(vertices), [](const Vector3& corner) { return toCyclone(corner); });
        hull.setShape(vertices, faces);
        // Closed shapes have two faces along every edge
        std::size_t edges = 0;
        for (const std::vector<int>& face : faces)
        {
            edges += face.size();
        }
        if (edges != hull.getEdges().size() * 2)
        {
            return false;
        }
        const cyclone::Vector3 centroid = hull.getCentroid();
        for (cyclone::Vector3& vertex : vertices)
        {
            vertex = vertex - centroid;
        }
        hull.setShape(vertices, faces);
        middle = toEngine(centroid);
        CORE_ASSERT(hull.getVolume() > 0);
        return true;
    }
}
