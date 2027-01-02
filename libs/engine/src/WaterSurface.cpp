#include "engine/WaterSurface.h"

#include "shaders/water_bed.comp.h"
#include "shaders/water_carry.comp.h"
#include "shaders/water_drift.comp.h"
#include "shaders/water_fill.comp.h"
#include "shaders/water_push.comp.h"
#include "shaders/water_aside.comp.h"
#include "shaders/water_rest.comp.h"
#include "shaders/water_start.comp.h"
#include "shaders/water_stir.comp.h"
#include "shaders/water_wet.comp.h"

#include <algorithm>
#include <cmath>
#include <numbers>
#include <numeric>
#include <tuple>
#include <utility>

#include "Halves.h"
#include "WaterGrid.h"
#include "WaterNumbers.h"
#include "WaterTurns.h"
#include "core/Assert.h"
#include "engine/FrameCosts.h"
#include "engine/Parallel.h"

namespace engine
{
    namespace
    {
        constexpr float GRAVITY = 9.81f;
        constexpr float WIDE_CELL = 0.15f; // Metres, from where on the processor can take
        constexpr float LONG_STEP = 1.0f / 60.0f; // so many seconds at once
        constexpr float ASK_EVERY = 0.03f; // Seconds between telling the processor
        constexpr float FILM = 0.003f; // Metres that leave all of a film behind, as in water_wet.comp.hlsl
        constexpr std::size_t IN_TOLD = 2; // Numbers for each cell
        constexpr std::uint32_t LOW_HALF = 0xffffu;
        constexpr std::uint32_t DEPTH = 0x7fffu;
        constexpr std::uint32_t RESTLESS = 0x8000u; // The bit next to that, as depths have no sign
        constexpr std::size_t IN_BLOCK = (std::size_t)WaterSurface::BLOCK * WaterSurface::BLOCK;
        constexpr std::uint32_t BYTE = 0xffu;
        // How high each of the sea's waves is next to the setting, how long it takes next to that, and where it starts
        constexpr std::array<Vector3, WaterSurface::WAVES> SWELL = { { { 0.33f, 1.0f, 0.0f }, { 0.2f, 0.843f, 2.4f }, { 0.133f, 0.714f, 4.8f }, { 0.08f, 0.6f, 0.9f }, { 0.167f, 1.186f, 3.3f }, { 0.053f, 0.5f, 5.7f } } };
        constexpr float MOST_SWELL = 0.45f; // Of how deep the sea is
        constexpr float MOST_BIG_WAVE = 0.78f;
        constexpr float BIG_WAVE_SHORTNESS = 1.6f; // Of its rise, a second
        constexpr float BIG_WAVE_FROM = 0.02f; // How far out it begins, in lengths of its rise
        constexpr float BIG_WAVE_RISES = 5.0f; // Until it's as high as it gets

        // Blocks as the numbers they're made of
        template<typename Block>
        std::span<const float> flatten(const std::vector<Block>& blocks)
        {
            static_assert(sizeof(Block) % sizeof(float) == 0);
            return { (const float*)blocks.data(), blocks.size() * sizeof(Block) / sizeof(float) };
        }

        float wrapTurn(float turn)
        {
            constexpr float WHOLE = 2.0f * std::numbers::pi_v<float>;
            CORE_ASSERT(std::isfinite(turn));
            return turn - WHOLE * std::floor(turn / WHOLE);
        }

        // How far ahead of a mouth it is, from 0 to 1, up to a little past its end
        float findPast(const WaterSurface::Mouth& mouth, Vector2 off, float cell)
        {
            const bool isNear = mouth.radius > 0.0f && mouth.half > 0.0f && length(off) < mouth.radius * 1.1f + 2.0f * cell;
            CORE_ASSERT(std::isfinite(off.x + off.y));
            return isNear ? std::clamp(dot(off, mouth.way) / (0.15f * mouth.radius), 0.0f, 1.0f) : 0.0f;
        }

        // Whether water that's at rest with some settings is with others too
        bool movesAlike(const WaterSettings& one, const WaterSettings& other)
        {
            const auto list = [](const WaterSettings& of) { return std::make_tuple(of.isSea, of.way.x, of.way.y, of.waveHeight, of.wavePeriod, of.soaksIn, of.keepsLevel, of.roughness); };
            CORE_ASSERT(one.size > 0.0f && other.size > 0.0f);
            return list(one) == list(other);
        }

        // As findFaded() in the shaders does
        float fade(const WaterSurface::Mouth& mouth, Vector2 off, float cell)
        {
            if (mouth.radius <= 0.0f || mouth.half <= 0.0f)
            {
                return 0.0f;
            }
            const float aside = std::abs(off.x * mouth.way.y - off.y * mouth.way.x) / mouth.half;
            const float beside = length(off) < mouth.radius ? std::clamp((aside - 0.85f) / 0.2f, 0.0f, 1.0f) : 0.0f;
            const float gone = std::max({ std::clamp(2.0f - 2.0f * length(off) / mouth.radius, 0.0f, 1.0f), beside, findPast(mouth, off, cell) });
            CORE_ASSERT(std::isfinite(gone));
            return gone * gone * (3.0f - 2.0f * gone);
        }
    }

    WaterSurface::WaterSurface() : mpTurns(std::make_unique<WaterTurns>())
    {
    }

    WaterSurface::~WaterSurface() = default;

    int WaterSurface::countAcross(const WaterSettings& settings)
    {
        const bool isPlain = settings.fineness == WaterDetail::PLAIN;
        const int most = isPlain ? MOST_PLAIN : settings.fineness == WaterDetail::HALF ? MOST_ACROSS / 2 : MOST_ACROSS;
        CORE_ASSERT(settings.size > 0.0f && settings.detail > 0.0f);
        const int blocks = (int)std::ceil(settings.size / settings.detail / (float)BLOCK - 0.001f);
        return std::clamp(blocks * BLOCK, isPlain ? LEAST_PLAIN : LEAST_ACROSS, most);
    }

