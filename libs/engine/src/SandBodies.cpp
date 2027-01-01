#include "engine/SandBodies.h"

#include <algorithm>
#include <cmath>

#include <core/Assert.h>
#include <cyclone/shapeQueries.h>

#include "engine/Conversions.h"
#include "engine/Parallel.h"

namespace engine
{
    namespace
    {
        constexpr float STRESS = 300000.0f; // Newtons for each square metre, for each metre deep, as measured in dry grains
        constexpr float DAMP_IS_FIRMER = 1.3f;
        constexpr float THROWN = 1500.0f; // Kilograms a cubic metre, of the sand it sets moving
        constexpr float GRIP = 0.6f; // Sideways, of what it can hold up
        constexpr float TOUCHING = 0.002f; // Metres
        constexpr float ALMOST = 0.3f; // Metres above the sand at most, from where on it's looked at closely
        constexpr float CLOSE = 0.05f; // And at least, for what hardly moves, such as things that float over it
        constexpr float SOON = 0.1f; // Seconds until it could be there
        constexpr int AROUND = 3; // Points beside it whose height counts
        constexpr float AHEAD = 4.0f; // Points further that sand is thrown for each metre a second
        constexpr float THROWN_FOR = 0.12f; // Seconds that it flies aside
        constexpr int MOST_PUSHES = 500; // Points in a step, and the rest of them in the next
        constexpr float FIRM = 1.0e9f; // Newtons, where it can't sink in any further
        constexpr int ROUNDS = 6;
        constexpr float COMES_OUT = 0.2f; // Of how far it's stuck, in each step

        // The highest there is around a place, looking only here and there
        float findLevel(const LooseSand& sand, Vector2 place, float reach)
        {
            constexpr int LOOKS = 5;
            float highest = -10000.0f;
            CORE_ASSERT(reach >= 0.0f);
            for (int i = 0; i < LOOKS * LOOKS; i++)
            {
                const int row = i / LOOKS;
                const float x = ((float)(i % LOOKS) / (float)(LOOKS - 1) * 2.0f - 1.0f) * reach;
                const float z = ((float)row / (float)(LOOKS - 1) * 2.0f - 1.0f) * reach;
                highest = std::max(highest, sand.getHeightAt(place.x + x, place.y + z));
            }
            return highest;
        }
    }

    void SandBodies::clear()
    {
        mBodies.clear();
        mLandings.clear();
        CORE_ASSERT(count() == 0);
    }

    int SandBodies::count() const
    {
        const int count = (int)std::count_if(mBodies.begin(), mBodies.end(), [](const Lying& lying) { return lying.touching > 0; });
        CORE_ASSERT(count <= (int)mBodies.size());
        return count;
    }

    bool SandBodies::isIn(const cyclone::Collider& collider)
    {
        const bool isShape = collider.type != cyclone::ColliderType::Mesh && collider.type != cyclone::ColliderType::Plane;
        CORE_ASSERT(collider.pBody == nullptr || collider.pBody->getInverseMass() >= 0);
        return collider.pBody != nullptr && isShape && !collider.isTrigger && (collider.touches & SAND_LAYER) == 0;
    }

    // Most of the time nothing moves, and then there's nothing to do
    bool SandBodies::areAsleep(const cyclone::World& physics) const
    {
        std::size_t seen = 0;
        for (const cyclone::Collider* pCollider : physics.colliders)
        {
            CORE_ASSERT(pCollider != nullptr);
            if (!isIn(*pCollider))
            {
                continue;
            }
            const bool isKnown = seen < mBodies.size() && mBodies[seen].pCollider == pCollider;
            if (!isKnown || pCollider->pBody->isAwake())
            {
                return false;
            }
            seen++;
        }
        return seen == mBodies.size();
    }

    std::uint32_t SandBodies::findLooks(const Lying& lying, const LooseSand& sand)
    {
        std::uint32_t looks = 0;
        CORE_ASSERT(lying.pCollider != nullptr);
        for (int z = lying.area.lowest.z; z <= lying.area.highest.z; z++)
        {
            for (int x = lying.area.lowest.x; x <= lying.area.highest.x; x++)
            {
                const int slot = sand.findSlot({ x, z });
                looks += slot >= 0 ? (std::uint32_t)sand.getTile((std::size_t)slot).looks : 0u;
            }
        }
        return looks;
    }

