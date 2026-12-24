#pragma once

#include <string>

#include <engine/Color.h>

#include "Component.h"

namespace objects
{
    // Shows a model from a file. However many objects show the same one, it's only read once.
    class Model : public Component
    {
    public:
        static constexpr const char* TYPE = "Model";

        std::string file; // Such as "assets/barn.glb"
        engine::Color tint = engine::WHITE;
        bool castsShadow = true;

        void visit(Properties& values) override;
        void onPrepare(engine::Loader& loader) override;
        void onDraw(const Drawing& drawing) override;
        [[nodiscard]] bool findBox(engine::Box& box) override;
        engine::RayHit castRay(const engine::Ray& ray) override;
    };
}
