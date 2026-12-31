#include "engine/Grass.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>

#include <raylib.h>
#include <rlgl.h>

#include "LowSun.h"
#include "Gathering.h"
#include "RaylibResources.h"
#include "SurfaceValues.h"
#include "core/Assert.h"
#include "engine/FlatGrass.h"
#include "engine/FrameCosts.h"
#include "engine/Frustum.h"
#include "engine/Lighting.h"
#include "engine/Parallel.h"
#include "engine/Wind.h"

namespace engine
{
    namespace
    {
        constexpr int TUFT_SIZE = 64; // Pixels each way of the picture of tips
        constexpr int TUFT_TIPS = 6; // Across it, the same number as in grass.vert.hlsl
        constexpr int BLADE_SIZE = 4 * (int)sizeof(float); // Of each blade's facts on the graphics card
        constexpr unsigned int BLADE_INPUT = 9; // Where the shader reads them, one input for each of a copy's blades
        constexpr int IN_COPY = 4; // Blades drawn by each copy, as the graphics card wastes most of its work on copies smaller
        constexpr unsigned int CORNER_INPUT = 1;
        constexpr float MOST_IN_TUFT = 40.0f; // Blades one stands for, past which they thin out over the floor
        constexpr float WIDEST = 4.0f; // Times as wide as blades are, as wider ones look like scraps of paper
        constexpr float SPLIT_WITHIN = Grass::PATCH * 2.0f; // Patches nearer are drawn a square at a time, as they need more
        constexpr float USUAL_HEIGHT = 0.1f; // The same as in grass.vert.hlsl
        constexpr float THINS_FROM = 0.3f; // Of the way out to where they end, as in grass.vert.hlsl
        // How bright a field looks beside flat ground of its colour, with blades shading each other and gaps between them
        constexpr float SHADE_ALONG = 1.0f;
        constexpr float SHADE_DOWN = 0.7f;
        constexpr float LOOKS_DOWN = 0.72f; // How steeply it's looked down on for that, as in grass.vert.hlsl
        // Of the way out to where blades curve, within which squares are drawn with the most corners. Then it's fewer, then a triangle.
        constexpr float MOST_CORNERS_WITHIN = 0.35f;
        constexpr float SEEN_AT_ONCE = 0.42f; // Of the grass all round, about how much is drawn at once

        constexpr float UPRIGHT_CUTOUT = 0.4f;
        constexpr float MOST_UPRIGHT = 500.0f; // Tufts on a square metre

        // From 0 to just under 1, the same every time for the same number
        float pick(unsigned int number)
        {
            unsigned int state = number * 747796405u + 2891336453u;
            state = ((state >> ((state >> 28u) + 4u)) ^ state) * 277803737u;
            state = (state >> 22u) ^ state;
            return (float)(state >> 8u) / 16777216.0f;
        }

        // A row of tips leaning a little, each narrowing from its foot. The tips fill the lower half, as a tuft's
        // triangle is twice as tall as its blades, and the top row is solid for blades and the floor to use.
        Image makeTufts()
        {
            Image image(TUFT_SIZE, TUFT_SIZE, { 255, 255, 255, 0 });
            std::span<Color> pixels = image.getPixels();
            constexpr float SPACING = (float)TUFT_SIZE / (float)TUFT_TIPS;
            for (int tip = 0; tip < TUFT_TIPS; tip++)
            {
                const unsigned int number = (unsigned int)tip * 3u;
                const float middle = ((float)tip + 0.5f) * SPACING + (pick(number) - 0.5f) * 0.3f * SPACING;
                const float tall = (0.6f + 0.4f * pick(number + 1u)) * (float)TUFT_SIZE * 0.48f;
                const float lean = (pick(number + 2u) - 0.5f) * 0.6f * SPACING;
                for (int row = 0; row < (int)tall; row++)
                {
                    const float up = (float)row / tall;
                    const float center = middle + lean * up;
                    const float half = 0.45f * SPACING * (1.0f - up);
                    for (int column = 0; column < TUFT_SIZE; column++)
                    {
                        float apart = std::fmod((float)column + 0.5f - center + 1.5f * (float)TUFT_SIZE, (float)TUFT_SIZE) - 0.5f * (float)TUFT_SIZE;
                        apart = std::abs(apart);
                        if (apart < half)
                        {
                            pixels[(std::size_t)row * TUFT_SIZE + (std::size_t)column].a = 255;
                        }
                    }
                }
            }
            for (int column = 0; column < TUFT_SIZE; column++)
            {
                pixels[(std::size_t)column].a = 255;
            }
            CORE_ASSERT(pixels.size() == (std::size_t)(TUFT_SIZE * TUFT_SIZE));
            return image;
        }

        // Where a blade grows in a square, spread so the first of them cover it evenly, its number plus which way it
        // faces, and a chance. For a whole patch, each is there for every square, with the square added to where.
        std::vector<float> makeBlades(int count, bool isWhole)
        {
            std::vector<float> blades;
            blades.reserve((std::size_t)count * (isWhole ? 64 : 4));
            for (int blade = 0; blade < count; blade++)
            {
                const unsigned int number = (unsigned int)blade;
                const float spacing = 0.5f / std::sqrt((float)blade + 1.0f);
                const float x = (float)(number * 3242174889u) / 4294967296.0f + (pick(number * 4u) - 0.5f) * spacing;
                const float z = (float)(number * 2447445414u) / 4294967296.0f + (pick(number * 4u + 1u) - 0.5f) * spacing;
                const float turned = (float)blade + std::min(pick(number * 4u + 2u), 0.99f);
                for (int square = 0; square < (isWhole ? Grass::SQUARES * Grass::SQUARES : 1); square++)
                {
                    const float column = (float)(square % Grass::SQUARES);
                    const float row = (float)std::div(square, Grass::SQUARES).quot;
                    blades.insert(blades.end(), { x - std::floor(x) + column, z - std::floor(z) + row, turned, pick(number * 4u + 3u) });
                }
            }
            CORE_ASSERT(blades.size() % 4 == 0);
            return blades;
        }

        constexpr int GROUND_SIZE = 512; // Pixels each way of the picture on the floor, a metre across
        // Two crossed, the second with a quarter added to which of the copy's blades it's for
        const std::vector<Vector3> CARD_CORNERS = { { -1.0f, 0.0f, 0.0f }, { 1.0f, 0.0f, 0.0f }, { -1.0f, 1.0f, 0.0f }, { 1.0f, 1.0f, 0.0f },
                                                    { -1.0f, 0.0f, 0.25f }, { 1.0f, 0.0f, 0.25f }, { -1.0f, 1.0f, 0.25f }, { 1.0f, 1.0f, 0.25f } };
        const std::vector<unsigned short> CARD_INDICES = { 0, 1, 3, 0, 3, 2, 4, 5, 7, 4, 7, 6 };
        constexpr int CARD_SIZE = 128; // Pixels each way of the picture on cards
        constexpr int IN_CARD = 16; // Blades in it, the same as in grass.vert.hlsl
        // Times the reach of every blade over which cards grow in as blades go, the same as in grass.vert.hlsl
        constexpr float CARDS_FROM = 4.0f;
        constexpr float CARDS_TO = 6.0f;
        constexpr float CARD_CUTOUT = 0.15f;

        // Blades of grass side by side, each curving its own way, as wide as the blades a card stands for. Their colour
        // comes from the card's corners, so the picture is only how much lighter or darker each is.
        Image makeCards()
        {
            Image image(CARD_SIZE, CARD_SIZE, { 220, 220, 220, 0 });
            std::span<Color> pixels = image.getPixels();
            constexpr float SIZE = (float)CARD_SIZE;
            const float footHalf = 0.5f * SIZE / (0.6f * (float)IN_CARD);
            for (unsigned int blade = 0; blade < (unsigned int)IN_CARD; blade++)
            {
                const float foot = (0.04f + 0.92f * pick(blade * 4u + 100u)) * SIZE;
                const float tall = (0.45f + 0.55f * pick(blade * 4u + 101u)) * SIZE;
                const float lean = (pick(blade * 4u + 102u) - 0.5f) * 0.5f * SIZE;
                const unsigned char shade = (unsigned char)(255.0f * (0.75f + 0.25f * pick(blade * 4u + 103u)));
                for (int up = 0; up < (int)tall; up++)
                {
                    const float along = (float)up / tall;
                    const float center = foot + lean * along * along;
                    const float half = footHalf * (1.0f - along);
                    for (int column = 0; column < CARD_SIZE; column++)
                    {
                        const float apart = std::fmod((float)column + 0.5f - center + 1.5f * SIZE, SIZE) - 0.5f * SIZE;
                        if (std::abs(apart) < half)
                        {
                            pixels[(std::size_t)(CARD_SIZE - 1 - up) * CARD_SIZE + (std::size_t)column] = { shade, shade, shade, 255 };
                        }
                    }
                }
            }
            CORE_ASSERT(pixels.size() == (std::size_t)(CARD_SIZE * CARD_SIZE));
            return image;
        }

