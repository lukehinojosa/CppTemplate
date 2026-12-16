#include "EffectPictures.h"

#include <algorithm>
#include <array>
#include <cmath>

#include <FastNoiseLite.h>

#include "core/Assert.h"

namespace engine
{
    namespace
    {
        constexpr int CELL = 128; // Pixels across each picture
        constexpr int COLUMNS = 4;
        constexpr int ROWS = 2;
        constexpr float EDGE = 0.94f; // Nothing is drawn past this, so neighbours never show

        enum Cell
        {
            GLOW,
            DOT,
            SPARK,
            RING,
            SMOKE // And the three after it
        };

        float smooth(float from, float to, float value)
        {
            const float t = std::clamp((value - from) / (to - from), 0.0f, 1.0f);
            return t * t * (3.0f - 2.0f * t);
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
            CORE_ASSERT(cell >= SMOKE && cell < COLUMNS * ROWS);
            // Lumps that also eat into the outline
            const float offset = (float)cell * 40.0f;
            const float lumps = noise.GetNoise(x * 1.6f + offset, y * 1.6f) * 0.5f + 0.5f;
            const float body = 1.0f - smooth(0.15f, EDGE, r + (0.5f - lumps) * 0.7f);
            return body * (0.45f + 0.55f * lumps) * (1.0f - smooth(0.75f, EDGE, r));
        }
    }

    Image makeParticlePictures()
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
        multiplyBySolidity(image);
        return image;
    }

    bool isUsualPicture(const std::string& name)
    {
        return name == "glow" || name == "dot" || name == "spark" || name == "ring" || name == "smoke";
    }

    Rectangle findUsualPicture(const std::string& name, float seed)
    {
        CORE_ASSERT(seed >= 0.0f && seed <= 1.0f);
        int cell = GLOW;
        if (name == "dot")
        {
            cell = DOT;
        }
        else if (name == "spark")
        {
            cell = SPARK;
        }
        else if (name == "ring")
        {
            cell = RING;
        }
        else if (name == "smoke")
        {
            cell = SMOKE + std::min((int)(seed * 4.0f), 3);
        }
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
