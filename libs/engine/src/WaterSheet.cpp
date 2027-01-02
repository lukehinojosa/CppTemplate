#include "engine/WaterSheet.h"

#include "shaders/water.frag.h"
#include "shaders/water.vert.h"
#include "shaders/water_even.comp.h"
#include "shaders/water_far.comp.h"
#include "shaders/water_lit.frag.h"
#include "shaders/water_mesh.comp.h"
#include "shaders/water_shown.comp.h"

#include <algorithm>
#include <cmath>
#include <cstdint>

#include <raylib.h>
#include <rlgl.h>

#include "RaylibResources.h"
#include "WaterShape.h"
#include "WaterTurns.h"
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
        using Corner = WaterShape::Corner;

        constexpr int FLAT_ACROSS = 33; // Corners of the flat sheet, each way
        constexpr float DEEPEST = 20.0f; // Metres, for the sea past the edges
        constexpr float DEEPENS = 0.3f; // Of its width from the edges, as water_mesh.comp.hlsl has it
        constexpr float SMALL_STEEP = 0.024f; // Of each small wave, where they're worked out as they're drawn
        constexpr int COPY_SLOT = 0;
        constexpr int DISTANCES_SLOT = 1;
        constexpr int RIPPLES_SLOT = 2;
        constexpr int FOAM_SLOT = 3;

        void bindPicture(int slot, unsigned int id)
        {
            CORE_ASSERT(slot >= 0);
            rlActiveTextureSlot(slot);
            rlEnableTexture(id);
        }
    }

    WaterSheet::WaterSheet() = default;

    WaterSheet::~WaterSheet()
    {
        unload();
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
        for (unsigned int* pBuffer : { &mSquareIndices, &mFarIndices, &mPlainCorners, &mPlainFarCorners })
        {
            *pBuffer != 0 && IsWindowReady() ? rlUnloadVertexBuffer(*pBuffer) : void();
            *pBuffer = 0;
        }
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
            for (const unsigned int buffer : { mFlatCorners, mFlatIndices })
            {
                buffer != 0 ? rlUnloadVertexBuffer(buffer) : void();
            }
        }
        mFlat = 0;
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
        rlSetVertexAttribute(1, 4, RL_FLOAT, false, SIZE, from + (int)offsetof(Corner, drift));
        for (const unsigned int input : { 0u, 1u, 2u, 3u })
        {
            rlEnableVertexAttribute(input);
        }
        rlEnableVertexBufferElement(indices);
        rlDisableVertexArray();
        rlDisableVertexBuffer();
        rlDisableVertexBufferElement();
        return array;
    }

    unsigned int WaterSheet::makeIndices(int across, int down, bool isOutwards)
    {
        std::vector<unsigned short> indices;
        CORE_ASSERT(across > 1 && down > 1 && across * down <= 65536);
        indices.reserve((std::size_t)(across - 1) * (std::size_t)(down - 1) * 6);
        for (int z = 0; z + 1 < down; z++)
        {
            for (int x = 0; x + 1 < across; x++)
            {
                const int first = z * across + x;
                const int right = first + (isOutwards ? across : 1);
                const int below = first + (isOutwards ? 1 : across);
                for (const int corner : { first, below, right, right, below, first + across + 1 })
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
        if (mAcross == across && mPlainCorners == 0)
        {
            return true;
        }
        unloadSquares();
        mSide = SIDE;
        mRings = RINGS;
        mCorners = ComputeBuffer(count * CORNERS, sizeof(Corner));
        mRows = ComputeBuffer((std::size_t)across * (std::size_t)across, sizeof(Vector2));
        mShown = ComputeBuffer((std::size_t)across * (std::size_t)across, sizeof(Vector4));
        mFarCorners = ComputeBuffer(mFar.size() * farCorners, sizeof(Corner));
        mSquareTurns = ComputeBuffer(count, sizeof(int));
        mIsNew = true;
        if (!mSquareTurns.isLoaded() || !mRows.isLoaded() || !mShown.isLoaded() || !mCorners.isLoaded() || !mFarCorners.isLoaded())
        {
            return false;
        }
        mSquareIndices = makeIndices(SIDE + 1, SIDE + 1, false);
        mFarIndices = makeIndices(across, RINGS, true);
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

    void WaterSheet::fitPlain(int across)
    {
        CORE_ASSERT(across > 1);
        if (mAcross == across && mPlainCorners != 0)
        {
            return;
        }
        unloadSquares();
        mSide = across - 1; // It's all one
        mRings = WaterShape::RINGS;
        const std::size_t row = (std::size_t)across * sizeof(Corner);
        const std::size_t farCorners = (std::size_t)across * WaterShape::RINGS;
        mPlainCorners = rlLoadVertexBuffer(nullptr, (int)(row * (std::size_t)across), true);
        mPlainFarCorners = rlLoadVertexBuffer(nullptr, (int)(row * WaterShape::RINGS * mFar.size()), true);
        rlDisableVertexBuffer();
        mSquareIndices = makeIndices(across, across, false);
        mFarIndices = makeIndices(across, WaterShape::RINGS, true);
        mSquares.push_back(connect(mPlainCorners, 0, mSquareIndices));
        for (std::size_t i = 0; i < mFar.size(); i++)
        {
            mFar[i] = connect(mPlainFarCorners, i * farCorners, mFarIndices);
        }
        mAcross = across;
        mAcrossSquares = 1;
        CORE_ASSERT(mPlainCorners != 0 && mPlainFarCorners != 0);
    }

    bool WaterSheet::preparePlain(const WaterSurface& water)
    {
        CORE_ASSERT(water.getGrid() != nullptr);
        (void)load(); // Whatever compute shaders say, it can be drawn
        if (!mDraw.isLoaded())
        {
            return false;
        }
        (void)mFoam.prepare();
        mpPlain = mpPlain != nullptr ? std::move(mpPlain) : std::make_unique<WaterShape>();
        fitPlain(water.getAcross());
        mpPlain->make(water, DEEPEST, std::max(FURTHEST / (0.5f * water.getSettings().size), 2.0f));
        const std::span<const Corner> corners = mpPlain->getCorners();
        const std::span<const Corner> beyond = mpPlain->getFarCorners();
        rlUpdateVertexBuffer(mPlainCorners, corners.data(), (int)corners.size_bytes(), 0);
        beyond.empty() ? void() : rlUpdateVertexBuffer(mPlainFarCorners, beyond.data(), (int)beyond.size_bytes(), 0);
        rlDisableVertexBuffer();
        CORE_ASSERT(mAcross == water.getAcross());
        return true;
    }

    bool WaterSheet::prepare(const WaterSurface& water)
    {
        CORE_ASSERT(water.isStarted());
        if (water.getGrid() != nullptr)
        {
            return preparePlain(water);
        }
        if (!load() || !fit(water.getAcross()) || !mFoam.prepare())
        {
            return false;
        }
        if (!mIsNew && water.isAsleep())
        {
            return true; // It looks as it did
        }
        const CostPart part("Water's shape");
        chooseSquares(water);
        water.tell(mEven);
        mEven.set("rows", mRows);
        water.run(mEven, mIsNew);
        water.tell(mEvenMore);
        mEvenMore.set("rows", mRows);
        mEvenMore.set("shown", mShown);
        water.run(mEvenMore, mIsNew);
        water.tell(mShape);
        mShape.set("side", SIDE);
        mShape.set("squares", mAcrossSquares);
        mShape.set("deepest", DEEPEST);
        mShape.set("shown", mShown);
        mShape.set("drift", water.getDrift());
        mShape.set("squareTurns", mSquareTurns);
        mShape.set("turnCount", mTurnCount);
        mShape.set("corners", mCorners);
        mShape.run(mTurnCount * (SIDE + 1) * (SIDE + 1));
        water.getSettings().isSea ? prepareSea(water) : void();
        mIsNew = false;
        CORE_ASSERT(mAcross == water.getAcross());
        return true;
    }

    void WaterSheet::prepareSea(const WaterSurface& water)
    {
        const float reach = 0.5f * water.getSettings().size;
        CORE_ASSERT(reach > 0.0f);
        water.tell(mShapeFar);
        mShapeFar.set("shown", mShown);
        mShapeFar.set("rings", RINGS);
        mShapeFar.set("furthest", std::max(FURTHEST / reach, 2.0f));
        mShapeFar.set("deepest", DEEPEST);
        tellBeds(mShapeFar, water);
        mShapeFar.set("corners", mFarCorners);
        mShapeFar.run((int)mFarCorners.getCount());
    }

    void WaterSheet::chooseSquares(const WaterSurface& water)
    {
        constexpr int IN_SQUARE = SIDE / WaterSurface::BLOCK;
        if (!mIsNew && mSeenTurns == water.getTurnsVersion())
        {
            return;
        }
        const int blocks = mAcross / WaterSurface::BLOCK;
        std::vector<std::uint8_t> isWanted(mSquares.size(), mIsNew ? 1 : 0);
        for (const int block : water.getTurns().getAwake())
        {
            const GroundPoint at = { block % blocks, block / blocks };
            for (int i = 0; i < 4; i++) // Those before it have its first corners along their edges
            {
                const int x = std::max(at.x - i % 2, 0) / IN_SQUARE;
                const int z = std::max(at.z - i / 2, 0) / IN_SQUARE;
                isWanted[(std::size_t)z * (std::size_t)mAcrossSquares + (std::size_t)x] = 1;
            }
        }
        std::vector<int> wanted;
        for (std::size_t i = 0; i < isWanted.size(); i++)
        {
            isWanted[i] != 0 ? wanted.push_back((int)i) : void();
        }
        mTurnCount = (int)wanted.size();
        wanted.empty() ? void() : mSquareTurns.set(std::span<const int>(wanted));
        mSeenTurns = water.getTurnsVersion();
        CORE_ASSERT(mTurnCount <= (int)mSquares.size());
    }

    void WaterSheet::tellBeds(ComputeShader& shader, const WaterSurface& water)
    {
        const std::vector<WaterSurface::Bed>& beds = water.getBeds();
        std::array<Vector4, WaterSurface::MOST_BEDS> places{};
        std::array<Vector4, WaterSurface::MOST_BEDS> halves{};
        CORE_ASSERT(beds.size() <= places.size());
        std::transform(beds.begin(), beds.end(), places.begin(), [](const WaterSurface::Bed& bed) { return Vector4{ bed.from.x, bed.from.y, bed.to.x, bed.to.y }; });
        std::transform(beds.begin(), beds.end(), halves.begin(), [](const WaterSurface::Bed& bed) { return Vector4{ bed.half, 0.0f, 0.0f, 0.0f }; });
        shader.set("beds", std::span<const Vector4>(places));
        shader.set("bedHalves", std::span<const Vector4>(halves));
        shader.set("bedCount", (int)beds.size());
    }

    void WaterSheet::ripple(Vector2 way, const Look& look, float seconds, const WaterSurface* pWater)
    {
        CORE_ASSERT(look.ripples >= 0.0f);
        mLight.beStill();
        if (mLight.prepare(way, look.ripples, seconds) && pWater != nullptr && pWater->getGrid() == nullptr)
        {
            mLight.follow(*pWater, mShown);
        }
    }

    void WaterSheet::pass(Vector2 way, float seconds)
    {
        constexpr float SAME = 0.8f; // As all of them jump when it's another
        constexpr float WHOLE = 1000.0f; // Seconds until it starts over, as numbers in shaders don't go on for ever
        CORE_ASSERT(seconds >= 0.0f);
        mSmallWay = mSeconds <= 0.0f || dot(way, mSmallWay) < SAME ? way : mSmallWay;
        mSeconds = std::fmod(mSeconds + seconds, WHOLE);
    }

    Vector3 WaterSheet::findTakes(const Look& look)
    {
        const Vector3 color = toLight(look.color);
        const float most = std::max({ color.x, color.y, color.z, 0.0001f });
        const auto take = [most, &look](float part) { return (0.35f + 0.3f * std::log(most / std::max(part, most * 0.01f))) / std::max(look.clearness, 0.01f); };
        CORE_ASSERT(look.clearness > 0.0f);
        return { take(color.x), take(color.y), take(color.z) };
    }

    WaterColors WaterSheet::findColors(const Look& look, const Lighting& lighting)
    {
        const float height = length(lighting.sun.direction) > 0.0f ? std::max(normalize(lighting.sun.direction).y, 0.0f) : 0.0f;
        CORE_ASSERT(std::isfinite(height));
        return { .color = toLight(look.color), .takes = findTakes(look), .sky = lighting.surroundings.above * lighting.ambient, .sun = toLight(lighting.sun.color, lighting.sun.intensity) * height };
    }

    void WaterSheet::shade(WaterShade& shade, const Look& look, float size)
    {
        mWhich = shade.count;
        if (!mLight.isReady() || shade.count >= WaterShade::MOST)
        {
            return;
        }
        mLight.addTo(shade, look.middle, size);
        WaterShade::One& one = shade.all[(std::size_t)mWhich];
        one.takes = findTakes(look);
        one.strength = std::min(look.ripples, 1.0f);
        one.onto = look.onto;
        CORE_ASSERT(shade.isAny());
    }

    void WaterSheet::begin(const View& view, const Look& look, const Lighting& lighting, const WaterSheet* pUnder)
    {
        CORE_ASSERT(mDraw.isLoaded());
        CORE_ASSERT(look.clearness > 0.0f);
        rlDrawRenderBatchActive();
        // Those that see through it need its small waves, and a picture of what's been drawn so far
        const bool isShared = pUnder != nullptr && pUnder->mIsFull && !pUnder->mHasInside && !look.eye.isClose;
        mpSeen = isShared ? pUnder->mpSeen : &mCopy;
        mIsFull = !lighting.isPlain() && mLight.isReady() && (isShared || mCopy.take(view));
        if (mIsFull && !mDrawFull.isLoaded())
        {
            mDrawFull = Shader(shaders::WATER_VERT, shaders::WATER_LIT_FRAG);
        }
        mIsFull = mIsFull && mDrawFull.isLoaded();
        mHasInside = mIsFull && look.eye.isClose && !isFlat(view) && mInside.load();
        mIsFull ? tellFull(mDrawFull, view, look, lighting) : void();
        if (mHasInside)
        {
            tellFull(mInside.getHaze(), view, look, lighting);
            tellFull(mInside.getBelow(), view, look, lighting);
            mInside.aim(view);
        }
        // Without how far off everything is, nobody can tell how much water is in front of it
        mHasNoInside = look.eye.isClose ? !mHasInside || mDistances == 0 : mHasNoInside;
        mDraw.set("middle", look.middle);
        mDraw.set("viewPos", view.position);
        mDraw.set("eye", view.position);
        mDraw.set("keepsOff", mIsFull || !look.eye.isClose ? 0.0f : 1.5f * WaterInside::findNearest(view) * (look.eye.isIn ? -1.0f : 1.0f));
        mDraw.set("exposure", lighting.exposure);
        mDraw.set("isUnbounded", view.isUnbounded ? 1 : 0);
        mDraw.set("eyeUnder", look.eye.isIn && look.eye.isHazy ? 1.0f : 0.0f);
        mDraw.set("sunDirection", length(lighting.sun.direction) > 0.0f ? normalize(lighting.sun.direction) : Vector3{ 0.0f, 1.0f, 0.0f });
        mDraw.set("sunColor", toLight(lighting.sun.color, lighting.sun.intensity));
        mDraw.set("smallWaves", Vector4{ mSmallWay.x, mSmallWay.y, look.ripples * SMALL_STEEP, mSeconds });
        mDraw.set("waterTurn", mTurn);
        mDraw.set("foamLeans", mFoamLeans);
        mDraw.set("texture0", COPY_SLOT);
        mDraw.set("clearness", std::max(look.clearness, 0.01f));
        mDraw.set("waterColor", toLight(look.color));
        mDraw.set("skyAbove", lighting.surroundings.above * lighting.ambient);
        mDraw.set("skyLevel", lighting.surroundings.level * lighting.ambient);
        lighting.fog.upload(mDraw);
        mCaps.tell(mDraw, lighting.pWind, look.whitens, look.middle.y);
        setBlend(Blend::NORMAL);
        setBothSides(true);
    }

    void WaterSheet::tellFull(Shader& shader, const View& view, const Look& look, const Lighting& lighting)
    {
        const TextureHandle& copy = mpSeen->getPicture();
        const float bottom = (float)view.target.texture.height - view.area.y - view.area.height;
        CORE_ASSERT(copy.id != 0);
        lighting.tellAll(shader, view);
        lighting.tellWaters(shader, mWhich);
        shader.set("middle", look.middle);
        shader.set("toClip", view.view * view.projection);
        // Rows are counted from the bottom, but for a target that has its top first
        const bool startsAtTop = view.rowsFromTop > 0;
        const float low = startsAtTop ? (float)view.rowsFromTop - bottom - view.area.height : bottom;
        shader.set("sceneSpan", Vector4{ 1.0f / (float)copy.width, 1.0f / (float)copy.height, view.area.width * 0.5f, view.area.height * (startsAtTop ? -0.5f : 0.5f) });
        shader.set("sceneEnds", Vector4{ view.area.x + 0.5f, low + 0.5f, view.area.x + view.area.width - 0.5f, low + view.area.height - 0.5f });
        tellDistances(shader, view, lighting);
        shader.set("insideNearest", mHasInside ? WaterInside::findNearest(view) : 0.0f);
        shader.set("insideLevel", Vector3{ look.eye.level, look.eye.rises.x, look.eye.rises.y });
        shader.set("insidePlain", look.eye.isHazy ? 1.0f : 0.0f);
        shader.set("insideAcross", mWhich < lighting.waterShade.count ? (float)lighting.waterShade.all[(std::size_t)mWhich].light.width : 0.0f);
        shader.set("ripplesSteep", look.ripples);
        mCaps.tell(shader, lighting.pWind, look.whitens, look.middle.y);
        shader.set("waterTurn", mTurn);
        shader.set("foamLeans", mFoamLeans);
        shader.set("deepens", Vector4{ look.middle.x, look.middle.z, mReach, 2.0f * DEEPENS * mReach });
        shader.set("waterColor", toLight(look.color));
        shader.set("lookTakes", findTakes(look));
        shader.set("texture0", COPY_SLOT);
        shader.set("texture1", DISTANCES_SLOT);
        shader.set("texture2", RIPPLES_SLOT);
        shader.set("texture3", FOAM_SLOT);
    }

    void WaterSheet::tellDistances(Shader& shader, const View& view, const Lighting& lighting)
    {
        const Nooks& nooks = lighting.getNooks();
        CORE_ASSERT(shader.isLoaded());
        if (!nooks.haveDistancesFor(view) || isFlat(view))
        {
            shader.set("distanceScale", Vector2{});
            mDistances = 0;
            return;
        }
        mDistances = nooks.getDistances().id;
        const float up = 1.0f / view.area.height;
        const bool startsAtTop = view.rowsFromTop > 0;
        shader.set("distancePlace", Vector4{ view.shift.x, startsAtTop ? (float)view.rowsFromTop - view.shift.y : view.shift.y, 1.0f / view.area.width, startsAtTop ? -up : up });
        shader.set("distanceScale", Vector2{ -0.5f * view.projection.m14, 0.5f - 0.5f * view.projection.m10 });
    }

    void WaterSheet::bindFull() const
    {
        CORE_ASSERT(mIsFull);
        bindPicture(COPY_SLOT, mpSeen->getPicture().id);
        bindPicture(RIPPLES_SLOT, mLight.getRipples().id);
        mFoam.isReady() ? bindPicture(FOAM_SLOT, mFoam.getHandle().id) : void();
        mDistances != 0 ? bindPicture(DISTANCES_SLOT, mDistances) : void();
        rlActiveTextureSlot(0);
        CORE_ASSERT(mpSeen->getPicture().id != 0);
    }

    void WaterSheet::drawInside(const View& view, const Look& look, const Lighting& lighting)
    {
        look.eye.isHazy && look.eye.isIn ? mInside.fillBehind(view, lighting.fog.color) : void();
        if (!mHasInside || look.eye.isHazy)
        {
            return;
        }
        const CostPart part("Inside water");
        setBlend(Blend::NONE);
        bindFull();
        mInside.fill();
        setBlend(Blend::NORMAL);
        CORE_ASSERT(mIsFull);
    }

    void WaterSheet::use(const Look& look, Side side)
    {
        const bool isOnlyNearness = side == Side::NEARNESS;
        CORE_ASSERT(mDraw.isLoaded());
        const Shader& full = side == Side::BELOW ? mInside.getBelow() : mDrawFull;
        const Shader& shader = mIsFull && !isOnlyNearness ? full : mDraw;
        mDraw.set("isOnlyNearness", isOnlyNearness ? 1 : 0);
        setDepthWrite(isOnlyNearness);
        if (mIsFull && !isOnlyNearness)
        {
            bindFull();
        }
        else if (mFoam.isReady())
        {
            bindPicture(COPY_SLOT, mFoam.getHandle().id);
        }
        const ::Shader raylib = toRaylib(&shader);
        rlEnableShader(raylib.id); // Last, as the lines above turn off whichever is on
        rlSetUniformMatrix(raylib.locs[SHADER_LOC_MATRIX_MVP], makeTranslation(look.middle) * rlGetMatrixTransform() * rlGetMatrixModelview() * rlGetMatrixProjection());
        CORE_ASSERT(raylib.id != 0);
    }

    void WaterSheet::end()
    {
        rlDisableVertexArray();
        rlDisableShader();
        for (const int slot : { COPY_SLOT, DISTANCES_SLOT, RIPPLES_SLOT, FOAM_SLOT })
        {
            mIsFull || slot == COPY_SLOT ? bindPicture(slot, 0) : void();
        }
        rlActiveTextureSlot(0);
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

    void WaterSheet::draw(const View& view, const WaterSurface& water, const Look& look, const Lighting& lighting, const Frustum* pSeen, const WaterSheet* pUnder)
    {
        const CostPart part("Water");
        if (!CORE_ASSERT(mAcross > 0) || !CORE_ASSERT(water.isStarted()))
        {
            return;
        }
        mTurn = water.getTurn();
        mReach = water.getSettings().isSea ? 0.5f * (float)(water.getAcross() - 1) * water.getCell() : 0.0f;
        mFoamLeans = water.getSettings().isSea ? water.getSettings().way : Vector2{};
        begin(view, look, lighting, pUnder);
        drawInside(view, look, lighting);
        // How near it is comes first, so that the far side of a wave is never drawn over the near one
        for (const Side side : { Side::NEARNESS, Side::ABOVE, Side::BELOW })
        {
            if (side == Side::BELOW && !mHasInside)
            {
                break;
            }
            use(look, side);
            drawAll(water, look.middle, pSeen);
        }
        end();
        mHasInside ? mInside.drawSpecks(view, look.eye, findColors(look, lighting), lighting.exposure) : void();
    }

    void WaterSheet::drawAll(const WaterSurface& water, Vector3 above, const Frustum* pSeen) const
    {
        CORE_ASSERT(mAcrossSquares > 0);
        if (water.getSettings().isSea)
        {
            std::for_each(mFar.begin(), mFar.end(), [this](unsigned int array) { drawGrid(array, mAcross, mRings); });
        }
        const float wide = (float)mSide * water.getCell();
        const float low = -water.getMostDepth();
        const float highest = water.getSettings().highest;
        const float radius = std::hypot(wide * 0.5f, wide * 0.5f, (highest - low) * 0.5f);
        for (std::size_t i = 0; i < mSquares.size(); i++)
        {
            const GroundPoint corner = { (int)i % mAcrossSquares * mSide, (int)i / mAcrossSquares * mSide };
            const Vector2 place = water.findPlace(corner.x, corner.z);
            const Vector3 middle = above + Vector3{ place.x + wide * 0.5f, (highest + low) * 0.5f, place.y + wide * 0.5f };
            if (water.isWet(corner, mSide) && (pSeen == nullptr || pSeen->canSee(middle, radius)))
            {
                drawGrid(mSquares[i], mSide + 1, mSide + 1);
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
            mFlatIndices = mFlatIndices != 0 ? mFlatIndices : makeIndices(FLAT_ACROSS, FLAT_ACROSS, false);
            mFlat != 0 ? rlUnloadVertexArray(mFlat) : void();
            mFlatCorners != 0 ? rlUnloadVertexBuffer(mFlatCorners) : void();
            mFlatCorners = rlLoadVertexBuffer(corners.data(), (int)(corners.size() * sizeof(Corner)), false);
            mFlat = connect(mFlatCorners, 0, mFlatIndices);
            mFlatSize = reach;
        }
        mTurn = mSeconds / WaterSurface::TURN;
        mReach = 0.0f;
        mFoamLeans = {};
        begin(view, look, lighting, nullptr);
        drawInside(view, look, lighting);
        for (const Side side : { Side::ABOVE, Side::BELOW })
        {
            if (side == Side::ABOVE || mHasInside)
            {
                use(look, side);
                drawGrid(mFlat, FLAT_ACROSS, FLAT_ACROSS);
            }
        }
        end();
        mHasInside ? mInside.drawSpecks(view, look.eye, findColors(look, lighting), lighting.exposure) : void();
        CORE_ASSERT(mFlat != 0);
    }
}
