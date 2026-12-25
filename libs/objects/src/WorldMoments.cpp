#include <algorithm>
#include <numeric>
#include <unordered_map>
#include <utility>

#include <core/Assert.h>
#include <core/Snapshot.h>
#include <engine/Tools.h>

#include "MissingComponent.h"
#include "objects/Solid.h"
#include "objects/World.h"

// Keeping all of a world as it is while it plays, and putting it back that way
namespace objects
{
    struct KeptComponent
    {
        Id id;
        std::string type;
        bool isOn = true;
        bool hasStarted = false;
        std::vector<std::byte> values; // From visit() and publish()
        std::vector<std::byte> own; // From onKeep()

        void keep(core::Snapshot& snapshot) { snapshot(id, type, isOn, hasStarted, values, own); }
    };

    struct KeptObject
    {
        Id id;
        std::string name;
        std::string prefab;
        std::string unread;
        engine::Vector3 position{};
        engine::Quaternion turn = engine::identity();
        engine::Vector3 angles{};
        engine::Vector3 scale{};
        bool isActive = true;
        std::vector<Id> children;
        std::vector<KeptComponent> components;

        void keep(core::Snapshot& snapshot) { snapshot(id, name, prefab, unread, position, turn, angles, scale, isActive, children, components); }
    };

    struct KeptWorld
    {
        struct Inside // Of a trigger
        {
            Id trigger;
            Id other;
        };

        std::vector<KeptObject> objects;
        std::unordered_map<std::uint64_t, std::size_t> places; // In the order of all of them, with each one's components after it
        std::vector<Id> roots;
        std::vector<Id> solids;
        std::vector<Id> colliders; // In the physics, where the order counts. None for those that aren't part of an object.
        std::vector<Id> bodies;
        std::vector<Inside> inside;
        bool isPaused = false;

        // All but the objects
        void keep(core::Snapshot& snapshot) { snapshot(roots, solids, colliders, bodies, inside, isPaused); }
        [[nodiscard]] bool holds(Id id) const { return places.contains(id.value); }
        // Those that aren't there come last
        std::size_t findPlace(Id id) const
        {
            const auto it = places.find(id.value);
            return it != places.end() ? it->second : places.size();
        }
    };

    namespace
    {
        // What it lists for others to see, which is most of what there is to it
        void passValues(Component& component, core::Snapshot& snapshot)
        {
            CORE_ASSERT(!component.getType().empty());
            if (component.isMissing())
            {
                std::string text = snapshot.isPuttingBack() ? std::string() : component.save().write(false);
                snapshot(text);
                const core::Result<core::Data> read = core::Data::read(text);
                if (snapshot.isPuttingBack() && CORE_ASSERT(read.isOk()))
                {
                    component.load(read.getValue());
                }
                return;
            }
            Properties values(snapshot);
            component.visit(values);
            NamedValues published(component, snapshot);
            component.publish(published);
        }

        void copyTo(std::vector<std::byte>& into, const core::Snapshot& snapshot)
        {
            into.assign(snapshot.getFilled().begin(), snapshot.getFilled().end());
            CORE_ASSERT(into.size() == snapshot.getFilled().size());
        }

        // The last one again when it's the same
        Moment::Shared share(Id id, std::span<const std::byte> bytes, const Moment::Shared& pLast)
        {
            CORE_ASSERT(pLast == nullptr || pLast->id == id);
            if (pLast != nullptr && std::equal(bytes.begin(), bytes.end(), pLast->bytes.begin(), pLast->bytes.end()))
            {
                return pLast;
            }
            return std::make_shared<const Moment::Part>(Moment::Part{ id, { bytes.begin(), bytes.end() } });
        }

        KeptWorld readMoment(const Moment& moment)
        {
            KeptWorld kept;
            kept.objects.resize(moment.objects.size());
            for (std::size_t i = 0; i < moment.objects.size(); i++)
            {
                core::Snapshot snapshot(moment.objects[i]->bytes);
                snapshot(kept.objects[i]);
                CORE_ASSERT(snapshot.isDone());
                kept.places.emplace(kept.objects[i].id.value, kept.places.size());
                for (const KeptComponent& component : kept.objects[i].components)
                {
                    kept.places.emplace(component.id.value, kept.places.size());
                }
            }
            core::Snapshot snapshot(moment.pRest->bytes);
            snapshot(kept);
            CORE_ASSERT(snapshot.isDone());
            return kept;
        }

