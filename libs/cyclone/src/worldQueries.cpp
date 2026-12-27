#include "world.h"

#include <algorithm>
#include <array>
#include <functional>
#include <iterator>

#include "core/Assert.h"
#include "shapeQueries.h"

using namespace cyclone;

// Triggers, and asking what's where

namespace
{
    constexpr int PROBE_CONTACTS = 16;

    bool isWanted(const Collider& collider, const QueryFilter& filter)
    {
        const bool isIgnored = filter.pIgnore != nullptr && collider.pBody == filter.pIgnore;
        const bool isTooHigh = collider.isPlatform && filter.platformsBelow < REAL_MAX && ShapeQueries::findTop(collider) > filter.platformsBelow;
        return (collider.layers & filter.layers) != 0 && !isIgnored && !isTooHigh && (filter.includesTriggers || !collider.isTrigger);
    }

    // Whether a line this wide passes near enough to bother testing the shape itself
    bool isNearLine(const Collider& collider, const Vector3& from, const Vector3& direction, real radius, real furthest)
    {
        CORE_ASSERT(radius >= 0 && furthest >= 0);
        CORE_ASSERT(isUnit(direction));
        const real reach = ShapeQueries::getReach(collider);
        if (reach < 0)
        {
            return true;
        }
        const Vector3 toMiddle = collider.getAxis(3) - from;
        const real along = std::clamp(toMiddle * direction, (real)0, furthest);
        const real room = reach + radius;
        return (toMiddle - direction * along).squareMagnitude() <= room * room;
    }

    bool isBefore(const TriggerTouch& a, const TriggerTouch& b)
    {
        const std::less<> before;
        return a.pTrigger != b.pTrigger ? before(a.pTrigger, b.pTrigger) : before(a.pOther, b.pOther);
    }

    bool isEither(const TriggerTouch& touch, const Collider& collider)
    {
        return touch.pTrigger == &collider || touch.pOther == &collider;
    }
}

bool World::isThroughPlatform(const Collider& a, const Collider& b) const
{
    constexpr real SUNK = (real)0.05; // That what rests on one can be in it
    constexpr real RISES = (real)0.5; // Metres a second, faster than it's pushed out of one
    CORE_ASSERT(&a != &b);
    if (a.isPlatform == b.isPlatform)
    {
        return a.isPlatform;
    }
    const Collider& platform = a.isPlatform ? a : b;
    const Collider& other = a.isPlatform ? b : a;
    const real risen = platform.pBody != nullptr ? platform.pBody->getLinearVelocity().y : 0;
    const real speed = (other.pBody != nullptr ? other.pBody->getLinearVelocity().y : 0) - risen;
    CORE_ASSERT(stepTime >= 0);
    const real fallen = std::max(-speed, (real)0) * stepTime;
    return speed > RISES || ShapeQueries::findBottom(other) + fallen < ShapeQueries::findTop(platform) - SUNK;
}

void World::updateColliders()
{
    for (Collider* pCollider : colliders)
    {
        if (CORE_ASSERT(pCollider != nullptr))
        {
            pCollider->updateInternals();
        }
    }
}

void World::removeCollider(const Collider& collider)
{
    std::erase(colliders, &collider);
    for (std::vector<TriggerTouch>* pList : { &inside, &wasInside, &entered, &left })
    {
        std::erase_if(*pList, [&collider](const TriggerTouch& touch) { return isEither(touch, collider); });
    }
}

bool World::noteTrigger(Collider& a, Collider& b)
{
    CORE_ASSERT(&a != &b);
    if (!a.isTrigger && !b.isTrigger)
    {
        return false;
    }
    Collider& trigger = a.isTrigger ? a : b;
    Collider& other = a.isTrigger ? b : a;
    if (other.isTrigger || other.pBody == nullptr || other.pBody == trigger.pBody)
    {
        return true;
    }
    std::array<Contact, PROBE_CONTACTS> touching;
    CollisionData data;
    data.contactArray = touching.data();
    data.reset(PROBE_CONTACTS);
    const int count = CollisionTests::Generate(trigger, other, &data);
    CORE_ASSERT(count <= PROBE_CONTACTS);
    // Some tests also give contacts just before shapes meet
    if (std::any_of(touching.begin(), touching.begin() + count, [](const Contact& contact) { return contact.penetration > 0; }))
    {
        inside.push_back(TriggerTouch{ &trigger, &other });
    }
    return true;
}

