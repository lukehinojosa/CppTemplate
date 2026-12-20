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
        constexpr int BUBBLES = 500;
        constexpr int TURRETS = 7; // Each rises by itself, the first one the tallest
        constexpr float FALLS = 10.0f; // How much less easily for each width away from a bubble
        constexpr float LEAST = 0.35f; // However damp it gets, less than this has no cloud
        constexpr float STRETCH = 1.6f; // About how much wider than tall the room for a tower is, which would squash its bubbles

        // Towers rise as one bubble after another bursts out of the last
        struct Bubble
        {
            Vector3 middle{}; // With y up, in widths and heights of the shape
            float size = 0.0f;
            float flat = STRETCH;
            float ease = 0.0f; // The later it comes, the less easily
        };

        // What each kind is like
        struct Look
        {
            float foot = 0.0f; // How wide it is at the bottom, then under the top
            float neck = 0.0f;
            float anvil = 0.0f; // How far the top spreads where it can't rise any more, or 0 for a round one
            float lean = 0.0f;
            float others = 0.0f; // How tall the rest of its turrets can be
        };
        constexpr std::array<Look, SHAPES> LOOKS = { Look{ 0.15f, 0.12f, 0.0f, 0.06f, 0.8f }, Look{ 0.13f, 0.12f, 0.36f, 0.06f, 0.65f },
                                                     Look{ 0.17f, 0.10f, 0.0f, 0.12f, 0.95f }, Look{ 0.14f, 0.14f, 0.29f, 0.10f, 0.5f } };

        struct Turret
        {
            Vector2 out{}; // From the middle, next to how wide the whole is
            float tall = 0.0f;
        };

        std::vector<Bubble> blow(int shape)
        {
            constexpr float TAU = 2.0f * std::numbers::pi_v<float>;
            constexpr float TALLEST = 0.93f;
            const Look& look = LOOKS[(std::size_t)shape];
            std::minstd_rand random((unsigned int)shape * 7919u + 17u);
            const auto pick = [&random] { return (float)(random() % 4096u) / 4095.0f; };
            std::array<Turret, TURRETS> turrets{};
            turrets[0].tall = TALLEST;
            for (int i = 1; i < TURRETS; i++)
            {
                const float turn = ((float)i + pick() * 0.8f) / (float)(TURRETS - 1) * TAU;
                const float out = std::lerp(0.55f, 1.0f, pick());
                turrets[(std::size_t)i] = { { std::cos(turn) * out, std::sin(turn) * out }, look.others * std::lerp(0.55f, 1.0f, pick()) };
            }
            std::vector<Bubble> bubbles(BUBBLES);
            for (int i = 0; i < BUBBLES; i++)
            {
                const bool isAnvil = look.anvil > 0.0f && i % 5 == 0;
                const Turret& turret = turrets[isAnvil || i % 2 == 0 ? 0 : (std::size_t)(i / 2 % (TURRETS - 1)) + 1];
                const float part = isAnvil ? 1.0f : pick();
                const float up = part * turret.tall;
                const float turn = pick() * TAU;
                // Out and in again as it rises, with most of them at its sides, where they show
                const float wide = std::lerp(look.foot, look.neck, up) * (1.0f + 0.16f * std::sin(up * 14.0f + turret.tall * 9.0f));
                const float round = std::sqrt(std::max(1.0f - part * part * part, 0.0f));
                const float away = isAnvil ? look.anvil * 0.85f * std::sqrt(pick()) : wide * 0.75f * round * std::sqrt(std::lerp(0.3f, 1.0f, pick()));
                Bubble& bubble = bubbles[(std::size_t)i];
                bubble.size = isAnvil ? look.anvil * std::lerp(0.12f, 0.24f, pick()) : wide * std::lerp(0.2f, 0.75f, pick() * pick());
                bubble.flat = isAnvil ? 0.45f : STRETCH;
                const Vector2 from = turret.out * (wide * 1.2f) + Vector2{ std::cos(turn), std::sin(turn) } * away;
                // Damp air fills the middle first, and the top last
                bubble.ease = 1.0f - 0.4f * up - 0.1f * pick();
                // All of it stays in the room there is, however damp it gets
                const float reach = bubble.size + (bubble.ease - LEAST) / FALLS;
                const float side = 0.48f - reach;
                bubble.middle = { 0.5f + std::clamp(look.lean * (up - 0.4f) + from.x, -side, side), std::min(up, 0.98f - reach * bubble.flat),
                                  0.5f + std::clamp(from.y, -side, side) };
            }
            CORE_ASSERT(shape >= 0 && shape < SHAPES);
            CORE_ASSERT(bubbles.size() == (std::size_t)BUBBLES);
            return bubbles;
        }

        float getEase(const std::vector<Bubble>& bubbles, Vector3 place)
        {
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
