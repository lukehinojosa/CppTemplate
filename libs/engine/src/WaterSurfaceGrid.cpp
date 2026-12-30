#include "engine/WaterSurface.h"

#include <algorithm>
#include <cmath>

#include <core/Assert.h>

#include "WaterGrid.h"
#include "WaterNumbers.h"
#include "engine/FrameCosts.h"

// Water on the processor, where the graphics card has no compute shaders
namespace engine
{
    namespace
    {
        WaterGrid::Rules makeRules(const WaterSurface& water, std::span<const Vector4, WaterSurface::WAVES> waves, const Vector4& bigWave, float seconds)
        {
            const WaterSettings& settings = water.getSettings();
            WaterGrid::Rules rules = { .across = water.getAcross(), .cell = water.getCell(), .mostSpeed = water.getMostSpeed(), .mostDepth = water.getMostDepth(), .way = settings.way, .isSea = settings.isSea, .seconds = seconds };
            std::copy(waves.begin(), waves.end(), rules.waves.begin());
            rules.bigWave = bigWave;
            CORE_ASSERT(rules.across > 0);
            return rules;
        }
    }

    void WaterSurface::startGrid(std::span<const float> ground)
    {
        mpGrid = std::make_unique<WaterGrid>();
        mpGrid->start(makeRules(*this, mWaves, mBigWave, mStep), ground);
        mpTold = std::make_shared<std::vector<std::uint32_t>>(countCells() * 2);
        mpGrid->tell(*mpTold);
        hear();
        CORE_ASSERT(isStarted());
    }

    // What was asked of it since the last time
    void WaterSurface::changeGrid()
    {
        CORE_ASSERT(mNewBlocks.size() == mNewCorners.size());
        for (std::size_t i = 0; i < mNewBlocks.size(); i++)
        {
            mpGrid->setGround({ mNewCorners[i] % mAcross / BLOCK, mNewCorners[i] / mAcross / BLOCK }, mNewBlocks[i]);
        }
        mNewBlocks.clear();
        mNewCorners.clear();
        mpGrid->stir(mStirs, makeRules(*this, mWaves, mBigWave, mStep));
        mStirs.clear();
        CORE_ASSERT(mStirs.empty());
    }

    void WaterSurface::stepGrid(float seconds)
    {
        CORE_ASSERT(seconds > 0.0f && seconds <= mStep * 1.001f);
        std::array<Vector4, WaterNumbers::MOST_POURS> pours{};
        std::array<Vector4, WaterNumbers::MOST_POURS> foams{};
        CORE_ASSERT(mPours.size() <= pours.size() && mFoamed.size() <= foams.size());
        std::transform(mPours.begin(), mPours.end(), pours.begin(), [](const Pour& pour) { return Vector4{ pour.place.x, pour.place.y, pour.radius, pour.depth }; });
        std::transform(mFoamed.begin(), mFoamed.end(), foams.begin(), [](const Foamed& foamed) { return Vector4{ foamed.place.x, foamed.place.y, foamed.radius, foamed.amount }; });
        const WaterGrid::Changes changes = { .pours = std::span<const Vector4>(pours).first(mPours.size()), .foams = std::span<const Vector4>(foams).first(mFoamed.size()),
                                             .drinks = mSettings.soaksIn ? WaterNumbers::DRINKS : 0.0f, .rises = mSettings.soaksIn && mSettings.isSea ? WaterNumbers::RISES : 0.0f,
                                             .roughness = WaterNumbers::ROUGHNESS, .foaming = mSettings.foam };
        mpGrid->step(makeRules(*this, mWaves, mBigWave, seconds), changes);
        mPours.clear();
        mFoamed.clear();
        moveWaves(seconds);
    }

    void WaterSurface::updateGrid(float seconds)
    {
        const CostPart part("Water", CostPart::Of::PROCESSOR);
        CORE_ASSERT(mpGrid != nullptr);
        changeGrid();
        const float whole = std::min(seconds, STEP * (float)MOST_STEPS);
        const int steps = (int)std::ceil(whole / mStep - 0.001f);
        CORE_ASSERT(steps <= MOST_STEPS);
        for (int i = 0; i < steps; i++)
        {
            stepGrid(std::min(whole / (float)steps, mStep));
        }
        if (steps <= 0)
        {
            return;
        }
        const float before = mTurn;
        mTurn = std::fmod(mTurn + whole / TURN, 1024.0f);
        const WaterGrid::Rules rules = makeRules(*this, mWaves, mBigWave, whole);
        mpGrid->soak(rules);
        mpGrid->drift(rules, mIsDriftNew || std::floor(before) != std::floor(mTurn), mIsDriftNew || std::floor(before + 0.5f) != std::floor(mTurn + 0.5f));
        mIsDriftNew = false;
        constexpr float TELLS_EVERY = 0.045f; // Seconds. The graphics card's news takes as long.
        mSinceTold += whole;
        if (mSinceTold < TELLS_EVERY && mNews > 0)
        {
            return;
        }
        mSinceTold = 0.0f;
        // Into another one when the last is kept for going back to
        mpTold = mpTold.use_count() == 1 ? mpTold : std::make_shared<std::vector<std::uint32_t>>(mpTold->size());
        mpGrid->tell(*mpTold);
        hear();
    }
}
