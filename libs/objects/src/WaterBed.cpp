#include "WaterBed.h"

#include <algorithm>
#include <cmath>
#include <utility>

#include <core/Assert.h>
#include <cyclone/shapeQueries.h>
#include <engine/Conversions.h>
#include <engine/FrameCosts.h>
#include <engine/Parallel.h>

#include "WaterRiver.h"
#include "objects/Ground.h"
#include "objects/Water.h"
#include "objects/World.h"

namespace objects
{
    using engine::GroundArea;
    using engine::GroundPoint;
    using engine::LooseSand;
    using engine::Vector2;
    using engine::Vector3;
    using engine::WaterSurface;

    namespace
    {
        constexpr int BLOCK = WaterSurface::BLOCK;
        constexpr float LETS_THROUGH = 0.3f; // Metres between something and the ground until water flows under it freely
        constexpr float COMES_OUT = 0.06f; // Metres above it, once it rests
        constexpr float DEEP_RISES = 4.0f; // Seconds, so that it doesn't throw up all the water over it
        constexpr float WASHED = 0.03f; // Metres of water over something
        constexpr float STAYS_UNDER = 0.03f; // Metres below the water, for what moves, or that would climb its sides

        // How much of the water something so wide holds back as it moves: all of it where it's shallow
        float findShallow(float deep, float wide)
        {
            CORE_ASSERT(wide > 0.0f);
            const float share = std::clamp(1.5f - deep / wide, 0.0f, 1.0f);
            return share * share * (3.0f - 2.0f * share);
        }

        // How far any of a shape is from its middle at most, or none when it has no inside
        float findReach(const cyclone::Collider& collider)
        {
            switch (collider.type)
            {
            case cyclone::ColliderType::Sphere:
                return (float)static_cast<const cyclone::SphereCollider&>(collider).radius;
            case cyclone::ColliderType::Box:
                return (float)static_cast<const cyclone::BoxCollider&>(collider).halfSize.magnitude();
            case cyclone::ColliderType::Capsule:
                return (float)(static_cast<const cyclone::CapsuleCollider&>(collider).radius + static_cast<const cyclone::CapsuleCollider&>(collider).halfHeight);
            case cyclone::ColliderType::Convex:
            {
                float most = 0.0f;
                for (const cyclone::Vector3& corner : static_cast<const cyclone::ConvexCollider&>(collider).getVertices())
                {
                    most = std::max(most, (float)corner.magnitude());
                }
                return most;
            }
            case cyclone::ColliderType::Plane:
            case cyclone::ColliderType::Mesh:
                break;
            }
            CORE_ASSERT(collider.type == cyclone::ColliderType::Plane || collider.type == cyclone::ColliderType::Mesh);
            return 0.0f;
        }

        constexpr float MOVES = 0.0005f; // Metres
        constexpr float SHOWS = 0.004f; // As the water around it doesn't change by less
        constexpr float RAISES = 0.0005f;

        bool isSame(const cyclone::Matrix4& one, const cyclone::Matrix4& other, float slack)
        {
            CORE_ASSERT(std::isfinite((float)one.data[3]));
            return std::equal(std::begin(one.data), std::end(one.data), std::begin(other.data), [slack](cyclone::real a, cyclone::real b) { return std::abs(a - b) < (cyclone::real)slack; });
        }
    }

    std::vector<float> WaterBed::make(const Water& water, const engine::WaterSettings& settings, Vector3 middle)
    {
        clear();
        mMiddle = middle;
        mDepth = water.depth;
        mAcross = WaterSurface::countAcross(settings);
        mCell = WaterSurface::findCell(settings);
        const int blocks = mAcross / BLOCK;
        mOld.assign((std::size_t)blocks * (std::size_t)blocks, 0);
        lookAtGround(water);
        lookAtRivers(water);
        noteSand();
        noteStanding(water.getWorld(), nullptr, 0.0f);
        std::fill(mOld.begin(), mOld.end(), (std::uint8_t)0);
        std::vector<float> all((std::size_t)mAcross * (std::size_t)mAcross);
        engine::parallelFor(blocks * blocks, [this, &all, blocks](int first, int end)
        {
            for (int i = first; i < end; i++)
            {
                const GroundPoint block = { i % blocks, i / blocks };
                WaterSurface::Block heights{};
                measure(block, heights);
                for (int row = 0; row < BLOCK; row++)
                {
                    const std::size_t to = ((std::size_t)(block.z * BLOCK + row) * (std::size_t)mAcross) + (std::size_t)(block.x * BLOCK);
                    std::copy_n(heights.begin() + (std::ptrdiff_t)row * BLOCK, BLOCK, all.begin() + (std::ptrdiff_t)to);
                }
            }
        }, 4);
        CORE_ASSERT(mCell > 0.0f);
        mLow = all;
        return all;
    }

