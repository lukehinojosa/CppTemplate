#include "engine/WaterSheet.h"

#include "shaders/water.frag.h"
#include "shaders/water.vert.h"
#include "shaders/water_even.comp.h"
#include "shaders/water_far.comp.h"
#include "shaders/water_mesh.comp.h"
#include "shaders/water_shown.comp.h"

#include <algorithm>
#include <cmath>
#include <cstdint>

#include <raylib.h>
#include <rlgl.h>

#include "RaylibResources.h"
#include "core/Assert.h"
#include "engine/DrawSettings.h"
#include "engine/FrameCosts.h"
#include "engine/Frustum.h"
#include "engine/Lighting.h"
#include "engine/WaterSurface.h"

namespace engine
{
    namespace
    {
        // As water_corner.hlsli has it
        struct Corner
        {
            Vector3 place{};
            float depth = 0.0f;
            Vector3 normal{ 0.0f, 1.0f, 0.0f };
            Color look = WHITE;
        };
        static_assert(sizeof(Corner) == 32);

        constexpr int FLAT_ACROSS = 33; // Corners of the flat sheet, each way
        constexpr float DEEPEST = 20.0f; // Metres, for the sea past the edges
        constexpr float HIGHEST = 3.0f; // That a wave gets, for skipping squares out of sight
    }

    void WaterSheet::unloadSquares()
    {
        for (const unsigned int array : mSquares)
        {
            IsWindowReady() ? rlUnloadVertexArray(array) : void();
        }
        for (unsigned int& array : mFar)
        {
            array != 0 && IsWindowReady() ? rlUnloadVertexArray(array) : void();
            array = 0;
        }
        mFarIndices != 0 && IsWindowReady() ? rlUnloadVertexBuffer(mFarIndices) : void();
        mFarIndices = 0;
        mSquares.clear();
        mAcross = 0;
        CORE_ASSERT(mSquares.empty());
    }

    void WaterSheet::unload()
    {
        unloadSquares();
        if (IsWindowReady())
        {
            mFlat != 0 ? rlUnloadVertexArray(mFlat) : void();
            for (const unsigned int buffer : { mSquareIndices, mFlatCorners, mFlatIndices })
            {
                buffer != 0 ? rlUnloadVertexBuffer(buffer) : void();
            }
        }
        mFlat = 0;
        mSquareIndices = 0;
        mFlatCorners = 0;
        mFlatIndices = 0;
        CORE_ASSERT(mFlat == 0);
    }

    unsigned int WaterSheet::connect(unsigned int buffer, std::size_t first, unsigned int indices)
    {
        constexpr int SIZE = (int)sizeof(Corner);
        const int from = (int)(first * sizeof(Corner));
        CORE_ASSERT(buffer != 0);
        CORE_ASSERT(indices != 0);
        const unsigned int array = rlLoadVertexArray();
        rlEnableVertexArray(array);
        rlEnableVertexBuffer(buffer);
        rlSetVertexAttribute(0, 4, RL_FLOAT, false, SIZE, from);
        rlSetVertexAttribute(2, 3, RL_FLOAT, false, SIZE, from + (int)offsetof(Corner, normal));
        rlSetVertexAttribute(3, 4, RL_UNSIGNED_BYTE, true, SIZE, from + (int)offsetof(Corner, look));
        for (const unsigned int input : { 0u, 2u, 3u })
        {
            rlEnableVertexAttribute(input);
        }
        rlEnableVertexBufferElement(indices);
        rlDisableVertexArray();
        rlDisableVertexBuffer();
        rlDisableVertexBufferElement();
        return array;
    }

    unsigned int WaterSheet::makeIndices(int across, int down)
    {
        std::vector<unsigned short> indices;
        CORE_ASSERT(across > 1 && down > 1 && across * down <= 65536);
        indices.reserve((std::size_t)(across - 1) * (std::size_t)(down - 1) * 6);
        for (int z = 0; z + 1 < down; z++)
        {
            for (int x = 0; x + 1 < across; x++)
            {
                const int first = z * across + x;
                for (const int corner : { first, first + across, first + 1, first + 1, first + across, first + across + 1 })
                {
                    indices.push_back((unsigned short)corner);
                }
            }
        }
        const unsigned int array = rlLoadVertexArray(); // As one is needed while they're made
        rlEnableVertexArray(array);
        const unsigned int buffer = rlLoadVertexBufferElement(indices.data(), (int)(indices.size() * sizeof(unsigned short)), false);
        rlDisableVertexArray();
        rlUnloadVertexArray(array);
        CORE_ASSERT(buffer != 0);
        return buffer;
    }

