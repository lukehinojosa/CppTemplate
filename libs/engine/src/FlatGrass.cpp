#include "engine/FlatGrass.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdlib>
#include <utility>
#include <vector>

#include <raylib.h>
#include <rlgl.h>

#include "Canvas.h"
#include "LowSun.h"
#include "RaylibResources.h"
#include "core/Assert.h"
#include "engine/Lighting.h"
#include "engine/RaisedSteps.h"
#include "engine/Wind.h"

namespace engine
{
    namespace
    {
        constexpr int REPEATS = 4; // Each way in the pictures
        constexpr float FURTHEST_LEAN = 0.45f; // Of a repeat, so blades only ever reach into the next one
        // Which of two kinds each corner between repeats is. Each way for four corners to be is there once, even across the
        // pictures' edges, and raised.hlsli knows where.
        constexpr std::array<std::array<unsigned int, REPEATS>, REPEATS> CORNERS = { { { 1, 1, 1, 0 }, { 1, 1, 0, 1 }, { 0, 1, 0, 0 }, { 1, 0, 0, 0 } } };
        constexpr unsigned int MOST_SEEDS = 26; // Kinds of corners, of edges each way, and repeats
        constexpr int UPRIGHT_SIZE = 256; // Pixels each way of a tuft seen from the side
        constexpr int UPRIGHT_KINDS = 4; // Side by side in the picture, the same as in grass.vert.hlsl
        constexpr int IN_UPRIGHT = 34; // Blades in each
        constexpr float FEET_UP_TO = 0.5f; // Of how tall they are, where the lowest part of blades in it starts
        constexpr float BLADES_ACROSS_PIXELS = 6.0f; // At the foot of each
        constexpr float ACROSS_IN_STEPS = 3.0f; // Pixels each blade is, at least, in the picture that says how far to step
        constexpr int PARTS = 10; // Along each blade, enough to look curved
        constexpr float THIN = 1.2f / 2048.0f; // Of the pictures, how thick a blade is, as half

        // From 0 to just under 1, the same every time for the same number
        float pick(unsigned int number)
        {
            unsigned int state = number * 747796405u + 2891336453u;
            state = ((state >> ((state >> 28u) + 4u)) ^ state) * 277803737u;
            state = (state >> 22u) ^ state;
            return (float)(state >> 8u) / 16777216.0f;
        }

        unsigned char toByte(float value)
        {
            return (unsigned char)std::clamp(value * 255.0f + 0.5f, 0.0f, 255.0f);
        }

        // How many times wider blades are than usual
        float getThickness(const FlatGrassSettings& settings)
        {
            CORE_ASSERT(settings.width > 0.0f);
            return settings.width / FlatGrassSettings().width;
        }

        // The numbers toRepeat() in raised.hlsli finds each repeat with, across the pictures or down them
        constexpr unsigned int findRepeats(bool isDown)
        {
            unsigned int found = 0;
            for (std::size_t row = 0; row < REPEATS; row++)
            {
                for (std::size_t column = 0; column < REPEATS; column++)
                {
                    const std::size_t right = (column + 1) % REPEATS;
                    const std::size_t below = (row + 1) % REPEATS;
                    const unsigned int kinds = CORNERS[row][column] + 2 * CORNERS[row][right] + 4 * CORNERS[below][column] + 8 * CORNERS[below][right];
                    found |= (unsigned int)(isDown ? row : column) << (2 * kinds);
                }
            }
            return found;
        }

        static_assert(findRepeats(false) == 0x313b46e6u && findRepeats(true) == 0x0f72275au);

        struct Blade
        {
            Vector2 foot{}; // In pixels
            Vector2 toward{}; // Which way it leans
            float tall = 0.0f; // As a share of the highest
            float leans = 0.0f; // How far its tip is from its foot, in pixels
            float halfWide = 0.0f; // At its foot, in pixels
            Color root{};
            Color tip{};
        };

