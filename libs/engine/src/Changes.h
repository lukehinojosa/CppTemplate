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
    // frames can hurry there, and most around lamps that went on or off, as what moves changes less at once but may never stop.
    // Small moves add up until they count, but the sun only counts when it changes all at once.
    class Changes
    {
    public:
        static constexpr std::size_t MOST = 16; // Places of each kind at once, the same number as in patch_light.comp.hlsl and ray_blend.frag.hlsl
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
        std::span<const Vector4> getMoved() const { return { mMoved.data(), mMoved.size() }; }
        std::span<const Vector4> getLit() const { return { mLit.data(), mLit.size() }; } // By lamps or the sun, or no longer
        // Whether nothing changes at all, not even a sun that slowly moves on
        [[nodiscard]] bool isCalm() const { return mIsCalm; }
        void moveOrigin(Vector3 by);
        void forget();

    private:
        using Places = core::FixedVector<Vector4, MOST>;

        static void add(Places& places, Vector3 place, float reach);
        void lookAtSolids(std::span<const graphics::RaySolid> solids);
        void lookAtLights(std::span<const Light> lights);

        std::vector<graphics::RaySolid> mSolids; // As they were when they last counted
        std::vector<Light> mLights;
        Around mAround;
        Places mMoved;
        Places mLit;
        bool mHasBefore = false;
        bool mIsCalm = false;
    };
}
