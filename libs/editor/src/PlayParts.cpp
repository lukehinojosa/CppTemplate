#include "PlayParts.h"

#include <algorithm>
#include <cmath>
#include <utility>

#include <core/Assert.h>

#include "editor/Address.h"

namespace editor
{
    using core::Data;
    using objects::GameObject;
    using objects::Id;
    using objects::World;

    namespace
    {
        using Kind = PlayChange::Kind;

        objects::Component* findComponentOf(const GameObject& object, Id id)
        {
            for (const std::unique_ptr<objects::Component>& pComponent : object.getComponents())
            {
                CORE_ASSERT(pComponent != nullptr);
                if (pComponent->getId() == id)
                {
                    return pComponent.get();
                }
            }
            return nullptr;
        }

        Id getParentId(const GameObject& object)
        {
            const GameObject* pParent = object.getParent();
            CORE_ASSERT(pParent != &object);
            return pParent != nullptr ? pParent->getId() : Id();
        }

        // What it's a value of, or null
        objects::Object* findSubject(const World& world, const PlayChange& change)
        {
            GameObject* pObject = findObject(world, change.object);
            CORE_ASSERT(!change.object.isNone());
            return pObject == nullptr || change.component.isNone() ? static_cast<objects::Object*>(pObject) : findComponentOf(*pObject, change.component);
        }

        // Whether it, or any in a list, stands for something that isn't there
        bool pointsNowhere(const World& world, const Data& value)
        {
            const World* pGlobal = world.getGlobal();
            const auto isLost = [&world, pGlobal](const Data& one)
            {
                const Id id = objects::readId(one.getText());
                return !id.isNone() && world.find(id) == nullptr && (pGlobal == nullptr || pGlobal->find(id) == nullptr);
            };
            CORE_ASSERT(pGlobal != &world);
            bool isAny = isLost(value);
            for (std::size_t i = 0; i < value.getCount() && !isAny; i++)
            {
                isAny = isLost(value.at(i));
            }
            return isAny;
        }

        void restoreAll(World& world, const ObjectStates& states)
        {
            const auto hasParent = [&world](const ObjectState& state) { return getParent(state).isNone() || findObject(world, getParent(state)) != nullptr; };
            std::vector<const ObjectState*> early; // Before what they're inside
            for (const ObjectState& state : states)
            {
                if (!hasParent(state))
                {
                    early.push_back(&state);
                }
                const GameObject* pMade = world.restore(state.data, state.place);
                CORE_ASSERT(pMade != nullptr);
            }
            for (const ObjectState* pState : early)
            {
                const GameObject* pMade = world.restore(pState->data, pState->place);
                CORE_ASSERT(pMade != nullptr);
            }
            world.readPrefabs();
        }

        void moveKept(World& world, GameObject& object, const PlayChange& change)
        {
            const bool isMoved = world.move(object, findObject(world, change.parent), World::Keep::WORLD_PLACE, change.place);
            CORE_ASSERT(isMoved);
            CORE_ASSERT(change.data.isGroup());
            if (change.isPlaced)
            {
                setValues(object, change.data);
            }
        }

        std::string findMoveProblem(const World& world, const GameObject& object, Id parent)
        {
            const GameObject* pParent = findObject(world, parent);
            CORE_ASSERT(&object.getWorld() == &world);
            if (pParent == nullptr && !parent.isNone())
            {
                return "what it's inside isn't in the scene";
            }
            return pParent != nullptr && (pParent == &object || object.holds(*pParent)) ? "it can't go inside itself" : std::string();
        }
    }

    bool isPlaceName(std::string_view name)
    {
        return std::find(PLACE_NAMES.begin(), PLACE_NAMES.end(), name) != PLACE_NAMES.end();
    }

    GameObject* findObject(const World& world, Id id)
    {
        objects::Object* pFound = !id.isNone() ? world.find(id) : nullptr;
        return pFound != nullptr ? pFound->as<GameObject>() : nullptr;
    }

