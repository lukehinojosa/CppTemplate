#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <utility>

#include <core/Assert.h>
#include <engine/SavedValues.h>
#include <engine/Tools.h>

#include "objects/World.h"

// What components publish by name, for others to show and to keep between runs
namespace objects
{
    namespace
    {
        constexpr std::string_view FULL = ".full"; // After a name, for what that is when it's full
        constexpr double EXACT = 1.0e15; // Whole numbers up to here are

        // Its digits after a colon, such as speed:1, taken off the name
        std::optional<int> takeDigits(std::string_view& name)
        {
            const std::size_t colon = name.rfind(':');
            const bool hasDigits = colon != std::string_view::npos && colon + 2 == name.size() && name.back() >= '0' && name.back() <= '9';
            if (!hasDigits)
            {
                return std::nullopt;
            }
            const int digits = name.back() - '0';
            name = name.substr(0, colon);
            CORE_ASSERT(digits >= 0 && digits <= 9);
            return digits;
        }
    }

    float NamedValue::getShare() const
    {
        CORE_ASSERT(property.read != nullptr);
        const double share = full > 0.0 ? property.read().getNumber() / full : 0.0;
        return std::isfinite(share) ? (float)std::clamp(share, 0.0, 1.0) : 0.0f;
    }

    const NamedValue* NamedValues::find(std::string_view name) const
    {
        const auto it = std::find_if(mList.begin(), mList.end(), [name](const NamedValue& value) { return value.property.name == name; });
        return it != mList.end() ? &*it : nullptr;
    }

    std::string showValue(const core::Data& value, std::optional<int> digits)
    {
        switch (value.getKind())
        {
        case core::Data::Kind::FLAG:
            return value.getFlag() ? "yes" : "no";
        case core::Data::Kind::TEXT:
            return value.getText();
        case core::Data::Kind::WHOLE:
        case core::Data::Kind::NUMBER:
            break;
        case core::Data::Kind::NOTHING:
        case core::Data::Kind::LIST:
        case core::Data::Kind::GROUP:
            return value.write(false);
        }
        const double number = value.getNumber();
        const bool isWhole = number == std::floor(number) && std::fabs(number) < EXACT;
        CORE_ASSERT(!digits.has_value() || *digits >= 0);
        return digits.has_value() || isWhole ? engine::format("%.*f", digits.value_or(0), number) : engine::format("%.6g", number);
    }

    void World::notePublished(Component& component)
    {
        CORE_ASSERT(&component.getWorld() == this);
        if (!mIsPlaying)
        {
            return;
        }
        NamedValues values(component);
        component.publish(values);
        for (const NamedValue& value : values.getAll())
        {
            component.mIsPublishing = true;
            std::vector<Id>& owners = mPublished[std::string(value.property.name)];
            if (std::find(owners.begin(), owners.end(), component.getId()) != owners.end())
            {
                continue;
            }
            if (!owners.empty())
            {
                engine::logWarning("OBJECTS: %s publishes %s, which something else here does already, so that one is used", component.getName().c_str(), std::string(value.property.name).c_str());
            }
            const std::optional<NamedValue> other = owners.empty() && value.isSaved ? findValue(value.property.name) : std::nullopt;
            if (other.has_value() && other->isSaved)
            {
                engine::logWarning("OBJECTS: %s saves %s, as does %s in another scene, so what's saved goes back and forth between them", component.getName().c_str(), std::string(value.property.name).c_str(), other->pOwner->getName().c_str());
            }
            owners.push_back(component.getId());
            const bool isFirst = owners.size() == 1;
            const core::Data saved = value.isSaved && isFirst && mServices.pSaved != nullptr ? mServices.pSaved->get(value.property.name) : core::Data();
            if (!saved.isNothing() && value.property.findProblem(saved).empty())
            {
                value.property.write(saved);
            }
        }
        CORE_ASSERT(values.getAll().size() <= mPublished.size());
    }