        // Of the parts of a picture that are there
        float getAverageLight(const Image& image)
        {
            float total = 0.0f;
            int count = 0;
            for (const Color pixel : image.getPixels())
            {
                total += pixel.a > 0 ? (float)pixel.g / 255.0f : 0.0f;
                count += pixel.a > 0 ? 1 : 0;
            }
            CORE_ASSERT(total >= 0.0f);
            return count > 0 ? total / (float)count : 1.0f;
        }

        // Blades lying every way over each other, the lower ones darker, for where standing ones thin out
        Image makeGround()
        {
            constexpr float SIZE = (float)GROUND_SIZE;
            constexpr unsigned int LYING = 7000;
            Image image(GROUND_SIZE, GROUND_SIZE, { 96, 100, 92, 255 });
            std::span<Color> pixels = image.getPixels();
            for (unsigned int blade = 0; blade < LYING; blade++)
            {
                const Vector2 foot = { pick(blade * 5u) * SIZE, pick(blade * 5u + 1u) * SIZE };
                const float turn = pick(blade * 5u + 2u) * 6.2831853f;
                const Vector2 along = { std::cos(turn), std::sin(turn) };
                const float length = 12.0f + 26.0f * pick(blade * 5u + 3u);
                const float above = (float)blade / (float)LYING;
                const float light = 0.42f + 0.34f * above + 0.22f * pick(blade * 5u + 4u);
                for (int step = 0; step < (int)(length * 1.5f); step++)
                {
                    const float part = (float)step / (length * 1.5f);
                    const float half = 1.6f * (1.0f - part);
                    const float shade = std::min(light * (0.8f + 0.3f * part), 1.0f) * 255.0f;
                    for (int side = 0; side <= (int)(half * 2.0f / 0.7f); side++)
                    {
                        const float across = (float)side * 0.7f - half;
                        const Vector2 at = foot + along * (length * part) + Vector2{ -along.y, along.x } * across;
                        const int column = ((int)std::floor(at.x) % GROUND_SIZE + GROUND_SIZE) % GROUND_SIZE;
                        const int row = ((int)std::floor(at.y) % GROUND_SIZE + GROUND_SIZE) % GROUND_SIZE;
                        pixels[(std::size_t)row * GROUND_SIZE + (std::size_t)column] = { (unsigned char)shade, (unsigned char)shade, (unsigned char)(shade * 0.92f), 255 };
                    }
                }
            }
            CORE_ASSERT(pixels.size() == (std::size_t)(GROUND_SIZE * GROUND_SIZE));
            return image;
        }

        // Broad patches of drier grass, from 0 to 1
        float getDryness(Vector3 at, float dryness)
        {
            const float waves = std::sin(at.x * 0.13f + at.z * 0.07f + 1.3f) * std::sin(at.z * 0.15f - at.x * 0.06f + 0.4f) + 0.5f * std::sin(at.x * 0.31f + at.z * 0.23f);
            CORE_ASSERT(dryness >= 0.0f && dryness <= 1.0f);
            return std::clamp(waves * 0.8f + dryness * 2.0f - 0.6f, 0.0f, 1.0f);
        }

        // Of a square's four corners, split into the two triangles that it's drawn as
        float findFloor(const std::array<float, 4>& corners, Vector2 within)
        {
            const bool isFirst = within.x + within.y <= 1.0f;
            const float x = isFirst ? within.x : 1.0f - within.x;
            const float z = isFirst ? within.y : 1.0f - within.y;
            const float from = isFirst ? corners[0] : corners[3];
            CORE_ASSERT(x >= 0.0f && z >= 0.0f);
            return from + x * ((isFirst ? corners[1] : corners[2]) - from) + z * ((isFirst ? corners[2] : corners[1]) - from);
        }

        constexpr int AIRS_ACROSS = 3; // Of the places in a patch the wind is worked out for

        Vector2 getAirPlace(Vector2 corner, int number)
        {
            static_assert(AIRS_ACROSS * AIRS_ACROSS == Grass::AIRS);
            CORE_ASSERT(number >= 0 && number < Grass::AIRS);
            constexpr float APART = Grass::PATCH / (float)(AIRS_ACROSS - 1);
            return corner + Vector2{ (float)(number % AIRS_ACROSS), (float)std::div(number, AIRS_ACROSS).quot } * APART;
        }

        // Which of a patch's corners is a square's first
        int getFirstCorner(int square)
        {
            CORE_ASSERT(square >= 0 && square < Grass::SQUARES * Grass::SQUARES);
            return std::div(square, Grass::SQUARES).quot * (Grass::SQUARES + 1) + square % Grass::SQUARES;
        }

        Vector4 toValues(Color color, float last)
        {
            return { (float)color.r / 255.0f, (float)color.g / 255.0f, (float)color.b / 255.0f, last };
        }

        void sendValue(const Shader& ours, const char* pName, Vector4 value)
        {
            SetShaderValue(toRaylib(&ours), findUniformInUse(ours, pName), &value, SHADER_UNIFORM_VEC4);
        }
    }

    void Grass::connectBlades(const Shape& shape, unsigned int buffer)
    {
        CORE_ASSERT(shape.array != 0 && buffer != 0);
        rlEnableVertexArray(shape.array);
        rlEnableVertexBuffer(buffer);
        for (int blade = 0; blade < IN_COPY; blade++)
        {
            const unsigned int input = BLADE_INPUT + (unsigned int)blade;
            rlEnableVertexAttribute(input);
            rlSetVertexAttribute(input, 4, RL_FLOAT, false, BLADE_SIZE * IN_COPY, BLADE_SIZE * blade);
            rlSetVertexAttributeDivisor(input, 1);
        }
        rlDisableVertexBuffer();
        rlDisableVertexArray();
    }

    Grass::Shape Grass::makeShape(const std::vector<Vector3>& corners, const std::vector<unsigned short>& indices, unsigned int blades, int copies)
    {
        CORE_ASSERT(!corners.empty() && indices.size() % 3 == 0);
        CORE_ASSERT(copies >= 1);
        // Each copy's corners say which of its blades they're for
        std::vector<Vector3> all;
        std::vector<unsigned short> joined;
        for (int copy = 0; copy < copies; copy++)
        {
            for (const Vector3 corner : corners)
            {
                all.push_back({ corner.x, corner.y, (float)copy + corner.z });
            }
            for (const unsigned short index : indices)
            {
                joined.push_back((unsigned short)(index + copy * (int)corners.size()));
            }
        }
        Shape shape;
        shape.array = rlLoadVertexArray();
        rlEnableVertexArray(shape.array);
        shape.corners = rlLoadVertexBuffer(all.data(), (int)(all.size() * sizeof(Vector3)), false);
        rlEnableVertexAttribute(CORNER_INPUT);
        rlSetVertexAttribute(CORNER_INPUT, 3, RL_FLOAT, false, 0, 0);
        shape.indices = rlLoadVertexBufferElement(joined.data(), (int)(joined.size() * sizeof(unsigned short)), false);
        shape.count = (int)joined.size();
        rlDisableVertexBuffer();
        rlDisableVertexArray();
        connectBlades(shape, blades);
        CORE_ASSERT(shape.array != 0 && shape.corners != 0);
        return shape;
    }

