#pragma once

#include "Math.h"

namespace engine
{
    class Shader;
    class Wind;

    // What wind does to open water: small waves get steeper, and from a fresh breeze on, some of their tops turn white. How much
    // of both was measured at sea. WaterSheet draws them with it.
    class Whitecaps
    {
    public:
        static constexpr float USUAL = 4.0f; // Metres a second, that ripples are as steep in as they're set to

        // How steep small waves are, next to in the usual wind
        static float findSteepness(float speed);
        // The share of open water that's white
        static float findCover(float speed);

        // Once a frame, with what has passed
        void update(const Wind* pWind, float height, float seconds);
        // For shaders that include whitecaps.hlsli, with how readily it turns white, from 0 for never
        void tell(Shader& shader, const Wind* pWind, float readily, float height) const;

    private:
        Vector2 mDrift{}; // How far foam was blown along, in metres
        float mTime = 0.0f; // Seconds
    };
}