        // Objects, or the components of one, in the order they had
        template<typename T> void sortAs(const KeptWorld& kept, std::vector<std::unique_ptr<T>>& list)
        {
            const auto isEarlier = [&kept](const std::unique_ptr<T>& pOne, const std::unique_ptr<T>& pOther) { return kept.findPlace(pOne->getId()) < kept.findPlace(pOther->getId()); };
            std::sort(list.begin(), list.end(), isEarlier);
            CORE_ASSERT(list.empty() || kept.holds(list.front()->getId()));
        }

        // Puts a list from the physics in the order it had, with those that aren't part of an object where such ones were
        template<typename T, typename FindId> void putInOrder(std::vector<T*>& list, const std::vector<Id>& order, FindId findId)
        {
            std::unordered_map<std::uint64_t, std::vector<T*>> left;
            for (auto it = list.rbegin(); it != list.rend(); ++it)
            {
                left[findId(*it).value].push_back(*it);
            }
            std::vector<T*> ordered;
            const auto take = [&left, &ordered](Id id)
            {
                std::vector<T*>& those = left[id.value];
                if (!those.empty())
                {
                    ordered.push_back(those.back());
                    those.pop_back();
                }
            };
            std::for_each(order.begin(), order.end(), take);
            for (const std::pair<const std::uint64_t, std::vector<T*>>& those : left)
            {
                ordered.insert(ordered.end(), those.second.rbegin(), those.second.rend());
            }
            CORE_ASSERT(ordered.size() == list.size());
            list = std::move(ordered);
        }
    }

    Component* World::findKept(Id id) const
    {
        Object* pFound = find(id);
        CORE_ASSERT(pFound == nullptr || pFound->getType() != GameObject::TYPE);
        return static_cast<Component*>(pFound);
    }

    Moment World::keepMoment(const Moment* pLast)
    {
        CORE_ASSERT(mIsPlaying);
        CORE_ASSERT(mCalls == 0);
        Moment moment;
        moment.seconds = mPlayedSeconds;
        moment.objects.reserve(mObjects.size());
        KeptObject kept;
        core::Snapshot whole;
        core::Snapshot part;
        std::size_t last = 0; // Where the last moment has the next one, as they stay in the same order
        for (const std::unique_ptr<GameObject>& pObject : mObjects)
        {
            GameObject& object = *pObject;
            kept.id = object.mId;
            kept.name = object.mName;
            kept.prefab = object.mPrefab;
            kept.unread = object.mUnread.isNothing() ? std::string() : object.mUnread.write(false);
            kept.position = object.mPosition;
            kept.turn = object.mTurn;
            kept.angles = object.mAngles;
            kept.scale = object.mScale;
            kept.isActive = object.mIsActive;
            kept.children.resize(object.mChildren.size());
            std::transform(object.mChildren.begin(), object.mChildren.end(), kept.children.begin(), [](const GameObject* pChild) { return pChild->getId(); });
            kept.components.resize(object.mComponents.size());
            for (std::size_t i = 0; i < object.mComponents.size(); i++)
            {
                Component& component = *object.mComponents[i];
                KeptComponent& into = kept.components[i];
                into.id = component.mId;
                into.type = component.mType;
                into.isOn = component.mIsOn;
                into.hasStarted = component.mHasStarted;
                part.clear();
                passValues(component, part);
                copyTo(into.values, part);
                part.clear();
                component.onKeep(part);
                copyTo(into.own, part);
            }
            whole.clear();
            whole(kept);
            const std::size_t count = pLast != nullptr ? pLast->objects.size() : 0;
            const auto isIt = [&object](const Moment::Shared& pEach) { return pEach->id == object.mId; };
            const auto it = count > 0 ? std::find_if(pLast->objects.begin() + (std::ptrdiff_t)last, pLast->objects.end(), isIt) : moment.objects.end();
            const bool isThere = count > 0 && it != pLast->objects.end();
            last = isThere ? (std::size_t)(it - pLast->objects.begin()) + 1 : last;
            moment.objects.push_back(share(object.mId, whole.getFilled(), isThere ? *it : nullptr));
        }
        moment.pRest = keepRest(pLast);
        return moment;
    }

    Moment::Shared World::keepRest(const Moment* pLast) const
    {
        KeptWorld kept;
        std::for_each(mRoots.begin(), mRoots.end(), [&kept](const GameObject* pRoot) { kept.roots.push_back(pRoot->getId()); });
        std::for_each(mSolids.begin(), mSolids.end(), [&kept](const Solid* pSolid) { kept.solids.push_back(pSolid->getId()); });
        std::for_each(mPhysics.colliders.begin(), mPhysics.colliders.end(), [this, &kept](const cyclone::Collider* pCollider) { kept.colliders.push_back(findSolid(pCollider)); });
        const auto addBody = [this, &kept](const cyclone::RigidBody* pBody)
        {
            const auto it = mBodies.find(pBody);
            kept.bodies.push_back(it != mBodies.end() ? it->second->getId() : Id());
        };
        std::for_each(mPhysics.bodies.begin(), mPhysics.bodies.end(), addBody);
        for (const cyclone::TriggerTouch& touch : mPhysics.getInside())
        {
            kept.inside.push_back({ findSolid(touch.pTrigger), findSolid(touch.pOther) });
        }
        kept.isPaused = mIsPaused;
        core::Snapshot snapshot;
        snapshot(kept);
        CORE_ASSERT(!snapshot.getFilled().empty());
        CORE_ASSERT(kept.roots.size() <= mObjects.size());
        return share({}, snapshot.getFilled(), pLast != nullptr ? pLast->pRest : nullptr);
    }