        float getThin(int size)
        {
            CORE_ASSERT(size > 0);
            return std::max(THIN * (float)size, 0.8f);
        }

        // Somewhere in a square as wide as a repeat, from its first corner
        Blade makeBlade(const FlatGrassSettings& settings, unsigned int number, float wide)
        {
            Blade blade;
            const float pixelsPerMetre = wide / settings.tile;
            blade.foot = { pick(number * 8u) * wide, pick(number * 8u + 1u) * wide };
            const float turned = pick(number * 8u + 2u) * 6.2831853f;
            blade.toward = { std::cos(turned), std::sin(turned) };
            blade.tall = 0.5f + 0.5f * pick(number * 8u + 3u);
            // Lawn blades lean every way, enough to hide the soil from above, and the same however tall they're stood up later
            blade.leans = (std::max(settings.bend, 0.2f) + 0.6f * pick(number * 8u + 4u)) * blade.tall * FlatGrassSettings().height * pixelsPerMetre * getThickness(settings);
            blade.leans = std::min(blade.leans, FURTHEST_LEAN * wide);
            blade.halfWide = 0.5f * settings.width * pixelsPerMetre;
            const float shade = 0.35f + 1.05f * pick(number * 8u + 5u); // Neighbours differ enough to be told apart in full sun
            const bool isDry = pick(number * 8u + 6u) < settings.dryness;
            const Color root = isDry ? ColorLerp(settings.root, settings.dry, 0.6f) : settings.root;
            const Color tip = isDry ? settings.dry : settings.tip;
            blade.root = { toByte((float)root.r / 255.0f * shade), toByte((float)root.g / 255.0f * shade), toByte((float)root.b / 255.0f * shade), 255 };
            blade.tip = { toByte((float)tip.r / 255.0f * shade), toByte((float)tip.g / 255.0f * shade), toByte((float)tip.b / 255.0f * shade), 255 };
            CORE_ASSERT(blade.halfWide > 0.0f);
            return blade;
        }

        // Whether a blade reaches over a line across its foot's square, at a place along one axis
        bool isOver(float foot, float leans, float halfWide, float line)
        {
            CORE_ASSERT(halfWide >= 0.0f);
            const float room = halfWide + 1.0f;
            return std::min(foot, foot + leans) - room < line && std::max(foot, foot + leans) + room > line;
        }

        // Blades that reach over exactly the given sides of a square that has the lines through its middle or along its edges
        void addBlades(std::vector<Blade>& blades, const FlatGrassSettings& settings, unsigned int seed, float wide, Vector2 start, bool isOverX, bool isOverY)
        {
            CORE_ASSERT(wide > 0.0f);
            CORE_ASSERT(seed < MOST_SEEDS);
            const unsigned int count = (unsigned int)std::lround(settings.density * settings.tile * settings.tile);
            for (unsigned int number = 0; number < count; number++)
            {
                Blade blade = makeBlade(settings, (seed * count + number) * 2u + 1u, wide);
                const float aside = blade.leans * blade.toward.x;
                const float along = blade.leans * blade.toward.y;
                // Squares that sit on a line have it through their middle, and the rest at both sides
                const float half = 0.5f * wide;
                const bool isX = isOverX ? isOver(blade.foot.x, aside, blade.halfWide, half) : isOver(blade.foot.x, aside, blade.halfWide, 0.0f) || isOver(blade.foot.x, aside, blade.halfWide, wide);
                const bool isY = isOverY ? isOver(blade.foot.y, along, blade.halfWide, half) : isOver(blade.foot.y, along, blade.halfWide, 0.0f) || isOver(blade.foot.y, along, blade.halfWide, wide);
                if (isX == isOverX && isY == isOverY)
                {
                    blade.foot += start;
                    blades.push_back(blade);
                }
            }
        }