    Id getParent(const ObjectState& state)
    {
        return objects::readId(state.data.get("parent").getText());
    }

    std::size_t findEntry(const Data& components, const std::string& id)
    {
        CORE_ASSERT(!id.empty());
        for (std::size_t i = 0; i < components.getCount(); i++)
        {
            if (components.at(i).get("id").getText() == id)
            {
                return i;
            }
        }
        return components.getCount();
    }

    bool isSamePart(double before, double after, bool isRough)
    {
        const double least = isRough ? 0.0001 * std::max(1.0, std::abs(before)) : 0.0;
        CORE_ASSERT(least >= 0.0);
        return std::abs(after - before) <= least;
    }

    Data mergeParts(const Data& now, const PlayChange& change)
    {
        if (change.parts.empty() || now.getCount() != change.parts.size())
        {
            return change.data;
        }
        Data merged = Data::makeList();
        for (std::size_t i = 0; i < change.parts.size(); i++)
        {
            merged.add(change.parts[i] ? change.data.at(i) : now.at(i));
        }
        CORE_ASSERT(merged.getCount() == change.data.getCount());
        return merged;
    }

    void changeComponent(Data& component, const PlayChange& change)
    {
        CORE_ASSERT(!change.value.empty());
        CORE_ASSERT(component.isGroup());
        if (change.value == "on")
        {
            component.set("on", change.data);
            return;
        }
        Data& values = component["values"];
        values.set(change.value, mergeParts(values.get(change.value), change));
    }

    void changeState(ObjectState& state, const PlayChange& change)
    {
        CORE_ASSERT(state.id == change.object);
        if (change.kind == Kind::VALUE && change.component.isNone())
        {
            state.data.set(change.value, mergeParts(state.data.get(change.value), change));
            return;
        }
        if (change.kind == Kind::MOVED)
        {
            state.place = change.place;
            state.data.remove("parent");
            if (!change.parent.isNone())
            {
                state.data.set("parent", objects::writeId(change.parent));
            }
            for (const char* pName : PLACE_NAMES)
            {
                if (change.isElsewhere)
                {
                    state.data.set(pName, change.data.get(pName));
                }
            }
            return;
        }
        const Data& before = state.data.get("components");
        const std::size_t which = findEntry(before, objects::writeId(change.component));
        Data components = Data::makeList();
        for (std::size_t i = 0; i < before.getCount(); i++)
        {
            Data entry = before.at(i);
            if (i == which && change.kind == Kind::VALUE)
            {
                changeComponent(entry, change);
            }
            if (i != which || change.kind != Kind::COMPONENT_REMOVED)
            {
                components.add(std::move(entry));
            }
        }
        if (change.kind == Kind::COMPONENT_ADDED)
        {
            components.add(change.data);
        }
        state.data.set("components", std::move(components));
        CORE_ASSERT(state.data.get("components").isList());
    }

    Data readKeptValue(const World& world, const PlayChange& change)
    {
        objects::Object* pSubject = findSubject(world, change);
        CORE_ASSERT(change.kind == Kind::VALUE);
        if (pSubject == nullptr)
        {
            return {};
        }
        const objects::Properties values = listValues(*pSubject);
        const auto it = std::find_if(values.getAll().begin(), values.getAll().end(), [&change](const objects::Property& property) { return property.name == change.value; });
        return it != values.getAll().end() ? it->read() : Data();
    }

    Data findKeptValue(const World& world, const PlayChange& change)
    {
        CORE_ASSERT(change.kind == Kind::VALUE);
        CORE_ASSERT(!change.data.isNothing());
        return mergeParts(readKeptValue(world, change), change);
    }

