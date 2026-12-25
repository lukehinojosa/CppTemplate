#include "engine/Draw3D.h"

#include <raylib.h>
#include <rlgl.h>

#include <core/Assert.h>

namespace engine
{
    namespace
    {
        constexpr int RINGS = 16;
        constexpr int SIDES = 16;

        struct Flat
        {
            Matrix before{};
            bool isBegun = false;
        };
        Flat gFlat;
    }

    void beginFlat(const Matrix& toWorld)
    {
        if (!CORE_ASSERT(!gFlat.isBegun))
        {
            return;
        }
        rlDrawRenderBatchActive(); // What was drawn before isn't on it
        gFlat = { rlGetMatrixModelview(), true };
        rlSetMatrixModelview(toWorld * gFlat.before);
        CORE_ASSERT(gFlat.isBegun);
    }

    void endFlat()
    {
        if (!CORE_ASSERT(gFlat.isBegun))
        {
            return;
        }
        rlDrawRenderBatchActive();
        rlSetMatrixModelview(gFlat.before);
        gFlat.isBegun = false;
    }

    void drawLine3D(Vector3 from, Vector3 to, Color color)
    {
        DrawLine3D(from, to, color);
    }

    void drawTriangle3D(Vector3 a, Vector3 b, Vector3 c, Color color)
    {
        DrawTriangle3D(a, b, c, color);
    }

    void drawPlane(Vector3 center, Vector2 size, Color color)
    {
        DrawPlane(center, size, color);
    }

    void drawGrid(int squares, float spacing)
    {
        CORE_ASSERT(squares > 0);
        CORE_ASSERT(spacing > 0.0f);
        DrawGrid(squares, spacing);
    }

    void drawCube(Vector3 center, Vector3 size, Color color)
    {
        DrawCubeV(center, size, color);
    }

    void drawCubeLines(Vector3 center, Vector3 size, Color color)
    {
        DrawCubeWiresV(center, size, color);
    }

    void drawSphere(Vector3 center, float radius, Color color)
    {
        CORE_ASSERT(radius >= 0.0f);
        DrawSphereEx(center, radius, RINGS, SIDES, color);
    }

    void drawSphereLines(Vector3 center, float radius, Color color)
    {
        CORE_ASSERT(radius >= 0.0f);
        DrawSphereWires(center, radius, RINGS, SIDES, color);
    }

    void drawCylinder(Vector3 from, Vector3 to, float fromRadius, float toRadius, Color color)
    {
        CORE_ASSERT(fromRadius >= 0.0f && toRadius >= 0.0f);
        DrawCylinderEx(from, to, fromRadius, toRadius, SIDES, color);
    }

    void drawCylinderLines(Vector3 from, Vector3 to, float fromRadius, float toRadius, Color color)
    {
        CORE_ASSERT(fromRadius >= 0.0f && toRadius >= 0.0f);
        DrawCylinderWiresEx(from, to, fromRadius, toRadius, SIDES, color);
    }
}
