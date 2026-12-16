#include "engine/PathGizmos.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <iterator>

#include "core/Assert.h"
#include "engine/Conversions.h"
#include "engine/Level.h"
#include "engine/Terrain.h"

namespace engine
{
    namespace
    {
        constexpr float LIFT = 0.05f; // So lines don't sink into the ground
        constexpr Color BLOCKED = { 255, 70, 70, 255 };
        constexpr std::array<Color, 4> AREAS = { Color{ 80, 170, 255, 255 }, Color{ 255, 190, 60, 255 }, Color{ 200, 110, 255, 255 },
                                                 Color{ 90, 220, 130, 255 } };
    }

    std::vector<ai::Triangle> collectTriangles(const Level& level)
    {
        std::vector<ai::Triangle> triangles;
        const cyclone::MeshCollider& scenery = level.getScenery();
        triangles.reserve(scenery.getTriangles().size());
        for (const cyclone::MeshCollider::Triangle& triangle : scenery.getTriangles())
        {
            std::array<ai::Vec3, 3> corners{};
            std::transform(std::begin(triangle.corners), std::end(triangle.corners), corners.begin(),
                           [&scenery](const cyclone::Vector3& point) { return toAi(toEngine(scenery.transform.transform(point))); });
            triangles.push_back({ corners[0], corners[1], corners[2] });
        }
        CORE_ASSERT(triangles.size() == scenery.getTriangles().size());
        return triangles;
    }

    std::vector<ai::Triangle> collectTriangles(const Terrain& terrain, float spacing)
    {
        std::vector<ai::Triangle> triangles;
        const float size = terrain.getSettings().size;
        if (!CORE_ASSERT(spacing > 0.0f) || !CORE_ASSERT(terrain.isGenerated()))
        {
            return triangles;
        }
        const int sides = std::max((int)std::floor(size / spacing), 1);
        const float step = size / (float)sides;
        triangles.reserve((std::size_t)sides * (std::size_t)sides * 2);
        const auto place = [&terrain, size, step](int x, int z)
        {
            // A hair inside the edge, as there's no ground past it
            const float most = size * 0.49999f;
            const float px = std::clamp((float)x * step - size / 2.0f, -most, most);
            const float pz = std::clamp((float)z * step - size / 2.0f, -most, most);
            return ai::Vec3{ px, terrain.getHeight(px, pz), pz };
        };
        for (int x = 0; x < sides; x++)
        {
            for (int z = 0; z < sides; z++)
            {
                triangles.push_back({ place(x, z), place(x, z + 1), place(x + 1, z + 1) });
                triangles.push_back({ place(x, z), place(x + 1, z + 1), place(x + 1, z) });
            }
        }
        return triangles;
    }

    void showMap(Gizmos& gizmos, const ai::NavMap& map, Vector3 around, float reach, GizmoStyle style)
    {
        CORE_ASSERT(reach > 0.0f);
        if (!gizmos.isShown())
        {
            return;
        }
        std::vector<ai::NavLink> links;
        const ai::Vec3 middle = toAi(around);
        for (int i = 0; i < map.getPlaceCount(); i++)
        {
            if ((map.getPlace(i) - middle).lengthSquared() > reach * reach)
            {
                continue;
            }
            const Color color = map.isBlocked(i) ? BLOCKED : AREAS[(std::size_t)map.getArea(i) % AREAS.size()];
            const Vector3 from = toEngine(map.getPlace(i) + map.getUp(i) * LIFT);
            links.clear();
            map.listLinks(i, links);
            for (const ai::NavLink& link : links)
            {
                CORE_ASSERT(link.to >= 0 && link.to < map.getPlaceCount());
                const Vector3 to = toEngine(map.getPlace(link.to) + map.getUp(link.to) * LIFT);
                if (link.jump >= 0)
                {
                    gizmos.arrow(from, to, color, style);
                }
                else if (link.to > i || map.isBlocked(link.to) != map.isBlocked(i))
                {
                    gizmos.line(from, lerp(from, to, map.isBlocked(i) || map.isBlocked(link.to) ? 0.5f : 1.0f), color, style);
                }
            }
        }
    }

    void showPath(Gizmos& gizmos, const ai::Path& path, Color color, GizmoStyle style)
    {
        for (std::size_t i = 1; i < path.points.size(); i++)
        {
            const ai::PathPoint& last = path.points[i - 1];
            const ai::PathPoint& next = path.points[i];
            const Vector3 from = toEngine(last.place + last.up * (LIFT * 2.0f));
            const Vector3 to = toEngine(next.place + next.up * (LIFT * 2.0f));
            CORE_ASSERT(std::isfinite(length(to)));
            if (next.jump >= 0)
            {
                gizmos.arrow(from, to, color, style);
            }
            else
            {
                gizmos.line(from, to, color, style);
            }
        }
        if (!path.points.empty())
        {
            const ai::PathPoint& end = path.points.back();
            CORE_ASSERT(end.up.length() > 0.5f);
            gizmos.circle(toEngine(end.place + end.up * LIFT), toEngine(end.up), 0.2f, color, style);
        }
    }
}
