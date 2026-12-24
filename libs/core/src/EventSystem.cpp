#include "core/EventSystem.h"
#include "core/EventListener.h"

#include "core/Assert.h"
#include "core/FixedVector.h"

namespace core
{
    EventSystem* EventSystem::mspInstance = nullptr;

    EventSystem::~EventSystem()
    {
        mspInstance = nullptr;
    }

    EventSystem* EventSystem::getInstance()
    {
        return mspInstance;
    }

    void EventSystem::createInstance()
    {
        static EventSystem instance;
        mspInstance = &instance;
    }

    void EventSystem::destroyInstance()
    {
        if (mspInstance != nullptr)
        {
            mspInstance->cleanup();
        }
        mspInstance = nullptr;
    }

    void EventSystem::init()
    {
        cleanup();
        mIsInitted = true;
    }

    void EventSystem::cleanup()
    {
        mListeners.clear();
        mIsInitted = false;
    }

    void EventSystem::addListener(EventType type, EventListener* pListener)
    {
        if (!CORE_ASSERT(pListener != nullptr) || isListening(type, pListener))
        {
            return;
        }
        if (CORE_ASSERT(mListeners.count(type) < MAX_LISTENERS_PER_EVENT))
        {
            mListeners.emplace(type, pListener);
        }
    }

    void EventSystem::removeListener(EventType type, EventListener* pListener)
    {
        if (!CORE_ASSERT(type != INVALID_EVENT_TYPE))
        {
            return;
        }
        if (!CORE_ASSERT(pListener != nullptr))
        {
            return;
        }
        auto range = mListeners.equal_range(type);
        for (auto it = range.first; it != range.second; ++it)
        {
            if (it->second == pListener)
            {
                mListeners.erase(it);
                return;
            }
        }
    }

    void EventSystem::removeListenerFromAllEvents(EventListener* pListener)
    {
        if (!CORE_ASSERT(pListener != nullptr))
        {
            return;
        }
        for (auto it = mListeners.begin(); it != mListeners.end();)
        {
            if (it->second == pListener)
            {
                it = mListeners.erase(it);
            }
            else
            {
                ++it;
            }
        }
    }

    bool EventSystem::isListening(EventType type, const EventListener* pListener) const
    {
        if (!CORE_ASSERT(pListener != nullptr) || !CORE_ASSERT(type != INVALID_EVENT_TYPE))
        {
            return false;
        }
        const auto range = mListeners.equal_range(type);
        for (auto it = range.first; it != range.second; ++it)
        {
            if (it->second == pListener)
            {
                return true;
            }
        }
        return false;
    }

    void EventSystem::fireEvent(const Event& theEvent)
    {
        const EventType type = theEvent.getType();
        if (!CORE_ASSERT(type != INVALID_EVENT_TYPE))
        {
            return;
        }

        // Snapshot first, since a handler can change the listener map
        FixedVector<EventListener*, MAX_LISTENERS_PER_EVENT> targets;
        const auto range = mListeners.equal_range(type);
        for (auto it = range.first; it != range.second; ++it)
        {
            if (!targets.push(it->second))
            {
                break;
            }
        }
        for (EventListener* pListener : targets)
        {
            CORE_ASSERT(pListener != nullptr);
            // Skip anyone removed by an earlier handler in this same dispatch
            if (isListening(type, pListener))
            {
                pListener->handleEvent(theEvent);
            }
        }
    }
}
