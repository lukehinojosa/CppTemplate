#include "LightPatches.h"

#include "shaders/patch_clear.comp.h"
#include "shaders/patch_find.comp.h"
#include "shaders/patch_light.comp.h"
#include "shaders/patch_smooth.comp.h"
#include "shaders/patch_table.comp.h"
#include "shaders/patch_wanted.comp.h"

#include <algorithm>
#include <cmath>

#include <raylib.h>

#include "Changes.h"
#include "core/Assert.h"
#include "engine/FrameCosts.h"
#include "engine/Graphics.h"
#include "engine/Rays.h"
#include "engine/Shader.h"

namespace engine
{
    namespace
    {
        constexpr int FIRST_FRAME = 10000; // So that nothing seems to have been seen just before it
        constexpr int RAYS = 4; // From each patch
        constexpr float USUAL_FRAMES = 32.0f; // How many go into the light of a patch that has settled
        constexpr float CALM_FRAMES = 256.0f;
        constexpr int SMALLEST_SQUARE = 4; // Pixels, of which one is looked at each frame
        constexpr int MOST_SQUARES = 131072; // As many as patch.hlsli has numbers for
        constexpr float CENTRE_REACH = 1.0f; // How far the head can move before sizes are worked out again
        constexpr std::size_t MARK_SIZE = 16;
        constexpr std::size_t PAIR_SIZE = 8;

        int toSquares(int pixels, int square)
        {
            CORE_ASSERT(pixels > 0 && square > 0);
            return (pixels + square - 1) / square;
        }
    }

    void LightPatches::unload()
    {
        if (areReady())
        {
            graphics::setRayBuffers({});
        }
        *this = {};
        CORE_ASSERT(!areReady());
        CORE_ASSERT(!mTable.isLoaded());
    }

    bool LightPatches::load()
    {
        static_assert(sizeof(Patch) == 112);
        CORE_ASSERT(!mHasFailed);
        if (mLight.isLoaded())
        {
            return true;
        }
        mClear = ComputeShader(shaders::PATCH_CLEAR_COMP);
        mFill = ComputeShader(shaders::PATCH_TABLE_COMP);
        mFind = ComputeShader(shaders::PATCH_FIND_COMP);
        mWant = ComputeShader(shaders::PATCH_WANTED_COMP);
        mLight = ComputeShader(shaders::PATCH_LIGHT_COMP);
        mSmoothen = ComputeShader(shaders::PATCH_SMOOTH_COMP);
        mTable = ComputeBuffer(PLACES, PAIR_SIZE);
        mPatches = ComputeBuffer(MOST, sizeof(Patch));
        mMarks = ComputeBuffer(MOST, MARK_SIZE);
        mNumbers = ComputeBuffer(MOST, PAIR_SIZE);
        mCounts = ComputeBuffer((std::size_t)Count::COUNTS, sizeof(std::uint32_t));
        mWanted = ComputeBuffer(MOST_WANTED, MARK_SIZE);
        const std::array<const ComputeShader*, 6> shaders = { &mClear, &mFill, &mFind, &mWant, &mLight, &mSmoothen };
        const std::array<const ComputeBuffer*, 6> lists = { &mTable, &mPatches, &mMarks, &mNumbers, &mCounts, &mWanted };
        const bool areLoaded = std::all_of(shaders.begin(), shaders.end(), [](const ComputeShader* pShader) { return pShader->isLoaded(); }) &&
                               std::all_of(lists.begin(), lists.end(), [](const ComputeBuffer* pList) { return pList->isLoaded(); });
        if (areLoaded)
        {
            giveLists();
        }
        return areLoaded;
    }

    void LightPatches::giveLists()
    {
        for (ComputeShader* pShader : { &mClear, &mFill, &mFind, &mWant, &mLight, &mSmoothen })
        {
            CORE_ASSERT(pShader->isLoaded());
            // Those that a shader has no use for are left out
            pShader->set("patchTable", mTable);
            pShader->set("patches", mPatches);
            pShader->set("marks", mMarks);
            pShader->set("numbers", mNumbers);
            pShader->set("counts", mCounts);
            pShader->set("wanted", mWanted);
            pShader->set("patchCell", FINEST);
        }
        CORE_ASSERT(mFrame == 0);
    }

    bool LightPatches::begin()
    {
        CORE_ASSERT(IsWindowReady());
        if (mHasFailed || !graphics::hasRays() || !ComputeShader::isPossible())
        {
            return false;
        }
        if (!load())
        {
            TraceLog(LOG_WARNING, "LIGHTING: there's no room for patches of light, so things won't light up each other");
            unload();
            mHasFailed = true;
        }
        CORE_ASSERT(mHasFailed || mLight.isLoaded());
        return !mHasFailed;
    }