        // Blades inside a repeat are its own. Those over an edge or a corner come from the kinds of corners there, so every
        // repeat with the same ones has the same blades crossing it.
        std::vector<Blade> plantRepeats(const FlatGrassSettings& settings, float wide)
        {
            std::vector<Blade> blades;
            const auto kindAt = [](int column, int row) { return CORNERS[(std::size_t)(row % REPEATS)][(std::size_t)(column % REPEATS)]; };
            for (int row = 0; row < REPEATS; row++)
            {
                for (int column = 0; column < REPEATS; column++)
                {
                    const Vector2 corner = { (float)column * wide, (float)row * wide };
                    const float half = 0.5f * wide;
                    const unsigned int kind = kindAt(column, row);
                    addBlades(blades, settings, kind, wide, corner - Vector2{ half, half }, true, true);
                    addBlades(blades, settings, 2u + kind + 2u * kindAt(column, row + 1), wide, corner - Vector2{ half, 0.0f }, true, false);
                    addBlades(blades, settings, 6u + kind + 2u * kindAt(column + 1, row), wide, corner - Vector2{ 0.0f, half }, false, true);
                    addBlades(blades, settings, 10u + (unsigned int)(row * REPEATS + column), wide, corner, false, false);
                }
            }
            CORE_ASSERT(settings.density <= 0.0f || !blades.empty());
            return blades;
        }

        // A short length of a blade
        struct Part
        {
            const Blade* pBlade = nullptr;
            float from = 0.0f; // Shares of the way up it
            float to = 0.0f;
        };

        // How high up in the pictures a share of the way along a blade is, as it rises before it curves over
        float getHeight(const Blade& blade, float along)
        {
            CORE_ASSERT(along >= 0.0f && along <= 1.0f);
            return blade.tall * along * (2.0f - along);
        }

        // From the lowest up, so when they're drawn in turn the highest part of any blade shows
        std::vector<Part> sortParts(const std::vector<Blade>& blades)
        {
            std::vector<Part> parts;
            parts.reserve(blades.size() * (std::size_t)PARTS);
            for (const Blade& blade : blades)
            {
                for (int i = 0; i < PARTS; i++)
                {
                    parts.push_back({ &blade, (float)i / (float)PARTS, (float)(i + 1) / (float)PARTS });
                }
            }
            std::stable_sort(parts.begin(), parts.end(), [](const Part& a, const Part& b) { return getHeight(*a.pBlade, a.to) < getHeight(*b.pBlade, b.to); });
            CORE_ASSERT(parts.size() == blades.size() * (std::size_t)PARTS);
            return parts;
        }

        // Both edges of a blade at a share of the way up it. Bumps say which way it faces, and how high it is.
        struct Rung
        {
            std::array<Vector2, 2> places{};
            std::array<Color, 2> colors{};
        };

        Rung makeRung(const Blade& blade, float along, float thin, bool isBumps)
        {
            Rung rung;
            const Vector2 aside = { -blade.toward.y, blade.toward.x };
            const float half = std::max(blade.halfWide * (1.0f - along), 0.6f);
            // As thick at both ends as blades that stand straight up look from above
            const float out = blade.leans * along * along + (along <= 0.0f ? -thin : 0.0f) + (along >= 1.0f ? thin : 0.0f);
            for (std::size_t i = 0; i < 2; i++)
            {
                const float side = i == 0 ? -1.0f : 1.0f;
                rung.places[i] = blade.foot + blade.toward * out + aside * (side * half);
                // Faces up and back from where it leans, and is rounded across
                const Vector3 normal = normalize(Vector3{ -0.4f * blade.toward.x + 0.5f * side * aside.x, -0.4f * blade.toward.y + 0.5f * side * aside.y, 1.0f });
                const Color bump = { toByte(normal.x * 0.5f + 0.5f), toByte(0.5f - normal.y * 0.5f), toByte(normal.z), toByte(getHeight(blade, along)) };
                rung.colors[i] = isBumps ? bump : ColorLerp(blade.root, blade.tip, along * along);
            }
            CORE_ASSERT(half > 0.0f);
            return rung;
        }

