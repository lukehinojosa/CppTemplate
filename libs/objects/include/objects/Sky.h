#pragma once

#include <engine/Atmosphere.h>
#include <engine/Color.h>
#include <engine/Sky.h>

#include "Component.h"

namespace objects
{
    // What's behind everything, and the light that comes from all around. The sun in it is a Light of that kind.
    class Sky : public Component
    {
    public:
        static constexpr const char* TYPE = "Sky";

        enum class Look
        {
            AIR, // As real air looks, at any height and time of day
            PAINTED // Plain colours, which are quicker
        };

        Look look = Look::AIR;
        float brightness = 1.0f; // Of the light from all around
        engine::Color ground = { 45, 45, 50, 255 }; // Below the horizon of a painted one, which lights things from below
        float stars = 1.0f;
        float haze = 0.0f; // How far can be seen through it, in metres, or 0 for as far as there is
        float hazeHeight = 50.0f;

        void visit(Properties& values) override;
        void onLightAround(engine::Lighting& lighting, engine::Vector3 eye) override;
        void onDrawSoon(const Showing& showing) override;
        void onDrawLast(const Drawing& drawing) override;

        const engine::Sky& get() const { return mSky; }

    private:
        engine::Sky mSky;
        engine::Atmosphere mAir;
        engine::Clouds* mpClouds = nullptr; // Those it was lit with last
        bool mIsReady = false;
    };
}
