#include "WaterThings.h"

#include <algorithm>
#include <cmath>

#include <core/Assert.h>
#include <cyclone/shapeQueries.h>
#include <engine/Conversions.h>

#include "objects/Body.h"
#include "objects/Character.h"
#include "objects/Water.h"
#include "objects/World.h"

namespace objects
{
    using engine::Vector2;
    using engine::Vector3;

    namespace
    {
        constexpr float LEGS = 0.05f; // How much of someone wading is legs that hit the water
        constexpr float RESTS_AFTER = 1.0f; // Seconds
        constexpr float STILL = 0.03f; // Metres a second
        constexpr float MOVES_IT = 0.35f; // How hard water has to push, next to what still weighs something down

        [[nodiscard]] bool canFloat(const Body& body)
        {
            const cyclone::Collider* pCollider = body.getCollider();
            const cyclone::RigidBody* pBody = body.getRigidBody();
            const bool isLoose = body.kind == Body::Kind::MOVES && body.seenFrom == SeenFrom::ANYWHERE && !body.isTrigger;
            CORE_ASSERT(pCollider == nullptr || !isLoose || pBody != nullptr);
            return isLoose && pCollider != nullptr && pBody != nullptr && pBody->hasFiniteMass() && cyclone::ShapeQueries::getReach(*pCollider) > 0;
        }

        engine::Box findBox(const cyclone::Collider& collider)
        {
            const Vector3 middle = engine::toEngine(collider.getAxis(3));
            const Vector3 spread = engine::toEngine(cyclone::ShapeQueries::findSpread(collider));
            CORE_ASSERT(spread.y > 0.0f);
            return { middle - spread, middle + spread };
        }
    }

    WaterThings::Thing& WaterThings::find(const Body& body)
    {
        const std::vector<Thing>::iterator it = std::find_if(mThings.begin(), mThings.end(), [&body](const Thing& thing) { return thing.id == body.getId(); });
        if (it != mThings.end())
        {
            return *it;
        }
        mThings.emplace_back();
        mThings.back().id = body.getId();
        CORE_ASSERT(!mThings.back().id.isNone());
        return mThings.back();
    }

    bool WaterThings::isResting(Thing& thing, const Body& body, const engine::WaterAround& around)
    {
        constexpr float CARRIES = 0.9f; // Of its weight, or the ground still holds it
        constexpr float DIFFERS = 0.02f;
        const cyclone::RigidBody& physics = *body.getRigidBody();
        const engine::Floating::Sunk& sunk = thing.floating.look(*body.getCollider(), around);
        const float weight = (float)physics.getMass();
        const float held = engine::Floating::DENSITY * sunk.cubicMetres / weight;
        CORE_ASSERT(weight > 0.0f);
        thing.held = thing.isAsleep ? thing.held : held;
        thing.isAsleep = true;
        const bool isLifted = std::max(held, thing.held) > CARRIES && std::abs(held - thing.held) > DIFFERS;
        const float push = 0.4f * engine::Floating::DENSITY * sunk.across * dot(around.flow, around.flow);
        return !isLifted && push < MOVES_IT * 9.81f * weight * std::max(1.0f - held, 0.05f);
    }

    void WaterThings::keepAwake(Thing& thing, const Body& body, const engine::WaterAround& around, float speed, float dt)
    {
        cyclone::RigidBody& physics = *body.getRigidBody();
        const engine::Floating::Sunk& sunk = thing.floating.getSunk();
        const bool isLight = sunk.share > 0.0f && engine::Floating::DENSITY * sunk.cubicMetres / sunk.share > (float)physics.getMass();
        const bool isCalm = speed < STILL && length(around.flow) < STILL && std::abs(around.level - thing.calmLevel) < 0.004f;
        CORE_ASSERT(dt > 0.0f);
        thing.calm = isCalm ? thing.calm + dt : 0.0f;
        thing.calmLevel = isCalm ? thing.calmLevel : around.level;
        isLight && thing.calm < RESTS_AFTER ? physics.setAwake() : void();
    }

    void WaterThings::meet(Water& water, Body& body, float dt)
    {
        const cyclone::Collider& collider = *body.getCollider();
        const engine::Box box = findBox(collider);
        const Vector3 middle = (box.lowest + box.highest) * 0.5f;
        const Vector3 half = (box.highest - box.lowest) * 0.5f;
        engine::WaterAround around;
        CORE_ASSERT(dt > 0.0f);
        const float reach = std::sqrt(half.x * half.x + half.z * half.z);
        if (!water.owns(middle) || !water.lookAround(middle, reach, around) || around.level + length(around.slope) * reach < box.lowest.y)
        {
            return;
        }
        Thing& thing = find(body);
        thing.isSeen = true;
        cyclone::RigidBody& physics = *body.getRigidBody();
        if (!physics.isAwake() && isResting(thing, body, around))
        {
            body.noteWater(std::min(thing.floating.getSunk().share, 1.0f), 0.0f);
            return;
        }
        thing.isAsleep = false;
        const Vector3 velocity = body.getVelocity();
        const float speed = length(velocity) + length(engine::toEngine(physics.getAngularVelocity())); // Before the water does anything
        const engine::Floating::Sunk& sunk = body.floats ? thing.floating.step(collider, physics, around, dt) : thing.floating.look(collider, around);
        body.noteWater(std::min(sunk.share, 1.0f), length(velocity));
        body.floats ? keepAwake(thing, body, around, speed, dt) : void();
        sunk.share > 0.0f ? water.splashThing(box, velocity, 1.0f, dt) : void();
    }

    void WaterThings::meet(Water& water, Character& character, float dt)
    {
        const Vector3 feet = character.getObject().getWorldPosition();
        const float tall = character.getHeight();
        const float wide = character.radius;
        engine::WaterAround around;
        CORE_ASSERT(tall > 0.0f && wide > 0.0f);
        if (!water.owns(feet) || !water.lookAround(feet, wide, around) || around.level <= feet.y)
        {
            return;
        }
        character.meetWater(around.level, around.flow);
        water.splashThing({ feet - Vector3{ wide, 0.0f, wide }, feet + Vector3{ wide, tall, wide } }, character.getVelocity(), LEGS, dt);
    }

    void WaterThings::step(Water& water, float dt)
    {
        std::for_each(mThings.begin(), mThings.end(), [](Thing& thing) { thing.isSeen = false; });
        for (const std::unique_ptr<GameObject>& pObject : water.getWorld().getObjects())
        {
            CORE_ASSERT(pObject != nullptr);
            Body* pBody = pObject->isInUse() ? pObject->get<Body>() : nullptr;
            Character* pCharacter = pObject->isInUse() ? pObject->get<Character>() : nullptr;
            pBody != nullptr && pBody->isInUse() && canFloat(*pBody) ? meet(water, *pBody, dt) : void();
            pCharacter != nullptr && pCharacter->isInUse() && pCharacter->getRigidBody() != nullptr ? meet(water, *pCharacter, dt) : void();
        }
        std::erase_if(mThings, [](const Thing& thing) { return !thing.isSeen; });
        CORE_ASSERT(dt > 0.0f);
    }
}