    float WaterSurface::findCell(const WaterSettings& settings)
    {
        CORE_ASSERT(settings.size > 0.0f);
        return settings.size / (float)countAcross(settings);
    }

    float WaterSurface::getMostDepth() const
    {
        const float fastest = 0.6f * mCell / mStep; // For waves, or it wouldn't stay calm
        CORE_ASSERT(mCell > 0.0f);
        return fastest * fastest / GRAVITY;
    }

    Vector2 WaterSurface::findPlace(int x, int z) const
    {
        CORE_ASSERT(isStarted());
        const float middle = 0.5f * (float)(mAcross - 1);
        return { ((float)x - middle) * mCell, ((float)z - middle) * mCell };
    }

    bool WaterSurface::load()
    {
        CORE_ASSERT(isPossible());
        if (!mCarry.isLoaded())
        {
            mCarry = ComputeShader(shaders::WATER_CARRY_COMP);
            mFill = ComputeShader(shaders::WATER_FILL_COMP);
            mPush = ComputeShader(shaders::WATER_PUSH_COMP);
            mPlace = ComputeShader(shaders::WATER_BED_COMP);
            mStart = ComputeShader(shaders::WATER_START_COMP);
            mSoak = ComputeShader(shaders::WATER_WET_COMP);
            mFollow = ComputeShader(shaders::WATER_DRIFT_COMP);
            mStir = ComputeShader(shaders::WATER_STIR_COMP);
            mRest = ComputeShader(shaders::WATER_REST_COMP);
            mAside = ComputeShader(shaders::WATER_ASIDE_COMP);
        }
        const std::array<const ComputeShader*, 10> all = { &mCarry, &mFill, &mPush, &mPlace, &mStart, &mSoak, &mFollow, &mStir, &mRest, &mAside };
        return std::all_of(all.begin(), all.end(), [](const ComputeShader* pShader) { return pShader->isLoaded(); });
    }

    bool WaterSurface::makeRoom(std::size_t cells)
    {
        CORE_ASSERT(cells > 0);
        if (mBed.getCount() != cells)
        {
            mCells = { ComputeBuffer(cells, sizeof(Cell)), ComputeBuffer(cells, sizeof(Cell)) };
            mBed = ComputeBuffer(cells, sizeof(float));
            mSoil = ComputeBuffer(cells * 2, sizeof(float));
            mWet = ComputeBuffer(cells, sizeof(Vector2));
            mDrift = { ComputeBuffer(cells, sizeof(Vector4)), ComputeBuffer(cells, sizeof(Vector4)) };
            mTold = ComputeBuffer(cells, IN_TOLD * sizeof(std::uint32_t));
            mSquares = ComputeBuffer(MOST_BLOCKS * (std::size_t)BLOCK * BLOCK * 2, sizeof(float));
            mCorners = ComputeBuffer(MOST_BLOCKS, sizeof(int));
            mTallies = ComputeBuffer(MOST_BLOCKS * 3, sizeof(std::uint32_t));
            mStirring = ComputeBuffer(MOST_STIRS, sizeof(Stir));
            mTurns = ComputeBuffer(cells / IN_BLOCK * 2, sizeof(int));
            mAllTurns = ComputeBuffer(cells / IN_BLOCK * 2, sizeof(int));
            mResting = ComputeBuffer(cells / IN_BLOCK, sizeof(int));
        }
        const std::array<const ComputeBuffer*, 15> all = { mCells.data(), &mCells[1], mDrift.data(), &mDrift[1], &mBed, &mSoil, &mWet, &mTold, &mSquares, &mCorners, &mTallies, &mStirring, &mTurns, &mAllTurns, &mResting };
        return std::all_of(all.begin(), all.end(), [](const ComputeBuffer* pBuffer) { return pBuffer->isLoaded(); });
    }

    bool WaterSurface::start(const WaterSettings& settings, std::span<const float> ground, std::span<const Cell> cells, std::span<const Soil> soil)
    {
        static_assert(sizeof(Cell) == 16 && sizeof(Soil) == 8);
        const int across = countAcross(settings);
        const std::size_t count = (std::size_t)across * (std::size_t)across;
        const bool isPlain = settings.fineness == WaterDetail::PLAIN;
        clear();
        const bool isWhole = ground.size() == count && (cells.empty() || cells.size() == count) && (soil.empty() || soil.size() == count);
        if (!CORE_ASSERT(isWhole) || (!isPlain && (!isPossible() || !load() || !makeRoom(count))))
        {
            return false;
        }
        mStep = isPlain && findCell(settings) >= WIDE_CELL ? LONG_STEP : STEP;
        mAcross = across;
        mCell = findCell(settings);
        mSettings = settings;
        mSeaDepth = findSeaDepth(ground);
        arrangeWaves();
        mpTurns->start(mAcross / BLOCK);
        if (isPlain)
        {
            startGrid(ground, cells, soil);
            return isStarted();
        }
        mBed.set(ground);
        const std::vector<int> all = mpTurns->list();
        mAllTurns.set(std::span<const int>(all));
        mSentTurns = 0;
        const std::vector<float> none(soil.empty() ? count * 2 : 0);
        mSoil.set(soil.empty() ? std::span<const float>(none) : std::span<const float>(&soil.front().drinks, soil.size() * 2));
        tell(mStart);
        mStart.set("next", mCells[mNow]);
        mStart.set("wet", mWet);
        mStart.run((int)count);
        tellStart(ground, cells);
        return isStarted();
    }

