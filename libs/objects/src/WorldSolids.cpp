#include <algorithm>
#include <array>
#include <utility>

#include <core/Assert.h>
#include <engine/Conversions.h>

#include "objects/Solid.h"
#include "objects/UsualEvents.h"
#include "objects/World.h"

// What's solid in a world, and what it touches and runs into
namespace objects
{
    namespace
    {
        constexpr cyclone::real TOUCHING = (cyclone::real)0.1; // Metres, as things sink into each other a little
        constexpr cyclone::real LEAST_KNOCK = (cyclone::real)0.5; // Metres a second. Anything slower is resting on each other.
    }

    GameObject* World::findOwner(const cyclone::Collider& collider) const
    {
        const auto it = mOwners.find(&collider);
        return it != mOwners.end() ? &it->second->getObject() : nullptr;
    }

    GameObject* World::findOwner(const cyclone::RigidBody& body) const
    {
        const auto it = mBodies.find(&body);
        return it != mBodies.end() ? &it->second->getObject() : nullptr;
    }

    void World::addSolid(Solid& solid, const cyclone::Collider* pCollider, const cyclone::RigidBody* pBody)
    {
        CORE_ASSERT(std::find(mSolids.begin(), mSolids.end(), &solid) == mSolids.end());
        mSolids.push_back(&solid);
        if (pCollider != nullptr)
        {
            CORE_ASSERT(!mOwners.contains(pCollider));
            mOwners[pCollider] = &solid;
        }
        if (pBody != nullptr)
        {
            mBodies[pBody] = &solid;
        }
    }

    void World::addSolid(Solid& solid, std::span<const std::unique_ptr<cyclone::Collider>> colliders, const cyclone::RigidBody* pBody)
    {
        addSolid(solid, nullptr, pBody);
        for (const std::unique_ptr<cyclone::Collider>& pCollider : colliders)
        {
            CORE_ASSERT(pCollider != nullptr);
            CORE_ASSERT(!mOwners.contains(pCollider.get()));
            mOwners[pCollider.get()] = &solid;
        }
    }

    void World::addCollider(Solid& solid, const cyclone::Collider& collider)
    {
        CORE_ASSERT(std::find(mSolids.begin(), mSolids.end(), &solid) != mSolids.end());
        CORE_ASSERT(!mOwners.contains(&collider));
        mOwners[&collider] = &solid;
    }

    void World::removeCollider(const cyclone::Collider& collider)
    {
        CORE_ASSERT(mOwners.contains(&collider));
        tellGone(collider);
        mPhysics.removeCollider(collider);
        mOwners.erase(&collider);
        CORE_ASSERT(!mOwners.contains(&collider));
    }

    void World::removeSolid(const Solid& solid)
    {
        CORE_ASSERT(std::find(mSolids.begin(), mSolids.end(), &solid) != mSolids.end());
        std::erase(mSolids, &solid);
        std::erase_if(mOwners, [&solid](const std::pair<const cyclone::Collider* const, Solid*>& each) { return each.second == &solid; });
        std::erase_if(mBodies, [&solid](const std::pair<const cyclone::RigidBody* const, Solid*>& each) { return each.second == &solid; });
        CORE_ASSERT(mBodies.size() <= mSolids.size());
    }

    Id World::findSolid(const cyclone::Collider* pCollider) const
    {
        const auto it = mOwners.find(pCollider);
        CORE_ASSERT(it == mOwners.end() || it->second != nullptr);
        return it != mOwners.end() ? it->second->getId() : Id();
    }

    cyclone::Collider* World::findCollider(Id solid) const
    {
        const auto isIts = [this, solid](const cyclone::Collider* pCollider) { return findSolid(pCollider) == solid; };
        const auto it = !solid.isNone() ? std::find_if(mPhysics.colliders.begin(), mPhysics.colliders.end(), isIts) : mPhysics.colliders.end();
        CORE_ASSERT(it == mPhysics.colliders.end() || *it != nullptr);
        return it != mPhysics.colliders.end() ? *it : nullptr;
    }

    void World::tellTouch(cyclone::Collider* pOne, cyclone::Collider* pOther, Touch touch) const
    {
        CORE_ASSERT(pOne != nullptr);
        CORE_ASSERT(pOther != nullptr);
        GameObject* pObject = findOwner(*pOne);
        GameObject* pTouched = findOwner(*pOther);
        if (pObject == nullptr || pTouched == nullptr)
        {
            return;
        }
        for (std::size_t i = 0; i < pObject->mComponents.size(); i++)
        {
            Component& component = *pObject->mComponents[i];
            if (component.mHasStarted && component.isInUse())
            {
                component.onTouch(*pTouched, touch);
            }
        }
    }

    void World::tellInside(const cyclone::Collider& trigger, const cyclone::Collider& other, Touch touch) const
    {
        const auto it = mOwners.find(&trigger);
        const GameObject* pOther = findOwner(other);
        if (it == mOwners.end() || pOther == nullptr || !it->second->mHasStarted || !it->second->isInUse())
        {
            return;
        }
        CORE_ASSERT(trigger.isTrigger);
        Solid& solid = *it->second;
        if (touch == Touch::ENTERED)
        {
            solid.tell(Entered{ .other = *pOther });
        }
        else
        {
            solid.tell(Left{ .other = *pOther });
        }
    }

