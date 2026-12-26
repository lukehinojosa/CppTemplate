#pragma once

#include <concepts>
#include <functional>
#include <optional>
#include <string_view>
#include <type_traits>
#include <vector>

#include <core/Assert.h>

#include "Event.h"
#include "Property.h"
#include "Reference.h"

namespace objects
{
    class GameObject;
    class Object;

    // One line of what a component lists in connect()
    struct Connection
    {
        enum class Kind
        {
            TELLS, // An event
            HEARS, // An event
            DOES // Something it can be told to do
        };

        Kind kind = Kind::TELLS;
        std::string_view name;
        std::string_view help{};
        std::vector<Property> values{}; // What the event carries, or the one the action takes, without a way to read or change it
        bool isFromOne = false; // It only hears it from the one below, which can be none
        Id from{};
        std::function<Told()> make{}; // One of that event with its usual values, unless only its name is known
    };

    // What Component::connect() gives its events and actions to. It lists them, or passes on one that has happened, whatever
    // it's for, so connect() always has to go through all of them.
    class Events
    {
    public:
        // To list them
        explicit Events(const Object& owner) : mpOwner(&owner) {}
        // To pass one on to whatever it does about it
        Events(const Object& owner, const Told& told) : mpOwner(&owner), mpTold(&told) {}
        // To have it do something, with what that takes, or nothing
        Events(const Object& owner, std::string_view action, const core::Data& value) : mpOwner(&owner), mAction(action), mpValue(&value) {}

        // That it does so itself is up to it, with tell()
        template<IsEvent T> void tells(std::string_view help = {})
        {
            if (isListing())
            {
                mList.push_back({ .kind = Connection::Kind::TELLS, .name = T::TYPE, .help = help, .values = describe<T>(), .make = []() { return makeUsual<T>(); } });
            }
        }
        // One that's only known by its name, as it is to a Link
        void tellsNamed(std::string_view name, std::string_view help = {});

        // Whoever told of it. What's done can take the event, and after that the GameObject* it came from, which is null when it
        // came from none or that has gone: [this](const CoinTaken& taken) { mWorth += taken.worth; }
        template<IsEvent T, typename Do> void on(Do act, std::string_view help = {}) { hear<T>(act, help, false, {}); }

        class FromOne
        {
        public:
            FromOne(Events& events, Id from) : mpEvents(&events), mFrom(from) {}
            template<IsEvent T, typename Do> void on(Do act, std::string_view help = {}) const { mpEvents->hear<T>(act, help, true, mFrom); }

        private:
            Events* mpEvents;
            Id mFrom;
        };
        // Only when it's that object or component that told of it, or never while it's none: events.from(mDoor).on<Opened>(...);
        template<typename T> [[nodiscard]] FromOne from(const Reference<T>& one) { return { *this, one.id }; }
        // For one that's only known by its name, as it is to a Link. From anyone, unless it's given who.
        void onNamed(std::string_view name, std::optional<Id> from, const std::function<void(const Told&)>& act, std::string_view help = {});

        // Something it can be told to do, by a name such as "open"; see World::act()
        template<typename Do> void can(std::string_view action, Do act, std::string_view help = {})
        {
            static_assert(std::is_invocable_v<Do&>, "What's done takes nothing");
            CORE_ASSERT(!action.empty());
            if (isListing())
            {
                mList.push_back({ .kind = Connection::Kind::DOES, .name = action, .help = help });
            }
            else if (!mHasActed && action == mAction)
            {
                mHasActed = true;
                act();
            }
        }

        // One that takes a value, which is any that visit() can list: events.can<float>("fade", [this](float seconds) { ... },
        // { .help = "Until it's silent", .unit = "s" });
        template<typename T, typename Do> void can(std::string_view action, Do act, Hints about = {})
        {
            static_assert(std::is_invocable_v<Do&, const T&>, "What's done takes that value");
            CORE_ASSERT(!action.empty());
            const bool isIt = !isListing() && !mHasActed && action == mAction;
            if (!isListing() && !isIt)
            {
                return;
            }
            T value{};
            const std::string_view help = about.help;
            Properties one;
            one("value", value, std::move(about));
            if (isListing())
            {
                mList.push_back({ .kind = Connection::Kind::DOES, .name = action, .help = help, .values = takeNames(one) });
            }
            else if (take(one))
            {
                mHasActed = true;
                act(value);
            }
        }

        const std::vector<Connection>& getAll() const& { return mList; }
        const std::vector<Connection>& getAll() && = delete; // As with Properties
        const Connection* find(Connection::Kind kind, std::string_view name) const;
        // Whether there was something by the name it was given, and it was given what that takes. Or whether the event that was
        // passed on was heard.
        [[nodiscard]] bool hasActed() const { return mHasActed; }

    private:
        [[nodiscard]] bool isListing() const { return mpTold == nullptr && mAction.empty(); }
        [[nodiscard]] bool isFrom(Id one) const;
        // Puts what it was given in there, if it can be that
        [[nodiscard]] bool take(const Properties& one) const;
        GameObject* findTeller() const;
        static std::vector<Property> takeNames(const Properties& values);

        template<IsEvent T> static Told makeUsual()
        {
            static const T USUAL{};
            return makeTold(USUAL);
        }

        template<typename T> static std::vector<Property> describe()
        {
            if constexpr (requires(T& event, Properties& values) { event.visit(values); })
            {
                T example{};
                Properties values;
                example.visit(values);
                return takeNames(values);
            }
            else
            {
                return {};
            }
        }

        template<typename T, typename Do> void hear(Do& act, std::string_view help, bool isFromOne, Id from)
        {
            if (isListing())
            {
                mList.push_back({ .kind = Connection::Kind::HEARS, .name = T::TYPE, .help = help, .values = describe<T>(), .isFromOne = isFromOne, .from = from, .make = []() { return makeUsual<T>(); } });
                return;
            }
            const bool isIt = mpTold != nullptr && mpTold->name == T::TYPE && (!isFromOne || isFrom(from));
            if (!isIt || !CORE_ASSERT(mpTold->size == sizeof(T))) // Or there are two by the same name
            {
                return;
            }
            mHasActed = true;
            const T& event = *static_cast<const T*>(mpTold->pEvent);
            if constexpr (std::is_invocable_v<Do&, const T&, GameObject*>)
            {
                act(event, findTeller());
            }
            else if constexpr (std::is_invocable_v<Do&, const T&>)
            {
                act(event);
            }
            else
            {
                static_assert(std::is_invocable_v<Do&>, "What's done takes the event, the event and a GameObject*, or nothing");
                act();
            }
        }

        const Object* mpOwner;
        const Told* mpTold = nullptr;
        std::string_view mAction{};
        const core::Data* mpValue = nullptr;
        bool mHasActed = false;
        std::vector<Connection> mList;
    };
}