void World::compareTriggers()
{
    std::sort(inside.begin(), inside.end(), isBefore);
    entered.clear();
    left.clear();
    std::set_difference(inside.begin(), inside.end(), wasInside.begin(), wasInside.end(), std::back_inserter(entered), isBefore);
    std::set_difference(wasInside.begin(), wasInside.end(), inside.begin(), inside.end(), std::back_inserter(left), isBefore);
    wasInside = inside;
    CORE_ASSERT(entered.size() <= inside.size());
    CORE_ASSERT(wasInside.size() == inside.size());
}

void World::setInside(std::span<const TriggerTouch> touches)
{
    inside.assign(touches.begin(), touches.end());
    compareTriggers();
    entered.clear();
    left.clear();
    CORE_ASSERT(wasInside.size() == touches.size());
}

WorldHit World::castRay(const Vector3& from, const Vector3& direction, real furthest, const QueryFilter& filter) const
{
    WorldHit best;
    if (!CORE_ASSERT(isFinite(from) && isFinite(direction)) || !CORE_ASSERT(direction.squareMagnitude() > 0 && furthest >= 0))
    {
        return best;
    }
    const Vector3 way = direction.unit();
    real nearest = furthest;
    for (Collider* pCollider : colliders)
    {
        if (!isWanted(*pCollider, filter) || !isNearLine(*pCollider, from, way, 0, nearest))
        {
            continue;
        }
        const ShapeHit hit = ShapeQueries::castRay(*pCollider, from, way, nearest);
        if (hit.isHit)
        {
            nearest = hit.distance;
            best = WorldHit{ pCollider, from + way * hit.distance, hit.normal, hit.distance };
        }
    }
    return best;
}

WorldHit World::castSphere(const Vector3& from, const Vector3& direction, real radius, real furthest, const QueryFilter& filter) const
{
    WorldHit best;
    if (!CORE_ASSERT(isFinite(from) && isFinite(direction)) || !CORE_ASSERT(direction.squareMagnitude() > 0 && furthest >= 0))
    {
        return best;
    }
    CORE_ASSERT(radius >= 0);
    const Vector3 way = direction.unit();
    real nearest = furthest;
    for (Collider* pCollider : colliders)
    {
        if (!isWanted(*pCollider, filter) || !isNearLine(*pCollider, from, way, radius, nearest))
        {
            continue;
        }
        const ShapeHit hit = ShapeQueries::castSphere(*pCollider, from, way, radius, nearest);
        if (hit.isHit)
        {
            nearest = hit.distance;
            best = WorldHit{ pCollider, from + way * hit.distance - hit.normal * radius, hit.normal, hit.distance };
        }
    }
    return best;
}

int World::findInSphere(const Vector3& centre, real radius, std::span<Collider*> found, const QueryFilter& filter) const
{
    if (!CORE_ASSERT(isFinite(centre)) || !CORE_ASSERT(radius >= 0))
    {
        return 0;
    }
    std::size_t count = 0;
    for (Collider* pCollider : colliders)
    {
        if (count >= found.size())
        {
            break;
        }
        if (isWanted(*pCollider, filter) && isNearLine(*pCollider, centre, Vector3(0, 1, 0), radius, 0) &&
            ShapeQueries::findNearest(*pCollider, centre, radius).distance <= radius)
        {
            found[count] = pCollider;
            count++;
        }
    }
    return (int)count;
}

int World::findContacts(const Collider& shape, CollisionData& data, const QueryFilter& filter) const
{
    CORE_ASSERT(data.contactArray != nullptr);
    const real reach = ShapeQueries::getReach(shape);
    if (!CORE_ASSERT(reach >= 0))
    {
        return 0;
    }
    int count = 0;
    for (const Collider* pCollider : colliders)
    {
        if (data.contactsLeft <= 0)
        {
            break;
        }
        const bool isOther = pCollider != &shape && (shape.pBody == nullptr || pCollider->pBody != shape.pBody);
        if (isOther && isWanted(*pCollider, filter) && canTouch(shape, *pCollider) &&
            isNearLine(*pCollider, shape.getAxis(3), Vector3(0, 1, 0), reach, 0))
        {
            count += CollisionTests::Generate(shape, *pCollider, &data);
        }
    }
    return count;
}
