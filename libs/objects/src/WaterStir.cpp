#include "WaterStir.h"

#include <algorithm>
#include <cmath>
#include <utility>

#include <core/Assert.h>
#include <cyclone/shapeQueries.h>
#include <engine/Conversions.h>
#include <engine/FrameCosts.h>

#include "WaterRiver.h"
#include "objects/GameObject.h"
#include "objects/Water.h"

namespace objects
{
    using engine::GroundArea;
    using engine::Vector2;
    using engine::Vector3;
    using engine::WaterSurface;

    namespace
    {
        constexpr int MARGIN = 2; // Cells around it
        constexpr int MOST_CELLS = 9216; // For one thing
        constexpr float MOST_RISE = 0.25f; // Metres in a frame
        constexpr float DRAGS = 8.0f; // How soon water goes along with what's in it, a second

        // How much of a column in water lifts the surface: all of it where it's shallow, while deep down water goes around
        // things rather than up, the more so the smaller they are. All are metres, with the column's ends from the ground up.
        float findLift(float lowest, float highest, float deep, float wide)
        {
            constexpr float MOST = 20.0f;
            CORE_ASSERT(wide > 0.0f && highest >= lowest);
            const float all = std::min(deep / wide, MOST);
            const auto find = [all, deep, wide](float height) { return std::sinh(std::clamp(all - (deep - height) / wide, 0.0f, all)); };
            return wide * (find(highest) - find(lowest)) / std::cosh(all);
        }
    }

    float WaterStir::Taken::read(int x, int z) const
    {
        if (x < cells.lowest.x || z < cells.lowest.z || x > cells.highest.x || z > cells.highest.z)
        {
            return 0.0f;
        }
        const std::size_t at = (std::size_t)(z - cells.lowest.z) * (std::size_t)(cells.highest.x - cells.lowest.x + 1) + (std::size_t)(x - cells.lowest.x);
        CORE_ASSERT(at < depths.size());
        return depths[at];
    }

    void WaterStir::clear()
    {
        mMovers.clear();
        mStirs.clear();
        mAcross = 0;
        CORE_ASSERT(mMovers.empty());
    }

    void WaterStir::soften(Taken& taken)
    {
        const int wide = taken.cells.highest.x - taken.cells.lowest.x + 1;
        const int tall = taken.cells.highest.z - taken.cells.lowest.z + 1;
        CORE_ASSERT(taken.depths.size() == (std::size_t)wide * (std::size_t)tall);
        // Along one way and then the other. The margin is empty, so nothing gets lost at the edges.
        const auto blur = [&taken](std::size_t first, std::size_t apart, int count)
        {
            float before = 0.0f;
            for (int i = 0; i < count; i++)
            {
                float& here = taken.depths[first + (std::size_t)i * apart];
                const float after = i + 1 < count ? taken.depths[first + (std::size_t)(i + 1) * apart] : 0.0f;
                const float own = here;
                here = 0.25f * before + 0.5f * own + 0.25f * after;
                before = own;
            }
        };
        for (int z = 0; z < tall; z++)
        {
            blur((std::size_t)z * (std::size_t)wide, 1, wide);
        }
        for (int x = 0; x < wide; x++)
        {
            blur((std::size_t)x, (std::size_t)wide, tall);
        }
    }

    bool WaterStir::measure(const Water& water, const WaterBed& bed, const WaterBed::Standing& standing, const WaterSurface& surface, Taken& taken)
    {
        const Vector3 spread = engine::toEngine(cyclone::ShapeQueries::findSpread(*standing.pCollider));
        const float bottom = standing.middle.y - spread.y;
        engine::WaterAround around;
        CORE_ASSERT(spread.x > 0.0f && spread.z > 0.0f);
        const float reach = std::sqrt(spread.x * spread.x + spread.z * spread.z);
        if (!water.lookAround(standing.middle, reach, around) || around.level + length(around.slope) * reach <= bottom)
        {
            return false;
        }
        const Vector2 corner = bed.findPlace(0, 0);
        const float cell = surface.getCell();
        const int last = surface.getAcross() - 1;
        const auto find = [cell, last](float from, int margin) { return std::clamp((int)std::lround(from / cell) + margin, 0, last); };
        taken.cells = { { find(standing.middle.x - spread.x - corner.x, -MARGIN), find(standing.middle.z - spread.z - corner.y, -MARGIN) }, { find(standing.middle.x + spread.x - corner.x, MARGIN), find(standing.middle.z + spread.z - corner.y, MARGIN) } };
        const int wide = taken.cells.highest.x - taken.cells.lowest.x + 1;
        const int tall = taken.cells.highest.z - taken.cells.lowest.z + 1;
        if (wide * tall > MOST_CELLS)
        {
            return false;
        }
        const float level = water.findMiddle().y;
        taken.depths.assign((std::size_t)wide * (std::size_t)tall, 0.0f);
        for (int i = 0; i < wide * tall; i++)
        {
            const Vector2 place = bed.findPlace(taken.cells.lowest.x + i % wide, taken.cells.lowest.z + i / wide);
            const cyclone::ShapeColumns::Column column = standing.columns.find((cyclone::real)place.x, (cyclone::real)place.y);
            const float high = around.level + dot(around.slope, Vector2{ place.x - standing.middle.x, place.y - standing.middle.z });
            const float low = (float)column.lowest;
            if (column.isHit && high > low)
            {
                // What dams the water already pushes it aside by that
                const float ground = level + bed.measureGround(place);
                const float open = 1.0f - WaterBed::findBlocked(low - ground) * standing.share;
                const float deep = std::max(high - ground, high - low);
                const float top = std::min(high, (float)column.highest);
                taken.depths[(std::size_t)i] = findLift(low - high + deep, top - high + deep, deep, 0.5f * (spread.x + spread.z)) * open;
            }
        }
        soften(taken);
        return true;
    }

