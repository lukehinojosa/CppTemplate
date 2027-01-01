#include "engine/WaterSurface.h"

#include <algorithm>
#include <cmath>

#include <core/Assert.h>

#include "WaterGrid.h"
#include "WaterNumbers.h"
#include "WaterTurns.h"
#include "engine/FrameCosts.h"

// Water on the processor, where the graphics card has no compute shaders
namespace engine
{
    namespace
    {
        WaterGrid::Rules makeRules(const WaterSurface& water, std::span<const Vector4, WaterSurface::WAVES> waves, const Vector4& bigWave, float seconds)
        {
            const WaterSettings& settings = water.getSettings();
            WaterGrid::Rules rules = { .across = water.getAcross(), .cell = water.getCell(), .mostSpeed = water.getMostSpeed(), .mostDepth = water.getMostDepth(), .way = settings.way, .isSea = settings.isSea, .seeps = settings.isSea || settings.keepsLevel, .keepsLevel = settings.keepsLevel, .seconds = seconds };
            std::copy(waves.begin(), waves.end(), rules.waves.begin());
            rules.bigWave = bigWave;
            const WaterSurface::Mouth& mouth = water.getMouth();
            rules.mouth = { mouth.place.x, mouth.place.y, mouth.radius, mouth.level };
            rules.mouthSpeed = mouth.way * mouth.speed;
            rules.mouthWay = mouth.half > 0.0f ? mouth.way : Vector2{};
            CORE_ASSERT(rules.across > 0);
            return rules;
        }

        // What the ground does all by itself
        WaterGrid::Changes makeChanges(const WaterSettings& settings)
        {
            CORE_ASSERT(settings.roughness >= 0.0f);
            return { .soaks = settings.soaksIn ? 1.0f : 0.0f, .rises = settings.soaksIn && settings.isSea ? WaterNumbers::RISES : 0.0f, .roughness = settings.roughness, .foaming = settings.foam };
        }
    }

    void WaterSurface::startGrid(std::span<const float> ground, std::span<const Cell> cells, std::span<const Soil> soil)
    {
        mpGrid = std::make_unique<WaterGrid>();
        mpGrid->start(makeRules(*this, mWaves, mBigWave, mStep), ground, soil);
        mpTold = std::make_shared<std::vector<std::uint32_t>>(countCells() * 2);
        mpGrid->tell(makeRules(*this, mWaves, mBigWave, mStep), makeChanges(mSettings), *mpTold);
        cells.empty() ? hearAll() : tellStart(ground, cells);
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
        for (std::size_t i = 0; i < mNewSoil.size(); i++)
        {
            mpGrid->setSoil({ mNewSoilCorners[i] % mAcross / BLOCK, mNewSoilCorners[i] / mAcross / BLOCK }, mNewSoil[i]);
        }
        mNewBlocks.clear();
        mNewCorners.clear();
        mNewSoil.clear();
        mNewSoilCorners.clear();
        mpGrid->stir(mStirs, makeRules(*this, mWaves, mBigWave, mStep));
        mStirs.clear();
        CORE_ASSERT(mStirs.empty());
    }

    void WaterSurface::stepGrid(float seconds)
    {
        CORE_ASSERT(seconds > 0.0f && seconds <= mStep * 1.06f);
        const std::vector<Vector4> pours = listPours(seconds);
        std::array<Vector4, WaterNumbers::MOST_POURS> foams{};
        CORE_ASSERT(mFoamed.size() <= foams.size());
        std::transform(mFoamed.begin(), mFoamed.end(), foams.begin(), [](const Foamed& foamed) { return Vector4{ foamed.place.x, foamed.place.y, foamed.radius, foamed.amount }; });
        std::array<Vector4, MOST_CURRENTS> currents{};
        std::array<Vector4, MOST_CURRENTS> speeds{};
        listCurrents(seconds, currents, speeds);
        const float calmer = mMouth.radius > 0.0f ? std::min(0.0625f / mCell, 1.0f) : 1.0f; // Wide cells make steps of a river's bed, which it would foam over all the way
        WaterGrid::Changes changes = makeChanges(mSettings);
        changes.pours = pours;
        changes.foams = std::span<const Vector4>(foams).first(mFoamed.size());
        changes.currents = std::span<const Vector4>(currents).first(mCurrents.size());
        changes.currentSpeeds = speeds;
        changes.evens = mEvens;
        changes.foaming *= calmer;
        mpGrid->step(makeRules(*this, mWaves, mBigWave, seconds), changes);
        mPours.clear();
        mFoamed.clear();
        moveWaves(seconds);
    }

    void WaterSurface::updateGrid(float seconds)
    {
        const CostPart part("Water", CostPart::Of::PROCESSOR);
        CORE_ASSERT(mpGrid != nullptr);
        chooseTurns(seconds);
        if (mSentTurns != mpTurns->getVersion())
        {
            mpGrid->setTurns(mpTurns->getAwake());
            mpGrid->rest(mpTurns->getResting());
            mSentTurns = mpTurns->getVersion();
        }
        changeGrid();
        const Pace pace = findPace(seconds);
        const float whole = pace.step * (float)pace.steps;
        for (int i = 0; i < pace.steps; i++)
        {
            isAsleep() ? moveWaves(pace.step) : stepGrid(pace.step);
        }
        if (pace.steps <= 0 || isAsleep())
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
        mpTold = mpTold.use_count() == 1 ? mpTold : std::make_shared<std::vector<std::uint32_t>>(*mpTold);
        mpGrid->tell(rules, makeChanges(mSettings), *mpTold);
        hear(mpTurns->getAwake(), {});
    }
}
