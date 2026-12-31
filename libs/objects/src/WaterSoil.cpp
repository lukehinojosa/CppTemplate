#include "WaterSoil.h"

#include <algorithm>
#include <cmath>
#include <functional>
#include <queue>
#include <utility>

#include <core/Assert.h>
#include <engine/Parallel.h>

#include "WaterBed.h"
#include "WaterRiver.h"
#include "objects/Ground.h"
#include "objects/Water.h"
#include "objects/World.h"

namespace objects
{
    using engine::GroundPoint;
    using engine::Vector2;
    using engine::Vector3;
    using engine::WaterSurface;

    namespace
    {
        constexpr int BLOCK = WaterSurface::BLOCK;
        constexpr int EDGE = 2; // Cells along its sides, where what gets there runs on
        constexpr float COVERED = 0.02f; // Metres that other water has to stand over the ground
        constexpr std::array<GroundPoint, 4> BESIDE = { { { 1, 0 }, { -1, 0 }, { 0, 1 }, { 0, -1 } } };
        constexpr float A_MINUTE = 6000.0f; // From centimetres a minute to metres a second
        constexpr float SEEPS_FROM = 0.3f; // Metres above a sea, up to where the ground is full of it from beneath
        constexpr float SEEPS_TO = 1.5f; // And from where it's as dry as anywhere
        constexpr float LEAST_DRUNK = 0.05f; // Next to dry ground, right beside the sea

        // How much a beach still drinks, so high above the sea
        float findRoom(float height)
        {
            CORE_ASSERT(SEEPS_TO > SEEPS_FROM);
            const float share = std::clamp((height - SEEPS_FROM) / (SEEPS_TO - SEEPS_FROM), 0.0f, 1.0f);
            return std::lerp(LEAST_DRUNK, 1.0f, share * share * (3.0f - 2.0f * share));
        }

        // The cell that a pond spreads from: the nearest one to its middle that's lower than its level, or less than 0
        int findDeep(std::span<const float> ground, int across)
        {
            const int middle = across / 2;
            int nearest = -1;
            int least = 0;
            CORE_ASSERT(across > 0);
            for (std::size_t i = 0; i < ground.size(); i++)
            {
                const int x = (int)i % across - middle;
                const int z = (int)i / across - middle;
                const int away = x * x + z * z;
                if (ground[i] < 0.0f && (nearest < 0 || away < least))
                {
                    nearest = (int)i;
                    least = away;
                }
            }
            return nearest;
        }
    }

    float WaterSoil::findBrim(std::span<const float> ground, int across, int from)
    {
        constexpr float RUNS_OFF = 0.15f; // Metres below its edge, where what gets past that is on its way down
        using Next = std::pair<float, int>;
        std::priority_queue<Next, std::vector<Next>, std::greater<Next>> next; // The lowest comes first, as water goes there first
        std::vector<std::uint8_t> isSeen(ground.size(), 0);
        float level = ground[(std::size_t)from];
        next.emplace(level, from);
        isSeen[(std::size_t)from] = 1;
        for (std::size_t i = 0; i < ground.size() && !next.empty() && level < 0.0f; i++)
        {
            const float height = next.top().first;
            const int at = next.top().second;
            const GroundPoint here = { at % across, at / across };
            const bool isAtSide = here.x == 0 || here.z == 0 || here.x == across - 1 || here.z == across - 1;
            next.pop();
            level = std::max(level, height);
            if (isAtSide && height < level - RUNS_OFF)
            {
                return level;
            }
            for (const GroundPoint& by : BESIDE)
            {
                const GroundPoint point = { here.x + by.x, here.z + by.z };
                const bool isThere = point.x >= 0 && point.z >= 0 && point.x < across && point.z < across;
                const std::size_t to = isThere ? (std::size_t)point.z * (std::size_t)across + (std::size_t)point.x : 0;
                if (isThere && isSeen[to] == 0)
                {
                    next.emplace(ground[to], (int)to);
                    isSeen[to] = 1;
                }
            }
        }
        CORE_ASSERT(!ground.empty());
        return 0.0f;
    }

    WaterSoil::Pond WaterSoil::findPond(std::span<const float> ground, int across)
    {
        Pond pond;
        pond.isIn.assign(ground.size(), 0);
        if (!CORE_ASSERT(across > 0) || !CORE_ASSERT(ground.size() == (std::size_t)across * (std::size_t)across))
        {
            return pond;
        }
        const int first = findDeep(ground, across);
        if (first < 0)
        {
            return pond;
        }
        pond.level = findBrim(ground, across, first);
        std::vector<int> reached = { first };
        pond.isIn[(std::size_t)first] = 1;
        for (std::size_t i = 0; i < reached.size(); i++) // Bounded: each cell is only added once
        {
            const GroundPoint here = { reached[i] % across, reached[i] / across };
            pond.bottom = std::min(pond.bottom, ground[(std::size_t)reached[i]]);
            for (const GroundPoint& by : BESIDE)
            {
                const GroundPoint next = { here.x + by.x, here.z + by.z };
                const bool isThere = next.x >= 0 && next.z >= 0 && next.x < across && next.z < across;
                const std::size_t at = isThere ? (std::size_t)next.z * (std::size_t)across + (std::size_t)next.x : 0;
                if (isThere && pond.isIn[at] == 0 && ground[at] < pond.level)
                {
                    pond.isIn[at] = 1;
                    reached.push_back((int)at);
                }
            }
        }
        return pond;
    }