    void Grass::unloadShape(Shape& shape)
    {
        CORE_ASSERT(shape.count >= 0);
        if (shape.array != 0)
        {
            rlUnloadVertexArray(shape.array);
            rlUnloadVertexBuffer(shape.corners);
            rlUnloadVertexBuffer(shape.indices);
        }
        shape = Shape();
        CORE_ASSERT(shape.array == 0);
    }

    bool Grass::load(Lighting& lighting)
    {
        CORE_ASSERT(mBlades == 0);
        mpLighting = &lighting;
        lighting.allowGrass();
        const std::vector<float> blades = makeBlades((int)MOST_DENSITY, false);
        mBlades = rlLoadVertexBuffer(blades.data(), (int)(blades.size() * sizeof(float)), false);
        // The stem rises, then curves over to its tip
        mCurved = makeShape({ { -1.0f, 0.0f, 0.0f }, { 1.0f, 0.0f, 0.0f }, { -1.0f, 0.4f, 0.0f }, { 1.0f, 0.4f, 0.0f }, { -1.0f, 0.75f, 0.0f }, { 1.0f, 0.75f, 0.0f }, { 0.0f, 1.0f, 0.0f } },
                            { 0, 1, 3, 0, 3, 2, 2, 3, 5, 2, 5, 4, 4, 5, 6 }, mBlades, IN_COPY);
        mBent = makeShape({ { -1.0f, 0.0f, 0.0f }, { 1.0f, 0.0f, 0.0f }, { -1.0f, 0.55f, 0.0f }, { 1.0f, 0.55f, 0.0f }, { 0.0f, 1.0f, 0.0f } }, { 0, 1, 3, 0, 3, 2, 2, 3, 4 }, mBlades, IN_COPY);
        mStraight = makeShape({ { -1.0f, 0.0f, 0.0f }, { 1.0f, 0.0f, 0.0f }, { 0.0f, 1.0f, 0.0f } }, { 0, 1, 2 }, mBlades, IN_COPY);
        std::vector<Vector3> corners;
        std::vector<unsigned short> indices;
        corners.reserve(CORNERS);
        for (int corner = 0; corner < CORNERS; corner++)
        {
            corners.push_back({ (float)(corner % (SQUARES + 1)), (float)std::div(corner, SQUARES + 1).quot, 0.0f });
        }
        for (int square = 0; square < SQUARES * SQUARES; square++)
        {
            const unsigned short first = (unsigned short)getFirstCorner(square);
            const unsigned short across = (unsigned short)(SQUARES + 1);
            indices.insert(indices.end(), { first, (unsigned short)(first + across), (unsigned short)(first + 1),
                                            (unsigned short)(first + 1), (unsigned short)(first + across), (unsigned short)(first + across + 1) });
        }
        mFloor = makeShape(corners, indices, mBlades, 1);
        mTufts = Texture(makeTufts());
        mTufts.setSmoothing(Smoothing::SMOOTH);
        mTufts.setRepeating(true);
        const Image ground = makeGround();
        mGroundLight = getAverageLight(ground);
        mGround = Texture(ground);
        mGround.setSmoothing(Smoothing::MIPMAPS);
        mGround.setRepeating(true);
        const Image cards = makeCards();
        mCardLight = getAverageLight(cards);
        mCards = Texture(cards);
        mCards.setSmoothing(Smoothing::MIPMAPS);
        mCards.setRepeating(true);
        mUpright = makeShape({ { -1.0f, 0.0f, 0.0f }, { 1.0f, 0.0f, 0.0f }, { -1.0f, 1.0f, 0.0f }, { 1.0f, 1.0f, 0.0f } }, { 0, 1, 3, 0, 3, 2 }, mBlades, IN_COPY);
        mCard = makeShape(CARD_CORNERS, CARD_INDICES, mBlades, IN_COPY);
        return mBlades != 0 && mFloor.array != 0 && mTufts.isLoaded() && mGround.isLoaded() && mCards.isLoaded();
    }

    void Grass::growWhole(int count) const
    {
        CORE_ASSERT(count >= 0);
        if (count <= mWholeCount)
        {
            return;
        }
        const int room = std::min(std::max({ count, mWholeCount * 2, 256 }), (int)MOST_DENSITY);
        const std::vector<float> repeated = makeBlades(room, true);
        if (mWholeBlades != 0)
        {
            rlUnloadVertexBuffer(mWholeBlades);
        }
        mWholeBlades = rlLoadVertexBuffer(repeated.data(), (int)(repeated.size() * sizeof(float)), false);
        mWholeCount = room;
        if (mWholeCard.array == 0)
        {
            mWholeCard = makeShape(CARD_CORNERS, CARD_INDICES, mWholeBlades, IN_COPY);
        }
        connectBlades(mWholeCard, mWholeBlades);
        if (mWhole.array == 0)
        {
            mWhole = makeShape({ { -1.0f, 0.0f, 0.0f }, { 1.0f, 0.0f, 0.0f }, { 0.0f, 1.0f, 0.0f } }, { 0, 1, 2 }, mWholeBlades, IN_COPY);
        }
        connectBlades(mWhole, mWholeBlades);
    }

    void Grass::unload()
    {
        unloadShape(mCurved);
        unloadShape(mBent);
        unloadShape(mStraight);
        unloadShape(mWhole);
        unloadShape(mCard);
        unloadShape(mWholeCard);
        unloadShape(mUpright);
        unloadShape(mFloor);
        for (unsigned int* pBuffer : { &mBlades, &mWholeBlades })
        {
            if (*pBuffer != 0)
            {
                rlUnloadVertexBuffer(*pBuffer);
            }
            *pBuffer = 0;
        }
        mWholeCount = 0;
        mTufts = Texture();
        mGround = Texture();
        mCards = Texture();
        mPatches.clear();
        mCorners.clear();
        mWet.clear();
        mSquares.clear();
        mPlanted = {};
        mpLighting = nullptr;
        CORE_ASSERT(!mTufts.isLoaded());
    }

    void Grass::plant(Vector2 lowest, Vector2 highest, const std::function<float(float, float)>& groundAt,
                      const std::function<float(float, float)>& lengthAt, const std::function<Color(float, float)>& shadeAt, const std::function<float(float, float)>& bareAt)
    {
        if (!CORE_ASSERT(highest.x > lowest.x && highest.y > lowest.y) || !CORE_ASSERT(groundAt && lengthAt))
        {
            return;
        }
        mPatches.clear();
        mWet.clear();
        mLowest = lowest;
        mPlanted = { (int)std::ceil((highest.x - lowest.x) / PATCH), (int)std::ceil((highest.y - lowest.y) / PATCH) };
        // At every square's corners, as patches side by side share theirs
        mCorners.assign((std::size_t)(mPlanted.column * SQUARES + 1) * (std::size_t)(mPlanted.row * SQUARES + 1), {});
        mSquares.assign((std::size_t)(mPlanted.column * SQUARES) * (std::size_t)(mPlanted.row * SQUARES), {});
        plantAgain(lowest, highest, groundAt, lengthAt, shadeAt, bareAt);
        CORE_ASSERT(mPatches.size() <= (std::size_t)(mPlanted.column * mPlanted.row));
    }

    void Grass::plantAgain(Vector2 lowest, Vector2 highest, const std::function<float(float, float)>& groundAt,
                           const std::function<float(float, float)>& lengthAt, const std::function<Color(float, float)>& shadeAt, const std::function<float(float, float)>& bareAt)
    {
        constexpr float STEP = PATCH / (float)SQUARES;
        const int width = mPlanted.column * SQUARES + 1;
        const int length = mPlanted.row * SQUARES + 1;
        if (!CORE_ASSERT(mCorners.size() == (std::size_t)width * (std::size_t)length) || !CORE_ASSERT(groundAt && lengthAt))
        {
            return;
        }
        const Places places = findPlaces(lowest, highest);
        const Place first = { places.first.column * SQUARES, places.first.row * SQUARES };
        const Place last = { (places.last.column + 1) * SQUARES, (places.last.row + 1) * SQUARES };
        parallelFor(std::max(last.row - first.row + 1, 0), [this, &groundAt, &lengthAt, &first, &last, width](int from, int end)
        {
            for (int row = first.row + from; row < first.row + end; row++)
            {
                for (int column = first.column; column <= last.column; column++)
                {
                    const Vector2 at = mLowest + Vector2{ (float)column, (float)row } * STEP;
                    Vector4& corner = mCorners[(std::size_t)row * (std::size_t)width + (std::size_t)column];
                    corner.x = groundAt(at.x, at.y);
                    corner.y = std::max(lengthAt(at.x, at.y), 0.0f);
                }
            }
        }, 16);
        leanCorners({ first, last }, width, length);
        bareSquares({ first, last }, bareAt);
        const auto isAgain = [this, &places](const Patch& patch)
        {
            const Place place = findPlaces(patch.corner + Vector2{ PATCH, PATCH } * 0.5f, patch.corner + Vector2{ PATCH, PATCH } * 0.5f).first;
            return place.column >= places.first.column && place.column <= places.last.column && place.row >= places.first.row && place.row <= places.last.row;
        };
        std::erase_if(mPatches, isAgain);
        const std::size_t kept = mPatches.size();
        for (int row = places.first.row; row <= places.last.row; row++)
        {
            for (int column = places.first.column; column <= places.last.column; column++)
            {
                addPatch(mLowest, { column, row }, mCorners, width);
            }
        }
        shadePatches(kept, shadeAt);
    }