    void World::goTo(const Moment& moment)
    {
        if (!CORE_ASSERT(mIsPlaying) || !CORE_ASSERT(mCalls == 0) || !CORE_ASSERT(moment.pRest != nullptr))
        {
            return;
        }
        const KeptWorld kept = readMoment(moment);
        mIsGoingBack = true;
        removeOthers(kept);
        makeMissing(kept);
        putPlaces(kept);
        std::vector<Id> changed = putValues(kept);
        startKept(kept);
        const std::vector<Id> again = putValues(kept); // As starting some can have changed others
        changed.insert(changed.end(), again.begin(), again.end());
        std::sort(changed.begin(), changed.end(), [](Id a, Id b) { return a.value < b.value; });
        changed.erase(std::unique(changed.begin(), changed.end()), changed.end());
        mCalls++;
        for (const Id id : changed)
        {
            findKept(id)->onChanged();
        }
        mCalls--;
        sweep();
        removeOthers(kept); // That any of those have added
        putPlaces(kept);
        putOwn(kept, true);
        putOwn(kept, true); // Again, as taking one out of the physics wakes the others
        putOwn(kept, false);
        putPhysics(kept);
        noteAllListening();
        mPlayedSeconds = moment.seconds;
        mHasNew = true;
        mIsGoingBack = false;
        noteChange();
        CORE_ASSERT(mObjects.size() == moment.objects.size());
    }

    void World::removeOthers(const KeptWorld& kept)
    {
        CORE_ASSERT(mCalls == 0);
        CORE_ASSERT(mIsGoingBack);
        std::vector<Component*> unstarted;
        for (const std::unique_ptr<GameObject>& pObject : mObjects)
        {
            pObject->mIsGoing = !kept.holds(pObject->mId);
            mHasGoing = mHasGoing || pObject->mIsGoing;
            for (const std::unique_ptr<Component>& pComponent : pObject->mComponents)
            {
                pComponent->mIsGoing = pComponent->mIsGoing || !kept.holds(pComponent->mId);
                mHasGoing = mHasGoing || pComponent->mIsGoing;
            }
        }
        sweep();
        mCalls++;
        for (const KeptObject& object : kept.objects)
        {
            for (const KeptComponent& component : object.components)
            {
                Component* pThere = findKept(component.id);
                if (pThere != nullptr && !component.hasStarted && std::exchange(pThere->mHasStarted, false))
                {
                    pThere->onStop();
                }
            }
        }
        mCalls--;
        sweep();
    }

    void World::makeMissing(const KeptWorld& kept)
    {
        CORE_ASSERT(mIsGoingBack);
        for (const KeptObject& each : kept.objects)
        {
            Object* pFound = find(each.id);
            GameObject* pThere = pFound != nullptr ? pFound->as<GameObject>() : nullptr;
            GameObject& object = pThere != nullptr ? *pThere : make(each.id);
            CORE_ASSERT(object.mId == each.id);
            for (const KeptComponent& component : each.components)
            {
                if (find(component.id) == nullptr)
                {
                    const ComponentType* pType = findComponentType(component.type);
                    const Component& made = object.addComponent(pType != nullptr ? pType->make() : std::make_unique<MissingComponent>(), component.type, component.id);
                    CORE_ASSERT(made.getId() == component.id);
                }
            }
        }
    }

