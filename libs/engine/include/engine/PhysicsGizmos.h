#pragma once

#include "Gizmos.h"

namespace cyclone
{
    class Collider;
    class World;
}

namespace engine
{
    struct PhysicsGizmoSettings
    {
        bool showsShapes = true;
        bool showsContacts = true;
        bool showsVelocities = false;
        // Meshes have a great many triangles, so only those this near to a spot are drawn
        Vector3 around{};
        float reach = 8.0f;
        GizmoStyle style{};
    };

    // Every collider's shape: green while awake, dim while asleep, blue when moved by the game, grey when it never
    // moves, and yellow for triggers, which turn orange with something inside. Contacts are red.
    void showPhysics(Gizmos& gizmos, const cyclone::World& world, const PhysicsGizmoSettings& settings = {});
    void showCollider(Gizmos& gizmos, const cyclone::Collider& collider, Color color, const PhysicsGizmoSettings& settings = {});
}
