#pragma once

#include <engine/Color.h>

#include "Component.h"

namespace objects
{
    // A simple solid shape, a metre across before its object's scale. For anything detailed, use a Model.
    class Shape : public Component
    {
    public:
        static constexpr const char* TYPE = "Shape";

        enum class Form
        {
            BOX,
            BALL,
            CYLINDER,
            CONE,
            PLANE // Flat, facing up
        };

        Form form = Form::BOX;
        engine::Color color = { 200, 200, 200, 255 };
        float roughness = 0.6f;
        float metalness = 0.0f;
        engine::Color glow = engine::BLACK;
        float glowStrength = 1.0f;
        bool castsShadow = true;

        void visit(Properties& values) override;
        void onDraw(const Drawing& drawing) override;
        [[nodiscard]] bool findBox(engine::Box& box) override;
        engine::RayHit castRay(const engine::Ray& ray) override;

    private:
        engine::Matrix findDrawnPlace() const;
    };
}
