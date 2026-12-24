#include "Prefab.h"

#include <algorithm>
#include <array>
#include <utility>

#include <core/Assert.h>

namespace objects
{
    namespace
    {
        // Of an object, besides the values it lists itself
        constexpr std::array<std::string_view, 5> KEPT_APART = { "id", "parent", "prefab", "unread", "components" };

        bool isSame(const core::Data& one, const core::Data& other)
        {
            return one.write(false) == other.write(false);
        }

        // The values that aren't what they were
        core::Data compareValues(const core::Data& original, const core::Data& now)
        {
            core::Data changed = core::Data::makeGroup();
            for (std::size_t i = 0; i < now.getCount(); i++)
            {
                const std::string& name = now.getName(i);
                CORE_ASSERT(!name.empty());
                if (std::find(KEPT_APART.begin(), KEPT_APART.end(), name) == KEPT_APART.end() && !isSame(original.get(name), now.at(i)))
                {
                    changed.set(name, now.at(i));
                }
            }
            CORE_ASSERT(changed.getCount() <= now.getCount());
            return changed;
        }

        // Which one of a list of components has that Id, or how many there are when none has
        std::size_t findComponent(const core::Data& list, const std::string& id)
        {
            std::size_t i = 0;
            // Bounded: by how many there are
            while (i < list.getCount() && list.at(i).get("id").getText() != id)
            {
                i++;
            }
            CORE_ASSERT(i <= list.getCount());
            return i;
        }

        void setSome(core::Data& group, const char* pName, core::Data list)
        {
            CORE_ASSERT(pName != nullptr);
            if (list.getCount() > 0)
            {
                group.set(pName, std::move(list));
            }
        }

        void compareComponents(const core::Data& original, const core::Data& now, core::Data& changes)
        {
            core::Data changed = core::Data::makeList();
            core::Data removed = core::Data::makeList();
            core::Data order = core::Data::makeList();
            core::Data usual = core::Data::makeList(); // The order they'd have without being told
            core::Data added = core::Data::makeList();
            for (std::size_t i = 0; i < original.getCount(); i++)
            {
                const core::Data& id = original.at(i).get("id");
                (findComponent(now, id.getText()) < now.getCount() ? usual : removed).add(id);
            }
            for (std::size_t i = 0; i < now.getCount(); i++)
            {
                const core::Data& component = now.at(i);
                const core::Data& before = original.at(findComponent(original, component.get("id").getText()));
                order.add(component.get("id"));
                if (before.isNothing())
                {
                    usual.add(component.get("id"));
                    added.add(component);
                    continue;
                }
                core::Data change = core::Data::makeGroup();
                change.set("id", component.get("id"));
                if (component.get("on").getFlag(true) != before.get("on").getFlag(true))
                {
                    change.set("on", component.get("on"));
                }
                setSome(change, "values", compareValues(before.get("values"), component.get("values")));
                if (change.getCount() > 1)
                {
                    changed.add(std::move(change));
                }
            }
            CORE_ASSERT(order.getCount() == usual.getCount());
            setSome(changes, "components", std::move(changed));
            setSome(changes, "added", std::move(added));
            setSome(changes, "removed", std::move(removed));
            if (!isSame(order, usual))
            {
                changes.set("order", std::move(order));
            }
        }

        void setValues(core::Data& group, const core::Data& values)
        {
            CORE_ASSERT(group.isGroup());
            for (std::size_t i = 0; i < values.getCount(); i++)
            {
                group.set(values.getName(i), values.at(i));
            }
        }
    }

    const core::Data* Prefab::find(Id id) const
    {
        const auto it = places.find(id.value);
        CORE_ASSERT(it == places.end() || it->second < objects.size());
        return it != places.end() ? &objects[it->second] : nullptr;
    }

    Id Prefab::getOutermost() const
    {
        CORE_ASSERT(isThere());
        return readId(objects.front().get("id").getText());
    }

    void Prefab::add(core::Data object)
    {
        const Id id = readId(object.get("id").getText());
        CORE_ASSERT(!id.isNone());
        places[id.value] = objects.size();
        ids.insert(id.value);
        if (isThere())
        {
            children[readId(object.get("parent").getText()).value].push_back(id);
        }
        const core::Data& components = object.get("components");
        for (std::size_t i = 0; i < components.getCount(); i++)
        {
            ids.insert(readId(components.at(i).get("id").getText()).value);
        }
        objects.push_back(std::move(object));
        CORE_ASSERT(places.size() <= ids.size());
    }

