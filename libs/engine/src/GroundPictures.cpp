#include "engine/GroundPictures.h"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <numeric>
#include <vector>

#include <core/Assert.h>

#include "engine/Parallel.h"

namespace engine
{
    namespace
    {
        // From 0 to just under 1, the same every time for the same place
        float pick(int x, int y, std::uint32_t seed)
        {
            std::uint32_t mixed = (std::uint32_t)x * 73856093u ^ (std::uint32_t)y * 19349663u ^ seed * 83492791u;
            mixed = (mixed ^ (mixed >> 15u)) * 2246822519u;
            mixed = (mixed ^ (mixed >> 13u)) * 3266489917u;
            return (float)((mixed ^ (mixed >> 16u)) >> 8u) / 16777216.0f;
        }

        int wrap(int at, int count)
        {
            CORE_ASSERT(count > 0);
            return (at % count + count) % count;
        }

        float ease(float amount)
        {
            return amount * amount * (3.0f - 2.0f * amount);
        }

        // Smooth lumps, from 0 to 1, so many of them across. The place goes from 0 to 1, and it repeats.
        float findLumps(Vector2 place, int across, std::uint32_t seed)
        {
            const Vector2 at = place * (float)across;
            const int x = (int)std::floor(at.x);
            const int y = (int)std::floor(at.y);
            const Vector2 in = { ease(at.x - (float)x), ease(at.y - (float)y) };
            const auto get = [across, seed](int column, int row) { return pick(wrap(column, across), wrap(row, across), seed); };
            CORE_ASSERT(across > 0);
            return std::lerp(std::lerp(get(x, y), get(x + 1, y), in.x), std::lerp(get(x, y + 1), get(x + 1, y + 1), in.x), in.y);
        }

        // Lumps of so many sizes, each half as large as the last
        float findRough(Vector2 place, int across, int sizes, std::uint32_t seed)
        {
            float total = 0.0f;
            float most = 0.0f;
            float counts = 1.0f;
            int count = across;
            for (int i = 0; i < sizes; i++)
            {
                total += findLumps(place, count, seed + (std::uint32_t)i * 17u) * counts;
                most += counts;
                counts *= 0.5f;
                count *= 2;
            }
            CORE_ASSERT(most > 0.0f);
            return total / most;
        }

        // Stones that lie side by side: how far to the nearest one's middle, how far to the edge between it and the next, both next
        // to how far apart they are, and which it is
        struct Stone
        {
            float middle = 0.0f;
            float edge = 0.0f;
            float chance = 0.0f;
        };
        Stone findStone(Vector2 place, int across, std::uint32_t seed)
        {
            const Vector2 at = place * (float)across;
            const int x = (int)std::floor(at.x);
            const int y = (int)std::floor(at.y);
            float nearest = 9.0f;
            float second = 9.0f;
            Stone stone;
            for (int i = 0; i < 9; i++)
            {
                const int column = x + i % 3 - 1;
                const int row = y + i / 3 - 1;
                const int kept = wrap(row, across) * across + wrap(column, across);
                const Vector2 middle = { (float)column + 0.15f + 0.7f * pick(kept, 1, seed), (float)row + 0.15f + 0.7f * pick(kept, 2, seed) };
                const float away = distance(middle, at);
                if (away < nearest)
                {
                    second = nearest;
                    nearest = away;
                    stone.chance = pick(kept, 3, seed);
                }
                else
                {
                    second = std::min(second, away);
                }
            }
            stone.middle = nearest;
            stone.edge = second - nearest;
            CORE_ASSERT(stone.edge >= 0.0f);
            return stone;
        }

        // Of one place, both from 0 to 1
        struct Look
        {
            float height = 0.5f;
            float light = 0.5f;
        };

        Look findSoil(Vector2 place)
        {
            const float rough = findRough(place, 6, 6, 11u);
            const Stone clod = findStone(place + Vector2{ 0.02f, 0.02f } * (findLumps(place, 24, 5u) - 0.5f), 34, 21u);
            const Stone pebble = findStone(place, 70, 31u);
            const float clods = std::clamp(1.0f - clod.middle * 1.5f, 0.0f, 1.0f) * (0.3f + 0.7f * clod.chance);
            const bool isPebble = pebble.chance > 0.86f && pebble.middle < 0.36f;
            const float round = isPebble ? std::sqrt(1.0f - pebble.middle * pebble.middle / (0.36f * 0.36f)) : 0.0f;
            CORE_ASSERT(rough >= 0.0f && rough <= 1.0f);
            return { std::clamp(rough * 0.55f + clods * 0.3f + round * 0.22f, 0.0f, 1.0f), std::clamp(0.22f + rough * 0.4f + clods * 0.16f + (isPebble ? 0.18f + pebble.chance * 0.1f : 0.0f), 0.0f, 1.0f) };
        }

