#include "engine/PhysicsGizmos.h"

#include <algorithm>

#include <cyclone/cyclone.h>

#include "core/Assert.h"
#include "engine/Conversions.h"

namespace engine
{
    namespace
    {
        constexpr Color AWAKE = { 90, 230, 120, 255 };
        constexpr Color ASLEEP = { 70, 130, 90, 255 };
        constexpr Color CARRIED = { 90, 170, 255, 255 };
        constexpr Color STILL = { 165, 165, 180, 255 };
        constexpr Color TRIGGER = { 250, 220, 80, 255 };
        constexpr Color TRIGGER_IN_USE = { 255, 140, 40, 255 };
        constexpr Color CONTACT = { 255, 70, 70, 255 };
        constexpr float PLANE_SIZE = 10.0f;

        Color findColor(const cyclone::World& world, const cyclone::Collider& collider)
        {
            if (collider.isTrigger)
            {
                const std::span<const cyclone::TriggerTouch> inside = world.getInside();
                const bool isInUse =
                    std::any_of(inside.begin(), inside.end(), [&collider](const cyclone::TriggerTouch& touch) { return touch.pTrigger == &collider; });
                return isInUse ? TRIGGER_IN_USE : TRIGGER;
            }
            if (collider.pBody == nullptr)
            {
                return STILL;
            }
            if (!collider.pBody->hasFiniteMass())
            {
                return CARRIED;
            }
            return collider.pBody->isAwake() ? AWAKE : ASLEEP;
        }

        void showConvex(Gizmos& gizmos, const cyclone::ConvexCollider& convex, Color color, GizmoStyle style)
        {
            const std::vector<cyclone::Vector3>& vertices = convex.getVertices();
            CORE_ASSERT(!vertices.empty());
            for (const std::pair<int, int>& edge : convex.getEdges())
            {
                const cyclone::Vector3 from = convex.transform.transform(vertices[(std::size_t)edge.first]);
                const cyclone::Vector3 to = convex.transform.transform(vertices[(std::size_t)edge.second]);
                gizmos.line(toEngine(from), toEngine(to), color, style);
            }
        }

        void showMesh(Gizmos& gizmos, const cyclone::MeshCollider& mesh, Color color, const PhysicsGizmoSettings& settings)
        {
            CORE_ASSERT(settings.reach >= 0.0f);
            cyclone::Bounds area;
            area.add(mesh.transform.transformInverse(toCyclone(settings.around)));
            area.grow((cyclone::real)settings.reach);
            const auto showTriangle = [&gizmos, &mesh, &settings, color](const cyclone::MeshCollider::Triangle& triangle)
            {
                for (int i = 0; i < 3; i++)
                {
                    const Vector3 from = toEngine(mesh.transform.transform(triangle.corners[i]));
                    const Vector3 to = toEngine(mesh.transform.transform(triangle.corners[(i + 1) % 3]));
                    // Edges that stick out are what things can catch on, so they stand out here too
                    Color shade = color;
                    shade.a = triangle.isOpen[i] ? color.a : (unsigned char)(color.a / 3);
                    gizmos.line(from, to, shade, settings.style);
                }
            };
            mesh.forEachIn(area, showTriangle);
        }

        void showPlane(Gizmos& gizmos, const cyclone::PlaneCollider& plane, Color color, const PhysicsGizmoSettings& settings)
        {
            const Vector3 normal = toEngine(plane.normal);
            const Vector3 middle = settings.around - normal * (dot(normal, settings.around) - (float)plane.offset);
            const Vector3 across = normalize(cross(normal, normal.y * normal.y < 0.8f ? Vector3{ 0.0f, 1.0f, 0.0f } : Vector3{ 1.0f, 0.0f, 0.0f }));
            const Vector3 other = cross(normal, across);
            CORE_ASSERT(length(across) > 0.5f);
            for (int i = -2; i <= 2; i++)
            {
                const float offset = (float)i * PLANE_SIZE / 4.0f;
                gizmos.line(middle + across * offset - other * (PLANE_SIZE / 2.0f), middle + across * offset + other * (PLANE_SIZE / 2.0f), color, settings.style);
                gizmos.line(middle + other * offset - across * (PLANE_SIZE / 2.0f), middle + other * offset + across * (PLANE_SIZE / 2.0f), color, settings.style);
            }
            gizmos.arrow(middle, middle + normal, color, settings.style);
        }
    }

    void showCollider(Gizmos& gizmos, const cyclone::Collider& collider, Color color, const PhysicsGizmoSettings& settings)
    {
        switch (collider.type)
        {
        case cyclone::ColliderType::Sphere:
            gizmos.sphere(toEngine(collider.getAxis(3)), (float)static_cast<const cyclone::SphereCollider&>(collider).radius, color, settings.style);
            break;
        case cyclone::ColliderType::Box:
        {
            const Vector3 half = toEngine(static_cast<const cyclone::BoxCollider&>(collider).halfSize);
            gizmos.box(Box{ -half, half }, toEngine(collider.transform), color, settings.style);
            break;
        }
        case cyclone::ColliderType::Capsule:
        {
            const cyclone::CapsuleCollider& capsule = static_cast<const cyclone::CapsuleCollider&>(collider);
            gizmos.capsule(toEngine(capsule.getBottom()), toEngine(capsule.getTop()), (float)capsule.radius, color, settings.style);
            break;
        }
        case cyclone::ColliderType::Convex:
            showConvex(gizmos, static_cast<const cyclone::ConvexCollider&>(collider), color, settings.style);
            break;
        case cyclone::ColliderType::Mesh:
            showMesh(gizmos, static_cast<const cyclone::MeshCollider&>(collider), color, settings);
            break;
        case cyclone::ColliderType::Plane:
            showPlane(gizmos, static_cast<const cyclone::PlaneCollider&>(collider), color, settings);
            break;
        }
    }

    void showPhysics(Gizmos& gizmos, const cyclone::World& world, const PhysicsGizmoSettings& settings)
    {
        if (!gizmos.isShown())
        {
            return;
        }
        for (const cyclone::Collider* pCollider : world.colliders)
        {
            CORE_ASSERT(pCollider != nullptr);
            if (settings.showsShapes)
            {
                showCollider(gizmos, *pCollider, findColor(world, *pCollider), settings);
            }
        }
        for (unsigned i = 0; i < world.getContactCount() && settings.showsContacts; i++)
        {
            const cyclone::Contact& contact = world.getContacts()[i];
            const Vector3 place = toEngine(contact.point);
            GizmoStyle onTop = settings.style;
            onTop.isOnTop = true;
            gizmos.point(place, 0.08f, CONTACT, onTop);
            gizmos.line(place, place + toEngine(contact.normal) * 0.3f, CONTACT, onTop);
        }
        for (const cyclone::RigidBody* pBody : world.bodies)
        {
            CORE_ASSERT(pBody != nullptr);
            if (settings.showsVelocities && pBody->isAwake())
            {
                const Vector3 place = toEngine(pBody->getPosition());
                gizmos.arrow(place, place + toEngine(pBody->getLinearVelocity()) * 0.25f, CARRIED, settings.style);
            }
        }
    }
}