    void WaterBed::clear()
    {
        mpGround = nullptr;
        mGroundVersion = -1;
        mSandVersion = -1;
        mpRiver = nullptr;
        mInflows.clear();
        mRiverVersions.clear();
        mTiles.clear();
        mStanding.clear();
        mOld.clear();
        mAcross = 0;
        CORE_ASSERT(mStanding.empty());
    }

    void WaterBed::forget()
    {
        std::fill(mOld.begin(), mOld.end(), (std::uint8_t)1);
        CORE_ASSERT(mAcross == 0 || !mOld.empty());
    }

    void WaterBed::note(const GroundArea& blocks)
    {
        const int across = mAcross / BLOCK;
        for (int z = std::max(blocks.lowest.z, 0); z <= std::min(blocks.highest.z, across - 1); z++)
        {
            for (int x = std::max(blocks.lowest.x, 0); x <= std::min(blocks.highest.x, across - 1); x++)
            {
                mOld[(std::size_t)z * (std::size_t)across + (std::size_t)x] = 1;
            }
        }
        CORE_ASSERT(across > 0);
    }

    GroundArea WaterBed::findBlocks(Vector3 middle, float reach) const
    {
        const float wide = mCell * (float)BLOCK;
        const float half = 0.5f * (float)mAcross * mCell;
        const auto find = [wide, half](float at) { return (int)std::floor((std::clamp(at, -half - wide, half + wide) + half) / wide); };
        CORE_ASSERT(wide > 0.0f);
        const Vector3 from = middle - mMiddle;
        return { { find(from.x - reach), find(from.z - reach) }, { find(from.x + reach), find(from.z + reach) } };
    }

    Vector2 WaterBed::findPlace(int x, int z) const
    {
        const float middle = 0.5f * (float)(mAcross - 1);
        CORE_ASSERT(mAcross > 0);
        return { mMiddle.x + ((float)x - middle) * mCell, mMiddle.z + ((float)z - middle) * mCell };
    }

    std::vector<int> WaterBed::listVersions(const Water& water)
    {
        const std::vector<const Water*> inflows = water.listInflows();
        std::vector<int> versions(inflows.size());
        std::transform(inflows.begin(), inflows.end(), versions.begin(), [](const Water* pInflow) { return pInflow->getRiver().getVersion(); });
        CORE_ASSERT(versions.size() == inflows.size());
        return versions;
    }

    bool WaterBed::isOther(const Water& water) const
    {
        CORE_ASSERT(mAcross > 0);
        return (mpGround != nullptr && mpGround->getVersion() != mGroundVersion) || listVersions(water) != mRiverVersions;
    }

    void WaterBed::lookAtRivers(const Water& water)
    {
        mpRiver = water.getRiver().isRunning() ? &water.getRiver() : nullptr;
        mInflows.clear();
        std::vector<int> versions = listVersions(water);
        for (const Water* pInflow : water.listInflows())
        {
            mInflows.push_back(&pInflow->getRiver());
        }
        if (versions != mRiverVersions)
        {
            mRiverVersions = std::move(versions);
            forget();
        }
        CORE_ASSERT(mInflows.size() == mRiverVersions.size());
    }

    void WaterBed::keepRiversApart(GroundPoint block, WaterSurface::Block& heights) const
    {
        const Vector2 middle = findPlace(block.x * BLOCK + BLOCK / 2, block.z * BLOCK + BLOCK / 2);
        const float reach = mCell * (float)BLOCK;
        CORE_ASSERT(mCell > 0.0f);
        for (std::size_t i = 0; i < heights.size() && mpRiver != nullptr; i++)
        {
            heights[i] = mpRiver->wall(block.x * BLOCK + (int)i % BLOCK, block.z * BLOCK + (int)i / BLOCK, heights[i]);
        }
        for (const WaterRiver* pInflow : mInflows)
        {
            for (std::size_t i = 0; i < heights.size() && pInflow->isNear(middle, reach); i++)
            {
                const Vector2 place = findPlace(block.x * BLOCK + (int)i % BLOCK, block.z * BLOCK + (int)i / BLOCK);
                heights[i] = pInflow->dam(place, heights[i] + mMiddle.y) - mMiddle.y;
            }
        }
    }

