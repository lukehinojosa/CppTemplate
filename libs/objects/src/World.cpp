#include "objects/World.h"

#include <algorithm>
#include <random>
#include <utility>

#include <core/Assert.h>
#include <engine/SpritePainter.h>
#include <engine/SpriteSheet.h>
#include <engine/TileSheet.h>
#include <engine/Tools.h>
#include <ui/Theme.h>

#include "Prefab.h"
#include "objects/Body.h"

namespace objects
{
    namespace
    {
        constexpr std::uint64_t MOST_ID = 0xffffffffffff; // Numbers this large are still exact wherever else a file is read

        std::uint64_t pickNumber()
        {
            static std::mt19937_64 numbers{ std::random_device{}() };
            return std::uniform_int_distribution<std::uint64_t>(1, MOST_ID)(numbers);
        }
    }

    World::World() : mpPainter(std::make_unique<engine::SpritePainter>()), mpPrefabs(std::make_shared<PrefabStore>()) {}

    World::~World()
    {
        CORE_ASSERT(mCalls == 0);
        clear();
    }

    Id World::makeId() const
    {
        Id id{ pickNumber() };
        // Bounded: finding one that's taken is next to impossible, let alone twice
        while (mById.contains(id.value))
        {
            id.value = pickNumber();
        }
        CORE_ASSERT(!id.isNone());
        return id;
    }

    void World::note(Object& object, Id id)
    {
        CORE_ASSERT(object.mpWorld == nullptr);
        object.mpWorld = this;
        object.mId = id.isNone() || mById.contains(id.value) ? makeId() : id;
        mById[object.mId.value] = &object;
        CORE_ASSERT(find(object.mId) == &object);
    }

    GameObject& World::make(Id id)
    {
        std::unique_ptr<GameObject> pObject = std::make_unique<GameObject>();
        pObject->mType = GameObject::TYPE;
        note(*pObject, id);
        mObjects.push_back(std::move(pObject));
        CORE_ASSERT(!mObjects.empty());
        return *mObjects.back();
    }

    GameObject& World::add(const std::string& name, GameObject* pParent)
    {
        CORE_ASSERT(pParent == nullptr || pParent->mpWorld == this);
        GameObject& object = make({});
        object.setName(name);
        link(object, pParent, AT_END);
        noteChange();
        return object;
    }

    void World::link(GameObject& object, GameObject* pParent, std::size_t place)
    {
        CORE_ASSERT(object.mpParent == nullptr);
        std::vector<GameObject*>& siblings = getSiblings(pParent);
        CORE_ASSERT(std::find(siblings.begin(), siblings.end(), &object) == siblings.end());
        siblings.insert(siblings.begin() + (std::ptrdiff_t)std::min(place, siblings.size()), &object);
        object.mpParent = pParent;
        object.moved();
    }

    void World::unlink(GameObject& object)
    {
        std::vector<GameObject*>& siblings = getSiblings(object.mpParent);
        const auto it = std::find(siblings.begin(), siblings.end(), &object);
        if (CORE_ASSERT(it != siblings.end()))
        {
            siblings.erase(it);
        }
        object.mpParent = nullptr;
        CORE_ASSERT(std::find(mRoots.begin(), mRoots.end(), &object) == mRoots.end());
    }

    std::size_t World::findPlace(const GameObject& object) const
    {
        const std::vector<GameObject*>& siblings = object.mpParent != nullptr ? object.mpParent->mChildren : mRoots;
        const auto it = std::find(siblings.begin(), siblings.end(), &object);
        CORE_ASSERT(it != siblings.end());
        return (std::size_t)(it - siblings.begin());
    }

    bool World::move(GameObject& object, GameObject* pParent, Keep keep, std::size_t place)
    {
        if (!CORE_ASSERT(object.mpWorld == this) || (pParent != nullptr && (pParent->mpWorld != this || object.holds(*pParent))))
        {
            return false;
        }
        const engine::Vector3 position = object.getWorldPosition();
        const engine::Quaternion turn = object.getWorldTurn();
        const engine::Vector3 scale = object.getWorldScale();
        const bool isSame = object.mpParent == pParent;
        const std::size_t now = findPlace(object);
        unlink(object);
        link(object, pParent, isSame && place != AT_END && place > now ? place - 1 : place); // As taking it out moved the rest up
        if (keep == Keep::WORLD_PLACE && !isSame)
        {
            object.setWorldPlace(position, turn);
            const engine::Vector3 around = pParent != nullptr ? pParent->getWorldScale() : engine::Vector3{ 1.0f, 1.0f, 1.0f };
            const auto divide = [](float a, float b) { return b != 0.0f ? a / b : 1.0f; };
            object.setScale({ divide(scale.x, around.x), divide(scale.y, around.y), divide(scale.z, around.z) });
        }
        noteChange();
        CORE_ASSERT(object.mpParent == pParent);
        return true;
    }