    void WaterSurface::tellStart(std::span<const float> ground, std::span<const Cell> cells)
    {
        const std::size_t count = ground.size();
        CORE_ASSERT(count == countCells());
        mpTold = std::make_shared<std::vector<std::uint32_t>>(count * IN_TOLD);
        for (std::size_t i = 0; i < count; i++)
        {
            const Cell here = cells.empty() ? Cell{ .depth = std::max(-ground[i], 0.0f) } : cells[i];
            (*mpTold)[i * IN_TOLD] = toHalf(here.depth) | (here.depth > 0.0f ? BYTE << 16u : 0u);
            (*mpTold)[i * IN_TOLD + 1] = toSignedHalf(here.u) | ((std::uint32_t)toSignedHalf(here.w) << 16u);
        }
        if (!cells.empty())
        {
            std::vector<Vector2> wet(count);
            std::transform(cells.begin(), cells.end(), wet.begin(), [](const Cell& cell) { return Vector2{ cell.depth > 0.0f ? 1.0f : 0.0f, 0.0f }; });
            mpGrid != nullptr ? mpGrid->putBack(cells, wet) : mCells[mNow].set(cells);
            mpGrid != nullptr ? void() : mWet.set(std::span<const Vector2>(wet));
        }
        hearAll();
    }

    void WaterSurface::clear()
    {
        mAcross = 0;
        mpGrid.reset();
        mNewBlocks.clear();
        mNewCorners.clear();
        mNewSoil.clear();
        mNewSoilCorners.clear();
        mPours.clear();
        mStirs.clear();
        mFoamed.clear();
        mIsDriftNew = true;
        mFrame = 0.0f;
        mOwed = 0.0f;
        mSteps = 0;
        mTurn = 0.0f;
        mBigWave = {};
        mSprings.clear();
        mEvens = 0.0f;
        mCurrents.clear();
        mBeds.clear();
        mMouth = {};
        mpTold.reset();
        mWetBlocks.clear();
        mIsLate = true;
        CORE_ASSERT(!isStarted());
    }

    void WaterSurface::suit(const WaterSettings& settings)
    {
        CORE_ASSERT(isStarted());
        if (!CORE_ASSERT(countAcross(settings) == mAcross))
        {
            return;
        }
        !movesAlike(settings, mSettings) ? mpTurns->wakeAll() : void();
        mSettings = settings;
        arrangeWaves();
    }

    float WaterSurface::findSeaDepth(std::span<const float> ground) const
    {
        const int last = mAcross - 1;
        const Vector2 way = mSettings.way;
        const bool isAlongX = std::abs(way.x) > std::abs(way.y);
        const int edge = (isAlongX ? way.x : way.y) > 0.0f ? 0 : last;
        float sum = 0.0f;
        for (int i = 0; i < mAcross; i++)
        {
            const std::size_t at = isAlongX ? (std::size_t)i * (std::size_t)mAcross + (std::size_t)edge : (std::size_t)edge * (std::size_t)mAcross + (std::size_t)i;
            sum += std::max(-ground[at], 0.0f);
        }
        CORE_ASSERT(sum >= 0.0f);
        return std::clamp(sum / (float)mAcross, 0.3f, getMostDepth());
    }

    float WaterSurface::limitHeight(float height, float most) const
    {
        const float highest = most * mSeaDepth;
        CORE_ASSERT(height >= 0.0f && highest > 0.0f);
        return highest * std::tanh(height / highest);
    }

    void WaterSurface::arrangeWaves()
    {
        const float speed = std::sqrt(GRAVITY * std::min(mSeaDepth, getMostDepth()));
        const float period = std::max(mSettings.wavePeriod, 1.0f);
        for (std::size_t i = 0; i < WAVES; i++)
        {
            const float turning = 2.0f * std::numbers::pi_v<float> / (period * SWELL[i].y);
            const float height = mSettings.isSea ? limitHeight(mSettings.waveHeight, MOST_SWELL) * SWELL[i].x : 0.0f;
            const float now = mWaves[i].y > 0.0f ? mWaves[i].z : SWELL[i].z;
            mWaves[i] = { height, turning / speed, now, turning };
        }
        CORE_ASSERT(speed > 0.0f);
    }

    void WaterSurface::setGround(GroundPoint block, const Block& heights)
    {
        CORE_ASSERT(isStarted());
        const int most = mAcross / BLOCK;
        if (!CORE_ASSERT(block.x >= 0 && block.z >= 0 && block.x < most && block.z < most) || !CORE_ASSERT(mNewBlocks.size() < MOST_BLOCKS))
        {
            return;
        }
        mNewBlocks.push_back(heights);
        mNewCorners.push_back((block.z * mAcross + block.x) * BLOCK);
    }

    void WaterSurface::setSoil(GroundPoint block, const SoilBlock& soil)
    {
        CORE_ASSERT(isStarted());
        const int most = mAcross / BLOCK;
        if (!CORE_ASSERT(block.x >= 0 && block.z >= 0 && block.x < most && block.z < most) || !CORE_ASSERT(mNewSoil.size() < MOST_BLOCKS))
        {
            return;
        }
        mNewSoil.push_back(soil);
        mNewSoilCorners.push_back((block.z * mAcross + block.x) * BLOCK);
    }

    void WaterSurface::place(const ComputeBuffer& onto, std::span<const float> squares, std::span<const int> corners, int numbers)
    {
        if (corners.empty())
        {
            return;
        }
        CORE_ASSERT(numbers > 0);
        CORE_ASSERT(squares.size() == corners.size() * (std::size_t)(BLOCK * BLOCK * numbers));
        mSquares.set(squares);
        mCorners.set(corners);
        mPlace.set("across", mAcross);
        mPlace.set("count", (int)corners.size());
        mPlace.set("numbers", numbers);
        mPlace.set("squares", mSquares);
        mPlace.set("corners", mCorners);
        mPlace.set("placed", onto);
        mPlace.run((int)squares.size());
    }

    void WaterSurface::moveAside(std::span<const float> heights)
    {
        if (mNewCorners.empty())
        {
            return;
        }
        CORE_ASSERT(mNewCorners.size() <= MOST_BLOCKS);
        CORE_ASSERT(heights.size() == mNewCorners.size() * IN_BLOCK);
        const std::vector<std::uint32_t> none(mNewCorners.size() * 3, 0);
        mTallies.set(std::span<const std::uint32_t>(none));
        mSquares.set(heights);
        mCorners.set(std::span<const int>(mNewCorners));
        mAside.set("across", mAcross);
        mAside.set("count", (int)mNewCorners.size());
        mAside.set("squares", mSquares);
        mAside.set("corners", mCorners);
        mAside.set("bed", mBed);
        mAside.set("cells", mCells[mNow]);
        mAside.set("tallies", mTallies);
        for (const int isMoving : { 0, 1 })
        {
            mAside.set("isMoving", isMoving);
            mAside.run((int)heights.size());
        }
    }

