#pragma once

#include "Camera.h"
#include "Math.h"
#include "Mesh.h"

// Finding what's under the mouse, or along any other line
namespace engine
{
    struct Ray
    {
        Vector3 origin{};
        Vector3 direction = { 0.0f, 0.0f, -1.0f }; // Any length but none
    };

    struct RayHit
    {
        bool isHit = false; // The rest means nothing without one
        float distance = 0.0f;
        Vector3 point{};
        Vector3 normal{}; // Straight out of the surface
        float grip = 1.0f; // How well feet hold on to it, where 1 is dry ground and ice is about 0.15
    };

    // From the camera through a spot in the part of the window it's drawn in, such as getWindowArea()
    Ray makeRay(Vector2 spot, const Camera3D& camera, Rectangle area);
    // Where in the window a point in the world is seen. Only means something for points in front of the camera.
    Vector2 findInWindow(Vector3 point, const Camera3D& camera, Rectangle area);

    RayHit castBox(const Ray& ray, const Box& box);
    // The same box, moved, turned or stretched
    RayHit castBox(const Ray& ray, const Box& box, const Matrix& transform);
    RayHit castSphere(const Ray& ray, Vector3 center, float radius);
    // From either side
    RayHit castTriangle(const Ray& ray, Vector3 a, Vector3 b, Vector3 c);
    // Looks at every triangle, so try its box first when there are many
    RayHit castMesh(const Ray& ray, const Mesh& mesh, const Matrix& transform);
}
