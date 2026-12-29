#pragma once

#include "collision.h"

namespace cyclone
{
    // The spot on a shape's surface nearest to a point
    struct SurfacePoint
    {
        Vector3 point;
        Vector3 normal = Vector3(0, 1, 0); // From the surface towards the point asked about, or out of the shape when inside
        real distance = REAL_MAX; // Below 0 inside. A mesh has no inside, so it never is for one.
    };

    // Where a line first meets a shape
    struct ShapeHit
    {
        bool isHit = false;
        real distance = REAL_MAX;
        Vector3 normal;
    };

    // Questions about one shape on its own; World asks them of everything in it. Transforms have to be up to date, as
    // they are after World::runPhysics(). Directions are unit length.
    class ShapeQueries
    {
    public:
        // Stops looking in a mesh past `furthest`, leaving the distance at REAL_MAX
        static SurfacePoint findNearest(const Collider& collider, const Vector3& point, real furthest = REAL_MAX);

        // A line starting inside a shape doesn't hit it. A mesh is hit from either side, with the normal facing back.
        static ShapeHit castRay(const Collider& collider, const Vector3& from, const Vector3& direction, real furthest);

        // A ball moved along a line. One that starts out touching hits at a distance of 0, unless it's moving away.
        static ShapeHit castSphere(const Collider& collider, const Vector3& from, const Vector3& direction, real radius, real furthest);

        // How far the collider reaches from its middle, or -1 for a plane, which has no end
        static real getReach(const Collider& collider);

        // How high its highest point is and its lowest. A plane is as high as its middle, and a mesh as far as it reaches.
        static real findTop(const Collider& collider);
        static real findBottom(const Collider& collider);
        // How far it reaches along x, y and z from its middle, at most. For those that getReach() is for.
        static Vector3 findSpread(const Collider& collider);
    };
}
