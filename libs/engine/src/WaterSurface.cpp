#include "engine/WaterSurface.h"

#include "shaders/water_bed.comp.h"
#include "shaders/water_carry.comp.h"
#include "shaders/water_drift.comp.h"
#include "shaders/water_fill.comp.h"
#include "shaders/water_push.comp.h"
#include "shaders/water_start.comp.h"
#include "shaders/water_stir.comp.h"
#include "shaders/water_wet.comp.h"

#include <algorithm>
#include <cmath>
#include <numbers>
#include <numeric>
#include <utility>

#include "Halves.h"
#include "WaterGrid.h"
#include "WaterNumbers.h"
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
        constexpr std::uint32_t BYTE = 0xffu;
        // How high each of the sea's waves is next to the setting, how long it takes next to that, and where it starts
        constexpr std::array<Vector3, WaterSurface::WAVES> SWELL = { { { 0.33f, 1.0f, 0.0f }, { 0.2f, 0.843f, 2.4f }, { 0.133f, 0.714f, 4.8f }, { 0.08f, 0.6f, 0.9f }, { 0.167f, 1.186f, 3.3f }, { 0.053f, 0.5f, 5.7f } } };
        constexpr float BIG_WAVE_SHORTNESS = 1.6f; // Of its rise, a second
        constexpr float BIG_WAVE_FROM = 8.0f; // How far out it begins, in lengths of its rise
        constexpr float BIG_WAVE_RISES = 5.0f; // Until it's as high as it gets

        float wrapTurn(float turn)
        {
            constexpr float WHOLE = 2.0f * std::numbers::pi_v<float>;
            CORE_ASSERT(std::isfinite(turn));
            return turn - WHOLE * std::floor(turn / WHOLE);
        }
    }

    WaterSurface::WaterSurface() = default;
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
        }
        const std::array<const ComputeShader*, 8> all = { &mCarry, &mFill, &mPush, &mPlace, &mStart, &mSoak, &mFollow, &mStir };
        return std::all_of(all.begin(), all.end(), [](const ComputeShader* pShader) { return pShader->isLoaded(); });
    }

    bool WaterSurface::makeRoom(std::size_t cells)
    {
        CORE_ASSERT(cells > 0);
        if (mBed.getCount() != cells)
        {
            mCells = { ComputeBuffer(cells, sizeof(Cell)), ComputeBuffer(cells, sizeof(Cell)) };
            mBed = ComputeBuffer(cells, sizeof(float));
            mWet = ComputeBuffer(cells, sizeof(Vector2));
            mDrift = { ComputeBuffer(cells, sizeof(Vector4)), ComputeBuffer(cells, sizeof(Vector4)) };
            mTold = ComputeBuffer(cells, IN_TOLD * sizeof(std::uint32_t));
            mSquares = ComputeBuffer(MOST_BLOCKS * (std::size_t)BLOCK * BLOCK, sizeof(float));
            mCorners = ComputeBuffer(MOST_BLOCKS, sizeof(int));
            mStirring = ComputeBuffer(MOST_STIRS, sizeof(Stir));
        }
        const std::array<const ComputeBuffer*, 10> all = { mCells.data(), &mCells[1], mDrift.data(), &mDrift[1], &mBed, &mWet, &mTold, &mSquares, &mCorners, &mStirring };
        return std::all_of(all.begin(), all.end(), [](const ComputeBuffer* pBuffer) { return pBuffer->isLoaded(); });
    }

    bool WaterSurface::start(const WaterSettings& settings, std::span<const float> ground)
    {
        static_assert(sizeof(Cell) == 16);
        const int across = countAcross(settings);
        const std::size_t cells = (std::size_t)across * (std::size_t)across;
        const bool isPlain = settings.fineness == WaterDetail::PLAIN;
        clear();
        if (!CORE_ASSERT(ground.size() == cells) || (!isPlain && (!isPossible() || !load() || !makeRoom(cells))))
        {
            return false;
        }
        mStep = isPlain && findCell(settings) >= WIDE_CELL ? LONG_STEP : STEP;
        mAcross = across;
        mCell = findCell(settings);
        mSettings = settings;
        mSeaDepth = findSeaDepth(ground);
        arrangeWaves();
        if (isPlain)
        {
            startGrid(ground);
            return isStarted();
        }
        mBed.set(ground);
        tell(mStart);
        mStart.set("next", mCells[mNow]);
        mStart.set("wet", mWet);
        mStart.run((int)cells);
        // The processor knows as much already
        mpTold = std::make_shared<std::vector<std::uint32_t>>(cells * IN_TOLD);
        for (std::size_t i = 0; i < cells; i++)
        {
            const float depth = std::max(-ground[i], 0.0f);
            (*mpTold)[i * IN_TOLD] = toHalf(depth) | (depth > 0.0f ? BYTE << 16u : 0u);
        }
        hear();
        return isStarted();
    }

    void WaterSurface::clear()
    {
        mAcross = 0;
        mpGrid.reset();
        mNewBlocks.clear();
        mNewCorners.clear();
        mPours.clear();
        mStirs.clear();
        mFoamed.clear();
        mIsDriftNew = true;
        mTurn = 0.0f;
        mBigWave = {};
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

    void WaterSurface::arrangeWaves()
    {
        const float speed = std::sqrt(GRAVITY * std::min(mSeaDepth, getMostDepth()));
        const float period = std::max(mSettings.wavePeriod, 1.0f);
        for (std::size_t i = 0; i < WAVES; i++)
        {
            const float turning = 2.0f * std::numbers::pi_v<float> / (period * SWELL[i].y);
            const float height = mSettings.isSea ? mSettings.waveHeight * SWELL[i].x : 0.0f;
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

    void WaterSurface::sendGround()
    {
        if (mNewBlocks.empty())
        {
            return;
        }
        CORE_ASSERT(mNewBlocks.size() == mNewCorners.size());
        const std::span<const float> heights(mNewBlocks.front().data(), mNewBlocks.size() * mNewBlocks.front().size());
        mSquares.set(heights);
        mCorners.set(std::span<const int>(mNewCorners));
        mPlace.set("across", mAcross);
        mPlace.set("count", (int)mNewCorners.size());
        mPlace.set("squares", mSquares);
        mPlace.set("corners", mCorners);
        mPlace.set("bed", mBed);
        mPlace.run((int)heights.size());
        mNewBlocks.clear();
        mNewCorners.clear();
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
        if (mPours.size() < WaterNumbers::MOST_POURS)
        {
            const float wide = std::max(radius, mCell * 2.0f);
            // It gets shallower towards its edge, to a third of a cylinder in all
            mPours.push_back({ place, wide, cubicMetres * 3.0f / (std::numbers::pi_v<float> * wide * wide) });
        }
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
        mFollow.run((int)countCells());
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
        mBigWave = { 0.0f, shortness, -reach - BIG_WAVE_FROM / shortness, height };
    }

    float WaterSurface::findSwell(Vector2 place) const
    {
        CORE_ASSERT(std::isfinite(place.x + place.y));
        return findSwell(mWaves, mBigWave, dot(place, mSettings.way));
    }

    float WaterSurface::findSwell(std::span<const Vector4> waves, const Vector4& bigWave, float along)
    {
        CORE_ASSERT(std::isfinite(along));
        const float sum = std::accumulate(waves.begin(), waves.end(), 0.0f, [along](float all, const Vector4& wave) { return all + wave.x * std::cos(wave.y * along - wave.z); });
        const float steep = bigWave.x > 0.0f ? std::exp(-std::abs(bigWave.y * (along - bigWave.z))) : 0.0f;
        const float hump = 2.0f * steep / (1.0f + steep * steep);
        return sum + bigWave.x * hump * hump;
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
        shader.set("cells", getCells());
        shader.set("bed", mBed);
        shader.set("wet", mWet);
    }

    void WaterSurface::turnCells(ComputeShader& shader)
    {
        CORE_ASSERT(shader.isLoaded());
        tell(shader);
        shader.set("next", mCells[1 - mNow]);
        shader.run((int)countCells());
        mNow = 1 - mNow;
        CORE_ASSERT(mNow < mCells.size());
    }

    void WaterSurface::step(float seconds)
    {
        CORE_ASSERT(seconds > 0.0f && seconds <= STEP * 1.001f);
        mSeconds = seconds;
        turnCells(mCarry);
        std::array<Vector4, WaterNumbers::MOST_POURS> pours{};
        std::transform(mPours.begin(), mPours.end(), pours.begin(), [](const Pour& pour) { return Vector4{ pour.place.x, pour.place.y, pour.radius, pour.depth }; });
        mFill.set("pours", std::span<const Vector4>(pours));
        mFill.set("pourCount", (int)mPours.size());
        std::array<Vector4, WaterNumbers::MOST_POURS> foams{};
        std::transform(mFoamed.begin(), mFoamed.end(), foams.begin(), [](const Foamed& foamed) { return Vector4{ foamed.place.x, foamed.place.y, foamed.radius, foamed.amount }; });
        mFill.set("foams", std::span<const Vector4>(foams));
        mFill.set("foamCount", (int)mFoamed.size());
        mFill.set("drinks", mSettings.soaksIn ? WaterNumbers::DRINKS : 0.0f);
        mFill.set("rises", mSettings.soaksIn && mSettings.isSea ? WaterNumbers::RISES : 0.0f);
        turnCells(mFill);
        mPours.clear();
        mFoamed.clear();
        mPush.set("roughness", WaterNumbers::ROUGHNESS);
        mPush.set("foams", mSettings.foam);
        turnCells(mPush);
        moveWaves(seconds);
        CORE_ASSERT(mPours.empty());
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
        sendGround();
        sendStirs();
        const float whole = std::min(seconds, STEP * (float)MOST_STEPS);
        const int steps = std::clamp((int)std::ceil(whole / STEP - 0.001f), 0, MOST_STEPS);
        for (int i = 0; i < steps; i++)
        {
            step(std::min(whole / (float)steps, STEP));
        }
        if (steps > 0)
        {
            mSeconds = whole;
            tell(mSoak);
            mSoak.set("told", mTold);
            mSoak.run((int)countCells());
            drift(whole);
        }
        const CostPart hearing("Read back", CostPart::Of::PROCESSOR);
        // Into another one when the last is kept for going back to
        std::shared_ptr<std::vector<std::uint32_t>> pNews = mpTold.use_count() == 1 && !mIsLate ? mpTold : std::make_shared<std::vector<std::uint32_t>>(mpTold->size());
        if (mTold.take(std::span<std::uint32_t>(*pNews)) && !std::exchange(mIsLate, false))
        {
            mpTold = std::move(pNews);
            hear();
        }
        mSinceAsked += seconds;
        if (steps > 0 && mSinceAsked >= ASK_EVERY)
        {
            mTold.ask(0, countCells());
            mSinceAsked = 0.0f;
        }
    }

    void WaterSurface::hear()
    {
        CORE_ASSERT(mpTold != nullptr && mpTold->size() == countCells() * IN_TOLD);
        const int blocks = mAcross / BLOCK;
        mWetBlocks.assign((std::size_t)blocks * (std::size_t)blocks, 0);
        parallelFor(blocks, [this, blocks](int first, int end)
        {
            for (int i = first * blocks * BLOCK; i < end * blocks * BLOCK; i++) // A row of one block after the other
            {
                const std::uint32_t* pFirst = mpTold->data() + (std::size_t)i * BLOCK * IN_TOLD;
                std::uint32_t any = 0;
                for (std::size_t j = 0; j < BLOCK; j++)
                {
                    any |= pFirst[j * IN_TOLD] & LOW_HALF;
                }
                const int block = i / (blocks * BLOCK) * blocks + i % blocks;
                mWetBlocks[(std::size_t)block] |= any != 0 ? 1 : 0;
            }
        }, 8);
        mNews++;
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
        return { fromHalf(first & LOW_HALF), part(16u), { fromHalf(second & LOW_HALF), fromHalf(second >> 16u) }, part(24u) };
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
        hear();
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