    void Grass::soak(Vector2 lowest, Vector2 highest, const std::function<float(float, float)>& wetAt)
    {
        constexpr float STEP = PATCH / (float)SQUARES;
        const int width = mPlanted.column * SQUARES + 1;
        const int length = mPlanted.row * SQUARES + 1;
        if (mCorners.empty() || !CORE_ASSERT(wetAt != nullptr) || !CORE_ASSERT(mCorners.size() == (std::size_t)width * (std::size_t)length))
        {
            return;
        }
        mWet.resize(mCorners.size(), 0.0f);
        const auto find = [](float away, int count) { return (int)std::ceil(std::clamp(away / STEP, 0.0f, (float)count)); };
        const Place first = { find(lowest.x - mLowest.x, width), find(lowest.y - mLowest.y, length) };
        const Place end = { find(highest.x - mLowest.x, width), find(highest.y - mLowest.y, length) };
        for (int row = first.row; row < end.row; row++)
        {
            for (int column = first.column; column < end.column; column++)
            {
                const Vector2 at = mLowest + Vector2{ (float)column, (float)row } * STEP;
                mWet[(std::size_t)row * (std::size_t)width + (std::size_t)column] = std::clamp(wetAt(at.x, at.y), 0.0f, 1.0f);
            }
        }
    }

    std::array<Vector4, (Grass::CORNERS + 3) / 4> Grass::findWet(const Patch& patch) const
    {
        std::array<Vector4, (CORNERS + 3) / 4> all{};
        if (mWet.empty())
        {
            return all;
        }
        const Vector2 at = (patch.corner - mLowest) / (PATCH / (float)SQUARES);
        const int width = mPlanted.column * SQUARES + 1;
        const int column = (int)std::lround(at.x);
        const int row = (int)std::lround(at.y);
        CORE_ASSERT(column >= 0 && row >= 0 && column + SQUARES < width);
        CORE_ASSERT((std::size_t)(row + SQUARES + 1) * (std::size_t)width <= mWet.size());
        for (int i = 0; i < CORNERS; i++)
        {
            const std::div_t in = std::div(i, SQUARES + 1);
            Vector4& four = all[(std::size_t)i / 4];
            float& one = i % 4 == 0 ? four.x : i % 4 == 1 ? four.y : i % 4 == 2 ? four.z : four.w;
            one = mWet[(std::size_t)(row + in.quot) * (std::size_t)width + (std::size_t)(column + in.rem)];
        }
        return all;
    }

    // The patches between two corners, of those there are
    Grass::Places Grass::findPlaces(Vector2 lowest, Vector2 highest) const
    {
        const auto find = [](float away, int count) { return std::clamp((int)std::floor(away / PATCH), 0, std::max(count - 1, 0)); };
        CORE_ASSERT(highest.x >= lowest.x && highest.y >= lowest.y);
        CORE_ASSERT(mPlanted.column >= 0 && mPlanted.row >= 0);
        return { { find(lowest.x - mLowest.x, mPlanted.column), find(lowest.y - mLowest.y, mPlanted.row) }, { find(highest.x - mLowest.x, mPlanted.column), find(highest.y - mLowest.y, mPlanted.row) } };
    }

    // Squares touching those corners, which are one further out as well
    void Grass::bareSquares(const Places& corners, const std::function<float(float, float)>& bareAt)
    {
        constexpr float STEP = PATCH / (float)SQUARES;
        constexpr float UNDER = 0.05f; // Metres, as the ground bends between the middles of cells
        constexpr float STEEPER = 0.15f; // More of it for how steep the square is
        const int across = mPlanted.column * SQUARES;
        const Place low = { std::max(corners.first.column - 1, 0), std::max(corners.first.row - 1, 0) };
        const Place high = { std::min(corners.last.column, across - 1), std::min(corners.last.row, mPlanted.row * SQUARES - 1) };
        CORE_ASSERT(mSquares.size() == (std::size_t)across * (std::size_t)(mPlanted.row * SQUARES));
        parallelFor(std::max(high.row - low.row + 1, 0), [this, &bareAt, low, high, across](int from, int end)
        {
            for (int row = low.row + from; row < low.row + end; row++)
            {
                for (int column = low.column; column <= high.column; column++)
                {
                    Square& square = mSquares[(std::size_t)row * (std::size_t)across + (std::size_t)column];
                    square = {};
                    const std::size_t corner = (std::size_t)row * (std::size_t)(across + 1) + (std::size_t)column;
                    const std::size_t below = corner + (std::size_t)across + 1;
                    const std::array<float, 4> floors = { mCorners[corner].x, mCorners[corner + 1].x, mCorners[below].x, mCorners[below + 1].x };
                    const auto [lowest, highest] = std::minmax_element(floors.begin(), floors.end());
                    const float under = UNDER + STEEPER * (*highest - *lowest);
                    for (int cell = 0; cell < CELLS * CELLS && bareAt; cell++)
                    {
                        const std::div_t to = std::div(cell, CELLS);
                        const Vector2 within = Vector2{ (float)to.rem + 0.5f, (float)to.quot + 0.5f } / (float)CELLS;
                        const Vector2 at = mLowest + (Vector2{ (float)column, (float)row } + within) * STEP;
                        const float height = bareAt(at.x, at.y);
                        if (std::isfinite(height))
                        {
                            const float floor = findFloor(floors, within);
                            square.bare = (std::uint16_t)(square.bare | (1u << (unsigned int)cell));
                            square.sink = std::max(square.sink, floor - height + under);
                        }
                    }
                }
            }
        }, 16);
        CORE_ASSERT(mCorners.size() == (std::size_t)(across + 1) * (std::size_t)(mPlanted.row * SQUARES + 1));
    }

    void Grass::noteBare(Patch& patch, Place place) const
    {
        const int across = mPlanted.column * SQUARES;
        const int down = mPlanted.row * SQUARES;
        const auto set = [](std::span<Vector4> all, int which, float value)
        {
            Vector4& four = all[(std::size_t)which / 4];
            float& one = which % 4 == 0 ? four.x : which % 4 == 1 ? four.y : which % 4 == 2 ? four.z : four.w;
            one = value;
        };
        CORE_ASSERT(mSquares.size() == (std::size_t)across * (std::size_t)down);
        for (int row = 0; row < SQUARES * CELLS; row++)
        {
            const std::div_t in = std::div(row, CELLS);
            unsigned int bits = 0;
            for (int square = 0; square < SQUARES; square++)
            {
                const unsigned int cells = mSquares[(std::size_t)(place.row * SQUARES + in.quot) * (std::size_t)across + (std::size_t)(place.column * SQUARES + square)].bare;
                bits |= (cells >> (unsigned int)(in.rem * CELLS) & 15u) << (unsigned int)(square * CELLS);
            }
            set(patch.bare, row, (float)bits);
        }
        for (int corner = 0; corner < CORNERS; corner++)
        {
            const std::div_t in = std::div(corner, SQUARES + 1);
            float sink = 0.0f;
            for (int side = 0; side < 4; side++) // Of the squares that meet there
            {
                const Place at = { place.column * SQUARES + in.rem - side % 2, place.row * SQUARES + in.quot - side / 2 };
                const bool isThere = at.column >= 0 && at.row >= 0 && at.column < across && at.row < down;
                sink = isThere ? std::max(sink, mSquares[(std::size_t)at.row * (std::size_t)across + (std::size_t)at.column].sink) : sink;
            }
            set(patch.sinks, corner, sink);
        }
        CORE_ASSERT(place.column >= 0 && place.row >= 0);
    }