    void World::forgetPublished(const Component& component)
    {
        for (std::pair<const std::string, std::vector<Id>>& published : mPublished)
        {
            CORE_ASSERT(!published.first.empty());
            std::erase(published.second, component.getId());
        }
        CORE_ASSERT(component.mIsPublishing);
    }

    void World::keepValues(Component& component) const
    {
        if (!component.mIsPublishing || mServices.pSaved == nullptr)
        {
            return;
        }
        NamedValues values(component);
        component.publish(values);
        for (const NamedValue& value : values.getAll())
        {
            CORE_ASSERT(value.property.read != nullptr);
            const auto it = mPublished.find(value.property.name);
            const bool isTheirs = it != mPublished.end() && !it->second.empty() && it->second.front() == component.getId();
            if (value.isSaved && isTheirs)
            {
                mServices.pSaved->set(value.property.name, value.property.read());
            }
        }
    }

    void World::keepValues() const
    {
        if (mServices.pSaved == nullptr)
        {
            return;
        }
        std::vector<Id> kept; // As one can publish several
        for (const std::pair<const std::string, std::vector<Id>>& published : mPublished)
        {
            Object* pOwner = !published.second.empty() ? find(published.second.front()) : nullptr;
            if (pOwner != nullptr && std::find(kept.begin(), kept.end(), pOwner->getId()) == kept.end())
            {
                CORE_ASSERT(pOwner->getType() != GameObject::TYPE);
                kept.push_back(pOwner->getId());
                keepValues(static_cast<Component&>(*pOwner));
            }
        }
        CORE_ASSERT(kept.size() <= mPublished.size());
    }

    std::vector<const World*> World::listWorlds() const
    {
        const World* pLast = mpGlobal != nullptr ? mpGlobal : this;
        std::vector<const World*> worlds(pLast->mLevels.rbegin(), pLast->mLevels.rend());
        for (const World* pWorld : { this, pLast })
        {
            if (std::find(worlds.begin(), worlds.end(), pWorld) == worlds.end())
            {
                worlds.push_back(pWorld);
            }
        }
        CORE_ASSERT(!worlds.empty());
        return worlds;
    }

    std::optional<NamedValue> World::findOwnValue(std::string_view name) const
    {
        const auto it = mPublished.find(name);
        if (it == mPublished.end())
        {
            return std::nullopt;
        }
        CORE_ASSERT(!name.empty());
        for (const Id id : it->second)
        {
            Object* pOwner = find(id);
            Component* pComponent = pOwner != nullptr && pOwner->getType() != GameObject::TYPE ? static_cast<Component*>(pOwner) : nullptr;
            if (pComponent == nullptr || !pComponent->isInUse())
            {
                continue;
            }
            NamedValues values(*pComponent);
            pComponent->publish(values);
            if (const NamedValue* pValue = values.find(name)) // It may have another name by now
            {
                return *pValue;
            }
        }
        return std::nullopt;
    }

    std::optional<NamedValue> World::findValue(std::string_view name) const
    {
        for (const World* pWorld : listWorlds())
        {
            CORE_ASSERT(pWorld != nullptr);
            std::optional<NamedValue> found = pWorld->findOwnValue(name);
            if (found.has_value())
            {
                return found;
            }
        }
        return std::nullopt;
    }

    core::Data World::getValue(std::string_view name) const
    {
        const std::optional<NamedValue> found = findValue(name);
        CORE_ASSERT(!found.has_value() || found->pOwner != nullptr);
        if (!found.has_value() && name.ends_with(FULL))
        {
            const std::optional<NamedValue> whole = findValue(name.substr(0, name.size() - FULL.size()));
            return whole.has_value() ? core::Data(whole->full) : core::Data();
        }
        return found.has_value() ? found->property.read() : core::Data();
    }

