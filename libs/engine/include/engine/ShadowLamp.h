#pragma once

#include <algorithm>

#include "Light.h"
#include "Math.h"
#include "Mesh.h"

namespace engine
{
    // How a lamp's shadow map sees the world, for ShadowPages. A spot or a panel looks one way, and the others six, which
    // together see everything. Each way is kept in several sizes, or mips, the first being the finest.
    struct ShadowLamp
    {
        static constexpr int MOST = 15; // Lamps at once, which is all that the shaders' numbers have room for
        static constexpr int FACES = 6;
        static constexpr int MIPS = 5;
        static constexpr int CELLS = 32; // Pages across a face at the finest
        static constexpr float NEAREST = 0.05f; // The same number as in shadows.hlsli
        static constexpr float PAST_BULB = 1.5f; // Its own radius times this, as the bulb may be in the scene. Also in lamp_pages.hlsli.

        struct Face
        {
            Vector3 right{};
            Vector3 up{};
            Vector3 ahead{};
        };

        // From 0 to 1 across a face
        struct Part
        {
            Vector2 lowest{};
            Vector2 highest{};
            bool isAny = false;
        };

        Vector3 place{};
        Vector3 ahead = { 0.0f, 0.0f, 1.0f }; // For one that only looks one way
        float reach = 1.0f; // How far aside it sees, a metre ahead
        float range = 0.0f;
        float nearest = NEAREST; // What's nearer casts no shadow
        int faces = 0; // None while it isn't in use

        static ShadowLamp make(const Light& light);
        // The same but for what rounding does
        [[nodiscard]] bool isSame(const ShadowLamp& other) const;
        Face getFace(int which) const;
        // Where a box could be seen on a face, or could shade
        Part findPart(int which, const Box& box) const;
        [[nodiscard]] bool isInRange(const Box& box) const;
        // How wide a texel is, this far ahead
        float getTexel(int mip, float away) const;
        static constexpr int getCells(int mip) { return CELLS >> std::clamp(mip, 0, MIPS - 1); }
    };
}