    std::vector<WaterSurface::Cell> WaterSoil::fillPond(const Pond& pond, std::span<const float> ground, float full)
    {
        std::vector<WaterSurface::Cell> cells(ground.size());
        const float level = std::lerp(pond.bottom, pond.level, std::clamp(full, 0.0f, 1.0f));
        CORE_ASSERT(pond.isIn.size() == ground.size());
        CORE_ASSERT(pond.level >= pond.bottom);
        for (std::size_t i = 0; i < cells.size(); i++)
        {
            cells[i].depth = pond.isIn[i] != 0 ? std::max(level - ground[i], 0.0f) : 0.0f;
        }
        return cells;
    }

    WaterSoil::Asked WaterSoil::ask(const Water& water, const WaterBed& bed)
    {
        const Ground* pGround = bed.getGround();
        Asked asked = { .pGround = pGround, .calms = water.fastSoaksLess };
        if (pGround != nullptr)
        {
            asked.groundVersion = pGround->getVersion();
            asked.soaks = pGround->soaks;
        }
        for (const std::unique_ptr<GameObject>& pObject : water.getWorld().getObjects())
        {
            CORE_ASSERT(pObject != nullptr);
            const Water* pOther = pObject->get<Water>();
            // What runs into this one is kept apart by its bed
            if (pOther != nullptr && pOther != &water && pOther->isInUse() && pOther->isFlowing() && pOther->getRiver().getInto() != water.getId())
            {
                asked.others.push_back({ pOther->getId(), pOther->getSoil().getVersion() });
            }
        }
        return asked;
    }

    std::vector<WaterSurface::Soil> WaterSoil::make(const Water& water, const WaterBed& bed, std::span<const float> ground, std::span<const WaterSurface::Cell> cells, std::span<const std::uint8_t> isIn)
    {
        static int sLast = 0; // So no two are ever the same
        mAcross = (int)std::lround(std::sqrt((double)ground.size()));
        mVersion = ++sLast;
        mKinds.assign(ground.size(), Kind::DRINKS);
        CORE_ASSERT(cells.empty() || cells.size() == ground.size());
        CORE_ASSERT(isIn.empty() || isIn.size() == ground.size());
        const WaterRiver& river = water.getRiver();
        for (std::size_t i = 0; i < ground.size(); i++)
        {
            const int row = (int)i / mAcross;
            const int column = (int)i % mAcross;
            const bool isUnder = cells.empty() ? ground[i] < 0.0f : cells[i].depth > 0.0f || (river.isRunning() && river.isBed(column, row));
            const float bare = isUnder ? 0.0f : bed.measureGround(bed.findPlace(column, row));
            // Whatever stands in it may go away
            mKinds[i] = isUnder || (bare < 0.0f && ground[i] > bare + 0.01f) ? Kind::FULL : !isIn.empty() && isIn[i] != 0 ? Kind::EMPTY : Kind::DRINKS;
        }
        const int blocks = mAcross / BLOCK;
        mInto.assign((std::size_t)blocks * (std::size_t)blocks, Id{});
        mAsked = ask(water, bed);
        std::vector<WaterSurface::Soil> all(ground.size());
        engine::parallelFor(blocks * blocks, [this, &water, &bed, &all, blocks](int first, int end)
        {
            for (int i = first; i < end; i++)
            {
                const GroundPoint block = { i % blocks, i / blocks };
                WaterSurface::SoilBlock soil{};
                measure(water, bed, block, soil);
                for (int row = 0; row < BLOCK; row++)
                {
                    const std::size_t to = (std::size_t)(block.z * BLOCK + row) * (std::size_t)mAcross + (std::size_t)(block.x * BLOCK);
                    std::copy_n(soil.begin() + (std::ptrdiff_t)row * BLOCK, BLOCK, all.begin() + (std::ptrdiff_t)to);
                }
            }
        }, 4);
        mOld.assign(mInto.size(), 0);
        listPassing();
        return all;
    }