    void SandBodies::wakeChanged(const LooseSand& sand)
    {
        for (Lying& lying : mBodies)
        {
            const std::uint32_t looks = !lying.pCollider->pBody->isAwake() ? findLooks(lying, sand) : lying.looks;
            looks != lying.looks ? wake(lying, sand) : void();
            lying.looks = looks;
        }
        CORE_ASSERT(sand.getCell() > 0.0f);
    }

    SandBodies::Lying& SandBodies::findLying(const cyclone::Collider& collider)
    {
        const std::vector<Lying>::iterator it = std::find_if(mBodies.begin(), mBodies.end(), [&collider](const Lying& lying) { return lying.pCollider == &collider; });
        CORE_ASSERT(mBodies.size() < 100000);
        if (it != mBodies.end())
        {
            it->isSeen = true;
            return *it;
        }
        Lying& made = mBodies.emplace_back();
        made.pCollider = &collider;
        made.isSeen = true;
        return made;
    }

    void SandBodies::findAll(const LooseSand& sand, const cyclone::World& physics)
    {
        for (Lying& lying : mBodies)
        {
            lying.isSeen = false;
        }
        for (const cyclone::Collider* pCollider : physics.colliders)
        {
            CORE_ASSERT(pCollider != nullptr);
            if (isIn(*pCollider))
            {
                const std::size_t before = mBodies.size();
                Lying& lying = findLying(*pCollider);
                lying.isLooking = mBodies.size() > before || pCollider->pBody->isAwake();
                lying.isHeld = false;
                lying.landed = 0.0f;
            }
        }
        std::erase_if(mBodies, [](const Lying& lying) { return !lying.isSeen; });
        CORE_ASSERT(sand.getCell() > 0.0f);
    }

    void SandBodies::step(LooseSand& sand, const cyclone::World& physics, Vector3 middle, float firmness, float dt)
    {
        CORE_ASSERT(dt > 0.0f && firmness > 0.0f);
        mLandings.clear();
        if (areAsleep(physics) && sand.getTileCount() == mTileCount)
        {
            sand.keepCovers();
            wakeChanged(sand);
            return;
        }
        findAll(sand, physics);
        const int count = (int)mBodies.size();
        parallelFor(count, [this, &sand, middle](int first, int end)
        {
            for (int i = first; i < end; i++)
            {
                Lying& lying = mBodies[(std::size_t)i];
                lying.isLooking ? findSpots(lying, sand, middle) : void();
                lying.isInside = lying.isInside && !lying.spots.empty();
            }
        }, 1);
        sand.startCovers();
        for (const Lying& lying : mBodies)
        {
            std::for_each(lying.spots.begin(), lying.spots.end(), [&sand](const Spot& spot) { sand.cover(spot.point, spot.underside); });
        }
        mPushes = 0;
        for (int i = 0; i < count; i++)
        {
            Lying& lying = mBodies[(std::size_t)(i + sand.getSteps()) % mBodies.size()]; // Another first each time, as not all may get to push
            lying.isHeld = lying.pCollider->pBody->isAwake() && !lying.spots.empty();
            lying.isHeld ? pushAside(lying, sand, middle) : void();
        }
        wakeChanged(sand);
        // Only once all have pushed, as nothing changes the sand from here on
        parallelFor(count, [this, &sand, middle, firmness, dt](int first, int end)
        {
            for (int i = first; i < end; i++)
            {
                Lying& lying = mBodies[(std::size_t)i];
                lying.isHeld ? hold(lying, sand, middle, firmness, dt) : void();
            }
        }, 1);
        for (const Lying& lying : mBodies)
        {
            push(lying);
            lying.landed > 0.0f ? mLandings.push_back({ lying.pCollider, lying.landedAt, lying.landed }) : void();
        }
        mTileCount = sand.getTileCount();
        CORE_ASSERT(mBodies.size() <= physics.colliders.size());
    }