    void WaterBed::lookAtGround(const Water& water)
    {
        const std::vector<const Ground*> grounds = Ground::listAll(water.getWorld());
        const Ground* pGround = water.getRiver().isRunning() ? water.getRiver().getGround() : Ground::findUnder(grounds, mMiddle);
        pGround = pGround == nullptr && !grounds.empty() ? grounds.front() : pGround;
        const Vector3 place = pGround != nullptr ? pGround->getObject().getWorldPosition() : Vector3{};
        const int version = pGround != nullptr ? pGround->getVersion() : -1;
        const bool isOther = pGround != mpGround || version != mGroundVersion || distance(place, mGroundPlace) > 0.0f;
        mpGround = pGround;
        mGroundVersion = version;
        mGroundPlace = place;
        isOther ? forget() : void();
        CORE_ASSERT(std::isfinite(place.y));
    }

    void WaterBed::noteSand()
    {
        const LooseSand* pSand = mpGround != nullptr ? mpGround->getSand() : nullptr;
        const int version = pSand != nullptr ? pSand->getVersion() : -1;
        if (version == mSandVersion)
        {
            return;
        }
        mSandVersion = version;
        const std::size_t count = pSand != nullptr ? pSand->getTileCount() : 0;
        const float wide = pSand != nullptr ? pSand->getCell() * (float)LooseSand::TILE : 0.0f;
        const auto noteTile = [this, wide](GroundPoint tile)
        {
            const Vector3 middle = mGroundPlace + Vector3{ ((float)tile.x + 0.5f) * wide, 0.0f, ((float)tile.z + 0.5f) * wide };
            note(findBlocks(middle, wide * 0.5f + mCell));
        };
        for (std::size_t i = count; i < mTiles.size(); i++)
        {
            wide > 0.0f ? noteTile(mTiles[i].place) : forget();
        }
        mTiles.resize(count);
        for (std::size_t i = 0; i < count; i++)
        {
            const LooseSand::TileView tile = pSand->getTile(i);
            if (mTiles[i].version == tile.looks && mTiles[i].place == tile.place)
            {
                continue;
            }
            mTiles[i].place == tile.place ? void() : noteTile(mTiles[i].place);
            noteTile(tile.place);
            mTiles[i] = { tile.place, tile.looks };
        }
        CORE_ASSERT(mTiles.size() == count);
    }

    void WaterBed::place(Standing& standing) const
    {
        const cyclone::Collider& collider = *standing.pCollider;
        standing.place = collider.transform;
        standing.columns.set(collider);
        standing.middle = engine::toEngine(collider.getAxis(3));
        standing.reach = findReach(collider);
        const cyclone::Vector3 spread = cyclone::ShapeQueries::findSpread(collider);
        standing.wide = std::max((float)(spread.x + spread.z), 0.01f);
        standing.blocks = findBlocks(standing.middle, standing.reach);
        float highest = -10000.0f; // The ground under it
        for (int i = 0; i < 5; i++)
        {
            const float away = i > 0 ? standing.reach * 0.7f : 0.0f;
            const Vector2 at = { standing.middle.x + (i % 2 == 0 ? -away : away), standing.middle.z + (i < 3 ? -away : away) };
            highest = std::max(highest, measureGround(at));
        }
        standing.isLow = (float)cyclone::ShapeQueries::findBottom(collider) - mMiddle.y < highest + LETS_THROUGH * 1.5f;
        CORE_ASSERT(standing.reach > 0.0f);
    }

    float WaterBed::findBlocked(float gap)
    {
        CORE_ASSERT(std::isfinite(gap));
        return 1.0f - std::clamp(gap / LETS_THROUGH, 0.0f, 1.0f);
    }

    float WaterBed::findLevel(const Standing& standing, const WaterSurface& water) const
    {
        constexpr int LOOKS = 8;
        float highest = -10000.0f;
        CORE_ASSERT(water.isStarted());
        for (int i = 0; i < LOOKS; i++)
        {
            const float turn = (float)i / (float)LOOKS * 6.2831853f;
            const float away = standing.reach + mCell * 3.0f;
            const Vector2 at = { standing.middle.x + std::cos(turn) * away, standing.middle.z + std::sin(turn) * away };
            const float depth = water.readAt({ at.x - mMiddle.x, at.y - mMiddle.z }).depth;
            highest = depth > 0.003f ? std::max(highest, measureGround(at) + depth) : highest;
        }
        return highest;
    }

