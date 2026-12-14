#pragma once

#include <map>

#include "Event.h"
#include "Trackable.h"

namespace core
{
    class EventListener;

    // Global publish/subscribe hub: listeners register for event types and fireEvent calls them
    class EventSystem : public Trackable
    {
    public:
        // Most listeners one event type can have
        static constexpr std::size_t MAX_LISTENERS_PER_EVENT = 64;

        static void createInstance();
        static void destroyInstance();
        [[nodiscard]] static EventSystem* getInstance() { return mspInstance; }

        void init();
        void cleanup();

        void addListener(EventType type, EventListener* pListener);
        void removeListener(EventType type, EventListener* pListener);
        void removeListenerFromAllEvents(EventListener* pListener);

        // Listeners may add or remove listeners while handling the event
        void fireEvent(const Event& theEvent);

        std::size_t getNumListeners() const { return mListeners.size(); }

    private:
        [[nodiscard]] bool isListening(EventType type, const EventListener* pListener) const;

        EventSystem() = default;
        ~EventSystem() { mspInstance = nullptr; }

        static EventSystem* mspInstance;
        std::multimap<EventType, EventListener*> mListeners;
        bool mIsInitted = false;
    };
}