        Look findRock(Vector2 place)
        {
            const Vector2 bent = place + Vector2{ findRough(place, 5, 4, 41u) - 0.5f, findRough(place, 5, 4, 43u) - 0.5f } * 0.22f;
            const Stone slab = findStone(bent, 3, 51u);
            const Stone chip = findStone(bent + Vector2{ 0.3f, 0.7f }, 11, 53u);
            const float crack = std::clamp(slab.edge * 9.0f, 0.0f, 1.0f);
            const float smallCrack = std::clamp(chip.edge * 6.0f, 0.0f, 1.0f);
            const float rough = findRough(place, 9, 6, 57u);
            const float ridge = 1.0f - std::abs(findRough(bent, 6, 5, 59u) * 2.0f - 1.0f); // Sharp along the top, as broken stone is
            const float height = 0.5f * ridge + 0.14f * slab.chance * crack + 0.07f * chip.chance * smallCrack + 0.06f * crack + rough * 0.22f;
            CORE_ASSERT(crack >= 0.0f);
            return { std::clamp(height, 0.0f, 1.0f), std::clamp((0.2f + 0.3f * rough + 0.24f * ridge * ridge + 0.08f * slab.chance) * (0.8f + 0.14f * crack + 0.06f * smallCrack), 0.0f, 1.0f) };
        }

        Look findSand(Vector2 place)
        {
            constexpr float TURN = 6.2831853f;
            constexpr float RIPPLES = 17.0f;
            const float bent = findRough(place, 4, 3, 61u);
            const float wave = 0.5f + 0.5f * std::sin(TURN * (RIPPLES * place.y + 2.0f * place.x + bent * 2.6f));
            const float ripple = std::pow(wave, 1.6f) * (0.35f + 0.65f * findLumps(place, 5, 63u));
            const float grain = findLumps(place, 256, 65u);
            CORE_ASSERT(ripple >= 0.0f);
            return { std::clamp(0.25f + 0.4f * ripple + 0.2f * bent + 0.06f * grain, 0.0f, 1.0f), std::clamp(0.36f + 0.1f * ripple + 0.12f * bent + 0.16f * (grain - 0.3f), 0.0f, 1.0f) };
        }

        Look findSnow(Vector2 place)
        {
            const float drift = findRough(place, 3, 3, 71u);
            const float grain = findLumps(place, 200, 73u);
            const float crust = findRough(place, 22, 4, 75u);
            CORE_ASSERT(drift >= 0.0f && drift <= 1.0f);
            return { std::clamp(0.2f + 0.5f * drift + 0.14f * crust + 0.03f * grain, 0.0f, 1.0f), std::clamp(0.42f + 0.08f * drift + 0.06f * crust + 0.05f * grain, 0.0f, 1.0f) };
        }

        // Blades lying every way, each over those before it
        void layBlades(std::vector<Look>& looks, int size)
        {
            const int count = size * size / 14;
            for (int i = 0; i < count; i++)
            {
                const float turn = pick(i, 1, 81u) * 6.2831853f;
                const Vector2 way = { std::cos(turn), std::sin(turn) };
                const float reach = (0.012f + 0.03f * pick(i, 2, 81u)) * (float)size;
                const Vector2 foot = Vector2{ pick(i, 3, 81u), pick(i, 4, 81u) } * (float)size;
                const float light = 0.2f + 0.5f * pick(i, 5, 81u);
                const float tall = 0.4f + 0.6f * pick(i, 6, 81u);
                const int steps = std::max((int)std::ceil(reach * 1.4f), 1);
                for (int step = 0; step <= steps; step++)
                {
                    const float along = (float)step / (float)steps;
                    const Vector2 at = foot + way * (reach * along);
                    Look& look = looks[(std::size_t)wrap((int)std::floor(at.y), size) * (std::size_t)size + (std::size_t)wrap((int)std::floor(at.x), size)];
                    const float height = tall * (0.25f + 0.75f * std::sin(along * 2.6f));
                    if (height >= look.height)
                    {
                        look = { height, light * (0.6f + 0.55f * along) };
                    }
                }
            }
            CORE_ASSERT(count > 0);
            CORE_ASSERT(looks.size() == (std::size_t)size * (std::size_t)size);
        }

        // Half as light as can be on average, so a picture shows the very color it's given
        void balance(std::vector<Look>& looks)
        {
            const float sum = std::accumulate(looks.begin(), looks.end(), 0.0f, [](float total, const Look& look) { return total + look.light; });
            const float scale = 0.5f * (float)looks.size() / std::max(sum, 0.001f);
            CORE_ASSERT(scale > 0.0f);
            std::for_each(looks.begin(), looks.end(), [scale](Look& look) { look.light = std::min(look.light * scale, 1.0f); });
        }

