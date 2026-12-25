#include <algorithm>
#include <array>
#include <utility>

#include <core/Assert.h>
#include <engine/Tools.h>

#include "objects/Events.h"
#include "objects/World.h"

// Passing events on to whoever hears them, and having components do what they can be told to
namespace objects
{
    namespace
    {
        constexpr int MOST_ROUNDS = 32; // Of events that others set off, after which they must be going in a circle
        constexpr std::size_t MOST_WAITING = 10000; // For when each sets off several
    }

    void Component::tellAll(const Told& told)
    {
        CORE_ASSERT(hasObject());
        getWorld().tell(told, this);
    }

    void World::noteListening(Component& component)
    {
        CORE_ASSERT(mIsPlaying);
        Events events(component);
        component.connect(events);
        for (const Connection& connection : events.getAll())
        {
            if (connection.kind != Connection::Kind::HEARS)
            {
                continue;
            }
            std::vector<Id>& listeners = mListening[std::string(connection.name)];
            component.mIsListening = true;
            if (std::find(listeners.begin(), listeners.end(), component.getId()) == listeners.end())
            {
                listeners.push_back(component.getId());
            }
        }
        CORE_ASSERT(!component.mIsListening || !mListening.empty());
    }

    void World::noteAllListening()
    {
        CORE_ASSERT(mIsPlaying);
        mListening.clear();
        for (const std::unique_ptr<GameObject>& pObject : mObjects)
        {
            for (const std::unique_ptr<Component>& pComponent : pObject->mComponents)
            {
                if (pComponent->mHasStarted)
                {
                    noteListening(*pComponent);
                }
            }
        }
        CORE_ASSERT(mCalls == 0);
    }

    void World::forgetListening(const Component& component)
    {
        CORE_ASSERT(component.mIsListening);
        for (std::pair<const std::string, std::vector<Id>>& listeners : mListening)
        {
            CORE_ASSERT(!listeners.first.empty());
            std::erase(listeners.second, component.getId());
        }
    }

    void World::checkListed(Component& component, std::string_view name)
    {
        CORE_ASSERT(!name.empty());
        const auto it = mTellers.find(component.getType());
        if (it != mTellers.end() && it->second.contains(name))
        {
            return;
        }
        Events events(component);
        component.connect(events);
        if (events.find(Connection::Kind::TELLS, name) == nullptr)
        {
            engine::logWarning("OBJECTS: a %s tells of %s, which it doesn't list in connect(), so the editor can't show that it does", component.getType().c_str(), std::string(name).c_str());
        }
        mTellers[component.getType()].emplace(name); // So it's only said once
    }

    void World::tell(const Told& told, Component* pFrom)
    {
        CORE_ASSERT(told.pEvent != nullptr);
        if (!mIsPlaying || mIsGoingBack)
        {
            return;
        }
        Told known = told;
        known.pWorld = this;
        if (pFrom != nullptr)
        {
            CORE_ASSERT(&pFrom->getWorld() == this);
            known.object = pFrom->getObject().getId();
            known.component = pFrom->getId();
            checkListed(*pFrom, told.name);
        }
        World& first = getFirst();
        if (first.mIsTelling || first.mStarting > 0)
        {
            first.addWaiting(known, *this);
            return;
        }
        first.mIsTelling = true;
        first.mRound = 0;
        tellNow(known);
        first.mIsTelling = false;
        first.tellWaiting();
    }

    void World::addWaiting(const Told& told, World& from)
    {
        const int round = mIsTelling ? mRound + 1 : 0;
        CORE_ASSERT(mpGlobal == nullptr);
        if (round > MOST_ROUNDS || (round > 0 && mWaiting.size() >= MOST_WAITING))
        {
            if (mCircles.emplace(told.name).second)
            {
                engine::logWarning("OBJECTS: %s and what hears it keep setting each other off, so that was stopped", std::string(told.name).c_str());
            }
            return;
        }
        Waiting waiting = { told, told.copy(), round, &from };
        CORE_ASSERT(waiting.pKept != nullptr);
        waiting.told.pEvent = waiting.pKept.get();
        waiting.told.copy = nullptr;
        mWaiting.push_back(std::move(waiting));
    }

    void World::tellWaiting()
    {
        CORE_ASSERT(!mIsTelling);
        if (mWaiting.empty())
        {
            return;
        }
        mIsTelling = true;
        for (std::size_t i = 0; i < mWaiting.size(); i++) // By number, as those can set off more
        {
            const Waiting next = mWaiting[i];
            mRound = next.round;
            next.pFrom->tellNow(next.told);
        }
        mWaiting.clear();
        mIsTelling = false;
        CORE_ASSERT(mRound <= MOST_ROUNDS);
    }

    void World::tellNow(const Told& told)
    {
        CORE_ASSERT(getFirst().mIsTelling);
        const std::array<World*, 2> hearing = { this, mpGlobal != nullptr ? mpGlobal : getLevel() };
        for (World* pWorld : hearing)
        {
            if (pWorld != nullptr)
            {
                pWorld->mCalls++; // So nothing goes before they've all been told
            }
        }
        for (World* pWorld : hearing)
        {
            if (pWorld != nullptr && pWorld->mIsPlaying && !pWorld->mIsGoingBack)
            {
                pWorld->tellOwn(told);
            }
        }
        for (World* pWorld : hearing)
        {
            if (pWorld != nullptr)
            {
                pWorld->mCalls--;
                pWorld->sweep();
                CORE_ASSERT(pWorld->mCalls >= 0);
            }
        }
    }

    void World::tellOwn(const Told& told)
    {
        CORE_ASSERT(mCalls > 0);
        const auto it = mListening.find(told.name);
        if (it == mListening.end())
        {
            return;
        }
        for (std::size_t i = 0; i < it->second.size(); i++)
        {
            Object* pFound = find(it->second[i]);
            Component* pComponent = pFound != nullptr && pFound->getType() != GameObject::TYPE ? static_cast<Component*>(pFound) : nullptr;
            if (CORE_ASSERT(pComponent != nullptr) && pComponent->mHasStarted && pComponent->isInUse())
            {
                Events events(*pComponent, told);
                pComponent->connect(events);
            }
        }
    }

    bool World::act(Component& component, std::string_view action)
    {
        CORE_ASSERT(&component.getWorld() == this);
        if (!mIsPlaying || !component.mHasStarted || !component.isInUse() || !CORE_ASSERT(!action.empty()))
        {
            return false;
        }
        mCalls++;
        Events events(component, action);
        component.connect(events);
        mCalls--;
        sweep();
        return events.hasActed();
    }
}
