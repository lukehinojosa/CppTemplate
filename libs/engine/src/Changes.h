#pragma once

#include <array>
#include <cstddef>
#include <span>
#include <vector>

#include "core/FixedVector.h"
#include "engine/Graphics.h"
#include "engine/Light.h"
#include "engine/Math.h"

namespace engine
{
    // Where light has just changed: around things that moved, came or went, and around lamps that did. What settles over many
    // frames can hurry there. Small moves add up until they count, but the sun only counts when it changes all at once.
    class Changes
    {
    public:
        static constexpr std::size_t MOST = 16; // Places at once, the same number as in patch_light.comp.hlsl
        static constexpr float REACH = 3.0f; // Metres around something that moved
        static constexpr float EVERYWHERE = 1e6f;

        // The sun and what surrounds everything, in amounts of light
        struct Around
        {
            Vector3 sunDirection{};
            Vector3 sun{};
            Vector3 above{};
            Vector3 level{};
            Vector3 below{};
        };

        // Compares all of that with how it was. The first time, everything is new.
        void look(std::span<const graphics::RaySolid> solids, std::span<const Light> lights, const Around& around);
        // Places with how far around each
        std::span<const Vector4> get() const { return { mFound.data(), mFound.size() }; }
        // Whether nothing changes at all, not even a sun that slowly moves on
        [[nodiscard]] bool isCalm() const { return mIsCalm; }
        void moveOrigin(Vector3 by);
        void forget();

    private:
        void add(Vector3 place, float reach);
        void lookAtSolids(std::span<const graphics::RaySolid> solids);
        void lookAtLights(std::span<const Light> lights);

        std::vector<graphics::RaySolid> mSolids; // As they were when they last counted
        std::vector<Light> mLights;
        Around mAround;
        core::FixedVector<Vector4, MOST> mFound;
        bool mHasBefore = false;
        bool mIsCalm = false;
    };
}