    bool Grass::isBare(Vector2 place) const
    {
        const Vector2 at = (place - mLowest) * ((float)(SQUARES * CELLS) / PATCH);
        const int across = mPlanted.column * SQUARES * CELLS;
        CORE_ASSERT(std::isfinite(at.x) && std::isfinite(at.y));
        if (at.x < 0.0f || at.y < 0.0f || at.x >= (float)across || at.y >= (float)(mPlanted.row * SQUARES * CELLS))
        {
            return false;
        }
        const std::div_t column = std::div((int)at.x, CELLS);
        const std::div_t row = std::div((int)at.y, CELLS);
        const unsigned int cells = mSquares[(std::size_t)row.quot * (std::size_t)(mPlanted.column * SQUARES) + (std::size_t)column.quot].bare;
        return (cells >> (unsigned int)(row.rem * CELLS + column.rem) & 1u) != 0;
    }

    // Works out how steep it is, up to one square further, as that depends on what's beside each corner
    void Grass::leanCorners(const Places& corners, int width, int length)
    {
        constexpr float STEP = PATCH / (float)SQUARES;
        const auto heightAt = [this, width](int x, int z) { return mCorners[(std::size_t)z * (std::size_t)width + (std::size_t)x].x; };
        for (int row = std::max(corners.first.row - 1, 0); row <= std::min(corners.last.row + 1, length - 1); row++)
        {
            for (int column = std::max(corners.first.column - 1, 0); column <= std::min(corners.last.column + 1, width - 1); column++)
            {
                const Place low = { std::max(column - 1, 0), std::max(row - 1, 0) };
                const Place high = { std::min(column + 1, width - 1), std::min(row + 1, length - 1) };
                Vector4& corner = mCorners[(std::size_t)row * (std::size_t)width + (std::size_t)column];
                corner.z = (heightAt(high.column, row) - heightAt(low.column, row)) / ((float)(high.column - low.column) * STEP);
                corner.w = (heightAt(column, high.row) - heightAt(column, low.row)) / ((float)(high.row - low.row) * STEP);
            }
        }
        CORE_ASSERT(width > 1 && length > 1);
        CORE_ASSERT(corners.last.column < width && corners.last.row < length);
    }

    void Grass::shadePatches(std::size_t first, const std::function<Color(float, float)>& shadeAt)
    {
        CORE_ASSERT(first <= mPatches.size());
        parallelFor((int)(mPatches.size() - first), [this, first, &shadeAt](int from, int end)
        {
            for (std::size_t i = first + (std::size_t)from; i < first + (std::size_t)end; i++)
            {
                for (int air = 0; air < AIRS; air++)
                {
                    const Vector2 at = getAirPlace(mPatches[i].corner, air);
                    const Color shade = shadeAt ? shadeAt(at.x, at.y) : WHITE;
                    mPatches[i].shades[(std::size_t)air] = ColorNormalize(shade);
                }
            }
        }, 64);
    }

    void Grass::addPatch(Vector2 lowest, Place place, std::span<const Vector4> ground, int width)
    {
        CORE_ASSERT(place.column >= 0 && place.row >= 0);
        Patch patch;
        patch.corner = lowest + Vector2{ (float)place.column, (float)place.row } * PATCH;
        patch.low = INFINITY;
        patch.high = -INFINITY;
        for (int corner = 0; corner < CORNERS; corner++)
        {
            const int column = place.column * SQUARES + corner % (SQUARES + 1);
            const int row = place.row * SQUARES + std::div(corner, SQUARES + 1).quot;
            const Vector4& here = ground[(std::size_t)row * (std::size_t)width + (std::size_t)column];
            patch.ground[(std::size_t)corner] = here;
            patch.low = std::min(patch.low, here.x);
            patch.high = std::max(patch.high, here.x);
            patch.longest = std::max(patch.longest, here.y);
            patch.shortest = std::min(patch.shortest, here.y);
        }
        if (patch.longest <= 0.0f)
        {
            return;
        }
        const unsigned int number = (unsigned int)(place.row * 4096 + place.column);
        noteBare(patch, place);
        patch.shift = Vector2{ 1.0f + pick(number * 7u + 1u), pick(number * 7u + 2u) };
        mPatches.push_back(patch);
        CORE_ASSERT(patch.high >= patch.low);
    }

    Grass::Ball Grass::getBall(const Patch& patch, int square) const
    {
        // Room for the tallest blades, leaning as far as they can, and tufts twice as tall
        const float tallest = 2.8f * std::max(settings.height, 0.0f) * patch.longest;
        const float rise = patch.high - patch.low + tallest;
        const float size = square < 0 ? PATCH : PATCH / (float)SQUARES;
        const Vector2 corner = square < 0 ? patch.corner : patch.corner + Vector2{ (float)(square % SQUARES), (float)std::div(square, SQUARES).quot } * size;
        Ball ball;
        ball.center = { corner.x + size * 0.5f, (patch.low + patch.high + tallest) * 0.5f, corner.y + size * 0.5f };
        ball.radius = std::sqrt(0.5f * size * size + 0.25f * rise * rise) + tallest;
        CORE_ASSERT(ball.radius > 0.0f);
        return ball;
    }

    float Grass::getNearest(const Patch& patch, int square, Vector3 eye)
    {
        const float size = square < 0 ? PATCH : PATCH / (float)SQUARES;
        Vector2 corner = patch.corner;
        float low = patch.low;
        float high = patch.high;
        if (square >= 0)
        {
            corner += Vector2{ (float)(square % SQUARES), (float)std::div(square, SQUARES).quot } * size;
            const std::size_t first = (std::size_t)getFirstCorner(square);
            const std::array<float, 4> heights = { patch.ground[first].x, patch.ground[first + 1].x, patch.ground[first + SQUARES + 1].x, patch.ground[first + SQUARES + 2].x };
            low = *std::min_element(heights.begin(), heights.end());
            high = *std::max_element(heights.begin(), heights.end());
        }
        const Vector3 nearest = { std::clamp(eye.x, corner.x, corner.x + size), std::clamp(eye.y, low, high), std::clamp(eye.z, corner.y, corner.y + size) };
        CORE_ASSERT(high >= low);
        return distance(nearest, eye);
    }

    float Grass::getWidth() const
    {
        CORE_ASSERT(settings.size > 0.0f);
        return std::max(settings.width, 0.0f) * std::max(settings.size, 0.01f);
    }

    float Grass::getDensity() const
    {
        const float size = std::max(settings.size, 0.01f);
        CORE_ASSERT(std::isfinite(settings.density));
        return std::clamp(std::clamp(settings.density, 0.0f, MOST_DENSITY) / (size * size), 0.0f, MOST_DENSITY);
    }

    float Grass::getCurvedReach() const
    {
        constexpr float CURVE = 0.05f; // How far a blade's middle is from where a straight one's would be, over how tall it is
        const float pixels = mpLighting != nullptr ? mpLighting->getPixelsPerMetre() : 700.0f;
        CORE_ASSERT(pixels > 0.0f);
        return std::max(CURVE * settings.height * pixels, 0.1f);
    }

    float Grass::getFullReach() const
    {
        const float pixels = mpLighting != nullptr ? mpLighting->getPixelsPerMetre() : 700.0f;
        const float reach = getWidth() * pixels / std::max(settings.thinnest, 0.1f) * mRoom;
        CORE_ASSERT(pixels > 0.0f);
        return std::max(reach, 0.05f);
    }

