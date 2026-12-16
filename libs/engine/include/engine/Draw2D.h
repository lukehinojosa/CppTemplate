#pragma once

#include <span>

#include "Color.h"
#include "Math.h"
#include "TextureHandle.h"

// Shapes and text for onDraw2D(), in pixels from the top left. Angles are in degrees, clockwise.
namespace engine
{
    // Fills everything being drawn to with a colour
    void clearTo(Color color);

    void drawPixel(int x, int y, Color color);
    void drawLine(Vector2 from, Vector2 to, float width, Color color);
    // From each point to the next
    void drawLines(std::span<const Vector2> points, Color color);

    void drawRectangle(Rectangle area, Color color);
    void drawRectangle(int x, int y, int width, int height, Color color);
    // Turned about the origin, which is counted from its top left corner and sits at the area's x and y
    void drawRectangle(Rectangle area, Vector2 origin, float angle, Color color);
    // The line goes inside the edges
    void drawRectangleLines(Rectangle area, float width, Color color);
    // Roundness goes from 0 to 1, where 1 makes the short sides half circles
    void drawRoundedRectangle(Rectangle area, float roundness, Color color);
    void drawRoundedRectangleLines(Rectangle area, float roundness, float width, Color color);

    void drawCircle(Vector2 center, float radius, Color color);
    void drawCircleLines(Vector2 center, float radius, Color color);
    void drawEllipse(Vector2 center, Vector2 radius, Color color);
    void drawEllipseLines(Vector2 center, Vector2 radius, Color color);
    // Part of a ring, or all of it from 0 to 360
    void drawRing(Vector2 center, float innerRadius, float outerRadius, float fromAngle, float toAngle, Color color);

    // The corners can go either way round
    void drawTriangle(Vector2 a, Vector2 b, Vector2 c, Color color);
    // Triangles from the first point to each pair after it, going round anticlockwise
    void drawTriangleFan(std::span<const Vector2> points, Color color);
    // Every side the same length
    void drawPolygon(Vector2 center, int sides, float radius, float angle, Color color);

    void drawTexture(const TextureHandle& texture, Vector2 position, Color tint = WHITE);
    // Part of it, in its own pixels, stretched over an area. A negative height turns it upside down, as pictures that
    // were drawn into need.
    void drawTexture(const TextureHandle& texture, Rectangle part, Rectangle area, Color tint = WHITE);
    // Turned about the origin, as with drawRectangle
    void drawTexture(const TextureHandle& texture, Rectangle part, Rectangle area, Vector2 origin, float angle, Color tint = WHITE);
    // Over four corners: top left, bottom left, bottom right, top right. The places are where in the texture each one
    // is, from 0 to 1.
    void drawTexture(const TextureHandle& texture, const Vector2 (&corners)[4], const Vector2 (&places)[4], Color tint = WHITE);

    // A corner of something drawn with a game's own shader, which gets the spare numbers as its normal and as z
    struct ShaderCorner
    {
        Vector2 position{};
        Vector2 place{}; // In the texture, from 0 to 1
        Vector3 spare{};
        float spareZ = 0.0f;
        Color color = WHITE;
    };

    // Four for each shape: top left, bottom left, bottom right, top right. Plain white without a texture.
    void drawCorners(const TextureHandle& texture, std::span<const ShaderCorner> corners);

    // Placed by its top left, with letters this many pixels tall
    void drawText(const char* pText, int x, int y, int size, Color color);
    int measureText(const char* pText, int size);
}