    void WaterBed::noteStanding(const World& world, const WaterSurface* pWater, float seconds)
    {
        constexpr int TURNS = 3; // As the water around them can't tell a frame or two
        const float half = 0.5f * (float)mAcross * mCell;
        mLooks = (mLooks + 1) % TURNS;
        std::for_each(mStanding.begin(), mStanding.end(), [](Standing& standing) { standing.isSeen = false; });
        for (const cyclone::Collider* pCollider : world.getPhysics().colliders)
        {
            const Vector3 from = engine::toEngine(pCollider->getAxis(3)) - mMiddle;
            const float reach = pCollider->isTrigger ? 0.0f : findReach(*pCollider);
            if (reach <= 0.0f || std::max(std::abs(from.x), std::abs(from.z)) > half + reach)
            {
                continue;
            }
            std::vector<Standing>::iterator it = std::find_if(mStanding.begin(), mStanding.end(), [pCollider](const Standing& standing) { return standing.pCollider == pCollider; });
            const bool isNew = it == mStanding.end();
            if (isNew)
            {
                mStanding.push_back({ .pCollider = pCollider, .still = pWater == nullptr ? RESTS + RISES : 0.0f });
                it = mStanding.end() - 1;
            }
            it->isSeen = true;
            const bool hasMoved = isNew || !isSame(it->last, pCollider->transform, MOVES);
            it->last = hasMoved ? pCollider->transform : it->last;
            const bool wasRising = it->isRising();
            const bool wasLow = it->isLow && !isNew;
            it->still = hasMoved && pWater != nullptr ? 0.0f : it->still + seconds;
            it->isRaised = it->isRaised || wasRising;
            const bool isDue = isNew || (int)(it - mStanding.begin()) % TURNS == mLooks;
            if (isNew || (isDue && !isSame(it->place, pCollider->transform, SHOWS)))
            {
                const GroundArea before = it->blocks;
                place(*it);
                wasLow ? note(before) : void();
                it->isLow ? note(it->blocks) : void();
            }
            else if (isDue && it->isRaised && it->isLow)
            {
                it->isRaised = it->isRising();
                note(it->blocks);
            }
            pWater != nullptr && wasRising && it->isLow ? rise(*it, *pWater) : void();
        }
        for (const Standing& standing : mStanding)
        {
            standing.isSeen ? void() : note(standing.blocks);
        }
        std::erase_if(mStanding, [](const Standing& standing) { return !standing.isSeen; });
        CORE_ASSERT(half > 0.0f);
    }

    void WaterBed::rise(Standing& standing, const WaterSurface& water) const
    {
        const float level = findLevel(standing, water);
        const float shallow = findShallow(level - measureGround({ standing.middle.x, standing.middle.z }), standing.wide);
        standing.rises = standing.still <= 0.0f ? std::lerp(DEEP_RISES, RISES, shallow) : standing.rises;
        const float risen = std::clamp((standing.still - RESTS) / standing.rises, 0.0f, 1.0f);
        standing.share = std::max(shallow, risen);
        standing.highest = level + std::lerp(-STAYS_UNDER, COMES_OUT, risen);
        // Not as high as it is while a wave goes over it, or that would be thrown up
        const float top = (float)standing.columns.find((cyclone::real)standing.middle.x, (cyclone::real)standing.middle.z).highest - mMiddle.y;
        const float over = water.readAt({ standing.middle.x - mMiddle.x, standing.middle.z - mMiddle.z }).depth;
        standing.still = top > standing.highest && over > WASHED ? std::min(standing.still, RESTS + 0.95f * standing.rises) : standing.still;
        CORE_ASSERT(standing.share >= 0.0f && standing.share <= 1.0f);
    }

    float WaterBed::measureGround(Vector2 place) const
    {
        CORE_ASSERT(std::isfinite(place.x + place.y));
        if (mpGround == nullptr)
        {
            return -mDepth;
        }
        const float x = place.x - mGroundPlace.x;
        const float z = place.y - mGroundPlace.z;
        const LooseSand* pSand = mpGround->getSand();
        const float height = pSand != nullptr ? pSand->getHeightAt(x, z) : mpGround->getShaped().getHeightAt(x / mpGround->detail, z / mpGround->detail);
        return height + mGroundPlace.y - mMiddle.y;
    }