    Id convertId(Id id, Id instance)
    {
        CORE_ASSERT(!instance.isNone());
        return { id.value ^ instance.value };
    }

    core::Data renewIds(const core::Data& data, const std::function<std::optional<std::string>(Id id)>& renew)
    {
        const std::string text = data.write(false);
        std::string renewed;
        renewed.reserve(text.size());
        CORE_ASSERT(renew != nullptr);
        std::size_t at = 0;
        // Bounded: each time goes past another quoted text
        while (at < text.size())
        {
            const std::size_t start = std::min(text.find('"', at), text.size());
            std::size_t end = start + 1;
            // Bounded: by the text's length
            while (end < text.size() && text[end] != '"')
            {
                end += text[end] == '\\' ? 2 : 1;
            }
            renewed.append(text, at, start - at);
            const Id id = end < text.size() ? readId(std::string_view(text).substr(start + 1, end - start - 1)) : Id();
            const std::optional<std::string> other = id.isNone() ? std::nullopt : renew(id);
            at = std::min(end + 1, text.size());
            renewed += other.has_value() ? "\"" + *other + "\"" : text.substr(std::min(start, text.size()), at - std::min(start, text.size()));
        }
        const core::Result<core::Data> read = core::Data::read(renewed);
        CORE_ASSERT(read.isOk());
        return read.isOk() ? read.getValue() : data;
    }

    core::Data makeObject(const Prefab& prefab, const core::Data& original, Id instance)
    {
        const Id outermost = prefab.getOutermost();
        const auto renew = [&prefab, outermost, instance](Id id) -> std::optional<std::string>
        {
            if (id == outermost)
            {
                return writeId(instance);
            }
            return prefab.ids.contains(id.value) ? std::optional<std::string>(writeId(convertId(id, instance))) : std::nullopt;
        };
        core::Data object = renewIds(original, renew);
        object.remove("prefab"); // Of one that's inside the prefab
        object.remove("unread");
        CORE_ASSERT(object.has("id"));
        CORE_ASSERT(object.has("components"));
        return object;
    }

    core::Data findChanges(const core::Data& original, const core::Data& now)
    {
        CORE_ASSERT(original.get("id").getText() == now.get("id").getText());
        core::Data changes = core::Data::makeGroup();
        changes.set("id", now.get("id"));
        setSome(changes, "values", compareValues(original, now));
        compareComponents(original.get("components"), now.get("components"), changes);
        CORE_ASSERT(changes.getCount() > 0);
        return changes.getCount() > 1 ? changes : core::Data();
    }

    void applyChanges(core::Data& object, const core::Data& changes)
    {
        CORE_ASSERT(object.get("components").isList());
        setValues(object, changes.get("values"));
        std::vector<core::Data> components;
        const auto isListed = [](const core::Data& list, const std::string& id)
        {
            std::size_t i = 0;
            // Bounded: by how many there are
            while (i < list.getCount() && list.at(i).getText() != id)
            {
                i++;
            }
            return i;
        };
        for (std::size_t i = 0; i < object.get("components").getCount(); i++)
        {
            core::Data component = object.get("components").at(i);
            const std::string id = component.get("id").getText();
            const core::Data& change = changes.get("components").at(findComponent(changes.get("components"), id));
            if (isListed(changes.get("removed"), id) < changes.get("removed").getCount())
            {
                continue;
            }
            component.set("on", change.get("on").getFlag(component.get("on").getFlag(true)));
            core::Data values = component.get("values");
            if (change.has("values") && values.isGroup())
            {
                setValues(values, change.get("values"));
                component.set("values", std::move(values));
            }
            components.push_back(std::move(component));
        }
        for (std::size_t i = 0; i < changes.get("added").getCount(); i++)
        {
            const core::Data& added = changes.get("added").at(i);
            const auto isThere = [&added](const core::Data& component) { return component.get("id").getText() == added.get("id").getText(); };
            if (std::none_of(components.begin(), components.end(), isThere)) // Or the prefab has it by now
            {
                components.push_back(added);
            }
        }
        const core::Data& order = changes.get("order");
        const auto isBefore = [&order, &isListed](const core::Data& one, const core::Data& other) { return isListed(order, one.get("id").getText()) < isListed(order, other.get("id").getText()); };
        std::stable_sort(components.begin(), components.end(), isBefore);
        core::Data list = core::Data::makeList();
        for (core::Data& component : components)
        {
            list.add(std::move(component));
        }
        object.set("components", std::move(list));
        CORE_ASSERT(object.has("id"));
    }
}
