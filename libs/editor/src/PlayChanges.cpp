#include "editor/PlayChanges.h"

#include <algorithm>
#include <cmath>
#include <functional>
#include <utility>

#include <core/Assert.h>

#include "PlayParts.h"

// What someone changed in a game while it played, told apart from what the game did
namespace editor
{
    using core::Data;
    using objects::Id;
    using objects::World;

    namespace
    {
        constexpr std::size_t MOST_PARTS = 4; // Longer lists of numbers are taken as a whole

        const ObjectState* findState(const ObjectStates& states, Id id)
        {
            const auto it = std::find_if(states.begin(), states.end(), [id](const ObjectState& state) { return state.id == id; });
            return it != states.end() ? &*it : nullptr;
        }

        // Of an object that can be gone, with those it was inside
        std::string findPath(const World& world, const ObjectStates& states, Id id)
        {
            std::string path;
            for (std::size_t i = 0; i <= states.size() && !id.isNone(); i++)
            {
                const objects::GameObject* pObject = findObject(world, id);
                const ObjectState* pState = findState(states, id);
                const std::string name = pObject != nullptr ? pObject->getPath() : pState != nullptr ? pState->data.get("name").getText() : std::string();
                path.insert(0, path.empty() ? "" : "/").insert(0, name);
                id = pObject == nullptr && pState != nullptr ? getParent(*pState) : Id();
            }
            CORE_ASSERT(!path.empty());
            return path;
        }

        // Such as "Light:2" for the second of a kind
        std::string nameListed(const Data& components, std::size_t which)
        {
            const std::string type = components.at(which).get("type").getText();
            int number = 0;
            for (std::size_t i = 0; i <= which; i++)
            {
                number += components.at(i).get("type").getText() == type ? 1 : 0;
            }
            CORE_ASSERT(number > 0);
            return number > 1 ? type + ":" + std::to_string(number) : type;
        }

        bool areNumbers(const Data& value)
        {
            bool isEach = value.isList() && value.getCount() > 0 && value.getCount() <= MOST_PARTS;
            for (std::size_t i = 0; i < value.getCount() && isEach; i++)
            {
                isEach = value.at(i).getKind() == Data::Kind::NUMBER || value.at(i).getKind() == Data::Kind::WHOLE;
            }
            return isEach;
        }

        // Where an object is comes back slightly different after going through the world's axes
        bool isSamePart(double before, double after, bool isRough)
        {
            const double least = isRough ? 0.0001 * std::max(1.0, std::abs(before)) : 0.0;
            CORE_ASSERT(least >= 0.0);
            return std::abs(after - before) <= least;
        }

        void compareValue(PlayChange change, const Data& before, const Data& after, std::vector<PlayChange>& changes)
        {
            const bool isWhere = change.component.isNone() && isPlaceName(change.value);
            CORE_ASSERT(!change.value.empty());
            if (before.write(false) == after.write(false))
            {
                return;
            }
            if (areNumbers(before) && areNumbers(after) && before.getCount() == after.getCount())
            {
                for (std::size_t i = 0; i < after.getCount(); i++)
                {
                    change.parts.push_back(!isSamePart(before.at(i).getNumber(), after.at(i).getNumber(), isWhere));
                }
                if (std::find(change.parts.begin(), change.parts.end(), true) == change.parts.end())
                {
                    return;
                }
                if (isWhere && change.value == "turn") // Its angles only mean something together
                {
                    change.parts.clear();
                }
            }
            change.data = after;
            changes.push_back(std::move(change));
        }

        void compareComponents(const PlayChange& start, const Data& before, const Data& after, std::vector<PlayChange>& changes)
        {
            for (std::size_t i = 0; i < before.getCount(); i++)
            {
                if (findEntry(after, before.at(i).get("id").getText()) == after.getCount())
                {
                    PlayChange change = start;
                    change.kind = PlayChange::Kind::COMPONENT_REMOVED;
                    change.component = objects::readId(before.at(i).get("id").getText());
                    change.type = nameListed(before, i);
                    changes.push_back(std::move(change));
                }
            }
            for (std::size_t i = 0; i < after.getCount(); i++)
            {
                const Data& now = after.at(i);
                PlayChange change = start;
                change.component = objects::readId(now.get("id").getText());
                change.type = nameListed(after, i);
                CORE_ASSERT(!change.component.isNone());
                const std::size_t at = findEntry(before, now.get("id").getText());
                if (at == before.getCount())
                {
                    change.kind = PlayChange::Kind::COMPONENT_ADDED;
                    change.data = now;
                    changes.push_back(std::move(change));
                    continue;
                }
                change.value = "on";
                compareValue(change, before.at(at).get("on"), now.get("on"), changes);
                const Data& values = now.get("values");
                for (std::size_t j = 0; j < values.getCount(); j++)
                {
                    change.value = values.getName(j);
                    compareValue(change, before.at(at).get("values").get(change.value), values.at(j), changes);
                }
            }
            CORE_ASSERT(!start.object.isNone());
        }