    WaterSurface::Stir* WaterStir::find(int cell)
    {
        CORE_ASSERT(cell >= 0 && (std::size_t)cell < mPlaces.size());
        int& place = mPlaces[(std::size_t)cell];
        if (place < 0 && mStirs.size() < WaterSurface::MOST_STIRS)
        {
            place = (int)mStirs.size();
            mStirs.push_back({ .at = cell });
        }
        return place >= 0 ? &mStirs[(std::size_t)place] : nullptr;
    }

    void WaterStir::note(const Taken& before, const Taken& after, const cyclone::RigidBody* pBody, const WaterBed& bed, float share)
    {
        const GroundArea all = { { std::min(before.cells.lowest.x, after.cells.lowest.x), std::min(before.cells.lowest.z, after.cells.lowest.z) }, { std::max(before.cells.highest.x, after.cells.highest.x), std::max(before.cells.highest.z, after.cells.highest.z) } };
        CORE_ASSERT(share >= 0.0f && share <= 1.0f);
        for (int z = std::max(all.lowest.z, 0); z <= std::min(all.highest.z, mAcross - 1); z++)
        {
            for (int x = std::max(all.lowest.x, 0); x <= std::min(all.highest.x, mAcross - 1); x++)
            {
                const float now = after.read(x, z);
                const float rises = std::clamp(now - before.read(x, z), -MOST_RISE, MOST_RISE);
                if (std::abs(rises) < 1.0e-5f && now <= 0.0f)
                {
                    continue;
                }
                WaterSurface::Stir* pStir = find(z * mAcross + x);
                if (pStir == nullptr)
                {
                    return;
                }
                pStir->rises += rises;
                if (pBody != nullptr && now > 0.0f)
                {
                    const Vector2 place = bed.findPlace(x, z);
                    const cyclone::Vector3 arm = cyclone::Vector3((cyclone::real)place.x, pBody->getPosition().y, (cyclone::real)place.y) - pBody->getPosition();
                    const cyclone::Vector3 speed = pBody->getLinearVelocity() + pBody->getAngularVelocity() % arm;
                    const float deep = std::max(-bed.measureGround(place), 0.05f);
                    pStir->speed = { (float)speed.x, (float)speed.z };
                    pStir->share = std::max(pStir->share, share * std::min(now / deep, 1.0f));
                }
            }
        }
    }

    void WaterStir::step(const Water& water, const WaterBed& bed, WaterSurface& surface, float seconds)
    {
        const engine::CostPart part("What moves in water", engine::CostPart::Of::PROCESSOR);
        CORE_ASSERT(surface.isStarted() && seconds >= 0.0f);
        const bool isFirst = mAcross != surface.getAcross();
        mAcross = surface.getAcross();
        mPlaces.resize((std::size_t)mAcross * (std::size_t)mAcross, -1);
        std::for_each(mMovers.begin(), mMovers.end(), [](Mover& mover) { mover.isSeen = false; });
        for (const WaterBed::Standing& standing : bed.getStanding())
        {
            const cyclone::RigidBody* pBody = standing.pCollider->pBody;
            std::vector<Mover>::iterator it = std::find_if(mMovers.begin(), mMovers.end(), [&standing](const Mover& mover) { return mover.pCollider == standing.pCollider; });
            if (pBody == nullptr || (it == mMovers.end() && !standing.isRising() && !isFirst))
            {
                continue;
            }
            const bool isNew = it == mMovers.end();
            it = isNew ? mMovers.insert(mMovers.end(), { .pCollider = standing.pCollider }) : it;
            it->isSeen = true;
            if (!standing.isRising() && !isNew)
            {
                continue;
            }
            if (!measure(water, bed, standing, surface, mNow))
            {
                mNow.cells = GroundArea::nothing();
                mNow.depths.clear();
            }
            if (!isNew || !isFirst)
            {
                note(it->taken, mNow, pBody, bed, 1.0f - std::exp(-DRAGS * seconds));
            }
            std::swap(it->taken, mNow);
        }
        for (const Mover& mover : mMovers)
        {
            mover.isSeen ? void() : note(mover.taken, {}, nullptr, bed, 0.0f); // It's gone, and water takes its place
        }
        std::erase_if(mMovers, [](const Mover& mover) { return !mover.isSeen; });
        surface.stir(mStirs);
        std::for_each(mStirs.begin(), mStirs.end(), [this](const WaterSurface::Stir& stir) { mPlaces[(std::size_t)stir.at] = -1; });
        mStirs.clear();
    }
}