    Id WaterSoil::findOwner(std::span<const Water* const> near, Vector3 ground)
    {
        CORE_ASSERT(std::isfinite(ground.y));
        for (const Water* pOther : near)
        {
            float level = 0.0f;
            const bool isCovered = pOther->findStill(ground, level) && level > ground.y + COVERED;
            if (isCovered && pOther->getSoil().isOwn(pOther->getBed(), { ground.x, ground.z }))
            {
                return pOther->getId();
            }
        }
        return {};
    }

    void WaterSoil::measure(const Water& water, const WaterBed& bed, GroundPoint block, WaterSurface::SoilBlock& soil)
    {
        const std::size_t which = (std::size_t)block.z * (std::size_t)(mAcross / BLOCK) + (std::size_t)block.x;
        const Vector2 middle = bed.findPlace(block.x * BLOCK + BLOCK / 2, block.z * BLOCK + BLOCK / 2);
        const float reach = distance(middle, bed.findPlace(block.x * BLOCK - 1, block.z * BLOCK - 1));
        std::vector<const Water*> near;
        CORE_ASSERT(which < mInto.size());
        for (const Other& other : mAsked.others)
        {
            const Water* pOther = Water::findById(water.getWorld(), other.id);
            const Vector3 from = pOther != nullptr ? pOther->findMiddle() : Vector3{};
            const bool isNear = pOther != nullptr && std::max(std::abs(from.x - middle.x), std::abs(from.z - middle.y)) < pOther->findSize() * 0.5f + reach;
            isNear ? near.push_back(pOther) : void();
        }
        mInto[which] = {};
        const Vector3 level = water.findMiddle();
        const bool isBeach = water.isSea && !water.getRiver().isRunning();
        for (std::size_t i = 0; i < soil.size(); i++)
        {
            const int x = block.x * BLOCK + (int)i % BLOCK;
            const int z = block.z * BLOCK + (int)i / BLOCK;
            Kind& kind = mKinds[(std::size_t)z * (std::size_t)mAcross + (std::size_t)x];
            soil[i] = {};
            const Ground* pGround = bed.getGround();
            if (kind == Kind::FULL || pGround == nullptr)
            {
                continue;
            }
            const Vector2 place = bed.findPlace(x, z);
            const float height = bed.measureGround(place);
            const Id owner = near.empty() || kind == Kind::EMPTY ? Id{} : findOwner(near, { place.x, level.y + height, place.y });
            const bool isAtSide = !isBeach && kind != Kind::EMPTY && std::min({ x, z, mAcross - 1 - x, mAcross - 1 - z }) < EDGE;
            mInto[which] = owner.isNone() ? mInto[which] : owner;
            kind = isAtSide || !owner.isNone() ? Kind::PASSES : kind == Kind::EMPTY ? kind : Kind::DRINKS;
            const Ground::Soaking soaking = pGround->findSoaking({ place.x, 0.0f, place.y }, water.fastSoaksLess);
            const float room = isBeach ? findRoom(height) : 1.0f;
            soil[i] = kind == Kind::PASSES ? WaterSurface::Soil{ -PASSES, 0.0f } : WaterSurface::Soil{ soaking.speed * room / A_MINUTE, soaking.calms };
        }
    }

    void WaterSoil::listPassing()
    {
        const int blocks = mAcross / BLOCK;
        const std::vector<Passing> before = std::exchange(mPassing, {});
        CORE_ASSERT(mInto.size() == (std::size_t)blocks * (std::size_t)blocks);
        for (std::size_t i = 0; i < mInto.size(); i++)
        {
            if (mInto[i].isNone())
            {
                continue;
            }
            const GroundPoint block = { (int)i % blocks, (int)i / blocks };
            const std::vector<Passing>::const_iterator it = std::find_if(before.begin(), before.end(), [block](const Passing& passing) { return passing.block == block; });
            mPassing.push_back(it != before.end() ? *it : Passing{ .block = block });
            mPassing.back().into = mInto[i];
        }
        CORE_ASSERT(mPassing.size() <= mInto.size());
    }

    void WaterSoil::follow(const Water& water, const WaterBed& bed, WaterSurface& surface)
    {
        CORE_ASSERT(surface.getAcross() == mAcross);
        const int blocks = mAcross / BLOCK;
        if (Asked asked = ask(water, bed); !(asked == mAsked))
        {
            mAsked = std::move(asked);
            std::fill(mOld.begin(), mOld.end(), (std::uint8_t)1);
        }
        std::vector<int> turn;
        for (std::size_t i = 0; i < mOld.size() && turn.size() < WaterSurface::MOST_BLOCKS; i++)
        {
            mOld[i] != 0 ? turn.push_back((int)i) : void();
            mOld[i] = turn.empty() || turn.back() != (int)i ? mOld[i] : (std::uint8_t)0;
        }
        if (turn.empty())
        {
            return;
        }
        mSoil.resize(turn.size());
        engine::parallelFor((int)turn.size(), [this, &water, &bed, &turn, blocks](int first, int end)
        {
            for (int i = first; i < end; i++)
            {
                measure(water, bed, { turn[(std::size_t)i] % blocks, turn[(std::size_t)i] / blocks }, mSoil[(std::size_t)i]);
            }
        }, 4);
        for (std::size_t i = 0; i < turn.size(); i++)
        {
            surface.setSoil({ turn[i] % blocks, turn[i] / blocks }, mSoil[i]);
        }
        listPassing();
    }

