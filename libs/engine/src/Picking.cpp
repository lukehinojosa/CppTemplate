#include "engine/Picking.h"

#include <array>

#include "RaylibResources.h"
#include "core/Assert.h"

namespace engine
{
    namespace
    {
        ::Ray toRaylib(const Ray& ray)
        {
            CORE_ASSERT(length(ray.direction) > 0.0f);
            return { ray.origin, normalize(ray.direction) };
        }

        RayHit toHit(const RayCollision& found)
        {
            return { found.hit, found.distance, found.point, found.normal };
        }
    }

    Ray makeRay(Vector2 spot, const Camera3D& camera, Rectangle area)
    {
        if (!CORE_ASSERT(area.width >= 1.0f && area.height >= 1.0f) || !CORE_ASSERT(distance(camera.position, camera.target) > 0.0f))
        {
            return {};
        }
        const ::Ray ray = GetScreenToWorldRayEx({ spot.x - area.x, spot.y - area.y }, camera, (int)area.width, (int)area.height);
        return { ray.position, ray.direction };
    }

    Vector2 findInWindow(Vector3 point, const Camera3D& camera, Rectangle area)
    {
        if (!CORE_ASSERT(area.width >= 1.0f && area.height >= 1.0f) || !CORE_ASSERT(distance(camera.position, camera.target) > 0.0f))
        {
            return {};
        }
        return GetWorldToScreenEx(point, camera, (int)area.width, (int)area.height) + Vector2{ area.x, area.y };
    }

    RayHit castBox(const Ray& ray, const Box& box)
    {
        return toHit(GetRayCollisionBox(toRaylib(ray), { box.lowest, box.highest }));
    }

    RayHit castBox(const Ray& ray, const Box& box, const Matrix& transform)
    {
        constexpr std::array<std::array<int, 4>, 6> SIDES = { { { 0, 2, 6, 4 }, { 1, 5, 7, 3 }, { 0, 4, 5, 1 }, { 2, 3, 7, 6 }, { 0, 1, 3, 2 }, { 4, 6, 7, 5 } } };
        std::array<Vector3, 8> corners{};
        for (std::size_t i = 0; i < corners.size(); i++)
        {
            const Vector3 corner = { (i & 1) != 0 ? box.highest.x : box.lowest.x, (i & 2) != 0 ? box.highest.y : box.lowest.y, (i & 4) != 0 ? box.highest.z : box.lowest.z };
            corners[i] = engine::transform(corner, transform);
        }
        CORE_ASSERT(box.lowest.x <= box.highest.x);
        CORE_ASSERT(box.lowest.y <= box.highest.y);
        RayHit nearest;
        for (const std::array<int, 4>& side : SIDES)
        {
            for (std::size_t half = 1; half <= 2; half++)
            {
                const RayHit hit = castTriangle(ray, corners[(std::size_t)side[0]], corners[(std::size_t)side[half]], corners[(std::size_t)side[half + 1]]);
                if (hit.isHit && (!nearest.isHit || hit.distance < nearest.distance))
                {
                    nearest = hit;
                }
            }
        }
        return nearest;
    }

    RayHit castSphere(const Ray& ray, Vector3 center, float radius)
    {
        CORE_ASSERT(radius >= 0.0f);
        return toHit(GetRayCollisionSphere(toRaylib(ray), center, radius));
    }

    RayHit castTriangle(const Ray& ray, Vector3 a, Vector3 b, Vector3 c)
    {
        return toHit(GetRayCollisionTriangle(toRaylib(ray), a, b, c));
    }

    RayHit castMesh(const Ray& ray, const Mesh& mesh, const Matrix& transform)
    {
        if (!CORE_ASSERT(mesh.isLoaded()))
        {
            return {};
        }
        return toHit(GetRayCollisionMesh(toRaylib(ray), mesh.getData()->mesh, transform));
    }
}