        void drawCorner(Vector2 place, Color color)
        {
            CORE_ASSERT(std::isfinite(place.x) && std::isfinite(place.y));
            rlColor4ub(color.r, color.g, color.b, color.a);
            rlVertex2f(place.x, place.y);
        }

        // Whatever sticks out of one side of the picture comes in at the other
        void drawPart(const Part& part, float size, bool isBumps)
        {
            const float thin = getThin((int)size);
            const Rung low = makeRung(*part.pBlade, part.from, thin, isBumps);
            const Rung high = makeRung(*part.pBlade, part.to, thin, isBumps);
            const float left = std::min({ low.places[0].x, low.places[1].x, high.places[0].x, high.places[1].x });
            const float right = std::max({ low.places[0].x, low.places[1].x, high.places[0].x, high.places[1].x });
            const float top = std::min({ low.places[0].y, low.places[1].y, high.places[0].y, high.places[1].y });
            const float bottom = std::max({ low.places[0].y, low.places[1].y, high.places[0].y, high.places[1].y });
            CORE_ASSERT(left <= right && top <= bottom);
            for (int i = 0; i < 9; i++)
            {
                const Vector2 turn = { (float)(i % 3 - 1) * size, (float)std::div(i, 3).quot * size - size };
                if (right + turn.x < 0.0f || left + turn.x > size || bottom + turn.y < 0.0f || top + turn.y > size)
                {
                    continue;
                }
                drawCorner(low.places[0] + turn, low.colors[0]);
                drawCorner(low.places[1] + turn, low.colors[1]);
                drawCorner(high.places[1] + turn, high.colors[1]);
                drawCorner(high.places[0] + turn, high.colors[0]);
            }
        }

        // On the graphics card, which is many times quicker than pixel by pixel here. Empty if it hasn't room for it.
        Texture drawParts(const std::vector<Part>& parts, int size, Color empty, bool isBumps)
        {
            CORE_ASSERT(size >= REPEATS);
            const Canvas canvas(size);
            Texture drawn(canvas.picture);
            if (canvas.buffer == 0)
            {
                return {};
            }
            BeginTextureMode({ canvas.buffer, canvas.picture, {} });
            // The other way up from raylib's, so the first row is where a picture from a file has it
            rlMatrixMode(RL_PROJECTION);
            rlLoadIdentity();
            rlOrtho(0.0, size, 0.0, size, 0.0, 1.0);
            rlMatrixMode(RL_MODELVIEW);
            rlDisableColorBlend();
            rlDisableBackfaceCulling();
            ClearBackground(empty);
            rlSetTexture(rlGetTextureIdDefault());
            rlBegin(RL_QUADS);
            for (const Part& part : parts)
            {
                drawPart(part, (float)size, isBumps);
            }
            rlEnd();
            rlSetTexture(0);
            EndTextureMode();
            rlEnableBackfaceCulling();
            rlEnableColorBlend();
            rlUnloadFramebuffer(canvas.buffer);
            CORE_ASSERT(drawn.isLoaded());
            return drawn;
        }

