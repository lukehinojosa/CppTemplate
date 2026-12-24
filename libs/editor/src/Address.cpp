#include "editor/Address.h"

#include <array>
#include <charconv>
#include <utility>

#include <core/Assert.h>
#include <objects/World.h>

namespace editor
{
    namespace
    {
        constexpr std::array<std::string_view, 3> AXES = { ".x", ".y", ".z" };
        constexpr const char* ON = "on";

        // Everything a value can be asked for by, for when it's mistyped
        std::string listNames(objects::Object& object)
        {
            std::string names;
            const objects::Properties values = listValues(object);
            for (const objects::Property& property : values.getAll())
            {
                names.append(names.empty() ? "" : ", ").append(property.name);
            }
            return names.empty() ? "nothing" : names;
        }
    }

    objects::Properties listValues(objects::Object& object)
    {
        objects::Properties values;
        if (object.getType() != objects::GameObject::TYPE)
        {
            objects::Component& component = static_cast<objects::Component&>(object);
            const auto read = [&component]() { return core::Data(component.isOn()); };
            const auto write = [&component](const core::Data& data) { component.setOn(data.getFlag(component.isOn())); };
            values.add({ .name = ON, .kind = objects::Property::Kind::FLAG, .hints = { .help = "Off, it does nothing and isn't drawn" }, .read = read, .write = write });
        }
        object.visit(values);
        CORE_ASSERT(object.getType().empty() == false);
        return values;
    }

    void setValues(objects::Object& object, const core::Data& values)
    {
        CORE_ASSERT(values.isGroup());
        if (object.getType() != objects::GameObject::TYPE && values.has(ON))
        {
            objects::Component& component = static_cast<objects::Component&>(object);
            component.setOn(values.get(ON).getFlag(component.isOn()));
        }
        object.load(values);
        object.getWorld().noteChange();
    }

    objects::Component* findComponent(const objects::GameObject& object, std::string_view name)
    {
        const std::size_t colon = name.find(':');
        const std::string_view type = name.substr(0, colon);
        int number = 1;
        if (colon != std::string_view::npos)
        {
            const std::string_view digits = name.substr(colon + 1);
            const std::from_chars_result read = std::from_chars(digits.data(), digits.data() + digits.size(), number);
            number = read.ec == std::errc() && read.ptr == digits.data() + digits.size() ? number : 0;
        }
        for (const std::unique_ptr<objects::Component>& pComponent : object.getComponents())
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

    std::string nameComponent(const objects::Component& component)
    {
        int number = 0;
        for (const std::unique_ptr<objects::Component>& pComponent : component.getObject().getComponents())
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

    core::Result<Address> readAddress(const objects::GameObject& object, std::string_view text)
    {
        Address address;
        std::string_view left = text;
        const std::size_t dot = left.find('.');
        const std::string_view first = left.substr(0, dot);
        if (findComponent(object, first) != nullptr)
        {
            address.component = first;
            left = dot != std::string_view::npos ? left.substr(dot + 1) : std::string_view();
        }
        for (std::size_t i = 0; i < AXES.size(); i++)
        {
            if (address.axis < 0 && left.ends_with(AXES[i]))
            {
                address.axis = (int)i;
                left.remove_suffix(AXES[i].size());
            }
        }
        address.value = left;
        if (address.component.empty() && left.find('.') != std::string_view::npos)
        {
            return core::Result<Address>::failure(object.getName() + " has no " + std::string(first));
        }
        CORE_ASSERT(address.axis < (int)AXES.size());
        return address;
    }

    std::string writeAddress(const Address& address)
    {
        CORE_ASSERT(address.axis < (int)AXES.size());
        std::string text = address.component.empty() ? address.value : address.component + "." + address.value;
        if (address.axis >= 0)
        {
            text += AXES[(std::size_t)address.axis];
        }
        return text;
    }

    core::Result<Place> findPlace(objects::GameObject& object, const Address& address)
    {
        using Kind = objects::Property::Kind;
        objects::Object* pObject = &object;
        if (!address.component.empty())
        {
            pObject = findComponent(object, address.component);
        }
        if (pObject == nullptr)
        {
            return core::Result<Place>::failure(object.getName() + " has no " + address.component);
        }
        const objects::Properties values = listValues(*pObject);
        const objects::Property* pProperty = values.find(address.value);
        if (pProperty == nullptr)
        {
            const std::string what = address.component.empty() ? object.getName() : address.component;
            return core::Result<Place>::failure(what + " has no value called \"" + address.value + "\"; there's " + listNames(*pObject));
        }
        const bool isVector = !pProperty->isList && (pProperty->kind == Kind::VECTOR3 || (pProperty->kind == Kind::VECTOR2 && address.axis < 2));
        if (address.axis >= 0 && !isVector)
        {
            return core::Result<Place>::failure(address.value + " has no " + std::string(AXES[(std::size_t)address.axis].substr(1)));
        }
        CORE_ASSERT(pProperty->read != nullptr);
        return Place{ pObject, *pProperty, address.axis };
    }

    core::Data findOriginalValue(objects::GameObject& object, const Address& address)
    {
        CORE_ASSERT(!address.value.empty());
        return findOriginalValue(object, object.getWorld().findOriginal(object), address);
    }

    core::Data findOriginalValue(objects::GameObject& object, const core::Data& original, const Address& address)
    {
        const bool isPlace = address.value == "position" || address.value == "turn";
        const objects::Component* pComponent = !address.component.empty() ? findComponent(object, address.component) : nullptr;
        if (original.isNothing() || (address.component.empty() && isPlace && !object.getPrefab().empty()) || (!address.component.empty() && pComponent == nullptr))
        {
            return {}; // Where an instance is was never the prefab's
        }
        core::Data value = pComponent == nullptr ? original.get(address.value) : core::Data();
        const core::Data& components = original.get("components");
        for (std::size_t i = 0; i < components.getCount() && pComponent != nullptr; i++)
        {
            if (components.at(i).get("id").getText() == objects::writeId(pComponent->getId()))
            {
                value = address.value == "on" ? components.at(i).get("on") : components.at(i).get("values").get(address.value);
            }
        }
        CORE_ASSERT(address.axis < (int)AXES.size());
        return address.axis >= 0 ? value.at((std::size_t)address.axis) : value;
    }
}
