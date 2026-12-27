#include "EffectPictures.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <numbers>
#include <string_view>

#include <FastNoiseLite.h>

#include "core/Assert.h"
#include "engine/EffectDesign.h"

namespace engine
{
    namespace
    {
        constexpr int CELL = 128; // Pixels across each picture
        constexpr int COLUMNS = 4;
        constexpr int ROWS = 4;
        constexpr float EDGE = 0.94f; // Nothing is drawn past this, so neighbours never show

        enum Cell
        {
            GLOW,
            DOT,
            SPARK,
            RING,
            SMOKE, // And the three after it
            STAR = 8,
            LEAF,
            HEART,
            FLAKE,
            DROP,
            SQUARE,
            BUBBLE,
            FLAME
        };

        struct Named
        {
            std::string_view name;
            Cell cell;
        };
        constexpr std::array<Named, 13> PICTURES = { { { "glow", GLOW }, { "dot", DOT }, { "spark", SPARK }, { "ring", RING }, { "smoke", SMOKE }, { "star", STAR }, { "leaf", LEAF }, { "heart", HEART }, { "flake", FLAKE }, { "drop", DROP }, { "square", SQUARE }, { "bubble", BUBBLE }, { "flame", FLAME } } };
        constexpr std::array<std::string_view, PICTURES.size()> NAMES = []()
        {
            std::array<std::string_view, PICTURES.size()> names;
            std::transform(PICTURES.begin(), PICTURES.end(), names.begin(), [](const Named& each) { return each.name; });
            return names;
        }();

        float smooth(float from, float to, float value)
        {
            const float t = std::clamp((value - from) / (to - from), 0.0f, 1.0f);
            return t * t * (3.0f - 2.0f * t);
        }

        // Solid inside an outline, which is where the distance is 0
        float fillIn(float distance)
        {
            constexpr float SOFT = 0.025f;
            return 1.0f - smooth(-SOFT, SOFT, distance);
        }

        // Pointed at the top and round at the bottom
        float findDrop(float x, float y)
        {
            const float down = std::clamp((y + 0.86f) / 1.1f, 0.0f, 1.0f); // From the tip to the middle of the round part
            const float r = std::sqrt(x * x + (y - 0.3f) * (y - 0.3f));
            const float cone = std::abs(x) - 0.53f * down * std::sqrt(down);
            CORE_ASSERT(down >= 0.0f && down <= 1.0f);
            return y < 0.24f ? (y < -0.86f ? 1.0f : cone) : r - 0.53f;
        }

        float findStar(float x, float y)
        {
            constexpr float POINT = 2.0f * std::numbers::pi_v<float> / 5.0f;
            const float r = std::sqrt(x * x + y * y);
            const float turned = std::abs(std::remainder(std::atan2(x, -y), POINT));
            const float way = turned / (POINT * 0.5f); // 0 at a point, 1 between two
            CORE_ASSERT(way >= 0.0f);
            return r - 0.9f * 0.42f / (0.42f + way * (1.0f - 0.42f) * 1.15f);
        }

        float findHeart(float x, float y)
        {
            const float across = x * 1.28f;
            const float up = -y * 1.28f + 0.12f;
            const float base = across * across + up * up - 1.0f;
            CORE_ASSERT(std::isfinite(base));
            return (base * base * base - across * across * up * up * up) * 0.35f;
        }

        // Six arms with twigs
        float findFlake(float x, float y)
        {
            constexpr float ARM = std::numbers::pi_v<float> / 3.0f;
            const float r = std::sqrt(x * x + y * y);
            const float turned = std::abs(std::remainder(std::atan2(x, -y), ARM));
            const float along = r * std::cos(turned);
            const float aside = r * std::sin(turned);
            const float twig = std::min(std::abs((along - 0.42f) - aside), std::abs((along - 0.62f) - aside)) * 0.7f;
            const float arm = along > 0.88f ? 1.0f : aside - 0.045f;
            CORE_ASSERT(aside >= -0.0001f);
            return std::min(arm, aside < 0.2f && along < 0.85f ? twig - 0.035f : 1.0f);
        }