    void WaterSurface::sendGround()
    {
        const std::span<const float> heights = flatten(mNewBlocks);
        moveAside(heights);
        place(mBed, heights, mNewCorners, 1);
        place(mSoil, flatten(mNewSoil), mNewSoilCorners, 2);
        mNewBlocks.clear();
        mNewCorners.clear();
        mNewSoil.clear();
        mNewSoilCorners.clear();
        CORE_ASSERT(mNewBlocks.empty());
    }

    void WaterSurface::stir(std::span<const Stir> stirs)
    {
        static_assert(sizeof(Stir) == 20);
        CORE_ASSERT(isStarted());
        const std::size_t room = MOST_STIRS - std::min(mStirs.size(), MOST_STIRS);
        CORE_ASSERT(stirs.size() <= room);
        const std::span<const Stir> fitting = stirs.first(std::min(stirs.size(), room));
        mStirs.insert(mStirs.end(), fitting.begin(), fitting.end());
    }

    void WaterSurface::sendStirs()
    {
        if (mStirs.empty())
        {
            return;
        }
        CORE_ASSERT(mStirs.size() <= MOST_STIRS);
        mStirring.set(std::span<const Stir>(mStirs));
        tell(mStir);
        mStir.set("stirCount", (int)mStirs.size());
        mStir.set("stirs", mStirring);
        mStir.set("stirred", mCells[mNow]);
        mStir.run((int)mStirs.size());
        mStirs.clear();
        CORE_ASSERT(mStirs.empty());
    }

    void WaterSurface::pour(Vector2 place, float cubicMetres, float radius)
    {
        CORE_ASSERT(std::isfinite(place.x + place.y + cubicMetres));
        CORE_ASSERT(radius > 0.0f);
        if (mPours.size() + MOST_SPRINGS < WaterNumbers::MOST_POURS) // The last ones are for springs
        {
            const float wide = std::max(radius, mCell * 2.0f);
            // It gets shallower towards its edge, to a third of a cylinder in all
            mPours.push_back({ place, wide, cubicMetres * 3.0f / (std::numbers::pi_v<float> * wide * wide) });
        }
    }

    std::vector<Vector4> WaterSurface::listPours(float seconds) const
    {
        std::vector<Vector4> pours(mPours.size());
        std::transform(mPours.begin(), mPours.end(), pours.begin(), [](const Pour& pour) { return Vector4{ pour.place.x, pour.place.y, pour.radius, pour.depth }; });
        for (const Spring& spring : mSprings)
        {
            const float wide = std::max(spring.radius, mCell * 2.0f);
            pours.push_back({ spring.place.x, spring.place.y, wide, spring.flow * seconds * 3.0f / (std::numbers::pi_v<float> * wide * wide) });
        }
        CORE_ASSERT(pours.size() <= WaterNumbers::MOST_POURS);
        return pours;
    }

    void WaterSurface::setSprings(std::vector<Spring> springs)
    {
        CORE_ASSERT(std::all_of(springs.begin(), springs.end(), [](const Spring& spring) { return spring.radius > 0.0f && std::isfinite(spring.flow); }));
        springs.resize(std::min(springs.size(), MOST_SPRINGS));
        mSprings = std::move(springs);
    }

    void WaterSurface::setCurrents(std::vector<Current> currents)
    {
        CORE_ASSERT(std::all_of(currents.begin(), currents.end(), [](const Current& current) { return current.radius > 0.0f; }));
        currents.resize(std::min(currents.size(), MOST_CURRENTS));
        mCurrents = std::move(currents);
    }

    void WaterSurface::listCurrents(float seconds, std::span<Vector4> places, std::span<Vector4> speeds) const
    {
        constexpr float TAKES = 0.08f; // How soon water goes along with it, a second. More would pile a pond up at its far side.
        CORE_ASSERT(places.size() >= mCurrents.size() && speeds.size() >= mCurrents.size());
        CORE_ASSERT(seconds >= 0.0f);
        const float share = 1.0f - std::exp(-TAKES * seconds);
        for (std::size_t i = 0; i < mCurrents.size(); i++)
        {
            const Current& current = mCurrents[i];
            places[i] = { current.place.x, current.place.y, current.radius, share };
            speeds[i] = { current.speed.x, current.speed.y, 0.0f, 0.0f };
        }
    }

    float WaterSurface::findMouth(Vector2 place) const
    {
        CORE_ASSERT(std::isfinite(place.x + place.y));
        return mMouth.radius > 0.0f ? std::clamp(2.0f - 2.0f * distance(place, mMouth.place) / mMouth.radius, 0.0f, 1.0f) : 0.0f;
    }

    float WaterSurface::findAhead(Vector2 place) const
    {
        CORE_ASSERT(std::isfinite(place.x + place.y));
        return findPast(mMouth, place - mMouth.place, mCell);
    }

    float WaterSurface::findFaded(Vector2 place) const
    {
        CORE_ASSERT(std::isfinite(place.x + place.y));
        if (mMouth.seen > 0.0f)
        {
            constexpr float FROM = 0.1f; // Of how far it's seen
            constexpr float TO = 0.35f;
            const Vector2 off = place - mMouth.lip;
            const float ahead = dot(off, mMouth.way);
            const float aside = std::abs(off.x * mMouth.way.y - off.y * mMouth.way.x) / std::max(mMouth.half, 0.01f);
            const bool isOver = ahead < mMouth.reach && ahead > -mMouth.half && aside < 2.0f;
            const float beside = std::clamp((aside - 0.8f) / 0.2f, 0.0f, 1.0f) * std::clamp(ahead / mMouth.half + 1.0f, 0.0f, 1.0f); // As it's in the air there
            const float past = isOver ? std::max(std::clamp((ahead / mMouth.seen - FROM) / (TO - FROM), 0.0f, 1.0f), beside) : 0.0f;
            return past * past * (3.0f - 2.0f * past);
        }
        return fade(mMouth, place - mMouth.place, mCell);
    }