    void LightPatches::giveSight(ComputeShader& shader, const Sight& sight) const
    {
        const int width = sight.depth.width;
        const int height = sight.depth.height;
        if (!CORE_ASSERT(width > 0 && height > 0))
        {
            return;
        }
        const int square = std::max(SMALLEST_SQUARE, (int)std::ceil(std::sqrt((float)width * (float)height / (float)MOST_SQUARES)) + 1);
        const Vector2 squares = { (float)toSquares(width, square), (float)toSquares(height, square) };
        CORE_ASSERT(squares.x * squares.y <= (float)MOST_SQUARES);
        uploadEye(shader, sight.view);
        shader.set("sightSize", Vector2{ (float)width, (float)height });
        shader.set("sightSquares", squares);
        shader.set("sightStep", (float)square);
        shader.set("depthMap", sight.depth);
        shader.set("solidMap", sight.solids);
    }

    void LightPatches::run(const Sight& sight, const TextureHandle& baked, const Changes& changes)
    {
        CORE_ASSERT(mLight.isLoaded());
        CORE_ASSERT(changes.getMoved().size() <= Changes::MOST && changes.getLit().size() <= Changes::MOST);
        mFrame = mFrame == 0 ? FIRST_FRAME : mFrame + 1;
        if (distance(mCentre, sight.centre) > CENTRE_REACH)
        {
            mCentre = sight.centre;
        }
        for (ComputeShader* pShader : { &mFill, &mFind, &mWant, &mLight, &mSmoothen })
        {
            pShader->set("patchCentre", mCentre);
            pShader->set("patchMoved", mMoved);
            pShader->set("patchFrame", mFrame);
        }
        mMoved = {};
        giveSight(mFind, sight);
        giveSight(mLight, sight);
        mLight.set("bakedMap", baked);
        mLight.set("rayCount", RAYS);
        mLight.set("mostBlend", changes.isCalm() ? CALM_FRAMES : USUAL_FRAMES);
        mLight.set("movedCount", (int)changes.getMoved().size());
        mLight.set("moved", changes.getMoved());
        mLight.set("litCount", (int)changes.getLit().size());
        mLight.set("lit", changes.getLit());

        mClear.run((int)PLACES);
        mFill.run((int)MOST);
        mFind.run(MOST_SQUARES);
        mWant.run((int)MOST_WANTED);
        mLight.run((int)MOST);
        mSmoothen.run((int)MOST);
        tellCosts();
        CORE_ASSERT(areReady());
    }

    // The card is a few frames behind, so these are for an earlier one
    void LightPatches::tellCosts()
    {
        CORE_ASSERT(mCounts.isLoaded());
        FrameCosts* pCosts = FrameCosts::getCurrent();
        if (pCosts == nullptr)
        {
            return;
        }
        std::array<std::uint32_t, (std::size_t)Count::COUNTS> counts{};
        if (mCounts.take(std::span<std::uint32_t>(counts)))
        {
            pCosts->count("Light patches", counts[(std::size_t)Count::LIVE]);
            pCosts->count("New light patches", counts[(std::size_t)Count::NEW]);
        }
        mCounts.ask(0, counts.size());
        CORE_ASSERT(counts[(std::size_t)Count::LIVE] <= MOST);
    }

    void LightPatches::moveOrigin(Vector3 by)
    {
        CORE_ASSERT(std::isfinite(length(by)));
        mMoved += by;
        mCentre -= by;
    }

    void LightPatches::upload(Shader& shader) const
    {
        CORE_ASSERT(shader.isLoaded());
        shader.set("patchCentre", mCentre);
        shader.set("patchCell", areReady() ? FINEST : 0.0f);
    }

    void LightPatches::upload(ComputeShader& shader) const
    {
        CORE_ASSERT(shader.isLoaded());
        CORE_ASSERT(areReady());
        shader.set("patchTable", mTable);
        shader.set("patches", mPatches);
        shader.set("patchCentre", mCentre);
        shader.set("patchCell", FINEST);
    }

    void LightPatches::bind() const
    {
        if (areReady())
        {
            CORE_ASSERT(mTable.isLoaded() && mPatches.isLoaded());
            graphics::setRayBuffers(std::array{ mTable.getId(), mPatches.getId() });
        }
    }
}
