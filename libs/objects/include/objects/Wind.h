#pragma once

#include <engine/Wind.h>

#include "Component.h"

namespace objects
{
    // Blows the way its object faces. It carries whatever is light in effects, such as smoke, snow and leaves.
    class Wind : public Component
    {
    public:
        static constexpr const char* TYPE = "Wind";

        float speed = 4.0f; // Metres a second
        float gusts = 0.5f; // From 0 for steady to 1

        const engine::Wind& get() const { return mWind; }

        void visit(Properties& values) override;
        void onChanged() override { follow(); }
        void onStart() override { follow(); }
        void onUpdate(float dt) override;

    private:
        // The way its object faces now
        void follow();

        engine::Wind mWind;
    };
}