    void SandBodies::findSpots(Lying& lying, const LooseSand& sand, Vector3 middle)
    {
        const cyclone::Collider& collider = *lying.pCollider;
        const Vector3 at = toEngine(collider.getAxis(3)) - middle;
        const float reach = (float)cyclone::ShapeQueries::getReach(collider);
        const float cell = sand.getCell();
        lying.spots.clear();
        lying.area = GroundArea::nothing();
        lying.touching = 0;
        CORE_ASSERT(reach > 0.0f);
        const cyclone::RigidBody& body = *collider.pBody;
        const float speed = (float)body.getLinearVelocity().magnitude() + (float)body.getAngularVelocity().magnitude() * reach;
        const float above = std::min(CLOSE + speed * SOON, ALMOST);
        if ((float)cyclone::ShapeQueries::findBottom(collider) - middle.y > findLevel(sand, { at.x, at.z }, reach) + above)
        {
            return;
        }
        lying.columns.set(collider);
        const GroundPoint low = sand.findPoint(at.x - reach, at.z - reach);
        const GroundPoint high = sand.findPoint(at.x + reach, at.z + reach);
        const auto findTile = [](int point) { return (int)std::floor((float)point / (float)LooseSand::TILE); };
        lying.area = { { findTile(low.x), findTile(low.z) }, { findTile(high.x), findTile(high.z) } };
        for (int z = low.z; z <= high.z; z++)
        {
            for (int x = low.x; x <= high.x; x++)
            {
                const cyclone::ShapeColumns::Column column = lying.columns.find((cyclone::real)((float)x * cell + middle.x), (cyclone::real)((float)z * cell + middle.z));
                if (column.isHit)
                {
                    const float underside = (float)column.lowest - middle.y;
                    lying.spots.push_back({ .point = { x, z }, .underside = underside, .isIn = sand.getHeight({ x, z }) > underside });
                }
            }
        }
        CORE_ASSERT(high.x >= low.x && high.z >= low.z);
    }

    void SandBodies::pushAside(Lying& lying, LooseSand& sand, Vector3 middle)
    {
        const Vector3 at = (toEngine(lying.pCollider->getAxis(3)) - middle) / sand.getCell();
        const Vector3 velocity = toEngine(lying.pCollider->pBody->getLinearVelocity());
        const float thrown = std::max(-velocity.y, 0.0f) * THROWN_FOR;
        for (Spot& spot : lying.spots)
        {
            if (!spot.isIn)
            {
                continue;
            }
            const Vector2 way = { (float)spot.point.x - at.x + velocity.x * AHEAD, (float)spot.point.z - at.z + velocity.z * AHEAD };
            const bool isPushed = mPushes < MOST_PUSHES && sand.pushOut(spot.point, way, thrown) > 0.0f;
            mPushes += isPushed ? 1 : 0;
            spot.isFirm = !isPushed && mPushes < MOST_PUSHES && sand.getHeight(spot.point) > spot.underside + TOUCHING;
        }
        CORE_ASSERT(std::isfinite(at.x + at.z));
    }

    void SandBodies::wake(const Lying& lying, const LooseSand& sand)
    {
        const auto isTouching = [&sand](const Spot& spot) { return sand.getHeight(spot.point) >= spot.underside - TOUCHING; };
        const int touching = (int)std::count_if(lying.spots.begin(), lying.spots.end(), isTouching);
        CORE_ASSERT(lying.pCollider->pBody != nullptr);
        if (touching * 4 < lying.touching * 3)
        {
            lying.pCollider->pBody->setAwake();
        }
    }

    void SandBodies::hold(Lying& lying, const LooseSand& sand, Vector3 middle, float firmness, float dt)
    {
        const cyclone::RigidBody& body = *lying.pCollider->pBody;
        lying.pushes.fill({});
        if (!body.hasFiniteMass())
        {
            return; // Such as a lift, which goes where it's put
        }
        lying.patches.fill({});
        lying.columns.set(*lying.pCollider);
        measure(lying, sand, middle, lying.patches);
        noteLanding(lying, lying.patches);
        findStrength(lying.patches, body, firmness);
        resist(lying, dt);
        CORE_ASSERT(cyclone::isFinite(body.getLinearVelocity()));
    }