    int Grass::countFor(float nearest, float shortest) const
    {
        CORE_ASSERT(nearest >= 0.0f);
        if (nearest > getReach())
        {
            return 0;
        }
        // As in grass.vert.hlsl, shorter grass needs more blades to cover the ground
        const float needs = std::clamp(USUAL_HEIGHT / std::max(settings.height * shortest, 1e-4f), 0.5f, 2.0f);
        const float full = getFullReach();
        const float along = std::clamp((nearest / std::max(getReach(), 0.01f) - THINS_FROM) / (1.0f - THINS_FROM), 0.0f, 1.0f);
        const float near = std::min(1.0f, needs * full * full / std::max(nearest * nearest, 1e-6f)) * (1.0f - along * along * (3.0f - 2.0f * along));
        const float share = std::min(1.0f, std::clamp(settings.share, 0.0f, 1.0f) * std::max(needs, 1.0f));
        const float density = getDensity();
        const int count = density > 0.0f ? std::min((int)std::ceil(density * near * share) + 1, (int)MOST_DENSITY) : 0;
        CORE_ASSERT(count >= 0);
        return count;
    }

    double Grass::countAll(Vector3 eye) const
    {
        double all = 0.0;
        for (const Patch& patch : mPatches)
        {
            const float nearest = getNearest(patch, -1, eye);
            if (nearest > SPLIT_WITHIN)
            {
                all += (double)countFor(nearest, patch.shortest) * SQUARES * SQUARES;
                continue;
            }
            for (int square = 0; square < SQUARES * SQUARES; square++)
            {
                all += (double)countFor(getNearest(patch, square, eye), patch.shortest);
            }
        }
        CORE_ASSERT(all >= 0.0);
        return all * (double)SEEN_AT_ONCE;
    }

    void Grass::makeRoom(Vector3 eye) const
    {
        constexpr int TRIES = 5; // Each comes closer, as most of what's left out is far away
        constexpr float LEAST = 0.05f;
        constexpr float MOST_THICKER = 1.75f; // Times as many for thicker grass, so asking for more blades gives more
        // Taller ones cover more pixels, so there's room for fewer
        const float each = 0.5f + 0.5f * std::max(settings.height, 0.0f) / USUAL_HEIGHT;
        const float thicker = std::clamp(settings.density / GrassSettings::USUAL_DENSITY, 1.0f, MOST_THICKER);
        const double most = (double)std::max(settings.most, 1) * (double)thicker / (double)each;
        mRoom = 1.0f;
        for (int i = 0; i < TRIES; i++)
        {
            const double all = countAll(eye);
            if (i == 0 && all <= most)
            {
                break;
            }
            mRoom = std::clamp(mRoom * (float)std::sqrt(most / std::max(all, 1.0)), LEAST, 1.0f);
        }
        CORE_ASSERT(settings.most > 0);
        CORE_ASSERT(mRoom > 0.0f && mRoom <= 1.0f);
    }

