#include <algorithm>
#include <array>
#include <utility>

#include <core/Assert.h>
#include <engine/Tools.h>

#include "objects/Actions.h"
#include "objects/EventHistory.h"
#include "objects/Events.h"
#include "objects/InputEvents.h"
#include "objects/Link.h"
#include "objects/World.h"

// Passing events on to whoever hears them, and having components do what they can be told to
namespace objects
{
    namespace
    {
        constexpr int MOST_ROUNDS = 32; // Of events that others set off, after which they must be going in a circle
        constexpr std::size_t MOST_WAITING = 10000; // For when each sets off several

        Told makeNamed(std::string_view event)
        {
            CORE_ASSERT(!event.empty());
            for (const Connection& connection : listInputEvents())
            {
                if (connection.name == event)
                {
                    return connection.make();
                }
            }
            for (const ComponentType& type : getComponentTypes())
            {
                const std::unique_ptr<Component> pComponent = type.make();
                Events events(*pComponent);
                pComponent->connect(events);
                for (const Connection& connection : events.getAll())
                {
                    if (connection.name == event && connection.make != nullptr)
                    {
                        return connection.make();
                    }
                }
            }
            static const char NOTHING = 0; // As it carries nothing
            Told told;
            told.pEvent = &NOTHING;
            told.copy = []() -> std::shared_ptr<const void> { return std::make_shared<const char>(NOTHING); };
            told.save = [](const void* /*pEvent*/) { return core::Data::makeGroup(); };
            return told;
        }
    }

    void Component::tellAll(const Told& told)
    {
        CORE_ASSERT(hasObject());
        getWorld().tell(told, this);
    }

    void Component::connectUsual(Events& events)
    {
        CORE_ASSERT(hasObject());
        events.can("turnOn", [this]() { setOn(true); });
        events.can("turnOff", [this]() { setOn(false); });
        events.can("toggle", [this]() { setOn(!isOn()); }, "On when it's off, and off when it's on");
    }

    void World::noteConnected(Component& component)
    {
        CORE_ASSERT(&component.getWorld() == this);
        if (mIsPlaying && component.mHasStarted) // Or it's noted when it does
        {
            noteListening(component);
        }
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

    void World::announce(GameObject& from, std::string_view event)
    {
        CORE_ASSERT(&from.getWorld() == this);
        announce(from.getId(), event);
    }

    void World::announce(Id from, std::string_view event)
    {
        if (!mIsPlaying || mIsGoingBack || !CORE_ASSERT(!event.empty()))
        {
            return;
        }
        auto it = mAnnounced.find(event);
        if (it == mAnnounced.end())
        {
            it = mAnnounced.emplace(event, makeNamed(event)).first;
        }
        Told told = it->second;
        told.name = it->first; // Which stays, as it may have to wait
        told.object = from;
        tell(told, nullptr);
        CORE_ASSERT(!it->first.empty());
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
        EventHistory* pHistory = getEventHistory();
        if (pHistory != nullptr)
        {
            pHistory->begin(told);
        }
        const std::array<World*, 2> hearing = { this, mpGlobal != nullptr ? mpGlobal : getLevel() };
        for (World* pWorld : hearing)
        {
            if (pWorld != nullptr)
            {
                pWorld->mCalls++; // So nothing goes before they've all been told
            }
        }
        for (const bool isToLinks : { false, true }) // Links last, so named values that go by the event are right for them
        {
            for (World* pWorld : hearing)
            {
                if (pWorld != nullptr && pWorld->mIsPlaying && !pWorld->mIsGoingBack)
                {
                    pWorld->tellOwn(told, isToLinks);
                }
            }
        }
        if (pHistory != nullptr)
        {
            pHistory->end();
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

    void World::tellOwn(const Told& told, bool isToLinks)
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
            if (CORE_ASSERT(pComponent != nullptr) && (pComponent->getType() == Link::TYPE) == isToLinks && pComponent->mHasStarted && pComponent->isInUse())
            {
                Events events(*pComponent, told);
                pComponent->connect(events);
                if (!isToLinks && events.hasActed() && getEventHistory() != nullptr) // Links say so themselves
                {
                    getEventHistory()->noteHeard(*pComponent);
                }
            }
        }
    }

    bool World::act(Component& component, std::string_view action, const core::Data& value)
    {
        CORE_ASSERT(&component.getWorld() == this);
        if (!mIsPlaying || component.mIsGoing || component.getObject().mIsGoing || !CORE_ASSERT(!action.empty()))
        {
            return false;
        }
        mCalls++;
        Events events(component, action, value);
        if (component.mHasStarted && component.isInUse())
        {
            component.connect(events);
        }
        component.connectUsual(events); // Also when it's off, or nothing could turn it on
        mCalls--;
        sweep();
        return events.hasActed();
    }

    core::Result<bool> World::act(GameObject& object, std::string_view action, const std::string& with)
    {
        using Outcome = core::Result<bool>;
        CORE_ASSERT(&object.getWorld() == this);
        const std::vector<Action> all = listActions(object);
        const auto it = std::find_if(all.begin(), all.end(), [action](const Action& each) { return each.name == action; });
        if (it == all.end())
        {
            return Outcome::failure(object.getName() + " can't do " + std::string(action));
        }
        const core::Result<core::Data> value = it->takes.has_value() ? readTyped(*it->takes, with, *this) : core::Result<core::Data>(core::Data());
        if (!value.isOk())
        {
            return Outcome::failure("what " + it->name + " takes " + value.getError());
        }
        const std::size_t dot = action.rfind('.');
        if (dot != std::string_view::npos)
        {
            Component* pComponent = objects::findComponent(object, action.substr(0, dot));
            return CORE_ASSERT(pComponent != nullptr) && act(*pComponent, action.substr(dot + 1), value.getValue());
        }
        if (!mIsPlaying || object.mIsGoing)
        {
            return false;
        }
        mCalls++;
        Events events(object, action, value.getValue());
        object.connect(events);
        mCalls--;
        sweep();
        return true;
    }
}
