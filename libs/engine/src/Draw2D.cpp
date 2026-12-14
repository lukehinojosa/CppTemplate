#include "engine/Draw2D.h"

#include <utility>

#include <raylib.h>

#include <core/Assert.h>

namespace engine
{
    namespace
    {
        constexpr int AUTO_SEGMENTS = 0; // raylib picks how many suit the size
    }

    void clearTo(Color color)
    {
        ClearBackground(color);
    }

    void drawPixel(int x, int y, Color color)
    {
        DrawPixel(x, y, color);
    }

    void drawLine(Vector2 from, Vector2 to, float width, Color color)
    {
        CORE_ASSERT(width > 0.0f);
        DrawLineEx(from, to, width, color);
    }

    void drawLines(std::span<const Vector2> points, Color color)
    {
        DrawLineStrip(points.data(), (int)points.size(), color);
    }

    void drawRectangle(Rectangle area, Color color)
    {
        DrawRectangleRec(area, color);
    }

    void drawRectangle(int x, int y, int width, int height, Color color)
    {
        DrawRectangle(x, y, width, height, color);
    }

    void drawRectangle(Rectangle area, Vector2 origin, float angle, Color color)
    {
        DrawRectanglePro(area, origin, angle, color);
    }

    void drawRectangleLines(Rectangle area, float width, Color color)
    {
        CORE_ASSERT(width > 0.0f);
        DrawRectangleLinesEx(area, width, color);
    }

    void drawRoundedRectangle(Rectangle area, float roundness, Color color)
    {
        CORE_ASSERT(roundness >= 0.0f && roundness <= 1.0f);
        DrawRectangleRounded(area, roundness, AUTO_SEGMENTS, color);
    }

    void drawRoundedRectangleLines(Rectangle area, float roundness, float width, Color color)
    {
        CORE_ASSERT(roundness >= 0.0f && roundness <= 1.0f);
        CORE_ASSERT(width > 0.0f);
        DrawRectangleRoundedLinesEx(area, roundness, AUTO_SEGMENTS, width, color);
    }

    void drawCircle(Vector2 center, float radius, Color color)
    {
        DrawCircleV(center, radius, color);
    }

    void drawCircleLines(Vector2 center, float radius, Color color)
    {
        DrawCircleLinesV(center, radius, color);
    }

    void drawEllipse(Vector2 center, Vector2 radius, Color color)
    {
        DrawEllipseV(center, radius.x, radius.y, color);
    }

    void drawEllipseLines(Vector2 center, Vector2 radius, Color color)
    {
        DrawEllipseLinesV(center, radius.x, radius.y, color);
    }

    void drawRing(Vector2 center, float innerRadius, float outerRadius, float fromAngle, float toAngle, Color color)
    {
        CORE_ASSERT(innerRadius >= 0.0f);
        CORE_ASSERT(outerRadius >= innerRadius);
        DrawRing(center, innerRadius, outerRadius, fromAngle, toAngle, AUTO_SEGMENTS, color);
    }

    void drawTriangle(Vector2 a, Vector2 b, Vector2 c, Color color)
    {
        // raylib leaves out triangles that go round clockwise
        const Vector2 toB = b - a;
        const Vector2 toC = c - a;
        if (toB.x * toC.y - toB.y * toC.x > 0.0f)
        {
            std::swap(b, c);
        }
        DrawTriangle(a, b, c, color);
    }

    void drawTriangleFan(std::span<const Vector2> points, Color color)
    {
        DrawTriangleFan(points.data(), (int)points.size(), color);
    }

    void drawPolygon(Vector2 center, int sides, float radius, float angle, Color color)
    {
        CORE_ASSERT(sides >= 3);
        DrawPoly(center, sides, radius, angle, color);
    }

    void drawText(const char* pText, int x, int y, int size, Color color)
    {
        if (!CORE_ASSERT(pText != nullptr))
        {
            return;
        }
        DrawText(pText, x, y, size, color);
    }

    int measureText(const char* pText, int size)
    {
        if (!CORE_ASSERT(pText != nullptr))
        {
            return 0;
        }
        return MeasureText(pText, size);
    }
}