    void World::remove(GameObject& object)
    {
        if (!CORE_ASSERT(object.mpWorld == this))
        {
            return;
        }
        for (GameObject* pInside : list(object))
        {
            pInside->mIsGoing = true;
        }
        mHasGoing = true;
        noteChange();
        sweep();
        CORE_ASSERT(mCalls > 0 || !mHasGoing);
    }

    void World::clear()
    {
        CORE_ASSERT(mCalls == 0);
        stop();
        mRoots.clear();
        mById.clear();
        mObjects.clear();
        noteChange();
        CORE_ASSERT(mSolids.empty());
    }

    void World::stopGoing()
    {
        mCalls++; // As they can take others away
        for (std::size_t i = 0; i < mObjects.size(); i++)
        {
            GameObject& object = *mObjects[i];
            for (std::size_t j = 0; j < object.mComponents.size(); j++)
            {
                Component& component = *object.mComponents[j];
                component.mIsGoing = component.mIsGoing || object.mIsGoing;
                if (component.mIsGoing && component.mIsPublishing)
                {
                    keepValues(component);
                    forgetPublished(component);
                }
                if (component.mIsGoing && component.mIsListening)
                {
                    forgetListening(component);
                }
                if (component.mIsGoing && std::exchange(component.mHasStarted, false))
                {
                    component.onStop();
                }
            }
        }
        mCalls--;
        CORE_ASSERT(mCalls >= 0);
    }

    void World::sweep()
    {
        if (mCalls > 0 || !mHasGoing)
        {
            return;
        }
        stopGoing();
        mHasGoing = false;
        for (const std::unique_ptr<GameObject>& pObject : mObjects)
        {
            const auto isGoing = [this](const std::unique_ptr<Component>& pComponent)
            {
                if (pComponent->mIsGoing)
                {
                    mById.erase(pComponent->mId.value);
                }
                return pComponent->mIsGoing;
            };
            std::erase_if(pObject->mComponents, isGoing);
            if (pObject->mIsGoing)
            {
                std::vector<GameObject*>& siblings = getSiblings(pObject->mpParent);
                std::erase(siblings, pObject.get());
                mById.erase(pObject->mId.value);
            }
        }
        std::erase_if(mObjects, [](const std::unique_ptr<GameObject>& pObject) { return pObject->mIsGoing; });
        CORE_ASSERT(mById.size() >= mObjects.size());
        CORE_ASSERT(mRoots.size() <= mObjects.size());
    }

    Object* World::find(Id id) const
    {
        const auto it = mById.find(id.value);
        return it != mById.end() ? it->second : nullptr;
    }

    GameObject* World::find(std::string_view name) const
    {
        const std::vector<GameObject*> found = findAll(name);
        return !found.empty() ? found.front() : nullptr;
    }

    std::vector<GameObject*> World::findAll(std::string_view name) const
    {
        std::vector<GameObject*> found;
        if (name.starts_with('#'))
        {
            Object* pFound = find(readId(name.substr(1)));
            GameObject* pObject = pFound != nullptr ? pFound->as<GameObject>() : nullptr;
            return pObject != nullptr ? std::vector<GameObject*>{ pObject } : found;
        }
        const bool isPath = name.find('/') != std::string_view::npos;
        for (GameObject* pObject : list())
        {
            CORE_ASSERT(pObject != nullptr);
            if (isPath ? pObject->getPath() == name : pObject->getName() == name)
            {
                found.push_back(pObject);
            }
        }
        CORE_ASSERT(found.size() <= mObjects.size());
        return found;
    }

    std::vector<GameObject*> World::list(GameObject& from)
    {
        std::vector<GameObject*> listed;
        std::vector<GameObject*> left = { &from };
        // Bounded: each object is inside only one other, so it comes up once
        while (!left.empty())
        {
            GameObject* pObject = left.back();
            left.pop_back();
            CORE_ASSERT(pObject != nullptr);
            listed.push_back(pObject);
            left.insert(left.end(), pObject->mChildren.rbegin(), pObject->mChildren.rend());
        }
        CORE_ASSERT(listed.front() == &from);
        return listed;
    }

    std::vector<GameObject*> World::list() const
    {
        std::vector<GameObject*> listed;
        for (GameObject* pRoot : mRoots)
        {
            const std::vector<GameObject*> inside = list(*pRoot);
            listed.insert(listed.end(), inside.begin(), inside.end());
        }
        CORE_ASSERT(listed.size() == mObjects.size());
        return listed;
    }

    Component* World::findOwn(std::string_view type) const
    {
        CORE_ASSERT(!type.empty());
        for (const std::unique_ptr<GameObject>& pObject : mObjects)
        {
            CORE_ASSERT(pObject != nullptr);
            Component* pFound = pObject->find(type);
            if (pFound != nullptr && pFound->isInUse())
            {
                return pFound;
            }
        }
        return nullptr;
    }

    Component* World::findUsed(std::string_view type) const
    {
        Component* pFound = findOwn(type);
        CORE_ASSERT(mpGlobal != this);
        return pFound == nullptr && mpGlobal != nullptr ? mpGlobal->findOwn(type) : pFound;
    }
}