    void SandBodies::noteLanding(Lying& lying, const Patches& patches)
    {
        const bool wasInside = lying.isInside;
        lying.isInside = lying.touching > 0;
        CORE_ASSERT(lying.pCollider != nullptr);
        if (wasInside || !lying.isInside)
        {
            return;
        }
        const Patches::const_iterator it = std::max_element(patches.begin(), patches.end(), [](const Patch& one, const Patch& other) { return one.touching < other.touching; });
        const cyclone::RigidBody& body = *lying.pCollider->pBody;
        const float speed = -(float)(body.getLinearVelocity() + body.getAngularVelocity() % (toCyclone(it->at) - body.getPosition())).y;
        if (speed > 0.0f)
        {
            lying.landed = speed;
            lying.landedAt = it->at;
        }
    }

    std::size_t SandBodies::findPatch(const GroundArea& area, GroundPoint point)
    {
        CORE_ASSERT(!area.isEmpty());
        const int wide = std::max(area.highest.x - area.lowest.x + 1, 1);
        const int deep = std::max(area.highest.z - area.lowest.z + 1, 1);
        const int x = std::clamp((point.x - area.lowest.x) * 3 / wide, 0, 2);
        const int z = std::clamp((point.z - area.lowest.z) * 3 / deep, 0, 2);
        return LooseSand::findPlace(x, z, 3);
    }

    void SandBodies::measure(Lying& lying, const LooseSand& sand, Vector3 middle, Patches& patches)
    {
        const float cell = sand.getCell();
        GroundArea area = GroundArea::nothing();
        for (const Spot& spot : lying.spots)
        {
            area = area.join({ spot.point, spot.point });
        }
        lying.touching = 0;
        for (const Spot& spot : lying.spots)
        {
            const float height = sand.getHeight(spot.point);
            if (height < spot.underside - TOUCHING || !sand.isLoose(spot.point))
            {
                continue;
            }
            Patch& patch = patches[findPatch(area, spot.point)];
            const float share = cell * cell * (1.0f + (DAMP_IS_FIRMER - 1.0f) * sand.getDamp(spot.point));
            patch.touching += share;
            patch.depth -= spot.underside * share;
            patch.at += Vector3{ (float)spot.point.x * cell, spot.underside, (float)spot.point.z * cell } * share;
            patch.stuck = std::max(patch.stuck, spot.isFirm ? height - spot.underside : 0.0f);
            lying.touching++;
        }
        for (Patch& patch : patches)
        {
            patch.at = patch.touching > 0.0f ? patch.at / patch.touching + middle : patch.at;
        }
        measureAround(lying.columns, area, sand, middle, patches);
        CORE_ASSERT(lying.touching <= (int)lying.spots.size());
    }

    void SandBodies::measureAround(const cyclone::ShapeColumns& columns, const GroundArea& area, const LooseSand& sand, Vector3 middle, Patches& patches)
    {
        const float cell = sand.getCell();
        const Vector2 centre = { (float)(area.lowest.x + area.highest.x) * 0.5f, (float)(area.lowest.z + area.highest.z) * 0.5f };
        const float reach = std::max((float)area.highest.x - centre.x, (float)area.highest.z - centre.y) + 1.0f;
        const GroundArea around = area.grow(AROUND);
        CORE_ASSERT(reach > 0.0f);
        for (int z = around.lowest.z; z <= around.highest.z; z += 2)
        {
            for (int x = around.lowest.x; x <= around.highest.x; x += 2)
            {
                const bool isUnder = columns.find((cyclone::real)((float)x * cell + middle.x), (cyclone::real)((float)z * cell + middle.z)).isHit;
                const float away = std::hypot((float)x - centre.x, (float)z - centre.y);
                if (!isUnder && away < reach * 1.5f)
                {
                    Patch& patch = patches[findPatch(area, { x, z })];
                    patch.level += sand.getHeight({ x, z });
                    patch.around++;
                }
            }
        }
    }

    void SandBodies::findStrength(Patches& patches, const cyclone::RigidBody& body, float firmness)
    {
        float level = 0.0f;
        int around = 0;
        for (const Patch& patch : patches)
        {
            level += patch.level;
            around += patch.around;
        }
        for (Patch& patch : patches)
        {
            if (patch.touching <= 0.0f)
            {
                continue;
            }
            const float own = patch.around > 0 ? patch.level / (float)patch.around : around > 0 ? level / (float)around : 0.0f;
            const float depth = std::max(0.0f, own + patch.depth / patch.touching);
            const cyclone::Vector3 arm = toCyclone(patch.at) - body.getPosition();
            const float down = std::max(0.0f, -(float)(body.getLinearVelocity() + body.getAngularVelocity() % arm).y);
            patch.strength = patch.stuck > TOUCHING ? FIRM : patch.touching * (STRESS * depth * firmness + THROWN * down * down);
        }
        CORE_ASSERT(around >= 0);
    }

