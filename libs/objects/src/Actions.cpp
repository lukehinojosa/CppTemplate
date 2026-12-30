#include "objects/Actions.h"

#include <algorithm>
#include <array>
#include <charconv>

#include <core/Assert.h>

#include "objects/InputEvents.h"
#include "objects/Link.h"
#include "objects/Music.h"
#include "objects/UsualEvents.h"
#include "objects/World.h"

namespace objects
{
    namespace
    {
        void addActions(const Events& events, const std::string& start, bool isUsual, std::vector<Action>& all)
        {
            for (const Connection& connection : events.getAll())
            {
                if (connection.kind == Connection::Kind::DOES)
                {
                    CORE_ASSERT(connection.values.size() <= 1);
                    all.push_back({ start + std::string(connection.name), std::string(connection.help), !connection.values.empty() ? std::optional<Property>(connection.values.front()) : std::nullopt, isUsual });
                }
            }
        }

        void addTold(Component& component, std::vector<Connection>& all)
        {
            Events events(component);
            component.connect(events);
            for (const Connection& connection : events.getAll())
            {
                const auto isSame = [&connection](const Connection& other) { return other.name == connection.name; };
                if (connection.kind == Connection::Kind::TELLS && std::none_of(all.begin(), all.end(), isSame))
                {
                    CORE_ASSERT(!connection.name.empty());
                    all.push_back(connection);
                }
            }
        }
    }

    std::vector<Action> listActions(GameObject& object)
    {
        std::vector<Action> all;
        for (const std::unique_ptr<Component>& pComponent : object.getComponents())
        {
            Events events(*pComponent);
            pComponent->connect(events);
            addActions(events, nameComponent(*pComponent) + ".", false, all);
        }
        Events own(object);
        object.connect(own);
        addActions(own, {}, true, all);
        for (const std::unique_ptr<Component>& pComponent : object.getComponents())
        {
            Events events(*pComponent);
            pComponent->connectUsual(events);
            addActions(events, nameComponent(*pComponent) + ".", true, all);
        }
        CORE_ASSERT(all.size() >= own.getAll().size());
        return all;
    }

    std::vector<Connection> listTold(const GameObject& object)
    {
        std::vector<Connection> all;
        for (const std::unique_ptr<Component>& pComponent : object.getComponents())
        {
            CORE_ASSERT(pComponent != nullptr);
            addTold(*pComponent, all);
        }
        return all;
    }

    std::vector<Connection> listAllTold()
    {
        std::vector<Connection> all = listInputEvents();
        for (const ComponentType& type : getComponentTypes())
        {
            CORE_ASSERT(type.make != nullptr);
            addTold(*type.make(), all);
        }
        std::sort(all.begin(), all.end(), [](const Connection& one, const Connection& other) { return one.name < other.name; });
        return all;
    }

    std::vector<Property> listCarried(std::string_view event)
    {
        const std::vector<Connection> all = listAllTold();
        const auto it = std::find_if(all.begin(), all.end(), [event](const Connection& told) { return told.name == event; });
        CORE_ASSERT(!event.empty());
        return it != all.end() ? it->values : std::vector<Property>();
    }

    std::vector<std::string> listAnnounced(const World& world, Id object)
    {
        std::vector<std::string> all;
        for (const World* pWorld : { &world, static_cast<const World*>(world.getGlobal()) })
        {
            for (const GameObject* pObject : pWorld != nullptr ? pWorld->list() : std::vector<GameObject*>())
            {
                CORE_ASSERT(pObject != nullptr);
                for (const std::unique_ptr<Component>& pComponent : pObject->getComponents())
                {
                    const Link* pLink = pComponent->as<Link>();
                    const bool isIt = pLink != nullptr && pLink->does == ANNOUNCE && !pLink->with.empty() && pLink->with.find('{') == std::string::npos;
                    const GameObject* pTeller = isIt && !object.isNone() ? pLink->findTarget() : nullptr;
                    if (isIt && (object.isNone() || (pTeller != nullptr && pTeller->getId() == object)) && std::find(all.begin(), all.end(), pLink->with) == all.end())
                    {
                        all.push_back(pLink->with);
                    }
                }
            }
        }
        return all;
    }

    bool isUsualEvent(std::string_view name)
    {
        constexpr std::array<std::string_view, 9> USUAL = { Beat::TYPE, PartBegan::TYPE, Clicked::TYPE, Entered::TYPE, Left::TYPE, Knocked::TYPE, Began::TYPE, Finished::TYPE, Reached::TYPE };
        CORE_ASSERT(!name.empty());
        return std::find(USUAL.begin(), USUAL.end(), name) != USUAL.end() || isInputEvent(name) || isBehaviourEvent(name);
    }

    std::span<const std::string_view> getBehaviourEvents()
    {
        static constexpr std::array<std::string_view, 23> ALL = { PickedUp::TYPE, Opened::TYPE, Closed::TYPE, Refused::TYPE, Hurt::TYPE, Healed::TYPE, Died::TYPE, Noticed::TYPE, LostSight::TYPE, Said::TYPE, Agreed::TYPE, Remembered::TYPE, Won::TYPE, Lifted::TYPE, LetGo::TYPE, TookSand::TYPE, LetSandGo::TYPE, Knocked::TYPE, EnteredWater::TYPE, LeftWater::TYPE, WentUnder::TYPE, CameUp::TYPE, Clicked::TYPE };
        CORE_ASSERT(!ALL.empty());
        return ALL;
    }

    bool isBehaviourEvent(std::string_view name)
    {
        const std::span<const std::string_view> all = getBehaviourEvents();
        CORE_ASSERT(!name.empty());
        return std::find(all.begin(), all.end(), name) != all.end();
    }

    Component* findComponent(const GameObject& object, std::string_view name)
    {
        const std::size_t colon = name.find(':');
        const std::string_view type = name.substr(0, colon);
        CORE_ASSERT(type.size() <= name.size());
        int number = 1;
        if (colon != std::string_view::npos)
        {
            const std::string_view digits = name.substr(colon + 1);
            const std::from_chars_result read = std::from_chars(digits.data(), digits.data() + digits.size(), number);
            number = read.ec == std::errc() && read.ptr == digits.data() + digits.size() ? number : 0;
        }
        for (const std::unique_ptr<Component>& pComponent : object.getComponents())
        {
            CORE_ASSERT(pComponent != nullptr);
            number -= pComponent->getType() == type ? 1 : 0;
            if (number == 0 && pComponent->getType() == type)
            {
                return pComponent.get();
            }
        }
        return nullptr;
    }

    std::string nameComponent(const Component& component)
    {
        CORE_ASSERT(component.hasObject());
        int number = 0;
        for (const std::unique_ptr<Component>& pComponent : component.getObject().getComponents())
        {
            number += pComponent->getType() == component.getType() ? 1 : 0;
            if (pComponent.get() == &component)
            {
                break;
            }
        }
        CORE_ASSERT(number > 0);
        return number > 1 ? component.getType() + ":" + std::to_string(number) : component.getType();
    }
}
