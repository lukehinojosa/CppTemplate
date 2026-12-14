#include "engine/Picking.h"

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
