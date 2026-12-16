#pragma once

#include <engine/Color.h>
#include <engine/Math.h>

// What an element looks like. Distances are in GUI units, of which the window is about 1280 across; see engine::uiScale().
namespace ui
{
    using engine::Color;
    using engine::Rectangle;
    using engine::Vector2;

    // How round each corner is. More than half the shorter side is the same as half, which makes a pill.
    struct Corners
    {
        float topLeft = 0.0f;
        float topRight = 0.0f;
        float bottomRight = 0.0f;
        float bottomLeft = 0.0f;
    };

    constexpr Corners roundAll(float radius) { return { radius, radius, radius, radius }; }

    struct Look
    {
        // From one colour to the other along an angle, clockwise from pointing right, so 90 is downwards. They tint the
        // picture when there is one.
        Color fill = engine::BLANK;
        Color fillEnd = engine::BLANK;
        float fillAngle = 90.0f;
        Corners corners{};
        Color border = engine::BLANK;
        float borderWidth = 0.0f;
        Color shadow = engine::BLANK;
        float shadowSize = 0.0f; // How soft it is; 0 has a hard edge
        Vector2 shadowShift{};
        Color text = engine::WHITE;
        Color textEdge = engine::BLANK; // An outline, which can't be much wider than a twentieth of the letters' height
        float textEdgeWidth = 0.0f;
        Color textShadow = engine::BLANK;
        Vector2 textShadowShift{};
        float scale = 1.0f;
        Vector2 shift{};
    };

    // Part of the way from one to another
    Color mix(Color from, Color to, float amount);
    Look mix(const Look& from, const Look& to, float amount);
}