        // One blade of a tuft from its foot up, with soft edges, over what's behind it
        void drawUprightBlade(Image& image, int kind, unsigned int number, float front, const FlatGrassSettings& settings)
        {
            constexpr float WIDE = (float)UPRIGHT_SIZE;
            const float across = 0.1f + 0.8f * pick(number * 8u);
            const float edge = 1.0f - 1.2f * (across - 0.5f) * (across - 0.5f) * 2.0f; // Shorter towards the sides
            const float tall = (0.5f + 0.48f * pick(number * 8u + 1u)) * edge * WIDE;
            const float lean = std::clamp((pick(number * 8u + 2u) - 0.5f) * 0.45f, 0.03f - across, 0.97f - across) * WIDE;
            const float halfFoot = 0.5f * BLADES_ACROSS_PIXELS * getThickness(settings) * (0.8f + 0.4f * pick(number * 8u + 3u));
            const bool isDry = pick(number * 8u + 4u) < settings.dryness;
            const Color root = isDry ? ColorLerp(settings.root, settings.dry, 0.6f) : settings.root;
            const Color tip = isDry ? settings.dry : settings.tip;
            const float shade = (0.8f + 0.3f * pick(number * 8u + 5u)) * (0.6f + 0.4f * front);
            // Feet end raggedly, so they fade into the grass on the ground instead of standing on it in a line
            const int foot = (int)(FEET_UP_TO * pick(number * 8u + 6u) * tall);
            for (int up = foot; up < (int)tall; up++)
            {
                const float along = (float)up / tall;
                const float center = across * WIDE + lean * along * along;
                const float half = halfFoot * std::sqrt(1.0f - along) * std::min((float)(up - foot) / (0.12f * tall) + 0.2f, 1.0f);
                const float open = std::lerp(std::lerp(settings.footLight, 1.0f, 0.5f), 1.0f, std::min((float)up / (0.6f * WIDE), 1.0f));
                const Color color = ColorLerp(root, tip, along);
                for (int column = std::max((int)(center - half) - 1, 0); column <= std::min((int)(center + half) + 1, UPRIGHT_SIZE - 1); column++)
                {
                    const float apart = (float)column + 0.5f - center;
                    const float there = std::clamp(half - std::abs(apart) + 0.5f, 0.0f, 1.0f);
                    Color& pixel = image.getPixels()[(std::size_t)(UPRIGHT_SIZE - 1 - up) * (std::size_t)(UPRIGHT_SIZE * UPRIGHT_KINDS) + (std::size_t)(kind * UPRIGHT_SIZE + column)];
                    // A little lighter along one side, as a blade is folded down its middle
                    const float lit = shade * open * (apart > 0.0f ? 1.08f : 0.92f);
                    const Color ours = { toByte((float)color.r / 255.0f * lit), toByte((float)color.g / 255.0f * lit), toByte((float)color.b / 255.0f * lit), 255 };
                    const unsigned char alpha = std::max(pixel.a, toByte(there));
                    pixel = ColorLerp(pixel, ours, there);
                    pixel.a = alpha;
                }
            }
            CORE_ASSERT(tall > 0.0f && halfFoot > 0.0f);
        }

        Image drawUprights(const FlatGrassSettings& settings)
        {
            // Where nothing is, it has their colour, so their edges don't darken further off
            Color empty = ColorLerp(settings.root, settings.tip, 0.5f);
            empty.a = 0;
            Image image(UPRIGHT_SIZE * UPRIGHT_KINDS, UPRIGHT_SIZE, empty);
            const int count = std::max((int)((float)IN_UPRIGHT / std::pow(getThickness(settings), 1.3f)), 1);
            for (int kind = 0; kind < UPRIGHT_KINDS; kind++)
            {
                for (int blade = 0; blade < count; blade++)
                {
                    drawUprightBlade(image, kind, (unsigned int)(kind * IN_UPRIGHT + blade) + 5000u, (float)blade / (float)count, settings);
                }
            }
            CORE_ASSERT(image.getPixels().size() == (std::size_t)(UPRIGHT_SIZE * UPRIGHT_SIZE * UPRIGHT_KINDS));
            return image;
        }

        Texture repeat(Texture&& texture)
        {
            texture.setSmoothing(Smoothing::MIPMAPS);
            texture.setRepeating(true);
            return std::move(texture);
        }
    }

