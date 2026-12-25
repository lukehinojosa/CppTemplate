#pragma once

#include "Color.h"
#include "Math.h"

// Simple unlit shapes for onDraw3D(), placed by their middle. For anything detailed, use a model instead.
namespace engine
{
    void drawLine3D(Vector3 from, Vector3 to, Color color);
    // Seen only from the side its corners go round anticlockwise
    void drawTriangle3D(Vector3 a, Vector3 b, Vector3 c, Color color);

    // 2D shapes, text and menus drawn between these go on something flat in the world, which the matrix takes them to: x goes
    // across it, y down it, and z out of its front. They can't be one inside another.
    void beginFlat(const Matrix& toWorld);
    void endFlat();

    // Flat on the ground
    void drawPlane(Vector3 center, Vector2 size, Color color);
    // Lines across the ground about the origin
    void drawGrid(int squares, float spacing);

    void drawCube(Vector3 center, Vector3 size, Color color);
    void drawCubeLines(Vector3 center, Vector3 size, Color color);
    void drawSphere(Vector3 center, float radius, Color color);
    void drawSphereLines(Vector3 center, float radius, Color color);
    // A different radius at each end makes a cone
    void drawCylinder(Vector3 from, Vector3 to, float fromRadius, float toRadius, Color color);
    void drawCylinderLines(Vector3 from, Vector3 to, float fromRadius, float toRadius, Color color);
}