    bool WaterSheet::load()
    {
        CORE_ASSERT(IsWindowReady());
        if (ComputeShader::isPossible() && !mShape.isLoaded())
        {
            mEven = ComputeShader(shaders::WATER_EVEN_COMP);
            mEvenMore = ComputeShader(shaders::WATER_SHOWN_COMP);
            mShape = ComputeShader(shaders::WATER_MESH_COMP);
            mShapeFar = ComputeShader(shaders::WATER_FAR_COMP);
        }
        if (!mDraw.isLoaded())
        {
            mDraw = Shader(shaders::WATER_VERT, shaders::WATER_FRAG);
        }
        CORE_ASSERT(mDraw.isLoaded());
        return mEven.isLoaded() && mEvenMore.isLoaded() && mShape.isLoaded() && mShapeFar.isLoaded() && mDraw.isLoaded();
    }

    bool WaterSheet::fit(int across)
    {
        constexpr std::size_t CORNERS = (std::size_t)(SIDE + 1) * (SIDE + 1);
        const std::size_t farCorners = (std::size_t)across * RINGS;
        const int squares = (across + SIDE - 1) / SIDE;
        const std::size_t count = (std::size_t)squares * (std::size_t)squares;
        CORE_ASSERT(squares > 0);
        if (mAcross == across)
        {
            return true;
        }
        unloadSquares();
        mCorners = ComputeBuffer(count * CORNERS, sizeof(Corner));
        mRows = ComputeBuffer((std::size_t)across * (std::size_t)across, sizeof(Vector2));
        mShown = ComputeBuffer((std::size_t)across * (std::size_t)across, sizeof(Vector4));
        mFarCorners = ComputeBuffer(mFar.size() * farCorners, sizeof(Corner));
        if (!mRows.isLoaded() || !mShown.isLoaded() || !mCorners.isLoaded() || !mFarCorners.isLoaded())
        {
            return false;
        }
        mSquareIndices = mSquareIndices != 0 ? mSquareIndices : makeIndices(SIDE + 1, SIDE + 1);
        mFarIndices = makeIndices(across, RINGS);
        for (std::size_t i = 0; i < count; i++)
        {
            mSquares.push_back(connect(mCorners.getId(), i * CORNERS, mSquareIndices));
        }
        for (std::size_t i = 0; i < mFar.size(); i++)
        {
            mFar[i] = connect(mFarCorners.getId(), i * farCorners, mFarIndices);
        }
        mAcross = across;
        mAcrossSquares = squares;
        CORE_ASSERT(mSquares.size() == count);
        return true;
    }

    bool WaterSheet::prepare(const WaterSurface& water)
    {
        CORE_ASSERT(water.isStarted());
        if (!load() || !fit(water.getAcross()))
        {
            return false;
        }
        const CostPart part("Water's shape");
        water.tell(mEven);
        mEven.set("rows", mRows);
        mEven.run((int)mRows.getCount());
        water.tell(mEvenMore);
        mEvenMore.set("rows", mRows);
        mEvenMore.set("shown", mShown);
        mEvenMore.run((int)mShown.getCount());
        water.tell(mShape);
        mShape.set("side", SIDE);
        mShape.set("squares", mAcrossSquares);
        mShape.set("deepest", DEEPEST);
        mShape.set("shown", mShown);
        mShape.set("corners", mCorners);
        mShape.run((int)mCorners.getCount());
        if (water.getSettings().isSea)
        {
            const float reach = 0.5f * water.getSettings().size;
            water.tell(mShapeFar);
            mShapeFar.set("shown", mShown);
            mShapeFar.set("rings", RINGS);
            mShapeFar.set("furthest", std::max(FURTHEST / reach, 2.0f));
            mShapeFar.set("deepest", DEEPEST);
            mShapeFar.set("corners", mFarCorners);
            mShapeFar.run((int)mFarCorners.getCount());
        }
        CORE_ASSERT(mAcross == water.getAcross());
        return true;
    }

    void WaterSheet::begin(const View& view, const Look& look, const Lighting& lighting) const
    {
        Shader& shader = mDraw;
        CORE_ASSERT(shader.isLoaded());
        CORE_ASSERT(look.clearness > 0.0f);
        rlDrawRenderBatchActive();
        shader.set("middle", look.middle);
        shader.set("viewPos", view.position);
        shader.set("exposure", lighting.exposure);
        shader.set("isUnbounded", view.isUnbounded ? 1 : 0);
        shader.set("sunDirection", length(lighting.sun.direction) > 0.0f ? normalize(lighting.sun.direction) : Vector3{ 0.0f, 1.0f, 0.0f });
        shader.set("sunColor", toLight(lighting.sun.color, lighting.sun.intensity));
        shader.set("clearness", std::max(look.clearness, 0.01f));
        shader.set("waterColor", toLight(look.color));
        shader.set("skyAbove", lighting.surroundings.above * lighting.ambient);
        shader.set("skyLevel", lighting.surroundings.level * lighting.ambient);
        lighting.fog.upload(shader);
        setBlend(Blend::NORMAL);
        setBothSides(true);
    }