        std::vector<Look> findLooks(GroundSurface surface, int size)
        {
            std::vector<Look> looks((std::size_t)size * (std::size_t)size);
            parallelFor(size, [&looks, surface, size](int first, int end)
            {
                for (int i = first * size; i < end * size; i++)
                {
                    const std::div_t spot = std::div(i, size);
                    const Vector2 place = Vector2{ (float)spot.rem + 0.5f, (float)spot.quot + 0.5f } / (float)size;
                    Look& look = looks[(std::size_t)i];
                    switch (surface)
                    {
                    case GroundSurface::GRASS: look = { 0.1f * findLumps(place, 40, 83u), 0.1f + 0.12f * findLumps(place, 60, 85u) }; break; // Soil between the blades
                    case GroundSurface::SOIL: look = findSoil(place); break;
                    case GroundSurface::ROCK: look = findRock(place); break;
                    case GroundSurface::SAND: look = findSand(place); break;
                    case GroundSurface::SNOW: look = findSnow(place); break;
                    }
                }
            }, 32);
            if (surface == GroundSurface::GRASS)
            {
                layBlades(looks, size);
            }
            balance(looks);
            CORE_ASSERT(!looks.empty());
            return looks;
        }

        // How many metres its highest parts stand over its lowest
        float getDepth(GroundSurface surface)
        {
            constexpr std::array<float, GROUND_SURFACES> DEPTHS = { 0.03f, 0.05f, 0.16f, 0.035f, 0.06f };
            CORE_ASSERT((std::size_t)surface < DEPTHS.size());
            return DEPTHS[(std::size_t)surface];
        }

        unsigned char toByte(float value)
        {
            return (unsigned char)std::clamp(value * 255.0f + 0.5f, 0.0f, 255.0f);
        }
    }

    Image GroundPictures::make(GroundSurface surface, int size)
    {
        constexpr float STEEPEST = 2.0f; // The same as in painted.hlsli
        CORE_ASSERT(size > 1);
        const std::vector<Look> looks = findLooks(surface, size);
        const float slope = getDepth(surface) / (2.0f * TILE / (float)size) / STEEPEST;
        const auto getHeight = [&looks, size](int x, int y) { return looks[(std::size_t)wrap(y, size) * (std::size_t)size + (std::size_t)wrap(x, size)].height; };
        Image image(size, size, WHITE);
        std::span<Color> pixels = image.getPixels();
        for (int i = 0; i < size * size; i++)
        {
            const int x = i % size;
            const int y = i / size;
            const float alongX = (getHeight(x + 1, y) - getHeight(x - 1, y)) * slope;
            const float alongY = (getHeight(x, y + 1) - getHeight(x, y - 1)) * slope;
            const Look& look = looks[(std::size_t)i];
            pixels[(std::size_t)i] = { toByte(alongX * 0.5f + 0.5f), toByte(alongY * 0.5f + 0.5f), toByte(look.light), toByte(look.height) };
        }
        CORE_ASSERT(pixels.size() == looks.size());
        return image;
    }

    void GroundPictures::prepare()
    {
        for (std::size_t i = 0; i < mImages.size(); i++)
        {
            mImages[i] = make((GroundSurface)i);
            CORE_ASSERT(!mImages[i].isEmpty());
        }
    }

    bool GroundPictures::finish()
    {
        for (std::size_t i = 0; i < mImages.size(); i++)
        {
            CORE_ASSERT(!mImages[i].isEmpty());
            mTextures[i] = Texture(mImages[i]);
            mTextures[i].setSmoothing(Smoothing::MIPMAPS);
            mTextures[i].setRepeating(true);
            mImages[i] = Image();
        }
        return isLoaded();
    }

    Color GroundPictures::getUsualColor(GroundSurface surface)
    {
        constexpr std::array<Color, GROUND_SURFACES> COLORS = { { { 62, 86, 30, 255 }, { 88, 66, 46, 255 }, { 112, 109, 104, 255 }, { 178, 156, 116, 255 }, { 170, 178, 190, 255 } } };
        CORE_ASSERT((std::size_t)surface < COLORS.size());
        return COLORS[(std::size_t)surface];
    }

    float GroundPictures::getRoughness(GroundSurface surface)
    {
        constexpr std::array<float, GROUND_SURFACES> ROUGHNESS = { 0.9f, 0.95f, 0.8f, 0.92f, 0.65f };
        CORE_ASSERT((std::size_t)surface < ROUGHNESS.size());
        return ROUGHNESS[(std::size_t)surface];
    }
}
