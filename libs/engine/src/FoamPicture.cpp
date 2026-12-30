#include "engine/FoamPicture.h"

#include "shaders/water_foam.comp.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <utility>
#include <vector>

#include <core/Assert.h>

#include "engine/Graphics.h"
#include "engine/Parallel.h"

namespace engine
{
    namespace
    {
        // Somewhere in a cell, the same each time it comes round
        Vector2 pickIn(int x, int z, int repeats, std::uint32_t seed)
        {
            std::uint32_t state = (std::uint32_t)((x + repeats) % repeats) * 73856093u ^ (std::uint32_t)((z + repeats) % repeats) * 19349663u ^ seed * 83492791u;
            state = (state ^ (state >> 16u)) * 0x45d9f3bu;
            state = (state ^ (state >> 16u)) * 0x45d9f3bu;
            state ^= state >> 16u;
            CORE_ASSERT(repeats > 0);
            return { (float)(state & 0xffffu) / 65536.0f, (float)(state >> 16u) / 65536.0f };
        }

        struct Nearest
        {
            float first = 9.0f;
            float second = 9.0f;
            Vector2 way{};
        };

        // As in water_foam.comp.hlsl, counted in cells
        Nearest findNearest(Vector2 at, int repeats, std::uint32_t seed)
        {
            const int cellX = (int)std::floor(at.x);
            const int cellZ = (int)std::floor(at.y);
            Nearest nearest;
            for (int i = 0; i < 9; i++)
            {
                const int x = cellX + i % 3 - 1;
                const int z = cellZ + i / 3 - 1;
                const Vector2 off = Vector2{ (float)x, (float)z } + pickIn(x, z, repeats, seed) - at;
                const float away = std::sqrt(dot(off, off));
                nearest.second = std::min(nearest.second, std::max(away, nearest.first));
                nearest.way = away < nearest.first ? off : nearest.way;
                nearest.first = std::min(nearest.first, away);
            }
            CORE_ASSERT(nearest.first <= nearest.second);
            return nearest;
        }

        Vector2 bend(Vector2 at)
        {
            const float x = at.x * 6.2831853f;
            const float z = at.y * 6.2831853f;
            CORE_ASSERT(std::isfinite(x + z));
            return Vector2{ std::sin(z * 3.0f + 1.7f * std::sin(x * 2.0f)), std::sin(x * 2.0f + 1.3f + 1.9f * std::sin(z * 3.0f)) } * 0.018f +
                   Vector2{ std::sin(z * 11.0f + 2.0f * std::sin(x * 7.0f)), std::sin(x * 13.0f + 2.0f * std::sin(z * 9.0f)) } * 0.0045f;
        }

        Color drawPixel(Vector2 place)
        {
            constexpr std::array<int, 3> HOLES = { 9, 23, 61 };
            constexpr std::array<float, 3> PARTS = { 0.42f, 0.46f, 0.44f };
            constexpr int BUBBLES = 95; // Half as many as in the finer one, or they'd be lost
            constexpr float WIDE = 0.62f;
            const auto toByte = [](float share) { return (unsigned char)std::lround(std::clamp(share, 0.0f, 1.0f) * 255.0f); };
            const Vector2 bent = place + bend(place);
            float shows = 0.0f;
            for (std::size_t i = 0; i < HOLES.size(); i++)
            {
                const Nearest hole = findNearest(bent * (float)HOLES[i], HOLES[i], 3u + (std::uint32_t)i);
                shows += std::clamp((hole.second - hole.first) * 1.35f, 0.0f, 1.0f) * PARTS[i];
            }
            const Nearest bubble = findNearest(place * (float)BUBBLES, BUBBLES, 9u);
            const float round = std::clamp(1.0f - bubble.first * bubble.first / (WIDE * WIDE), 0.0f, 1.0f);
            const float leans = round > 0.0f ? -0.5f / WIDE : 0.0f;
            CORE_ASSERT(shows >= 0.0f);
            return { toByte(shows), toByte(std::sqrt(round)), toByte(bubble.way.x * leans + 0.5f), toByte(bubble.way.y * leans + 0.5f) };
        }
    }

    bool FoamPicture::preparePlain()
    {
        std::vector<Color> pixels((std::size_t)PLAIN_SIDE * PLAIN_SIDE);
        parallelFor(PLAIN_SIDE, [&pixels](int first, int end)
        {
            for (int i = first * PLAIN_SIDE; i < end * PLAIN_SIDE; i++)
            {
                const int row = i / PLAIN_SIDE;
                pixels[(std::size_t)i] = drawPixel(Vector2{ (float)(i % PLAIN_SIDE) + 0.5f, (float)row + 0.5f } / (float)PLAIN_SIDE);
            }
        }, 16);
        mPlain = Texture(PLAIN_SIDE, PLAIN_SIDE, PixelKind::COLOR);
        mHasFailed = !mPlain.isLoaded();
        if (mHasFailed)
        {
            return false;
        }
        mPlain.updatePart(0, 0, PLAIN_SIDE, PLAIN_SIDE, pixels);
        mPlain.setRepeating(true);
        mPlain.setSmoothing(Smoothing::MIPMAPS);
        CORE_ASSERT(isReady());
        return true;
    }

    bool FoamPicture::prepare()
    {
        if (isReady() || mHasFailed)
        {
            return isReady();
        }
        if (!ComputeShader::isPossible())
        {
            return preparePlain();
        }
        ComputeShader draw(shaders::WATER_FOAM_COMP);
        ComputePicture picture(SIDE, SIDE);
        mHasFailed = !draw.isLoaded() || !picture.isLoaded();
        if (!CORE_ASSERT(!mHasFailed))
        {
            return false;
        }
        picture.setRepeating(true);
        draw.set("side", SIDE);
        draw.set("result", picture);
        draw.run(SIDE, SIDE);
        graphics::smoothWhenShrunk(picture.getHandle().id);
        mPicture = std::move(picture);
        CORE_ASSERT(isReady());
        return true;
    }
}