    bool FlatGrass::load(Lighting& lighting)
    {
        lighting.allowRaised();
        CORE_ASSERT(settings.tile > 0.0f && settings.density >= 0.0f);
        if (!CORE_ASSERT(settings.width > 0.0f))
        {
            return false;
        }
        unload(); // First, as there may not be room for both
        // Smaller if the graphics card can't hold any that large
        for (int size = std::max(settings.pictureSize, REPEATS * 64); size >= REPEATS * 64 && !(mColor.isLoaded() && mBumps.isLoaded()); size /= 2)
        {
            const std::vector<Blade> blades = plantRepeats(settings, (float)size / (float)REPEATS);
            const std::vector<Part> parts = sortParts(blades);
            mColor = drawParts(parts, size, settings.soil, false);
            mBumps = drawParts(parts, size, { 128, 128, 255, 0 }, true);
        }
        if (!mColor.isLoaded() || !mBumps.isLoaded())
        {
            return false;
        }
        if (mColor.getWidth() < settings.pictureSize)
        {
            TraceLog(LOG_WARNING, "GRASS: the graphics card has no room for pictures %d pixels across, so they're %d", settings.pictureSize, mColor.getWidth());
        }
        mColor = repeat(std::move(mColor));
        mBumps = repeat(std::move(mBumps));
        const float needed = ACROSS_IN_STEPS * settings.tile / settings.width;
        const int inRepeat = std::clamp((int)std::exp2(std::ceil(std::log2(needed))), 32, 256);
        mSteps = makeRaisedSteps(mBumps, inRepeat * Surface::Raised::COMES_ROUND, true);
        mUpright = Texture(drawUprights(settings));
        mUpright.setSmoothing(Smoothing::MIPMAPS);
        return mUpright.isLoaded() && mSteps.isLoaded() && mColor.isLoaded() && mBumps.isLoaded();
    }

    float FlatGrass::getUprightWidth() const
    {
        CORE_ASSERT(settings.height >= 0.0f);
        // Wider for taller grass, so it isn't stretched as much
        return FlatGrassSettings().width * (float)UPRIGHT_SIZE / BLADES_ACROSS_PIXELS * std::sqrt(std::max(settings.height / 0.1f, 1.0f));
    }

    void FlatGrass::enlarge(float size)
    {
        if (!CORE_ASSERT(size > 0.0f) || !CORE_ASSERT(!isLoaded()))
        {
            return;
        }
        settings.width *= size;
        settings.density /= size * size;
    }

    void FlatGrass::unload()
    {
        mColor = Texture();
        mBumps = Texture();
        mSteps = Texture();
        mUpright = Texture();
        CORE_ASSERT(!isLoaded());
    }

    Material FlatGrass::getMaterial(const Lighting& lighting) const
    {
        CORE_ASSERT(isLoaded());
        Material material;
        material.pShader = &lighting.getShader();
        material.textures[0] = mColor.getHandle();
        material.surface = settings.surface;
        material.surface.bumpMap = mBumps.getHandle();
        material.surface.skyLight = getLowSunLight(lighting, settings.lowSunLight);
        Surface::Raised& raised = material.surface.raised;
        raised.steps = mSteps.getHandle();
        raised.height = settings.height;
        raised.bottomLight = settings.footLight;
        raised.mostSteps = settings.mostSteps;
        raised.reach = settings.detailReach;
        raised.picksRepeats = true;
        if (lighting.pWind != nullptr)
        {
            // As far as Grass's blades lean, which never lie flat however hard it blows
            const Vector3 steady = lighting.pWind->getSteady(lighting.pWind->floor);
            Vector2 lean = { steady.x, steady.z };
            lean = lean * (0.09f * settings.sway * settings.height);
            const float tall = std::max(settings.height, 1e-4f);
            lean = lean * (1.0f / std::sqrt(1.0f + 1.3f * dot(lean, lean) / (tall * tall)));
            raised.lean = lean;
            raised.gusts = lighting.pWind->gusts;
            raised.swept = length(Vector2{ steady.x, steady.z }) * lighting.pWind->getTime();
        }
        CORE_ASSERT(material.pShader != nullptr);
        return material;
    }
}
