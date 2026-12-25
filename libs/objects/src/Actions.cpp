#include "objects/Actions.h"

#include <algorithm>
#include <charconv>

#include <core/Assert.h>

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
        std::vector<Connection> all;
        for (const ComponentType& type : getComponentTypes())
        {
            CORE_ASSERT(type.make != nullptr);
            addTold(*type.make(), all);
        }
        std::sort(all.begin(), all.end(), [](const Connection& one, const Connection& other) { return one.name < other.name; });
        return all;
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