    void Grass::sendShared(const Shader& shader, Vector3 eye) const
    {
        const ::Shader raylib = toRaylib(&shader);
        const Matrix toWorld = rlGetMatrixTransform();
        const Matrix toPicture = toWorld * rlGetMatrixModelview() * rlGetMatrixProjection();
        const int slot = 0;
        const float white[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
        SetShaderValueMatrix(raylib, raylib.locs[SHADER_LOC_MATRIX_MVP], toPicture);
        SetShaderValueMatrix(raylib, raylib.locs[SHADER_LOC_MATRIX_MODEL], toWorld);
        SetShaderValue(raylib, raylib.locs[SHADER_LOC_COLOR_DIFFUSE], white, SHADER_UNIFORM_VEC4);
        SetShaderValue(raylib, raylib.locs[SHADER_LOC_MAP_DIFFUSE], &slot, SHADER_UNIFORM_INT);
        const float sway = mpLighting->pWind != nullptr ? settings.sway : 0.0f;
        sendValue(shader, "grassShape", { std::max(settings.height, 0.0f), getWidth(), settings.bend, sway });
        sendValue(shader, "grassReach", { getFullReach(), std::max(getReach(), 0.01f), getDensity(), getThickness() });
        sendValue(shader, "grassEye", { eye.x, eye.y, eye.z, mpLighting->getPixelsPerMetre() });
        sendValue(shader, "grassLook", { std::clamp(settings.share, 0.01f, 1.0f), WIDEST, settings.tufts ? std::max(settings.tipPixels, 0.5f) : 0.0f, MOST_IN_TUFT });
        sendValue(shader, "grassRoot", toValues(settings.root, settings.variety));
        sendValue(shader, "grassTip", toValues(settings.tip, mpLighting->pWind != nullptr ? mpLighting->pWind->getTime() : 0.0f));
        sendValue(shader, "grassDry", toValues(settings.dry, getCurvedReach()));
        sendValue(shader, "grassFar", { SHADE_ALONG, SHADE_DOWN, std::lerp(std::clamp(settings.footLight, 0.0f, 1.0f), 1.0f, 0.4f), (float)getFarShade().g / 255.0f * SHADE_ALONG });
        CORE_ASSERT(shader.isLoaded());
    }

    float Grass::getReach() const
    {
        const float reach = std::min(settings.reach, settings.farthest);
        CORE_ASSERT(reach >= 0.0f);
        return reach;
    }

    float Grass::getThickness() const
    {
        // However many blades there are, as with more of them less of what's shaded between them can be seen
        const float thickness = -2.0f * std::log(std::clamp(settings.footLight, 0.01f, 1.0f));
        CORE_ASSERT(thickness >= 0.0f);
        return thickness;
    }

    float Grass::getFieldShade(float down)
    {
        const float along = std::clamp(down / LOOKS_DOWN, 0.0f, 1.0f);
        CORE_ASSERT(std::isfinite(down));
        return std::lerp(SHADE_ALONG, SHADE_DOWN, along * along * (3.0f - 2.0f * along));
    }

    Vector3 Grass::getFieldColor(float grown, float dryness) const
    {
        CORE_ASSERT(grown >= 0.0f);
        CORE_ASSERT(dryness >= 0.0f && dryness <= 1.0f);
        // As in grass.vert.hlsl
        constexpr float DULLER = 0.88f;
        const Vector4 green = toValues(ColorLerp(settings.root, settings.tip, 0.6f), 1.0f);
        const Vector4 dry = toValues(settings.dry, 1.0f);
        const float light = std::exp(-0.5f * getThickness() * grown * 0.4f) * SHADE_ALONG;
        return Vector3{ std::lerp(green.x, dry.x * DULLER, dryness), std::lerp(green.y, dry.y * DULLER, dryness), std::lerp(green.z, dry.z * DULLER, dryness) } * light;
    }

    Color Grass::getFarShade() const
    {
        // As steeply as the last of the blades are looked down on
        const Vector3 eye = mpLighting != nullptr ? mpLighting->getEye() : Vector3{};
        float low = eye.y;
        float nearest = INFINITY;
        for (const Patch& patch : mPatches)
        {
            const float away = distance(Vector2{ eye.x, eye.z }, patch.corner);
            low = away < nearest ? patch.low : low;
            nearest = std::min(nearest, away);
        }
        const float up = std::max(eye.y - low, 0.0f);
        const float shade = getFieldShade(up / std::max(std::hypot(up, getReach()), 0.01f)) / SHADE_ALONG;
        CORE_ASSERT(shade > 0.0f && shade <= 1.0f);
        return ColorFromNormalized({ shade, shade, shade, 1.0f });
    }

    Color Grass::getFarColor() const
    {
        const Vector3 color = getFieldColor(1.0f, 0.0f) * ((float)getFarShade().g / 255.0f);
        CORE_ASSERT(color.x >= 0.0f);
        return ColorFromNormalized({ color.x, color.y, color.z, 1.0f });
    }

    Image Grass::makeFarPicture() const
    {
        const Vector3 usual = getFieldColor(1.0f, 0.0f);
        Image image(std::max(mPlanted.column, 1) * SQUARES, std::max(mPlanted.row, 1) * SQUARES, ColorFromNormalized({ usual.x, usual.y, usual.z, 1.0f }));
        const Vector2 size = { (float)mPlanted.column * PATCH, (float)mPlanted.row * PATCH };
        repaintFarPicture(image, mLowest, mLowest + size);
        CORE_ASSERT(!image.isEmpty());
        return image;
    }

    void Grass::repaintFarPicture(Image& picture, Vector2 lowest, Vector2 highest) const
    {
        const Vector3 usual = getFieldColor(1.0f, 0.0f);
        const Color bare = ColorFromNormalized({ usual.x, usual.y, usual.z, 1.0f });
        const int across = std::max(mPlanted.column, 1) * SQUARES;
        const int width = mPlanted.column * SQUARES + 1;
        const Places places = findPlaces(lowest, highest);
        const float dryness = std::clamp(settings.dryness, 0.0f, 1.0f);
        const std::span<Color> pixels = picture.getPixels();
        if (!CORE_ASSERT(pixels.size() == (std::size_t)across * (std::size_t)std::max(mPlanted.row, 1) * SQUARES) || mCorners.empty())
        {
            return;
        }
        const int count = places.last.column - places.first.column + 1; // Of patches in a row
        const auto isBare = [this, width](Place first)
        {
            bool isAll = true;
            for (int i = 0; i < CORNERS; i++)
            {
                const std::div_t at = std::div(i, SQUARES + 1);
                isAll = isAll && mCorners[(std::size_t)(first.row + at.quot) * (std::size_t)width + (std::size_t)(first.column + at.rem)].y <= 0.0f;
            }
            return isAll;
        };
        parallelFor(count * (places.last.row - places.first.row + 1), [this, &pixels, &places, &isBare, bare, count, across, width, dryness](int from, int end)
        {
            for (int i = from * SQUARES * SQUARES; i < end * SQUARES * SQUARES; i++)
            {
                const std::div_t patch = std::div(std::div(i, SQUARES * SQUARES).quot, count);
                const std::div_t in = std::div(i % (SQUARES * SQUARES), SQUARES);
                const Place first = { (places.first.column + patch.rem) * SQUARES, (places.first.row + patch.quot) * SQUARES };
                const Place place = { first.column + in.rem, first.row + in.quot };
                const std::size_t corner = (std::size_t)place.row * (std::size_t)width + (std::size_t)place.column;
                const float grown = 0.25f * (mCorners[corner].y + mCorners[corner + 1].y + mCorners[corner + (std::size_t)width].y + mCorners[corner + (std::size_t)width + 1].y);
                const Vector2 middle = mLowest + Vector2{ (float)place.column + 0.5f, (float)place.row + 0.5f } * (PATCH / (float)SQUARES);
                const Vector3 color = getFieldColor(grown, getDryness({ middle.x, 0.0f, middle.y }, dryness));
                pixels[(std::size_t)place.row * (std::size_t)across + (std::size_t)place.column] = isBare(first) ? bare : ColorFromNormalized({ color.x, color.y, color.z, 1.0f });
            }
        }, 64);
        CORE_ASSERT(count > 0);
    }

    Surface Grass::getFarSurface() const
    {
        Surface surface{ .roughness = 1.0f, .shine = 0.0f };
        surface.skyLight = mpLighting != nullptr ? getLowSunLight(*mpLighting, settings.lowSunLight) : 1.0f;
        CORE_ASSERT(surface.skyLight >= 0.0f);
        return surface;
    }

    void Grass::sendPatch(const Shader& shader, const Patch& patch) const
    {
        const ::Shader raylib = toRaylib(&shader);
        const Matrix toWorld = rlGetMatrixTransform();
        const float dryness = std::clamp(settings.dryness, 0.0f, 1.0f);
        std::array<Vector4, AIRS> air{};
        for (int i = 0; i < AIRS; i++)
        {
            const Vector2 at = getAirPlace(patch.corner, i);
            const std::size_t corner = (std::size_t)(std::div(i, AIRS_ACROSS).quot * 2 * (SQUARES + 1) + i % AIRS_ACROSS * 2);
            const Vector3 place = transform({ at.x, patch.ground[corner].x, at.y }, toWorld);
            const Vector3 wind = mpLighting->pWind != nullptr ? mpLighting->pWind->getAt(place) : Vector3{};
            air[(std::size_t)i] = { wind.x, wind.z, getDryness(place, dryness), 0.0f };
        }
        const Vector4 place = { patch.corner.x, patch.corner.y, patch.shift.x, patch.shift.y };
        SetShaderValue(raylib, findUniformInUse(shader, "grassPatch"), &place, SHADER_UNIFORM_VEC4);
        SetShaderValueV(raylib, findUniformInUse(shader, "grassGround"), patch.ground.data(), SHADER_UNIFORM_VEC4, CORNERS);
        SetShaderValueV(raylib, findUniformInUse(shader, "grassAir"), air.data(), SHADER_UNIFORM_VEC4, AIRS);
        SetShaderValueV(raylib, findUniformInUse(shader, "grassShade"), patch.shades.data(), SHADER_UNIFORM_VEC4, AIRS);
        SetShaderValueV(raylib, findUniformInUse(shader, "grassBare"), patch.bare.data(), SHADER_UNIFORM_VEC4, (int)patch.bare.size());
        const std::array<Vector4, (CORNERS + 3) / 4> wet = findWet(patch);
        SetShaderValueV(raylib, findUniformInUse(shader, "grassWet"), wet.data(), SHADER_UNIFORM_VEC4, (int)wet.size());
        SetShaderValueV(raylib, findUniformInUse(shader, "grassSink"), patch.sinks.data(), SHADER_UNIFORM_VEC4, (int)patch.sinks.size());
        CORE_ASSERT(shader.isLoaded());
        CORE_ASSERT(patch.high >= patch.low);
    }

    void Grass::findSeen(Vector3 eye) const
    {
        const Matrix toWorld = rlGetMatrixTransform();
        const Frustum frustum(toWorld * rlGetMatrixModelview() * rlGetMatrixProjection());
        const auto canSee = [&frustum, &toWorld, this](const Ball& ball)
        { return frustum.canSee(ball.center, ball.radius) && !mpLighting->isHidden(transform(ball.center, toWorld), ball.radius); };
        mSeen.clear();
        mFloors.clear();
        const float full = getFullReach();
        const float curved = getCurvedReach();
        for (const Patch& patch : mPatches)
        {
            const float nearest = getNearest(patch, -1, eye);
            const int count = countFor(nearest, patch.shortest);
            const Ball whole = getBall(patch, -1);
            if (count == 0 || !canSee(whole))
            {
                continue;
            }
            const auto has = [&eye, full, this](const Ball& ball, Seen& seen)
            {
                const float away = distance(ball.center, eye);
                seen.hasBlades = !settings.cards || away - ball.radius < CARDS_TO * full;
                seen.hasCards = settings.cards && away + ball.radius > CARDS_FROM * full;
            };
            if (nearest > SPLIT_WITHIN)
            {
                Seen seen{ &patch, -1, count, distance(whole.center, eye), 2 };
                has(whole, seen);
                mSeen.push_back(seen);
                growWhole(count);
                mFloors.push_back(&patch);
                continue;
            }
            for (int square = 0; square < SQUARES * SQUARES; square++)
            {
                const float near = getNearest(patch, square, eye);
                const int inSquare = countFor(near, patch.shortest);
                const Ball ball = getBall(patch, square);
                if (inSquare > 0 && canSee(ball))
                {
                    Seen seen{ &patch, square, inSquare, distance(ball.center, eye), near < MOST_CORNERS_WITHIN * curved ? 0 : near < curved ? 1 : 2 };
                    has(ball, seen);
                    mSeen.push_back(seen);
                }
            }
            mFloors.push_back(&patch);
        }
        // Nearest first, so what's hidden behind them is passed over before it's lit
        std::sort(mSeen.begin(), mSeen.end(), [](const Seen& a, const Seen& b) { return a.away < b.away; });
        CORE_ASSERT(mSeen.size() <= mPatches.size() * (std::size_t)(SQUARES * SQUARES));
    }

    void Grass::drawFloors(const Shader& shader) const
    {
        rlEnableShader(toRaylib(&shader).id);
        sendShared(shader, mpLighting->getEye());
        sendSurface(&shader, getFarSurface());
        // Brighter, as the picture on it is darker on average
        const float raised = 1.0f / std::max(mGroundLight, 0.1f);
        const float color[4] = { raised, raised, raised, 1.0f };
        SetShaderValue(toRaylib(&shader), toRaylib(&shader).locs[SHADER_LOC_COLOR_DIFFUSE], color, SHADER_UNIFORM_VEC4);
        rlEnableTexture(mGround.getHandle().id);
        sendValue(shader, "grassArea", { 0.0f, 0.0f, 1.0f, 1.0f });
        rlEnableVertexArray(mFloor.array);
        for (const Patch* pPatch : mFloors)
        {
            sendPatch(shader, *pPatch);
            rlDrawVertexArrayElements(0, mFloor.count, nullptr);
        }
        CORE_ASSERT(mFloors.size() <= mPatches.size());
    }

    void Grass::drawSeen(const Shader& shader, bool isCards) const
    {
        rlEnableShader(toRaylib(&shader).id);
        sendShared(shader, mpLighting->getEye());
        Surface surface = settings.surface;
        surface.skyLight = getLowSunLight(*mpLighting, settings.lowSunLight);
        surface.cutout = isCards ? CARD_CUTOUT : settings.tufts ? 0.5f : 0.0f;
        sendSurface(&shader, surface);
        if (isCards)
        {
            // Brighter, as the picture's blades are darker on average
            const float raised = 1.0f / std::max(mCardLight, 0.1f);
            const float color[4] = { raised, raised, raised, 1.0f };
            SetShaderValue(toRaylib(&shader), toRaylib(&shader).locs[SHADER_LOC_COLOR_DIFFUSE], color, SHADER_UNIFORM_VEC4);
        }
        rlEnableTexture(isCards ? mCards.getHandle().id : mTufts.getHandle().id);
        const Patch* pLast = nullptr;
        const Shape* pShape = nullptr;
        for (const Seen& seen : mSeen)
        {
            if (!(isCards ? seen.hasCards : seen.hasBlades))
            {
                continue;
            }
            if (seen.pPatch != pLast)
            {
                sendPatch(shader, *seen.pPatch);
                pLast = seen.pPatch;
            }
            const bool isWhole = seen.square < 0;
            const std::array<const Shape*, 3> shapes = { &mCurved, &mBent, &mStraight };
            const Shape& shape = isCards ? (isWhole ? mWholeCard : mCard) : isWhole ? mWhole : *shapes[(std::size_t)seen.corners];
            if (&shape != pShape)
            {
                rlEnableVertexArray(shape.array);
                pShape = &shape;
            }
            const float cards = isCards ? 1.0f : settings.cards ? 0.0f : -1.0f;
            sendValue(shader, "grassArea", { (float)std::max(seen.square, 0), cards, isWhole ? 1.0f : 0.0f, 0.0f });
            const int count = isCards ? seen.count / IN_CARD + 2 : seen.count;
            const int blades = isWhole ? std::min(count, mWholeCount) * SQUARES * SQUARES : count;
            rlDrawVertexArrayElementsInstanced(0, shape.count, nullptr, (blades + IN_COPY - 1) / IN_COPY);
            mDrawn += blades;
        }
        CORE_ASSERT(mDrawn >= 0);
    }

    void Grass::findUpright(Vector3 eye, float reach) const
    {
        CORE_ASSERT(reach >= 0.0f);
        const Matrix toWorld = rlGetMatrixTransform();
        const Frustum frustum(toWorld * rlGetMatrixModelview() * rlGetMatrixProjection());
        const auto canSee = [&frustum, &toWorld, this](const Ball& ball)
        { return frustum.canSee(ball.center, ball.radius) && !mpLighting->isHidden(transform(ball.center, toWorld), ball.radius); };
        mSeen.clear();
        for (const Patch& patch : mPatches)
        {
            const Ball whole = getBall(patch, -1);
            if (distance(whole.center, eye) - whole.radius > reach || !canSee(whole))
            {
                continue;
            }
            for (int square = 0; square < SQUARES * SQUARES; square++)
            {
                const Ball ball = getBall(patch, square);
                const float away = distance(ball.center, eye);
                if (away - ball.radius < reach && canSee(ball))
                {
                    mSeen.push_back({ &patch, square, 0, away });
                }
            }
        }
        std::sort(mSeen.begin(), mSeen.end(), [](const Seen& a, const Seen& b) { return a.away < b.away; });
        CORE_ASSERT(mSeen.size() <= mPatches.size() * (std::size_t)(SQUARES * SQUARES));
    }

    void Grass::drawUpright(const FlatGrass& flat) const
    {
        mDrawn = 0;
        const float tall = flat.settings.height;
        const bool isWanted = tall > 0.0f && flat.settings.uprightCover > 0.0f && flat.settings.uprightReach > 0.0f && flat.isLoaded();
        if (!isWanted || mpLighting == nullptr || mPatches.empty() || Gathering::getCurrent() != nullptr || !mpLighting->getCutGrassShader().isLoaded())
        {
            return;
        }
        rlDrawRenderBatchActive();
        const Vector3 eye = mpLighting->getEye();
        findUpright(eye, flat.settings.uprightReach);
        Surface surface = flat.settings.surface;
        surface.cutout = UPRIGHT_CUTOUT;
        const Shader& shader = mpLighting->getCutGrassShader();
        rlActiveTextureSlot(0);
        rlDisableBackfaceCulling();
        rlEnableShader(toRaylib(&shader).id);
        sendShared(shader, eye);
        sendSurface(&shader, surface);
        // Enough that a look across passes through about as many as the settings say, seen at every angle
        const float wide = flat.getUprightWidth();
        const float forCover = flat.settings.uprightCover / (0.64f * wide * tall);
        const float most = std::min(forCover, MOST_UPRIGHT);
        const float least = std::min(0.2f * forCover, most);
        sendValue(shader, "grassShape", { tall, wide, forCover, mpLighting->pWind != nullptr ? flat.settings.sway : 0.0f });
        sendValue(shader, "grassReach", { flat.settings.uprightReach, least, most, getLowSunLight(*mpLighting, flat.settings.lowSunLight) });
        rlEnableTexture(flat.getUpright().getHandle().id);
        rlEnableVertexArray(mUpright.array);
        const Patch* pLast = nullptr;
        for (const Seen& seen : mSeen)
        {
            if (seen.pPatch != pLast)
            {
                sendPatch(shader, *seen.pPatch);
                pLast = seen.pPatch;
            }
            // As many as stand where it's looked down on most steeply
            const float aside = std::max(seen.away - 1.0f, 0.1f);
            const int count = (int)std::ceil(std::clamp(forCover * std::max(eye.y - seen.pPatch->low, 0.0f) / aside, least, most)) + 1;
            sendValue(shader, "grassArea", { (float)seen.square, 2.0f, 0.0f, 0.0f });
            rlDrawVertexArrayElementsInstanced(0, mUpright.count, nullptr, (count + IN_COPY - 1) / IN_COPY);
            mDrawn += count;
        }
        rlDisableVertexArray();
        rlEnableBackfaceCulling();
        rlDisableTexture();
        rlDisableShader();
        CORE_ASSERT(mDrawn >= 0);
    }

    void Grass::draw() const
    {
        const CostPart part("Grass");
        mDrawn = 0;
        if (mpLighting == nullptr || mPatches.empty() || Gathering::getCurrent() != nullptr || !CORE_ASSERT(mBlades != 0))
        {
            return;
        }
        const Shader& ours = mpLighting->getGrassShader();
        if (!ours.isLoaded())
        {
            return; // Making shadows
        }
        rlDrawRenderBatchActive();
        makeRoom(mpLighting->getEye());
        findSeen(mpLighting->getEye());
        if (mSeen.empty())
        {
            return;
        }
        rlActiveTextureSlot(0);
        rlDisableBackfaceCulling();
        // Cards after blades, as blades hide some of them; the floors last, as rough as bare ground, as both hide most of them
        const Shader& blades = settings.tufts ? mpLighting->getCutGrassShader() : ours;
        if (blades.isLoaded())
        {
            drawSeen(blades, false);
        }
        if (settings.cards && mpLighting->getCutGrassShader().isLoaded())
        {
            drawSeen(mpLighting->getCutGrassShader(), true);
        }
        drawFloors(ours);
        rlDisableVertexArray();
        rlEnableBackfaceCulling();
        rlDisableTexture();
        rlDisableShader();
    }
}
