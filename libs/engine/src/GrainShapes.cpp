#include "engine/GrainShapes.h"

#include <algorithm>
#include <cmath>
#include <iterator>
#include <numbers>

#include <core/Assert.h>

#include "GrainNumbers.h"
#include "RaylibResources.h"
#include "engine/Graphics.h"
#include "engine/Lighting.h"
#include "engine/Tools.h"

namespace engine
{
    namespace
    {
        constexpr float WIDE = 0.0042f; // Metres across, for one of the usual size
        constexpr float SEEN = 0.0008f; // Metres across, a metre away. Any smaller and they'd blink.
        constexpr float MOVED = 0.02f; // Metres, before the eye counts as somewhere else

        Color shade(Color color, float light)
        {
            const auto scale = [light](unsigned char part) { return (unsigned char)std::clamp((float)part * light, 0.0f, 255.0f); };
            CORE_ASSERT(light >= 0.0f);
            return { scale(color.r), scale(color.g), scale(color.b), 255 };
        }

        // As sand.hlsli has it
        float findDampLight(float damp)
        {
            CORE_ASSERT(damp >= 0.0f && damp <= 1.0f);
            return 1.0f - 0.56f * damp;
        }
    }

    // A ball goes along with whoever holds it in every picture, not only after each step. Those inside it, that nobody would see,
    // cover it instead.
    Vector3 GrainShapes::findDrawn(const LooseGrains& grains, const LooseGrains::Grain& grain)
    {
        constexpr float COVER = 0.92f; // Of the way out
        CORE_ASSERT(grain.state != LooseGrains::State::GONE);
        for (const LooseGrains::Handful& handful : grains.getHandfuls())
        {
            if (grain.state == LooseGrains::State::HELD && grain.handful == (std::uint8_t)handful.number && handful.held > LooseGrains::GATHERS)
            {
                const float out = length(grain.speed);
                const float share = std::clamp((handful.held - LooseGrains::GATHERS) * 8.0f, 0.0f, 1.0f);
                const float shown = COVER + (1.0f - COVER) * (float)grain.look / 255.0f;
                const float larger = out < COVER && out > 0.001f ? 1.0f + (shown / out - 1.0f) * share : 1.0f;
                return handful.place + grain.speed * (handful.radius * larger);
            }
        }
        return grain.place;
    }

    GrainShapes::~GrainShapes()
    {
        if (isWindowOpen())
        {
            mGrains.unload();
            mBalls.unload();
        }
    }

    Mesh GrainShapes::makeGrain()
    {
        MeshData data;
        data.positions = { { 0.5f, 0.05f, 0.0f }, { -0.46f, 0.0f, 0.08f }, { 0.04f, 0.4f, 0.03f }, { 0.0f, -0.38f, -0.05f }, { -0.06f, 0.02f, 0.44f }, { 0.08f, -0.03f, -0.48f } };
        data.indices = { 0, 2, 4, 4, 2, 1, 1, 2, 5, 5, 2, 0, 4, 3, 0, 1, 3, 4, 5, 3, 1, 0, 3, 5 };
        std::transform(data.positions.begin(), data.positions.end(), std::back_inserter(data.normals), [](Vector3 place) { return normalize(place); });
        CORE_ASSERT(data.normals.size() == data.positions.size());
        return Mesh(data);
    }

    // As lumpy as LooseGrains has them
    Mesh GrainShapes::makeBall()
    {
        constexpr int ROWS = 14;
        constexpr int SIDES = 22;
        MeshData data;
        for (int i = 0; i < (ROWS + 1) * (SIDES + 1); i++)
        {
            const int row = i / (SIDES + 1);
            const float down = (float)row / (float)ROWS * std::numbers::pi_v<float>;
            const float round = (float)(i % (SIDES + 1)) / (float)SIDES * 2.0f * std::numbers::pi_v<float>;
            const Vector3 way = { std::sin(down) * std::cos(round), std::cos(down), std::sin(down) * std::sin(round) };
            data.positions.push_back(way * LooseGrains::findLumps(way));
            data.normals.push_back(way);
        }
        for (int i = 0; i < ROWS * SIDES; i++)
        {
            const unsigned short at = (unsigned short)(i / SIDES * (SIDES + 1) + i % SIDES);
            const unsigned short under = (unsigned short)(at + SIDES + 1);
            data.indices.insert(data.indices.end(), { at, (unsigned short)(at + 1), under, under, (unsigned short)(at + 1), (unsigned short)(under + 1) });
        }
        CORE_ASSERT(data.positions.size() == data.normals.size());
        return Mesh(data);
    }