    bool isKept(const World& world, const PlayChange& change)
    {
        const GameObject* pObject = findObject(world, change.object);
        const auto isThere = [&world](const ObjectState& state) { return findObject(world, state.id) != nullptr; };
        CORE_ASSERT(!change.object.isNone());
        switch (change.kind)
        {
        case Kind::ADDED:
            return pObject != nullptr;
        case Kind::REMOVED:
            return std::none_of(change.states.begin(), change.states.end(), isThere);
        case Kind::MOVED:
            return pObject != nullptr && getParentId(*pObject) == change.parent && (change.isElsewhere || world.findPlace(*pObject) == change.place);
        case Kind::COMPONENT_ADDED:
            return pObject != nullptr && findComponentOf(*pObject, change.component) != nullptr;
        case Kind::COMPONENT_REMOVED:
            return pObject != nullptr && findComponentOf(*pObject, change.component) == nullptr;
        case Kind::VALUE:
            break;
        }
        const Data now = readKeptValue(world, change);
        return findKeepProblem(world, change).empty() && now.write(false) == mergeParts(now, change).write(false);
    }

    bool isStillBefore(const World& world, const PlayChange& change)
    {
        if (change.kind != Kind::VALUE)
        {
            return !isKept(world, change);
        }
        const Data now = readKeptValue(world, change);
        const bool isWhere = change.component.isNone() && isPlaceName(change.value);
        CORE_ASSERT(!change.value.empty());
        if (!change.was.isList() || now.getCount() != change.was.getCount() || (change.parts.empty() && !isWhere))
        {
            return now.write(false) == change.was.write(false);
        }
        bool isSame = true;
        for (std::size_t i = 0; i < now.getCount(); i++)
        {
            const bool isIts = change.parts.size() <= i || change.parts[i];
            isSame = isSame && (!isIts || isSamePart(change.was.at(i).getNumber(), now.at(i).getNumber(), isWhere));
        }
        CORE_ASSERT(change.parts.empty() || change.parts.size() == now.getCount());
        return isSame;
    }

    std::string findKeepProblem(const World& world, const PlayChange& change)
    {
        const GameObject* pObject = findObject(world, change.object);
        CORE_ASSERT(!change.object.isNone());
        if (change.kind == Kind::ADDED)
        {
            return change.parent.isNone() || findObject(world, change.parent) != nullptr ? std::string() : "what it's inside isn't in the scene";
        }
        if (change.kind == Kind::REMOVED)
        {
            return {};
        }
        if (pObject == nullptr)
        {
            return "it isn't in the scene, only in the game";
        }
        if (change.kind == Kind::MOVED)
        {
            return findMoveProblem(world, *pObject, change.parent);
        }
        if (change.kind == Kind::VALUE && readKeptValue(world, change).isNothing())
        {
            return "it has no " + change.type + " in the scene";
        }
        const bool isWhere = change.kind == Kind::VALUE && change.component.isNone() && isPlaceName(change.value);
        if (isWhere && getParentId(*pObject) != change.parent)
        {
            return "it was inside something else then";
        }
        return change.kind == Kind::VALUE && pointsNowhere(world, change.data) ? "it stands for something that isn't in the scene" : std::string();
    }

    void keepChange(World& world, const PlayChange& change)
    {
        CORE_ASSERT(findKeepProblem(world, change).empty());
        if (change.kind == Kind::ADDED)
        {
            restoreAll(world, change.states);
            return;
        }
        if (change.kind == Kind::REMOVED)
        {
            for (const ObjectState& state : change.states)
            {
                if (GameObject* pGone = findObject(world, state.id)) // It can have gone with what it was inside
                {
                    world.remove(*pGone);
                }
            }
            return;
        }
        GameObject* pObject = findObject(world, change.object);
        if (!CORE_ASSERT(pObject != nullptr))
        {
            return;
        }
        if (change.kind == Kind::VALUE)
        {
            Data values = Data::makeGroup();
            values.set(change.value, findKeptValue(world, change));
            setValues(*findSubject(world, change), values);
        }
        else if (change.kind == Kind::MOVED)
        {
            moveKept(world, *pObject, change);
        }
        else
        {
            const std::size_t place = world.findPlace(*pObject);
            ObjectState state = { change.object, World::describe(*pObject), place };
            changeState(state, change);
            const GameObject* pChanged = world.restore(state.data, place);
            CORE_ASSERT(pChanged == pObject);
        }
    }
}
