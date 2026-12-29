#pragma once

#include <engine/Color.h>

#include "Component.h"
#include "Soak.h"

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
            PLANE, // Flat, facing up
            RAMP, // Goes up the way its object faces
            STAIRS, // The same, with as many steps as that takes
            ROCK // One of many, by its seed
        };

        Form form = Form::BOX;
        int seed = 1; // Another is another rock
        engine::Color color = { 200, 200, 200, 255 };
        float roughness = 0.6f;
        float metalness = 0.0f;
        engine::Color glow = engine::BLACK;
        float glowStrength = 1.0f;
        bool castsShadow = true;

        void visit(Properties& values) override;
        void onKeep(core::Snapshot& snapshot) override;
        void onUpdate(float dt) override { mSoak.dry(dt); }
        void onSoak(float height) override;
        void onDraw(const Drawing& drawing) override;
        [[nodiscard]] bool findBox(engine::Box& box) override;
        engine::RayHit castRay(const engine::Ray& ray) override;

    private:
        const engine::Mesh& findMesh() const;
        engine::Matrix findDrawnPlace() const;

        Soak mSoak;
    };
}