    void SandBodies::Moving::give(const cyclone::Vector3& push, const cyclone::Vector3& arm)
    {
        CORE_ASSERT(cyclone::isFinite(push));
        velocity += push * lightness;
        spin += inertia * (arm % push);
    }

    cyclone::real SandBodies::Moving::findLightness(const cyclone::Vector3& way, const cyclone::Vector3& arm) const
    {
        CORE_ASSERT(lightness > 0);
        return lightness + ((inertia * (arm % way)) % arm) * way;
    }

    // Each patch in turn takes away what speed it can of the body's where it is, a few times over
    void SandBodies::resist(Lying& lying, float dt)
    {
        const Patches& patches = lying.patches;
        const cyclone::RigidBody& body = *lying.pCollider->pBody;
        Moving moving = { body.getLinearVelocity() + body.getAcceleration() * (cyclone::real)dt, body.getAngularVelocity(), body.getInverseInertiaTensorWorld(), body.getInverseMass() };
        for (int i = 0; i < ROUNDS * (int)patches.size(); i++)
        {
            const Patch& patch = patches[(std::size_t)i % patches.size()];
            if (patch.strength > 0.0f)
            {
                resistAt(patch, toCyclone(patch.at) - body.getPosition(), moving, lying.pushes[(std::size_t)i % patches.size()], dt);
            }
        }
        std::transform(lying.pushes.begin(), lying.pushes.end(), lying.pushes.begin(), [dt](const cyclone::Vector3& push) { return push * (1 / (cyclone::real)dt); });
        CORE_ASSERT(cyclone::isFinite(moving.velocity) && cyclone::isFinite(moving.spin));
    }

    void SandBodies::push(const Lying& lying)
    {
        CORE_ASSERT(lying.pCollider != nullptr);
        if (!lying.isHeld || !lying.pCollider->pBody->hasFiniteMass())
        {
            return; // Its patches are of some other time
        }
        for (std::size_t i = 0; i < lying.patches.size(); i++)
        {
            lying.patches[i].strength > 0.0f ? lying.pCollider->pBody->addForceAtPoint(lying.pushes[i], toCyclone(lying.patches[i].at)) : void();
        }
        CORE_ASSERT(cyclone::isFinite(lying.pCollider->pBody->getLinearVelocity()));
    }

    void SandBodies::resistAt(const Patch& patch, const cyclone::Vector3& arm, Moving& moving, cyclone::Vector3& push, float dt)
    {
        const cyclone::real most = (cyclone::real)(patch.strength * dt);
        const cyclone::real wanted = (cyclone::real)(std::clamp(patch.stuck - TOUCHING, 0.0f, 0.1f) * COMES_OUT / dt);
        const cyclone::Vector3 up(0, 1, 0);
        const cyclone::real rising = moving.findVelocity(arm).y;
        const cyclone::real before = push.y;
        push.y = std::clamp(before + (wanted - rising) / moving.findLightness(up, arm), (cyclone::real)0, most);
        moving.give(up * (push.y - before), arm);
        cyclone::Vector3 sliding = moving.findVelocity(arm);
        sliding.y = 0;
        const cyclone::real speed = sliding.magnitude();
        CORE_ASSERT(most >= 0);
        if (speed < (cyclone::real)1.0e-6)
        {
            return;
        }
        const cyclone::Vector3 way = sliding * (1 / speed);
        cyclone::Vector3 aside = cyclone::Vector3(push.x, 0, push.z) - way * (speed / moving.findLightness(way, arm));
        const cyclone::real size = aside.magnitude();
        aside = size > most * (cyclone::real)GRIP ? aside * (most * (cyclone::real)GRIP / size) : aside;
        moving.give(aside - cyclone::Vector3(push.x, 0, push.z), arm);
        push = cyclone::Vector3(aside.x, push.y, aside.z);
        CORE_ASSERT(cyclone::isFinite(push));
    }
}