        void compareObject(const World& world, const ObjectState& before, const ObjectState& after, std::vector<PlayChange>& changes)
        {
            PlayChange change;
            change.object = after.id;
            change.path = findPath(world, {}, after.id);
            change.parent = getParent(after);
            CORE_ASSERT(before.id == after.id);
            const bool isElsewhere = getParent(before) != change.parent;
            if (isElsewhere || before.place != after.place)
            {
                PlayChange move = change;
                move.kind = PlayChange::Kind::MOVED;
                move.place = after.place;
                move.isElsewhere = isElsewhere;
                move.data = Data::makeGroup();
                for (const char* pName : PLACE_NAMES)
                {
                    move.data.set(pName, after.data.get(pName));
                }
                changes.push_back(std::move(move));
            }
            for (std::size_t i = 0; i < after.data.getCount(); i++)
            {
                change.value = after.data.getName(i);
                const bool isOwn = std::find(OTHER_NAMES.begin(), OTHER_NAMES.end(), change.value) == OTHER_NAMES.end();
                if (isOwn && !(isElsewhere && isPlaceName(change.value)))
                {
                    compareValue(change, before.data.get(change.value), after.data.at(i), changes);
                }
            }
            change.value.clear();
            compareComponents(change, before.data.get("components"), after.data.get("components"), changes);
            CORE_ASSERT(!change.path.empty());
        }

        // Those that are only in the first, each with what's inside it
        void findOnly(const World& world, const ObjectStates& states, const ObjectStates& others, PlayChange::Kind kind, std::vector<PlayChange>& changes)
        {
            const std::size_t first = changes.size();
            for (const ObjectState& state : states)
            {
                if (findState(others, state.id) != nullptr)
                {
                    continue;
                }
                const Id parent = getParent(state);
                const auto holds = [parent](const PlayChange& change) { return findState(change.states, parent) != nullptr; };
                const auto it = std::find_if(changes.begin() + (std::ptrdiff_t)first, changes.end(), holds);
                if (it != changes.end())
                {
                    it->states.push_back(state);
                    continue;
                }
                PlayChange change;
                change.kind = kind;
                change.object = state.id;
                change.path = findPath(world, states, state.id);
                change.parent = parent;
                change.states = { state };
                changes.push_back(std::move(change));
            }
            CORE_ASSERT(changes.size() <= first + states.size());
        }
    }

    std::vector<PlayChange> findPlayChanges(const World& world, const ObjectStates& before, const ObjectStates& after)
    {
        std::vector<PlayChange> changes;
        findOnly(world, before, after, PlayChange::Kind::REMOVED, changes);
        findOnly(world, after, before, PlayChange::Kind::ADDED, changes);
        for (const ObjectState& state : after)
        {
            const ObjectState* pBefore = findState(before, state.id);
            if (pBefore != nullptr)
            {
                compareObject(world, *pBefore, state, changes);
            }
        }
        for (PlayChange& change : changes)
        {
            CORE_ASSERT(!change.object.isNone());
            change.scene = world.getFile();
        }
        return changes;
    }

    void PlayChanges::clear()
    {
        mList.clear();
        mVersion++;
        CORE_ASSERT(mList.empty());
    }

    void PlayChanges::remove(std::size_t which)
    {
        if (CORE_ASSERT(which < mList.size()))
        {
            mList.erase(mList.begin() + (std::ptrdiff_t)which);
            mVersion++;
        }
    }

    void PlayChanges::add(PlayChange change)
    {
        CORE_ASSERT(!change.object.isNone());
        mVersion++;
        if (change.kind == PlayChange::Kind::REMOVED)
        {
            addRemoved(std::move(change));
        }
        else if (change.kind == PlayChange::Kind::ADDED)
        {
            mList.push_back(std::move(change));
        }
        else if (!isPartOfAdded(change))
        {
            const bool isValue = change.kind == PlayChange::Kind::VALUE;
            isValue ? addValue(std::move(change)) : change.kind == PlayChange::Kind::MOVED ? addMove(std::move(change)) : addComponent(std::move(change));
        }
    }

    bool PlayChanges::isPartOfAdded(const PlayChange& change)
    {
        CORE_ASSERT(change.kind != PlayChange::Kind::ADDED && change.kind != PlayChange::Kind::REMOVED);
        for (PlayChange& added : mList)
        {
            if (added.kind != PlayChange::Kind::ADDED || added.scene != change.scene)
            {
                continue;
            }
            for (ObjectState& state : added.states)
            {
                if (state.id == change.object)
                {
                    changeState(state, change);
                    added.parent = getParent(added.states.front());
                    added.path = added.object == change.object ? change.path : added.path;
                    return true;
                }
            }
        }
        return false;
    }