    float WaterSurface::findCovered(Vector2 place) const
    {
        float covered = 0.0f;
        for (const Current& current : mCurrents)
        {
            const Vector2 off = place - current.place;
            const Mouth mouth = { .place = current.place, .radius = current.radius, .way = current.way, .half = current.half };
            covered = current.half > 0.0f && length(off) < current.radius ? std::max(covered, 1.0f - fade(mouth, off, mCell)) : covered;
        }
        CORE_ASSERT(covered >= 0.0f && covered <= 1.0f);
        return covered;
    }

    void WaterSurface::setBeds(std::vector<Bed> beds)
    {
        CORE_ASSERT(std::all_of(beds.begin(), beds.end(), [](const Bed& bed) { return bed.half > 0.0f; }));
        beds.resize(std::min(beds.size(), MOST_BEDS));
        mBeds = std::move(beds);
    }

    float WaterSurface::findUnder(Vector2 place, float apart) const
    {
        constexpr float UNDER = 5.0f;
        constexpr float WIDEST = 6.0f; // Metres that it takes to come up again beside it
        const float beside = std::clamp(apart, 0.5f, WIDEST);
        float under = 0.0f;
        CORE_ASSERT(std::isfinite(place.x + place.y) && apart >= 0.0f);
        for (const Bed& bed : mBeds)
        {
            const Vector2 way = bed.to - bed.from;
            const float share = std::clamp(dot(place - bed.from, way) / std::max(dot(way, way), 0.0001f), 0.0f, 1.0f);
            under = std::max(under, std::clamp(1.0f - (distance(place, bed.from + way * share) - bed.half - beside) / beside, 0.0f, 1.0f));
        }
        CORE_ASSERT(under >= 0.0f && under <= 1.0f);
        return UNDER * under;
    }

    void WaterSurface::foam(Vector2 place, float amount, float radius)
    {
        CORE_ASSERT(std::isfinite(place.x + place.y));
        CORE_ASSERT(amount >= 0.0f && radius > 0.0f);
        if (mFoamed.size() < WaterNumbers::MOST_POURS)
        {
            mFoamed.push_back({ place, std::max(radius, mCell), amount });
        }
    }

    void WaterSurface::drift(float seconds)
    {
        CORE_ASSERT(seconds > 0.0f);
        const float before = mTurn;
        mTurn = std::fmod(mTurn + seconds / TURN, 1024.0f);
        tell(mFollow);
        mFollow.set("startsFirst", mIsDriftNew || std::floor(before) != std::floor(mTurn) ? 1 : 0);
        mFollow.set("startsSecond", mIsDriftNew || std::floor(before + 0.5f) != std::floor(mTurn + 0.5f) ? 1 : 0);
        mFollow.set("before", mDrift[mDriftNow]);
        mFollow.set("drift", mDrift[1 - mDriftNow]);
        run(mFollow);
        mDriftNow = 1 - mDriftNow;
        mIsDriftNew = false;
        CORE_ASSERT(mDriftNow < mDrift.size());
    }

    void WaterSurface::sendWave(float height)
    {
        CORE_ASSERT(height >= 0.0f);
        const float speed = std::sqrt(GRAVITY * mSeaDepth);
        const float reach = 0.5f * mSettings.size * (std::abs(mSettings.way.x) + std::abs(mSettings.way.y));
        const float shortness = BIG_WAVE_SHORTNESS / speed;
        CORE_ASSERT(shortness > 0.0f);
        mBigWave = { 0.0f, shortness, -reach - BIG_WAVE_FROM / shortness, limitHeight(height, MOST_BIG_WAVE) };
    }

    float WaterSurface::findSwell(Vector2 place) const
    {
        CORE_ASSERT(std::isfinite(place.x + place.y));
        return findSwell(mWaves, mBigWave, mSettings.way, place);
    }

    float WaterSurface::getSlant(std::size_t wave)
    {
        constexpr std::array<float, WAVES> SLANTS = { 0.06f, -0.35f, 0.5f, -0.8f, 0.3f, 0.9f };
        return CORE_ASSERT(wave < WAVES) ? SLANTS[wave] : 0.0f;
    }

    Vector2 WaterSurface::bendBigWave(float aside)
    {
        CORE_ASSERT(std::isfinite(aside));
        return { 1.5f * std::sin(0.11f * aside) + 0.6f * std::sin(0.27f * aside + 2.0f), 0.82f + 0.18f * std::cos(0.09f * aside + 1.0f) };
    }

    float WaterSurface::findSwell(std::span<const Vector4, WAVES> waves, const Vector4& bigWave, Vector2 way, Vector2 place)
    {
        const float along = dot(place, way);
        const float aside = place.y * way.x - place.x * way.y;
        CORE_ASSERT(std::isfinite(along + aside));
        float sum = 0.0f;
        for (std::size_t i = 0; i < WAVES; i++)
        {
            sum += waves[i].x * std::cos(waves[i].y * (along + getSlant(i) * aside) - waves[i].z);
        }
        if (bigWave.x <= 0.0f)
        {
            return sum;
        }
        const Vector2 bent = bendBigWave(aside);
        const float steep = std::exp(-std::abs(bigWave.y * (along + bent.x - bigWave.z)));
        const float hump = 2.0f * steep / (1.0f + steep * steep);
        return sum + bigWave.x * bent.y * hump * hump;
    }

