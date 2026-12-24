#pragma once

#include "Color.h"
#include "Math.h"

namespace engine
{
    enum class LightKind
    {
        POINT, // Shines every way, like a bulb
        SPOT, // A cone, like a torch
        PANEL, // A flat rectangle that shines from its front, like a window or a screen
        TUBE // A line, like a neon sign
    };

    struct Light
    {
        Vector3 position = { 0.0f, 3.0f, 0.0f };
        Color color = WHITE;
        float intensity = 1.0f; // At 1, white paper a metre away looks white. Twice as far, it gets a quarter of the light.
        float range = 15.0f; // It eases to nothing by here, so shorter ones cost less to draw
        LightKind kind = LightKind::POINT;
        Vector3 direction = { 0.0f, -1.0f, 0.0f }; // Where a spot or a panel faces
        Vector3 across = { 1.0f, 0.0f, 0.0f }; // Which way a panel's width or a tube runs
        Vector2 area = { 1.0f, 1.0f }; // A panel's width and height. A tube only has a width, which is its length.
        float size = 0.0f; // The radius of the bulb, the torch or the tube. Larger ones have softer highlights.
        float innerAngle = 20.0f; // Degrees from the middle of a spot to where it starts to fade
        float outerAngle = 30.0f; // And to where it ends, at most 80
        bool castsShadows = false; // Costs a picture of what's around it every frame, or six unless it's a spot or a panel. Less with Lighting::shadowPages.
        bool isBaked = false; // Already in the baked light, so it's left out where there is any
    };

    // Points toward the sun
    struct SunLight
    {
        Vector3 direction = { 0.4f, 1.0f, 0.3f };
        Color color = { 255, 244, 214, 255 };
        float intensity = 1.0f;
        float size = 0.5f; // Degrees across, which is how soft ray traced shadows get further away
    };

    // How much light a colour is, for adding up and mixing
    Vector3 toLight(Color color, float intensity = 1.0f);
}