    void WaterSheet::use(const Look& look, bool isOnlyNearness) const
    {
        CORE_ASSERT(mDraw.isLoaded());
        mDraw.set("isOnlyNearness", isOnlyNearness ? 1 : 0);
        setDepthWrite(isOnlyNearness);
        const ::Shader raylib = toRaylib(&mDraw);
        rlEnableShader(raylib.id); // Last, as the lines above turn off whichever is on
        rlSetUniformMatrix(raylib.locs[SHADER_LOC_MATRIX_MVP], makeTranslation(look.middle) * rlGetMatrixTransform() * rlGetMatrixModelview() * rlGetMatrixProjection());
        CORE_ASSERT(raylib.id != 0);
    }

    void WaterSheet::end()
    {
        rlDisableVertexArray();
        rlDisableShader();
        setBothSides(false);
        setDepthWrite(true);
        CORE_ASSERT(IsWindowReady());
    }

    void WaterSheet::drawGrid(unsigned int array, int across, int down)
    {
        CORE_ASSERT(array != 0);
        rlEnableVertexArray(array);
        rlDrawVertexArrayElements(0, (across - 1) * (down - 1) * 6, nullptr);
        CORE_ASSERT(across > 1 && down > 1);
    }

    void WaterSheet::draw(const View& view, const WaterSurface& water, const Look& look, const Lighting& lighting, const Frustum* pSeen) const
    {
        const CostPart part("Water");
        if (!CORE_ASSERT(mAcross > 0) || !CORE_ASSERT(water.isStarted()))
        {
            return;
        }
        begin(view, look, lighting);
        // How near it is comes first, so that the far side of a wave is never drawn over the near one
        for (const bool isOnlyNearness : { true, false })
        {
            use(look, isOnlyNearness);
            drawAll(water, look.middle, pSeen);
        }
        end();
    }

    void WaterSheet::drawAll(const WaterSurface& water, Vector3 above, const Frustum* pSeen) const
    {
        CORE_ASSERT(mAcrossSquares > 0);
        if (water.getSettings().isSea)
        {
            std::for_each(mFar.begin(), mFar.end(), [this](unsigned int array) { drawGrid(array, mAcross, RINGS); });
        }
        const float wide = (float)SIDE * water.getCell();
        const float low = -water.getMostDepth();
        const float radius = std::hypot(wide * 0.5f, wide * 0.5f, (HIGHEST - low) * 0.5f);
        for (std::size_t i = 0; i < mSquares.size(); i++)
        {
            const GroundPoint corner = { (int)i % mAcrossSquares * SIDE, (int)i / mAcrossSquares * SIDE };
            const Vector2 place = water.findPlace(corner.x, corner.z);
            const Vector3 middle = above + Vector3{ place.x + wide * 0.5f, (HIGHEST + low) * 0.5f, place.y + wide * 0.5f };
            if (water.isWet(corner, SIDE) && (pSeen == nullptr || pSeen->canSee(middle, radius)))
            {
                drawGrid(mSquares[i], SIDE + 1, SIDE + 1);
            }
        }
        CORE_ASSERT(water.getAcross() == mAcross);
    }

    void WaterSheet::drawFlat(const View& view, float size, bool isSea, const Look& look, const Lighting& lighting)
    {
        CORE_ASSERT(size > 0.0f);
        (void)load(); // Whatever compute shaders say, it can be drawn
        if (!mDraw.isLoaded())
        {
            return;
        }
        const float reach = isSea ? std::max(FURTHEST, size) : size * 0.5f;
        if (mFlat == 0 || mFlatSize != reach)
        {
            constexpr float DEPTH = 2.0f; // As nobody knows it
            const auto spread = [reach](int i) // Finer towards the middle
            {
                const float to = (float)i / (float)(FLAT_ACROSS - 1) * 2.0f - 1.0f;
                return to * std::abs(to * to * to) * reach;
            };
            std::vector<Corner> corners;
            corners.reserve((std::size_t)FLAT_ACROSS * (std::size_t)FLAT_ACROSS);
            for (int i = 0; i < FLAT_ACROSS * FLAT_ACROSS; i++)
            {
                const int row = i / FLAT_ACROSS;
                corners.push_back({ { spread(i % FLAT_ACROSS), 0.0f, spread(row) }, DEPTH });
            }
            mFlatIndices = mFlatIndices != 0 ? mFlatIndices : makeIndices(FLAT_ACROSS, FLAT_ACROSS);
            mFlat != 0 ? rlUnloadVertexArray(mFlat) : void();
            mFlatCorners != 0 ? rlUnloadVertexBuffer(mFlatCorners) : void();
            mFlatCorners = rlLoadVertexBuffer(corners.data(), (int)(corners.size() * sizeof(Corner)), false);
            mFlat = connect(mFlatCorners, 0, mFlatIndices);
            mFlatSize = reach;
        }
        begin(view, look, lighting);
        use(look, false);
        drawGrid(mFlat, FLAT_ACROSS, FLAT_ACROSS);
        end();
        CORE_ASSERT(mFlat != 0);
    }
}