        // Those with an outline, rather than lumps or a glow
        float findOutlined(int cell, float x, float y)
        {
            const float r = std::sqrt(x * x + y * y);
            CORE_ASSERT(cell >= STAR);
            switch (cell)
            {
            case STAR:
                return fillIn(findStar(x, y));
            case LEAF:
            {
                const float wide = 0.42f * (1.0f - y * y / 0.77f) * (1.0f + y * 0.35f);
                const float vein = 1.0f - 0.35f * std::exp(-x * x * 900.0f);
                return fillIn(std::abs(x) - wide) * vein;
            }
            case HEART:
                return fillIn(findHeart(x, y));
            case FLAKE:
                return fillIn(findFlake(x, y));
            case DROP:
                return fillIn(findDrop(x, y));
            case SQUARE:
                return fillIn(std::max(std::abs(x), std::abs(y)) - 0.7f);
            case BUBBLE:
            {
                const float shine = std::exp(-((x + 0.36f) * (x + 0.36f) + (y + 0.4f) * (y + 0.4f)) * 45.0f);
                const float rim = std::exp(-(r - 0.8f) * (r - 0.8f) * 260.0f);
                return std::clamp(rim * 0.85f + shine * 0.9f + (r < 0.8f ? 0.1f + r * r * 0.18f : 0.0f), 0.0f, 1.0f) * (1.0f - smooth(0.86f, EDGE, r));
            }
            default:
                break;
            }
            CORE_ASSERT(cell == FLAME);
            const float inside = -findDrop(x * 1.15f, y);
            return smooth(0.0f, 0.34f, inside) * (0.55f + 0.45f * smooth(-0.9f, 0.4f, y));
        }

        // How solid a picture is at a spot, from -1 to 1 each way
        float findSolidity(int cell, float x, float y, const FastNoiseLite& noise)
        {
            const float r = std::sqrt(x * x + y * y);
            const float rim = 1.0f - smooth(0.6f, EDGE, r);
            switch (cell)
            {
            case GLOW:
                return std::exp(-r * r * 5.0f) * rim;
            case DOT:
                return 1.0f - smooth(EDGE - 0.06f, EDGE, r);
            case SPARK:
                return std::exp(-y * y * 40.0f) * (1.0f - smooth(0.2f, EDGE, std::abs(x))) * (1.0f - smooth(0.6f, EDGE, std::abs(y)));
            case RING:
                return std::exp(-(r - 0.75f) * (r - 0.75f) * 160.0f) * (1.0f - smooth(0.88f, EDGE, r));
            default:
                break;
            }
            if (cell >= STAR)
            {
                return findOutlined(cell, x, y);
            }
            CORE_ASSERT(cell >= SMOKE);
            // Lumps that also eat into the outline
            const float offset = (float)cell * 40.0f;
            const float lumps = noise.GetNoise(x * 1.6f + offset, y * 1.6f) * 0.5f + 0.5f;
            const float body = 1.0f - smooth(0.15f, EDGE, r + (0.5f - lumps) * 0.7f);
            return body * (0.45f + 0.55f * lumps) * (1.0f - smooth(0.75f, EDGE, r));
        }
    }

    Image drawUsualPictures()
    {
        FastNoiseLite noise(11);
        noise.SetNoiseType(FastNoiseLite::NoiseType_OpenSimplex2);
        noise.SetFractalType(FastNoiseLite::FractalType_FBm);
        noise.SetFractalOctaves(5);
        noise.SetFrequency(1.0f);
        Image image(CELL * COLUMNS, CELL * ROWS, BLANK);
        for (int py = 0; py < CELL * ROWS; py++)
        {
            for (int px = 0; px < CELL * COLUMNS; px++)
            {
                const int cell = py / CELL * COLUMNS + px / CELL;
                const float x = ((float)(px % CELL) + 0.5f) / (float)CELL * 2.0f - 1.0f;
                const float y = ((float)(py % CELL) + 0.5f) / (float)CELL * 2.0f - 1.0f;
                const float solid = std::clamp(findSolidity(cell, x, y, noise), 0.0f, 1.0f);
                image.setPixel(px, py, { 255, 255, 255, (unsigned char)std::lround(solid * 255.0f) });
            }
        }
        CORE_ASSERT(!image.isEmpty());
        return image;
    }

    std::span<const std::string_view> listUsualPictures()
    {
        return NAMES;
    }

    bool isUsualPicture(const std::string& name)
    {
        CORE_ASSERT(NAMES.front() == "glow");
        return std::find(NAMES.begin(), NAMES.end(), name) != NAMES.end();
    }

    Rectangle findUsualPicture(std::string_view name, float seed)
    {
        CORE_ASSERT(seed >= 0.0f && seed <= 1.0f);
        const auto it = std::find_if(PICTURES.begin(), PICTURES.end(), [&name](const Named& each) { return each.name == name; });
        int cell = it != PICTURES.end() ? it->cell : GLOW;
        cell += cell == SMOKE ? std::min((int)(seed * 4.0f), 3) : 0;
        constexpr float WIDTH = 1.0f / (float)COLUMNS;
        constexpr float HEIGHT = 1.0f / (float)ROWS;
        CORE_ASSERT(cell < COLUMNS * ROWS);
        const int row = cell / COLUMNS;
        return { (float)(cell % COLUMNS) * WIDTH, (float)row * HEIGHT, WIDTH, HEIGHT };
    }

    void multiplyBySolidity(Image& image)
    {
        for (Color& pixel : image.getPixels())
        {
            const auto scale = [&pixel](unsigned char value) { return (unsigned char)((int)value * (int)pixel.a / 255); };
            pixel = { scale(pixel.r), scale(pixel.g), scale(pixel.b), pixel.a };
        }
    }
}