    void WaterBed::addStanding(const Standing& standing, GroundPoint block, WaterSurface::Block& heights) const
    {
        constexpr int LOOKS = 4; // In each cell, so that its sides aren't jagged
        const bool isRising = standing.isRising();
        CORE_ASSERT(standing.pCollider != nullptr);
        for (std::size_t i = 0; i < heights.size(); i++)
        {
            const Vector2 place = findPlace(block.x * BLOCK + (int)i % BLOCK, block.z * BLOCK + (int)i / BLOCK);
            if (std::max(std::abs(place.x - standing.middle.x), std::abs(place.y - standing.middle.z)) > standing.reach + mCell)
            {
                continue;
            }
            float raised = 0.0f;
            for (int j = 0; j < LOOKS; j++)
            {
                const float right = j % 2 == 0 ? -0.25f : 0.25f;
                const float down = j < LOOKS / 2 ? -0.25f : 0.25f;
                const cyclone::ShapeColumns::Column column = standing.columns.find((cyclone::real)(place.x + right * mCell), (cyclone::real)(place.y + down * mCell));
                const float top = (float)column.highest - mMiddle.y;
                const float under = (float)column.lowest - mMiddle.y;
                const float solid = column.isHit ? findBlocked(under - heights[i]) * standing.share : 0.0f;
                raised += std::max((isRising ? std::min(top, standing.highest) : top) - heights[i], 0.0f) * solid;
            }
            heights[i] += raised / (float)LOOKS;
        }
    }

    void WaterBed::measure(GroundPoint block, WaterSurface::Block& heights) const
    {
        for (std::size_t i = 0; i < heights.size(); i++)
        {
            heights[i] = measureGround(findPlace(block.x * BLOCK + (int)i % BLOCK, block.z * BLOCK + (int)i / BLOCK));
        }
        keepRiversApart(block, heights);
        for (const Standing& standing : mStanding)
        {
            const GroundArea& in = standing.blocks;
            if (block.x >= in.lowest.x && block.x <= in.highest.x && block.z >= in.lowest.z && block.z <= in.highest.z)
            {
                addStanding(standing, block, heights);
            }
        }
        CORE_ASSERT(std::isfinite(heights.front()));
    }

    bool WaterBed::isAsItWas(GroundPoint block, const WaterSurface::Block& heights) const
    {
        bool isSame = true;
        CORE_ASSERT(mLow.size() == (std::size_t)mAcross * (std::size_t)mAcross);
        for (std::size_t i = 0; i < heights.size() && isSame; i++)
        {
            isSame = std::abs(heights[i] - getHeight(block.x * BLOCK + (int)i % BLOCK, block.z * BLOCK + (int)i / BLOCK)) < RAISES;
        }
        return isSame;
    }

    void WaterBed::follow(const Water& water, WaterSurface& surface, float seconds)
    {
        CORE_ASSERT(surface.getAcross() == mAcross);
        CORE_ASSERT(seconds >= 0.0f);
        const engine::CostPart part("What water lies on", engine::CostPart::Of::PROCESSOR);
        lookAtGround(water);
        lookAtRivers(water);
        noteSand();
        noteStanding(water.getWorld(), &surface, seconds);
        const int blocks = mAcross / BLOCK;
        mTurn.clear();
        for (std::size_t i = 0; i < mOld.size() && mTurn.size() < WaterSurface::MOST_BLOCKS; i++)
        {
            const std::size_t which = (mNext + i) % mOld.size();
            if (mOld[which] != 0)
            {
                mOld[which] = 0;
                mTurn.push_back({ (int)which % blocks, (int)which / blocks });
            }
        }
        mNext = !mTurn.empty() ? (std::size_t)(mTurn.back().z * blocks + mTurn.back().x + 1) % mOld.size() : mNext;
        mHeights.resize(mTurn.size());
        engine::parallelFor((int)mTurn.size(), [this](int first, int end)
        {
            for (int i = first; i < end; i++)
            {
                measure(mTurn[(std::size_t)i], mHeights[(std::size_t)i]);
            }
        }, 4);
        for (std::size_t i = 0; i < mTurn.size(); i++)
        {
            if (isAsItWas(mTurn[i], mHeights[i]))
            {
                continue; // The water there can go on sleeping
            }
            surface.setGround(mTurn[i], mHeights[i]);
            for (int row = 0; row < BLOCK; row++)
            {
                const std::size_t to = ((std::size_t)(mTurn[i].z * BLOCK + row) * (std::size_t)mAcross) + (std::size_t)(mTurn[i].x * BLOCK);
                std::copy_n(mHeights[i].begin() + (std::ptrdiff_t)row * BLOCK, BLOCK, mLow.begin() + (std::ptrdiff_t)to);
            }
        }
    }
}