    void World::tellKnocks()
    {
        CORE_ASSERT(mCalls > 0);
        const cyclone::Contact* pHardest = nullptr;
        for (unsigned i = 0; i < mPhysics.getContactCount(); i++)
        {
            // Those of the same two come one after another, and count as one knock
            const cyclone::Contact& contact = mPhysics.getContacts()[i];
            const bool isSamePair = pHardest != nullptr && contact.body[0] == pHardest->body[0] && contact.body[1] == pHardest->body[1];
            if (pHardest != nullptr && !isSamePair)
            {
                tellKnock(*pHardest);
                pHardest = nullptr;
            }
            const bool isHarder = contact.speed >= LEAST_KNOCK && (pHardest == nullptr || contact.speed > pHardest->speed);
            pHardest = isHarder ? &contact : pHardest;
        }
        if (pHardest != nullptr)
        {
            tellKnock(*pHardest);
        }
        CORE_ASSERT(mCalls > 0);
    }

    GameObject* World::findStillAt(const cyclone::Vector3& point) const
    {
        std::array<cyclone::Collider*, 8> found{};
        const int count = mPhysics.findInSphere(point, TOUCHING, found);
        CORE_ASSERT(count >= 0 && (std::size_t)count <= found.size());
        for (int i = 0; i < count; i++)
        {
            const cyclone::Collider& collider = *found[(std::size_t)i];
            if (collider.pBody == nullptr && !collider.isTrigger)
            {
                return findOwner(collider);
            }
        }
        return nullptr;
    }

    void World::tellKnock(const cyclone::Contact& contact) const
    {
        CORE_ASSERT(contact.speed >= LEAST_KNOCK);
        for (int side = 0; side < 2; side++)
        {
            GameObject* pObject = contact.body[side] != nullptr ? findOwner(*contact.body[side]) : nullptr;
            const cyclone::RigidBody* pOther = contact.body[1 - side];
            if (pObject == nullptr)
            {
                continue;
            }
            Knock knock;
            knock.pOther = pOther != nullptr ? findOwner(*pOther) : findStillAt(contact.point);
            knock.point = engine::toEngine(contact.point);
            knock.normal = engine::toEngine(contact.normal) * (side == 0 ? 1.0f : -1.0f);
            knock.speed = (float)contact.speed;
            tellKnock(*contact.body[side], knock);
        }
    }

    void World::tellKnock(const cyclone::RigidBody& body, const Knock& knock) const
    {
        GameObject* pObject = findOwner(body);
        CORE_ASSERT(pObject != nullptr && knock.pOther != pObject);
        for (std::size_t i = 0; i < pObject->mComponents.size(); i++)
        {
            Component& component = *pObject->mComponents[i];
            if (component.mHasStarted && component.isInUse())
            {
                component.onKnock(knock);
            }
        }
        Solid& solid = *mBodies.at(&body);
        if (solid.mHasStarted && solid.isInUse())
        {
            solid.tell(Knocked{ .other = knock.pOther != nullptr ? Reference<GameObject>(*knock.pOther) : Reference<GameObject>(), .speed = knock.speed });
        }
    }

    void World::tellLanding(const cyclone::RigidBody& body, GameObject& on, engine::Vector3 point, float speed)
    {
        const bool isKnown = findOwner(body) != nullptr;
        CORE_ASSERT(std::isfinite(speed));
        if (!isKnown || speed < (float)LEAST_KNOCK)
        {
            return;
        }
        mCalls++; // So nothing goes before they've all been told
        tellKnock(body, { .pOther = &on, .point = point, .normal = { 0.0f, 1.0f, 0.0f }, .speed = speed });
        mCalls--;
    }

    void World::tellTouches()
    {
        CORE_ASSERT(mCalls > 0); // So nothing goes before they've all been told
        for (const cyclone::TriggerTouch& touch : mPhysics.getEntered())
        {
            tellTouch(touch.pTrigger, touch.pOther, Touch::ENTERED);
            tellTouch(touch.pOther, touch.pTrigger, Touch::ENTERED);
            tellInside(*touch.pTrigger, *touch.pOther, Touch::ENTERED);
        }
        for (const cyclone::TriggerTouch& touch : mPhysics.getLeft())
        {
            tellTouch(touch.pTrigger, touch.pOther, Touch::LEFT);
            tellTouch(touch.pOther, touch.pTrigger, Touch::LEFT);
            tellInside(*touch.pTrigger, *touch.pOther, Touch::LEFT);
        }
    }

    void World::tellGone(const cyclone::Collider& collider)
    {
        if (!mIsPlaying || mIsGoingBack)
        {
            return;
        }
        const std::vector<cyclone::TriggerTouch> inside(mPhysics.getInside().begin(), mPhysics.getInside().end());
        mCalls++; // So nothing goes before they've all been told
        for (const cyclone::TriggerTouch& touch : inside)
        {
            if (touch.pTrigger == &collider || touch.pOther == &collider)
            {
                tellTouch(touch.pTrigger, touch.pOther, Touch::LEFT);
                tellTouch(touch.pOther, touch.pTrigger, Touch::LEFT);
                tellInside(*touch.pTrigger, *touch.pOther, Touch::LEFT);
            }
        }
        mCalls--;
        CORE_ASSERT(mCalls >= 0);
        CORE_ASSERT(mPhysics.getInside().size() == inside.size());
    }
}