    void GrainShapes::load(const Lighting& lighting)
    {
        constexpr float WHOLE = 2.0f * std::numbers::pi_v<float>;
        CORE_ASSERT(isWindowOpen());
        mGrains.load(makeGrain(), lighting);
        mBalls.load(makeBall(), lighting);
        mGrains.setSurface({ .roughness = 0.85f });
        mBalls.setSurface({ .roughness = 0.95f });
        for (std::size_t i = 0; i < TURNS; i++)
        {
            const std::uint32_t mixed = mixNumber(i);
            const auto take = [mixed](unsigned int from) { return takeShare(mixed, from); };
            const Vector3 size = { 0.75f + 0.5f * take(0), 0.75f + 0.4f * take(8), 0.75f + 0.5f * take(16) };
            const Quaternion turn = fromEuler(take(24) * WHOLE, take(4) * WHOLE, take(12) * WHOLE);
            mTurns[i] = makeScale(size * (WIDE * (0.75f + 0.5f * take(20)))) * makeRotation(turn);
        }
        CORE_ASSERT(std::isfinite(mTurns.back().m0));
    }

    void GrainShapes::addGrains(const LooseGrains& grains, Color color, std::span<const Vector3> eyes)
    {
        constexpr float LOOSE = 1.3f; // How much larger they are out of a ball, where they'd look like less than they are
        constexpr float CLOSE = 1.2f; // How much lighter those in a ball are, as they shade each other more than sand on the ground seems to
        mCopies.clear();
        for (std::size_t i = 0; i < grains.getGrains().size(); i++)
        {
            const LooseGrains::Grain& grain = grains.getGrains()[i];
            float away = 1000.0f;
            std::for_each(eyes.begin(), eyes.end(), [&away, &grain](Vector3 eye) { away = std::min(away, distance(eye, grain.place)); });
            // Far off they're fewer but larger, which looks the same
            const float larger = std::max(SEEN * away / WIDE, 1.0f);
            const float share = larger * larger * 256.0f;
            if ((float)(mixNumber(i) >> 24u) * share >= 65536.0f && larger > 1.0f)
            {
                continue;
            }
            const std::uint32_t mixed = mixNumber((std::size_t)grain.look + 1000);
            const float light = (0.8f + 0.36f * takeShare(mixed, 0)) * (takeShare(mixed, 8) < 0.06f ? 0.55f : 1.0f) * findDampLight((float)grain.damp / 255.0f) * (grain.state == LooseGrains::State::HELD ? CLOSE : 1.0f);
            const Matrix& turn = mTurns[(i * 7 + grain.look) % TURNS];
            const float size = grain.state == LooseGrains::State::HELD ? larger : larger * LOOSE;
            Matrix place = turn;
            for (float* pPart : { &place.m0, &place.m1, &place.m2, &place.m4, &place.m5, &place.m6, &place.m8, &place.m9, &place.m10 })
            {
                *pPart *= size;
            }
            const Vector3 at = findDrawn(grains, grain);
            place.m12 = at.x;
            place.m13 = at.y;
            place.m14 = at.z;
            mCopies.push_back({ place, shade(color, light) });
        }
        CORE_ASSERT(mCopies.size() <= grains.getGrains().size());
    }

    void GrainShapes::addBalls(const LooseGrains& grains, Color color)
    {
        constexpr float INSIDE = 0.88f;
        mCopies.clear();
        for (const LooseGrains::Handful& handful : grains.getHandfuls())
        {
            const float size = handful.radius * INSIDE * std::clamp(handful.held / LooseGrains::GATHERS * 2.0f - 1.0f, 0.0f, 1.0f);
            if (size > 0.0f)
            {
                mCopies.push_back({ makeScale({ size, size, size }) * makeTranslation(handful.place), shade(color, 0.85f * findDampLight(handful.damp)) });
            }
        }
        CORE_ASSERT(mCopies.size() <= grains.getHandfuls().size());
    }

    void GrainShapes::follow(const LooseGrains& grains, const Lighting& lighting, Color color, std::span<const Vector3> eyes)
    {
        const bool hasMoved = mEyes.size() != eyes.size() || !std::equal(eyes.begin(), eyes.end(), mEyes.begin(), [](Vector3 one, Vector3 other) { return distance(one, other) < MOVED; });
        if (grains.getVersion() == mVersion && color == mColor && (!hasMoved || grains.getGrains().empty()))
        {
            return;
        }
        if (mGrains.getCount() == 0 && !grains.getGrains().empty() && mTurns[0].m0 == 0.0f)
        {
            load(lighting);
        }
        mVersion = grains.getVersion();
        mColor = color;
        mEyes.assign(eyes.begin(), eyes.end());
        addGrains(grains, color, eyes);
        mGrains.moveCopies(mCopies);
        addBalls(grains, color);
        mBalls.moveCopies(mCopies);
        CORE_ASSERT(mVersion >= 0);
    }

    void GrainShapes::draw(const Lighting& lighting, Vector3 middle)
    {
        if (mGrains.getCount() == 0)
        {
            return;
        }
        CORE_ASSERT(lighting.getInstancedShader().isLoaded());
        rlPushMatrix();
        rlTranslatef(middle.x, middle.y, middle.z);
        mGrains.follow(lighting);
        mGrains.draw();
        mBalls.follow(lighting);
        mBalls.draw();
        rlPopMatrix();
    }
}