    void WaterSurface::moveWaves(float seconds)
    {
        CORE_ASSERT(seconds >= 0.0f);
        std::for_each(mWaves.begin(), mWaves.end(), [seconds](Vector4& wave) { wave.z = wrapTurn(wave.z + wave.w * seconds); });
        mBigWave.z += std::sqrt(GRAVITY * mSeaDepth) * seconds;
        // It rises on its way in, as one that was just there would be seen to come from nowhere
        const float reach = 0.5f * mSettings.size * (std::abs(mSettings.way.x) + std::abs(mSettings.way.y));
        const float risen = std::clamp((mBigWave.z + reach) * mBigWave.y + BIG_WAVE_FROM, 0.0f, BIG_WAVE_RISES) / BIG_WAVE_RISES;
        mBigWave.x = mBigWave.w * risen * risen * (3.0f - 2.0f * risen);
        mBigWave = mBigWave.z > mSettings.size * 8.0f ? Vector4{} : mBigWave;
        CORE_ASSERT(std::isfinite(mBigWave.z));
    }

    void WaterSurface::tell(ComputeShader& shader) const
    {
        CORE_ASSERT(isStarted());
        shader.set("across", mAcross);
        shader.set("cell", mCell);
        shader.set("mostSpeed", getMostSpeed());
        shader.set("mostDepth", getMostDepth());
        shader.set("way", mSettings.way);
        shader.set("isSea", mSettings.isSea ? 1 : 0);
        shader.set("seconds", mSeconds);
        shader.set("waves", std::span<const Vector4>(mWaves));
        shader.set("bigWave", mBigWave);
        shader.set("mouth", Vector4{ mMouth.place.x, mMouth.place.y, mMouth.radius, mMouth.level });
        shader.set("mouthWay", mMouth.way);
        shader.set("mouthHalf", mMouth.half);
        shader.set("mouthSpeed", mMouth.speed);
        shader.set("lip", Vector4{ mMouth.lip.x, mMouth.lip.y, mMouth.seen, mMouth.reach });
        shader.set("cells", getCells());
        shader.set("bed", mBed);
        shader.set("wet", mWet);
    }

    void WaterSurface::turnCells(ComputeShader& shader)
    {
        CORE_ASSERT(shader.isLoaded());
        tell(shader);
        shader.set("next", mCells[1 - mNow]);
        run(shader);
        mNow = 1 - mNow;
        CORE_ASSERT(mNow < mCells.size());
    }

    void WaterSurface::step(float seconds)
    {
        CORE_ASSERT(seconds > 0.0f && seconds <= STEP * 1.06f);
        mSeconds = seconds;
        turnCells(mCarry);
        std::vector<Vector4> pours = listPours(seconds);
        mFill.set("pourCount", (int)pours.size());
        pours.resize(WaterNumbers::MOST_POURS);
        mFill.set("pours", std::span<const Vector4>(pours));
        std::array<Vector4, WaterNumbers::MOST_POURS> foams{};
        std::transform(mFoamed.begin(), mFoamed.end(), foams.begin(), [](const Foamed& foamed) { return Vector4{ foamed.place.x, foamed.place.y, foamed.radius, foamed.amount }; });
        mFill.set("foams", std::span<const Vector4>(foams));
        mFill.set("foamCount", (int)mFoamed.size());
        std::array<Vector4, MOST_CURRENTS> currents{};
        std::array<Vector4, MOST_CURRENTS> speeds{};
        listCurrents(seconds, currents, speeds);
        mFill.set("currents", std::span<const Vector4>(currents));
        mFill.set("currentSpeeds", std::span<const Vector4>(speeds));
        mFill.set("soil", mSoil);
        mFill.set("soaks", mSettings.soaksIn ? 1.0f : 0.0f);
        mFill.set("evens", mEvens);
        mFill.set("rises", mSettings.soaksIn && mSettings.isSea ? WaterNumbers::RISES : 0.0f);
        turnCells(mFill);
        mPours.clear();
        mFoamed.clear();
        mPush.set("roughness", mSettings.roughness);
        mPush.set("foams", mSettings.foam);
        turnCells(mPush);
        moveWaves(seconds);
        CORE_ASSERT(mPours.empty());
    }

    WaterSurface::Pace WaterSurface::findPace(float seconds)
    {
        constexpr float MOST = STEP * (float)MOST_STEPS;
        constexpr float FOLLOWS = 0.03f; // Of how far it's off, each frame
        constexpr float LONGER = 1.05f; // A step may be, so that a little doesn't take another one
        CORE_ASSERT(seconds >= 0.0f);
        if (seconds <= 0.0f)
        {
            return {};
        }
        const float frame = std::min(seconds, MOST);
        mFrame = mFrame > 0.0f ? std::lerp(mFrame, frame, FOLLOWS) : frame;
        mOwed = std::min(mOwed + frame, 2.0f * MOST);
        const float whole = std::clamp(std::lerp(mFrame, mOwed, FOLLOWS), 0.0f, MOST);
        mOwed -= whole;
        const int least = std::max((int)std::ceil(whole / (mStep * LONGER) - 0.001f), 1);
        const bool isEnough = mSteps > least && whole <= mStep * 1.01f * (float)(mSteps - 1);
        mSteps = mSteps > least && !isEnough ? mSteps : least; // Not back and forth between two numbers of them
        CORE_ASSERT(mSteps <= MOST_STEPS);
        return { mSteps, whole / (float)mSteps };
    }

    void WaterSurface::update(float seconds)
    {
        if (!CORE_ASSERT(isStarted()) || !CORE_ASSERT(seconds >= 0.0f))
        {
            return;
        }
        if (mpGrid != nullptr)
        {
            updateGrid(seconds);
            return;
        }
        const CostPart part("Water");
        chooseTurns(seconds);
        rest();
        sendTurns();
        sendGround();
        sendStirs();
        const Pace pace = findPace(seconds);
        const int steps = pace.steps;
        const float whole = pace.step * (float)steps;
        const bool isGoing = steps > 0 && !isAsleep();
        for (int i = 0; i < steps; i++)
        {
            isGoing ? step(pace.step) : moveWaves(pace.step);
        }
        if (isGoing)
        {
            mSeconds = whole;
            tell(mSoak);
            mSoak.set("told", mTold);
            mSoak.set("seeps", mSettings.isSea || mSettings.keepsLevel ? 1 : 0);
            mSoak.set("keepsLevel", mSettings.keepsLevel ? 1 : 0);
            mSoak.set("soil", mSoil);
            mSoak.set("soaks", mSettings.soaksIn ? 1.0f : 0.0f);
            mSoak.set("rises", mSettings.soaksIn && mSettings.isSea ? WaterNumbers::RISES : 0.0f);
            run(mSoak);
            drift(whole);
        }
        const CostPart hearing("Read back", CostPart::Of::PROCESSOR);
        takeNews();
        mSinceAsked += seconds;
        if (isGoing && mSinceAsked >= ASK_EVERY && !mTold.isOnItsWay())
        {
            mAsked.assign(mpTurns->getAwake().begin(), mpTurns->getAwake().end());
            mTold.ask(0, mAsked.size() * IN_BLOCK);
            mSinceAsked = 0.0f;
        }
    }

