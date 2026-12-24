#pragma once

#include <engine/Color.h>

#include "Component.h"

namespace objects
{
    // A lamp where its object is, facing where that faces, or the sun
    class Light : public Component
    {
    public:
        static constexpr const char* TYPE = "Light";

        enum class Kind
        {
            POINT, // Shines every way, like a bulb
            SPOT, // A cone, like a torch
            PANEL, // A flat rectangle, like a window
            TUBE, // A line, like a neon sign
            SUN // Far away, so only which way it faces counts
        };

        Kind kind = Kind::POINT;
        engine::Color color = { 255, 236, 206, 255 };
        float intensity = 1.0f; // At 1, white paper a metre away looks white
        float range = 15.0f;
        float angle = 30.0f; // From the middle of a spot to its edge
        float softEdge = 10.0f; // How much of that it takes to fade
        engine::Vector2 area = { 1.0f, 1.0f }; // A panel's width and height, or a tube's length
        float size = 0.05f; // The bulb's radius, for softer highlights
        float sunSize = 0.5f; // Degrees across, which is how soft its shadows get further away
        bool castsShadows = false;

        void visit(Properties& values) override;
        void onLight(engine::Lighting& lighting) override;
    };
}