    PlayChange* PlayChanges::findSame(const PlayChange& change)
    {
        const bool isWhere = change.kind == PlayChange::Kind::VALUE && change.component.isNone() && isPlaceName(change.value);
        const auto isSame = [&change, isWhere](const PlayChange& other)
        {
            const bool isAlike = other.kind == change.kind && other.scene == change.scene && other.object == change.object && other.component == change.component;
            return isAlike && other.value == change.value && (!isWhere || other.parent == change.parent);
        };
        const auto it = std::find_if(mList.begin(), mList.end(), isSame);
        CORE_ASSERT(it == mList.end() || it->object == change.object);
        return it != mList.end() ? &*it : nullptr;
    }

    void PlayChanges::addValue(PlayChange change)
    {
        for (PlayChange& other : mList)
        {
            const bool isIts = other.kind == PlayChange::Kind::COMPONENT_ADDED && other.component == change.component && other.scene == change.scene;
            if (isIts)
            {
                changeComponent(other.data, change);
                return;
            }
        }
        PlayChange* pSame = findSame(change);
        if (pSame == nullptr)
        {
            mList.push_back(std::move(change));
            return;
        }
        const bool isInParts = !change.parts.empty() && change.parts.size() == pSame->parts.size();
        pSame->data = isInParts ? mergeParts(pSame->data, change) : change.data;
        for (std::size_t i = 0; i < change.parts.size() && isInParts; i++)
        {
            pSame->parts[i] = pSame->parts[i] || change.parts[i];
        }
        if (!isInParts)
        {
            pSame->parts.clear();
        }
        pSame->path = std::move(change.path);
        CORE_ASSERT(!pSame->data.isNothing());
    }

    void PlayChanges::addMove(PlayChange change)
    {
        CORE_ASSERT(change.data.isGroup());
        PlayChange* pSame = findSame(change);
        if (pSame != nullptr)
        {
            change.isPlaced = change.isElsewhere && pSame->isPlaced;
            change.isElsewhere = change.isElsewhere || pSame->isElsewhere;
        }
        if (change.isElsewhere)
        {
            // Where it was put before that would be counted from what it's no longer inside
            const auto isBefore = [&change](const PlayChange& other)
            {
                const bool isWhere = other.kind == PlayChange::Kind::VALUE && other.component.isNone() && isPlaceName(other.value);
                return isWhere && other.object == change.object && other.scene == change.scene && other.parent != change.parent;
            };
            change.isPlaced = std::erase_if(mList, isBefore) > 0 || change.isPlaced;
            pSame = findSame(change);
        }
        if (pSame != nullptr)
        {
            *pSame = std::move(change);
            return;
        }
        mList.push_back(std::move(change));
        CORE_ASSERT(!mList.empty());
    }

    void PlayChanges::addComponent(PlayChange change)
    {
        CORE_ASSERT(!change.component.isNone());
        if (change.kind == PlayChange::Kind::COMPONENT_ADDED)
        {
            mList.push_back(std::move(change));
            return;
        }
        const auto isOnIt = [&change](const PlayChange& other) { return other.component == change.component && other.scene == change.scene; };
        const auto isAdded = [&isOnIt](const PlayChange& other) { return isOnIt(other) && other.kind == PlayChange::Kind::COMPONENT_ADDED; };
        const bool wasAdded = std::any_of(mList.begin(), mList.end(), isAdded);
        std::erase_if(mList, isOnIt);
        if (!wasAdded)
        {
            mList.push_back(std::move(change));
        }
        CORE_ASSERT(wasAdded || !mList.empty());
    }

    void PlayChanges::addRemoved(PlayChange change)
    {
        const auto isGone = [&change](Id id) { return findState(change.states, id) != nullptr; };
        std::vector<Id> added;
        for (PlayChange& other : mList)
        {
            if (other.kind != PlayChange::Kind::ADDED || other.scene != change.scene)
            {
                continue;
            }
            for (const ObjectState& state : other.states)
            {
                if (isGone(state.id))
                {
                    added.push_back(state.id);
                }
            }
            std::erase_if(other.states, [&isGone](const ObjectState& state) { return isGone(state.id); });
        }
        const auto isDone = [&change, &isGone](const PlayChange& other)
        {
            const bool isIts = other.scene == change.scene && isGone(other.object);
            return other.kind == PlayChange::Kind::ADDED ? other.states.empty() : isIts;
        };
        std::erase_if(mList, isDone);
        std::erase_if(change.states, [&added](const ObjectState& state) { return std::find(added.begin(), added.end(), state.id) != added.end(); });
        if (!change.states.empty())
        {
            change.object = change.states.front().id;
            mList.push_back(std::move(change));
        }
        CORE_ASSERT(std::none_of(mList.begin(), mList.end(), [](const PlayChange& other) { return other.object.isNone(); }));
    }
}