    void WaterSurface::takeNews()
    {
        mHeard.resize(mAsked.size() * IN_BLOCK * IN_TOLD);
        if (mHeard.empty() || !mTold.take(std::span<std::uint32_t>(mHeard)) || std::exchange(mIsLate, false))
        {
            return;
        }
        // Into another one when the last is kept for going back to
        mpTold = mpTold.use_count() == 1 ? mpTold : std::make_shared<std::vector<std::uint32_t>>(*mpTold);
        CORE_ASSERT(mpTold->size() == countCells() * IN_TOLD);
        hear(mAsked, mHeard);
    }

    void WaterSurface::hearAll()
    {
        const int blocks = mAcross / BLOCK;
        CORE_ASSERT(mpTold != nullptr && mpTold->size() == countCells() * IN_TOLD);
        mWetBlocks.assign((std::size_t)blocks * (std::size_t)blocks, 0);
        std::vector<int> all(mWetBlocks.size());
        std::iota(all.begin(), all.end(), 0);
        hear(all, {});
    }

    // With fresh ones, those come one block after the other and are put where they belong first
    void WaterSurface::hear(std::span<const int> blocks, std::span<const std::uint32_t> fresh)
    {
        CORE_ASSERT(mpTold != nullptr && mpTold->size() == countCells() * IN_TOLD);
        mIsRestless.assign(blocks.size(), 0);
        CORE_ASSERT(fresh.empty() || fresh.size() == blocks.size() * IN_BLOCK * IN_TOLD);
        parallelFor((int)blocks.size(), [this, blocks, fresh](int first, int end)
        {
            const int across = mAcross / BLOCK;
            for (int i = first; i < end; i++)
            {
                const int block = blocks[(std::size_t)i];
                const std::size_t corner = (std::size_t)(block / across * mAcross + block % across) * BLOCK;
                std::uint32_t any = 0;
                for (std::size_t row = 0; row < BLOCK; row++)
                {
                    std::uint32_t* const pRow = mpTold->data() + (corner + row * (std::size_t)mAcross) * IN_TOLD;
                    if (!fresh.empty())
                    {
                        std::copy_n(fresh.data() + ((std::size_t)i * IN_BLOCK + row * BLOCK) * IN_TOLD, BLOCK * IN_TOLD, pRow);
                    }
                    for (std::size_t j = 0; j < BLOCK; j++)
                    {
                        any |= pRow[j * IN_TOLD];
                    }
                }
                mWetBlocks[(std::size_t)block] = (any & DEPTH) != 0 ? 1 : 0;
                mIsRestless[(std::size_t)i] = (any & RESTLESS) != 0 ? 1 : 0;
            }
        }, 64);
        for (std::size_t i = 0; i < blocks.size(); i++)
        {
            mIsRestless[i] != 0 ? mpTurns->wake(blocks[i]) : void();
        }
        mNews++;
    }

    bool WaterSurface::isAsleep() const
    {
        CORE_ASSERT(isStarted());
        return mpTurns->getAwake().empty();
    }

    float WaterSurface::findAwake() const
    {
        CORE_ASSERT(isStarted());
        return (float)(mpTurns->getAwake().size() * IN_BLOCK) / (float)countCells();
    }

    int WaterSurface::getTurnsVersion() const
    {
        CORE_ASSERT(mpTurns != nullptr);
        return mpTurns->getVersion();
    }

    void WaterSurface::run(ComputeShader& shader, bool isForAll) const
    {
        const std::size_t count = isForAll ? countCells() : mpTurns->getAwake().size() * IN_BLOCK;
        CORE_ASSERT(shader.isLoaded() && mpGrid == nullptr);
        shader.set("turns", isForAll ? mAllTurns : mTurns);
        count > 0 ? shader.run((int)count) : void();
    }

    void WaterSurface::wakeSources()
    {
        const auto wakeAround = [this](Vector2 place, float radius)
        {
            const float middle = 0.5f * (float)mAcross;
            mpTurns->wakeAround(place / mCell + Vector2{ middle, middle }, std::max(radius / mCell, 2.0f));
        };
        std::for_each(mPours.begin(), mPours.end(), [wakeAround](const Pour& pour) { wakeAround(pour.place, pour.radius); });
        std::for_each(mFoamed.begin(), mFoamed.end(), [wakeAround](const Foamed& foamed) { wakeAround(foamed.place, foamed.radius); });
        std::for_each(mSprings.begin(), mSprings.end(), [wakeAround](const Spring& spring) { spring.flow != 0.0f ? wakeAround(spring.place, spring.radius) : void(); });
        std::for_each(mCurrents.begin(), mCurrents.end(), [wakeAround](const Current& current) { wakeAround(current.place, current.radius); });
        mMouth.radius > 0.0f ? wakeAround(mMouth.place, mMouth.radius * 1.1f) : void();
        const bool hasWaves = mSettings.isSea && (mBigWave.w > 0.0f || std::any_of(mWaves.begin(), mWaves.end(), [](const Vector4& wave) { return wave.x > 0.0f; }));
        hasWaves ? mpTurns->wakeEdges() : void();
        CORE_ASSERT(mCell > 0.0f);
    }