    void World::putPlaces(const KeptWorld& kept)
    {
        CORE_ASSERT(mObjects.size() == kept.objects.size());
        sortAs(kept, mObjects);
        for (const std::unique_ptr<GameObject>& pObject : mObjects)
        {
            pObject->mpParent = nullptr; // Until what it's inside has it as one of its own
            pObject->mIsPlaced = false;
        }
        const auto findObject = [this](Id id) { return find(id)->as<GameObject>(); };
        for (std::size_t i = 0; i < kept.objects.size(); i++)
        {
            const KeptObject& each = kept.objects[i];
            GameObject& object = *mObjects[i];
            CORE_ASSERT(object.mId == each.id);
            object.mName = each.name;
            object.mPrefab = each.prefab;
            const core::Result<core::Data> unread = !each.unread.empty() ? core::Data::read(each.unread) : core::Result<core::Data>(core::Data());
            object.mUnread = unread.isOk() ? unread.getValue() : core::Data();
            object.mPosition = each.position;
            object.mTurn = each.turn;
            object.mAngles = each.angles;
            object.mScale = each.scale;
            object.mIsActive = each.isActive;
            object.mChildren.resize(each.children.size());
            std::transform(each.children.begin(), each.children.end(), object.mChildren.begin(), findObject);
            std::for_each(object.mChildren.begin(), object.mChildren.end(), [&object](GameObject* pChild) { pChild->mpParent = &object; });
            sortAs(kept, object.mComponents);
            for (std::size_t j = 0; j < each.components.size(); j++)
            {
                object.mComponents[j]->mIsOn = each.components[j].isOn;
            }
        }
        mRoots.resize(kept.roots.size());
        std::transform(kept.roots.begin(), kept.roots.end(), mRoots.begin(), findObject);
        CORE_ASSERT(list().size() == mObjects.size());
    }

    std::vector<Id> World::putValues(const KeptWorld& kept)
    {
        std::vector<Id> changed;
        core::Snapshot now;
        for (const KeptObject& object : kept.objects)
        {
            for (const KeptComponent& each : object.components)
            {
                Component& component = *findKept(each.id);
                now.clear();
                passValues(component, now);
                if (std::equal(now.getFilled().begin(), now.getFilled().end(), each.values.begin(), each.values.end()))
                {
                    continue;
                }
                core::Snapshot then(each.values);
                passValues(component, then);
                changed.push_back(each.id);
            }
        }
        CORE_ASSERT(mIsGoingBack);
        CORE_ASSERT(changed.size() <= kept.places.size());
        return changed;
    }

    void World::startKept(const KeptWorld& kept)
    {
        std::vector<Component*> late;
        for (const KeptObject& object : kept.objects)
        {
            for (const KeptComponent& each : object.components)
            {
                Component* pComponent = findKept(each.id);
                if (each.hasStarted && !pComponent->mHasStarted)
                {
                    late.push_back(pComponent);
                }
            }
        }
        std::for_each(late.begin(), late.end(), [this](Component* pComponent) { notePublished(*pComponent); });
        mCalls++;
        for (Component* pComponent : late)
        {
            CORE_ASSERT(mIsGoingBack);
            pComponent->mHasStarted = true;
            pComponent->onStart();
        }
        mCalls--;
        sweep();
        CORE_ASSERT(mCalls == 0);
    }

    void World::putOwn(const KeptWorld& kept, bool isForSolids)
    {
        CORE_ASSERT(mIsGoingBack);
        for (const KeptObject& object : kept.objects)
        {
            for (const KeptComponent& each : object.components)
            {
                Component& component = *findKept(each.id);
                if (component.isSolid() != isForSolids)
                {
                    continue;
                }
                core::Snapshot snapshot(each.own);
                component.onKeep(snapshot);
                if (!snapshot.isDone())
                {
                    engine::logWarning("OBJECTS: what a %s lists in onKeep() isn't the same each time, so %s isn't as it was", each.type.c_str(), object.name.c_str());
                }
            }
        }
        CORE_ASSERT(mCalls == 0);
    }

    void World::putPhysics(const KeptWorld& kept)
    {
        CORE_ASSERT(mSolids.size() == kept.solids.size());
        putInOrder(mSolids, kept.solids, [](const Solid* pSolid) { return pSolid->getId(); });
        putInOrder(mPhysics.colliders, kept.colliders, [this](const cyclone::Collider* pCollider) { return findSolid(pCollider); });
        const auto findBody = [this](const cyclone::RigidBody* pBody)
        {
            const auto it = mBodies.find(pBody);
            return it != mBodies.end() ? it->second->getId() : Id();
        };
        putInOrder(mPhysics.bodies, kept.bodies, findBody);
        mPhysics.updateColliders();
        std::vector<cyclone::TriggerTouch> inside;
        for (const KeptWorld::Inside& each : kept.inside)
        {
            const cyclone::TriggerTouch touch = { findCollider(each.trigger), findCollider(each.other) };
            if (touch.pTrigger != nullptr && touch.pOther != nullptr)
            {
                inside.push_back(touch);
            }
        }
        mPhysics.setInside(inside);
        mPhysics.clearCoherence();
        mIsPaused = kept.isPaused;
        CORE_ASSERT(mPhysics.getInside().size() <= kept.inside.size());
    }
}