    void WaterSoil::gather(const WaterSurface& surface, const WaterBed& bed, Passing& passing, float passed) const
    {
        const GroundPoint corner = { passing.block.x * BLOCK, passing.block.z * BLOCK };
        float deep = 0.0f;
        Vector2 sum{};
        CORE_ASSERT(passed >= 0.0f);
        for (int i = 0; i < BLOCK * BLOCK && surface.isWet(corner, BLOCK); i++)
        {
            const int x = corner.x + i % BLOCK;
            const int z = corner.z + i / BLOCK;
            const bool isPassing = mKinds[(std::size_t)z * (std::size_t)mAcross + (std::size_t)x] == Kind::PASSES;
            const float here = isPassing ? surface.read(x, z).depth : 0.0f;
            deep += here;
            sum += bed.findPlace(x, z) * here;
        }
        if (deep > 0.0f)
        {
            const float amount = deep * surface.getCell() * surface.getCell() * (1.0f - std::exp(-PASSES * passed));
            passing.place = passing.amount > 0.0f ? (passing.place * passing.amount + sum / deep * amount) / (passing.amount + amount) : sum / deep;
            passing.amount += amount;
        }
        CORE_ASSERT(std::isfinite(passing.amount));
    }

    void WaterSoil::pass(const Water& water, const WaterBed& bed, float passed)
    {
        constexpr std::size_t AT_ONCE = 3; // As each water takes only a few in a frame
        constexpr float LEAST = 0.0001f; // Cubic metres
        const WaterSurface& surface = water.getFlowing();
        CORE_ASSERT(surface.isStarted());
        std::for_each(mPassing.begin(), mPassing.end(), [this, &surface, &bed, passed](Passing& passing) { gather(surface, bed, passing, passed); });
        for (std::size_t i = 0; i < std::min(AT_ONCE, mPassing.size()); i++)
        {
            Passing& most = *std::max_element(mPassing.begin(), mPassing.end(), [](const Passing& a, const Passing& b) { return a.amount < b.amount; });
            Water* pInto = most.amount > LEAST ? Water::findById(water.getWorld(), most.into) : nullptr;
            if (pInto == nullptr)
            {
                break;
            }
            const float wide = std::max({ 0.4f, 3.0f * surface.getCell(), 3.0f * pInto->getFlowing().getCell() });
            pInto->pour({ most.place.x, 0.0f, most.place.y }, most.amount, wide);
            most.amount = 0.0f;
        }
    }

    void WaterSoil::clear()
    {
        std::for_each(mPassing.begin(), mPassing.end(), [](Passing& passing) { passing.amount = 0.0f; });
        CORE_ASSERT(mPassing.size() <= mInto.size());
    }

    bool WaterSoil::isOwn(const WaterBed& bed, Vector2 place) const
    {
        const Vector2 first = bed.findPlace(0, 0);
        const Vector2 apart = bed.findPlace(1, 1) - first;
        CORE_ASSERT(apart.x > 0.0f);
        const int x = (int)std::lround((place.x - first.x) / apart.x);
        const int z = (int)std::lround((place.y - first.y) / apart.y);
        return x >= 0 && z >= 0 && x < mAcross && z < mAcross && mKinds[(std::size_t)z * (std::size_t)mAcross + (std::size_t)x] <= Kind::EMPTY;
    }

    float WaterSoil::findSurplus(const WaterBed& bed, const WaterSurface& surface) const
    {
        constexpr int LOOKS = 64; // Each way
        constexpr float LEAST = 0.005f; // Metres deep
        const int apart = std::max(mAcross / LOOKS, 1);
        float sum = 0.0f;
        int count = 0;
        CORE_ASSERT(surface.getAcross() == mAcross);
        for (int i = 0; i < (mAcross / apart) * (mAcross / apart); i++)
        {
            const int x = i % (mAcross / apart) * apart + apart / 2;
            const int z = i / (mAcross / apart) * apart + apart / 2;
            const float depth = surface.read(x, z).depth;
            if (depth > LEAST && mKinds[(std::size_t)z * (std::size_t)mAcross + (std::size_t)x] == Kind::FULL)
            {
                sum += bed.getHeight(x, z) + depth;
                count++;
            }
        }
        CORE_ASSERT(std::isfinite(sum));
        return count > 0 ? sum / (float)count : 0.0f;
    }
}