    void WaterSurface::chooseTurns(float seconds)
    {
        const int across = mAcross / BLOCK;
        const auto wakeCell = [this, across](int cell) { mpTurns->wake(cell / mAcross / BLOCK * across + cell % mAcross / BLOCK); };
        CORE_ASSERT(across > 0);
        std::for_each(mNewCorners.begin(), mNewCorners.end(), wakeCell);
        std::for_each(mNewSoilCorners.begin(), mNewSoilCorners.end(), wakeCell);
        std::for_each(mStirs.begin(), mStirs.end(), [wakeCell](const Stir& stir) { wakeCell(stir.at); });
        wakeSources();
        for (std::size_t i = 0; i < mWetBlocks.size() && mEvens != 0.0f; i++)
        {
            mWetBlocks[i] != 0 ? mpTurns->wake((int)i) : void();
        }
        mpTurns->pass(seconds);
        CORE_ASSERT(mWetBlocks.size() == (std::size_t)across * (std::size_t)across);
    }

    void WaterSurface::rest()
    {
        const std::span<const int> resting = mpTurns->getResting();
        if (resting.empty())
        {
            return;
        }
        CORE_ASSERT(mRest.isLoaded());
        CORE_ASSERT(resting.size() <= mResting.getCount());
        mResting.set(resting);
        mRest.set("across", mAcross);
        mRest.set("resting", mResting);
        mRest.set("cells", mCells[mNow]);
        mRest.set("next", mCells[1 - mNow]);
        mRest.set("drift", mDrift[mDriftNow]);
        mRest.set("before", mDrift[1 - mDriftNow]);
        mRest.run((int)(resting.size() * IN_BLOCK));
    }

    void WaterSurface::sendTurns()
    {
        if (mSentTurns == mpTurns->getVersion())
        {
            return;
        }
        const std::vector<int> all = mpTurns->list();
        CORE_ASSERT(all.size() <= mTurns.getCount());
        mTurns.set(std::span<const int>(all));
        mSentTurns = mpTurns->getVersion();
    }

    bool WaterSurface::isWet(GroundPoint corner, int side) const
    {
        const int blocks = mAcross / BLOCK;
        const auto clip = [blocks](int cell) { return std::clamp(cell, 0, blocks - 1); };
        CORE_ASSERT(isStarted());
        CORE_ASSERT(side > 0);
        const GroundPoint low = { clip(corner.x / BLOCK - 1), clip(corner.z / BLOCK - 1) };
        const GroundPoint high = { clip((corner.x + side - 1) / BLOCK + 1), clip((corner.z + side - 1) / BLOCK + 1) };
        for (int z = low.z; z <= high.z; z++)
        {
            for (int x = low.x; x <= high.x; x++)
            {
                if (mWetBlocks[(std::size_t)z * (std::size_t)blocks + (std::size_t)x] != 0)
                {
                    return true;
                }
            }
        }
        return false;
    }

    WaterSurface::Spot WaterSurface::read(int x, int z) const
    {
        if (!isStarted() || mpTold == nullptr || x < 0 || z < 0 || x >= mAcross || z >= mAcross)
        {
            return {};
        }
        const std::size_t at = ((std::size_t)z * (std::size_t)mAcross + (std::size_t)x) * IN_TOLD;
        const std::uint32_t first = (*mpTold)[at];
        const std::uint32_t second = (*mpTold)[at + 1];
        CORE_ASSERT(at + 1 < mpTold->size());
        const auto part = [first](std::uint32_t from) { return (float)((first >> from) & BYTE) / 255.0f; };
        return { fromHalf(first & DEPTH), part(16u), { fromHalf(second & LOW_HALF), fromHalf(second >> 16u) }, part(24u) };
    }

    WaterSurface::Spot WaterSurface::readAt(Vector2 place) const
    {
        const float middle = 0.5f * (float)(mAcross - 1);
        CORE_ASSERT(std::isfinite(place.x + place.y));
        const float x = std::clamp(place.x / mCell + middle, -2.0f, (float)mAcross + 1.0f);
        const float z = std::clamp(place.y / mCell + middle, -2.0f, (float)mAcross + 1.0f);
        const GroundPoint low = { (int)std::floor(x), (int)std::floor(z) };
        const Vector2 past = { x - (float)low.x, z - (float)low.z };
        Spot spot;
        for (int i = 0; i < 4; i++)
        {
            const Spot corner = read(low.x + i % 2, low.z + i / 2);
            const float share = (i % 2 == 0 ? 1.0f - past.x : past.x) * (i / 2 == 0 ? 1.0f - past.y : past.y);
            spot.depth += corner.depth * share;
            spot.damp += corner.damp * share;
            spot.flow += corner.flow * share;
            spot.foam += corner.foam * share;
        }
        return spot;
    }

    void WaterSurface::putBack(const Kept& kept)
    {
        if (!isStarted() || kept.pTold == nullptr || kept.pTold->size() != countCells() * IN_TOLD)
        {
            return;
        }
        mpTold = std::make_shared<std::vector<std::uint32_t>>(*kept.pTold);
        mWaves = kept.waves;
        mBigWave = kept.bigWave;
        std::vector<Cell> cells(countCells());
        std::vector<Vector2> wet(countCells());
        for (std::size_t i = 0; i < cells.size(); i++)
        {
            const Spot here = read((int)i % mAcross, (int)i / mAcross);
            cells[i] = { here.depth, here.flow.x, here.flow.y, here.foam };
            wet[i] = { here.damp, std::min(here.depth / FILM, 1.0f) };
        }
        if (mpGrid != nullptr)
        {
            mpGrid->putBack(cells, wet);
        }
        else
        {
            mCells[mNow].set(std::span<const Cell>(cells));
            mWet.set(std::span<const Vector2>(wet));
        }
        mIsLate = true;
        mIsDriftNew = true;
        mpTurns->wakeAll();
        hearAll();
        CORE_ASSERT(mpTold != nullptr);
    }

    bool WaterSurface::readAll(std::span<Cell> cells)
    {
        CORE_ASSERT(cells.size() == countCells());
        if (mpGrid != nullptr)
        {
            mpGrid->readAll(cells);
            return true;
        }
        return isStarted() && mCells[mNow].read(cells);
    }
}
