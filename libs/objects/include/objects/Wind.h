#pragma once

#include <memory>

#include <engine/Wind.h>

#include "Component.h"

namespace objects
{
    // Blows the way its object faces. It carries whatever is light in effects, such as smoke, snow and leaves, roughens Water,
    // and is heard in the ears of whoever stands in it, less behind walls.
    class Wind : public Component
    {
    public:
        static constexpr const char* TYPE = "Wind";

        float speed = 4.0f; // Metres a second
        float gusts = 0.5f; // From 0 for steady to 1
        float loudness = 1.0f; // Next to how loud it really is, or 0 for none

        Wind();
        ~Wind() override;

        const engine::Wind& get() const { return mWind; }
        [[nodiscard]] bool isHeard() const { return mpHeard != nullptr; }

        void visit(Properties& values) override;
        void onChanged() override { follow(); }
        void onStart() override { follow(); }
        void onStop() override;
        void onUpdate(float dt) override;

    private:
        // The way its object faces now
        void follow();
        void hear(float dt);

        struct Heard;

        engine::Wind mWind;
        std::unique_ptr<Heard> mpHeard; // Only while it's heard
        bool mIsSilent = false; // As there's nothing to play it on
    };
}
