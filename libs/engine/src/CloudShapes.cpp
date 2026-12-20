#include "CloudShapes.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <numbers>
#include <random>

#include "core/Assert.h"
#include "engine/Math.h"
#include "engine/Parallel.h"

namespace engine::cloudShapes
{
    namespace
    {
        constexpr std::size_t PLACES = (std::size_t)SIZE * SIZE * SIZE;
        constexpr int BUBBLES = 260;

        // Towers rise as one bubble after another bursts out of the last
        struct Bubble
        {
            Vector3 middle{}; // With y up, in widths and heights of the shape
            float size = 0.0f;
            float flat = 1.0f; // How squashed it is
            float ease = 0.0f; // The later it comes, the less easily
        };

        // What each kind is like
        struct Look
        {
            float foot = 0.0f; // How wide it is at the bottom, then under the top
            float neck = 0.0f;
            float anvil = 0.0f; // How far the top spreads where it can't rise any more, or 0 for a round one
            float lean = 0.0f;
            float second = 0.0f; // How tall another beside it is
        };
        constexpr std::array<Look, SHAPES> LOOKS = { Look{ 0.21f, 0.16f, 0.0f, 0.05f, 0.0f }, Look{ 0.19f, 0.16f, 0.44f, 0.04f, 0.45f },
                                                     Look{ 0.23f, 0.12f, 0.0f, 0.14f, 0.6f }, Look{ 0.17f, 0.15f, 0.34f, 0.10f, 0.7f } };

        std::vector<Bubble> blow(int shape)
        {
            constexpr float TAU = 2.0f * std::numbers::pi_v<float>;
            constexpr float ANVIL_FROM = 0.84f;
            const Look& look = LOOKS[(std::size_t)shape];
            std::minstd_rand random((unsigned int)shape * 7919u + 17u);
            const auto pick = [&random] { return (float)(random() % 4096u) / 4095.0f; };
            std::vector<Bubble> bubbles(BUBBLES);
            for (int i = 0; i < BUBBLES; i++)
            {
                const float part = (float)i / (float)(BUBBLES - 1);
                const bool isSecond = look.second > 0.0f && i % 3 == 0;
                const float up = part * (isSecond ? look.second : 0.93f);
                const bool isAnvil = !isSecond && look.anvil > 0.0f && up > ANVIL_FROM;
                const float wide = isAnvil ? look.anvil : std::lerp(look.foot, look.neck, up) * (isSecond ? 0.7f : 1.0f);
                const float turn = pick() * TAU;
                const float out = wide * std::sqrt(pick()) * 0.75f;
                const float aside = look.lean * up + (isSecond ? 0.2f : 0.0f) + (look.second > 0.0f ? -0.07f : 0.0f);
                Bubble& bubble = bubbles[(std::size_t)i];
                bubble.size = std::lerp(0.55f, 0.28f, pick()) * (isAnvil ? 0.3f : wide);
                bubble.flat = isAnvil ? 0.4f : 1.0f;
                bubble.middle = { 0.5f + aside + std::cos(turn) * out, std::min(up, 0.95f - bubble.size * bubble.flat), 0.5f + std::sin(turn) * out };
                // Damp air fills the middle first, and the top last
                bubble.ease = 1.0f - 0.4f * up - 0.15f * out / wide;
            }
            CORE_ASSERT(shape >= 0 && shape < SHAPES);
            CORE_ASSERT(bubbles.size() == (std::size_t)BUBBLES);
            return bubbles;
        }

        float getEase(const std::vector<Bubble>& bubbles, Vector3 place)
        {
            constexpr float FALLS = 10.0f; // For each height away from a bubble
            float most = 0.0f;
            for (const Bubble& bubble : bubbles)
            {
                Vector3 away = place - bubble.middle;
                away.y /= bubble.flat;
                // Less easily from its middle outwards, so that it's round at any size
                most = std::max(most, bubble.ease - std::max(length(away) - bubble.size, 0.0f) * FALLS);
            }
            CORE_ASSERT(std::isfinite(most));
            CORE_ASSERT(most <= 1.0f);
            return most;
        }

        std::uint8_t read(const std::vector<float>& values, int x, int y, int slice)
        {
            // Nothing is past the edges
            const bool isIn = x >= 0 && x < SIZE && y >= 0 && y < SIZE && slice >= 0 && slice < SIZE;
            return isIn ? (std::uint8_t)std::lround(values[((std::size_t)slice * SIZE + (std::size_t)y) * SIZE + (std::size_t)x] * 255.0f) : (std::uint8_t)0;
        }
    }

    std::vector<float> make(int shape)
    {
        CORE_ASSERT(shape >= 0 && shape < SHAPES);
        const std::vector<Bubble> bubbles = blow(shape);
        std::vector<float> values(PLACES);
        parallelFor(SIZE, [&bubbles, &values](int first, int end)
        {
            for (int i = first * SIZE * SIZE; i < end * SIZE * SIZE; i++)
            {
                const int slice = i / SIZE / SIZE;
                const int row = i / SIZE % SIZE;
                const Vector3 place = Vector3{ (float)(i % SIZE) + 0.5f, (float)slice + 0.5f, (float)row + 0.5f } / (float)SIZE;
                values[(std::size_t)i] = getEase(bubbles, place);
            }
        });
        CORE_ASSERT(values.size() == PLACES);
        return values;
    }

    std::vector<std::uint8_t> draw()
    {
        constexpr int WIDTH = ACROSS * ROOM;
        constexpr int HEIGHT = DOWN * ROOM;
        constexpr std::size_t PARTS = 4;
        static_assert(ACROSS * DOWN == SIZE * SHAPES / 2);
        std::array<std::vector<float>, SHAPES> shapes;
        for (int i = 0; i < SHAPES; i++)
        {
            shapes[(std::size_t)i] = make(i);
        }
        std::vector<std::uint8_t> picture((std::size_t)WIDTH * HEIGHT * PARTS);
        for (int i = 0; i < WIDTH * HEIGHT; i++)
        {
            const int x = i % WIDTH;
            const int y = i / WIDTH;
            const int tile = y / ROOM * ACROSS + x / ROOM;
            const int slice = tile % SIZE;
            for (std::size_t part = 0; part < PARTS; part++)
            {
                const std::vector<float>& shape = shapes[(std::size_t)(tile / SIZE) * 2 + part / 2];
                picture[(std::size_t)i * PARTS + part] = read(shape, x % ROOM - 1, y % ROOM - 1, slice + (int)(part % 2));
            }
        }
        CORE_ASSERT(shapes[0].size() == PLACES);
        CORE_ASSERT(!picture.empty());
        return picture;
    }
}