    bool World::setValue(std::string_view name, const core::Data& value) const
    {
        const std::optional<NamedValue> found = findValue(name);
        if (!found.has_value())
        {
            return false;
        }
        const std::string problem = found->property.findProblem(value);
        if (!problem.empty())
        {
            engine::logWarning("OBJECTS: %s %s", std::string(name).c_str(), problem.c_str());
            return false;
        }
        CORE_ASSERT(found->pOwner != nullptr);
        found->property.write(value);
        found->pOwner->onChanged();
        const World& theirs = found->pOwner->getWorld();
        theirs.keepValues(*found->pOwner);
        return true;
    }

    std::string World::fillWith(std::string_view pattern, const std::function<std::optional<NamedValue>(std::string_view)>& find, bool& isWhole)
    {
        std::string text;
        isWhole = true;
        std::size_t start = 0;
        for (std::size_t open = pattern.find('{'); open != std::string_view::npos; open = pattern.find('{', start))
        {
            const std::size_t close = pattern.find('}', open);
            if (close == std::string_view::npos)
            {
                break;
            }
            text += pattern.substr(start, open - start);
            start = close + 1;
            std::string_view name = pattern.substr(open + 1, close - open - 1);
            const std::optional<int> digits = takeDigits(name);
            std::optional<NamedValue> found = find(name);
            const bool isFull = !found.has_value() && name.ends_with(FULL);
            found = isFull ? find(name.substr(0, name.size() - FULL.size())) : found;
            if (!found.has_value())
            {
                isWhole = false;
                text += pattern.substr(open, start - open);
                continue;
            }
            text += showValue(isFull ? core::Data(found->full) : found->property.read(), digits);
            CORE_ASSERT(start > open);
        }
        return text + std::string(pattern.substr(start));
    }

    std::optional<std::string> World::fillText(std::string_view pattern) const
    {
        bool isWhole = false;
        std::string text = fillWith(pattern, [this](std::string_view name) { return findValue(name); }, isWhole);
        return isWhole ? std::optional<std::string>(std::move(text)) : std::nullopt;
    }

    std::optional<std::string> World::fillText(std::string_view pattern, const core::Data& first) const
    {
        const auto findFirst = [this, &first](std::string_view name) -> std::optional<NamedValue>
        {
            if (!first.has(name))
            {
                return findValue(name);
            }
            NamedValue value;
            value.property.name = name;
            value.property.read = [&first, name]() { return first.get(name); };
            return value;
        };
        bool isWhole = false;
        std::string text = fillWith(pattern, findFirst, isWhole);
        CORE_ASSERT(first.isGroup() || first.isNothing());
        return isWhole ? std::optional<std::string>(std::move(text)) : std::nullopt;
    }

    std::string World::fillStartText(std::string_view pattern) const
    {
        bool isWhole = false;
        std::string text = fillWith(pattern, [this](std::string_view name) { return findStartValue(name); }, isWhole);
        CORE_ASSERT(isWhole || !text.empty());
        return text;
    }

    std::optional<NamedValue> World::findStartValue(std::string_view name) const
    {
        if (mIsPlaying)
        {
            return findValue(name);
        }
        const std::vector<NamedValue> values = listValues();
        const auto it = std::find_if(values.begin(), values.end(), [name](const NamedValue& value) { return value.property.name == name; });
        CORE_ASSERT(it == values.end() || it->pOwner != nullptr);
        return it != values.end() ? std::optional<NamedValue>(*it) : std::nullopt;
    }

    std::vector<NamedValue> World::listValues() const
    {
        std::vector<NamedValue> all;
        const auto add = [&all](Component& component)
        {
            NamedValues values(component);
            component.publish(values);
            for (const NamedValue& value : values.getAll())
            {
                const auto isSame = [&value](const NamedValue& other) { return other.property.name == value.property.name; };
                if (std::none_of(all.begin(), all.end(), isSame))
                {
                    all.push_back(value);
                }
            }
        };
        for (const World* pWorld : listWorlds())
        {
            CORE_ASSERT(pWorld != nullptr);
            pWorld->forEach(add);
        }
        return all;
    }
}
