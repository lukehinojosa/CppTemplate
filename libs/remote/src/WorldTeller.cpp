#include "remote/WorldTeller.h"

#include <algorithm>
#include <functional>
#include <utility>

#include <core/Assert.h>
#include <objects/HandChange.h>

#include "remote/Messages.h"

namespace remote
{
    using core::Data;
    using objects::GameObject;
    using objects::Id;
    using objects::World;

    namespace
    {
        constexpr std::size_t MOST_PLACES = 200; // At once, and the others the next time

        std::uint64_t getParent(const GameObject& object)
        {
            const GameObject* pParent = object.getParent();
            CORE_ASSERT(pParent != &object);
            return pParent != nullptr ? pParent->getId().value : 0;
        }
    }

    void WorldTeller::clear()
    {
        mpWorld = nullptr;
        mFile.clear();
        mKnown.clear();
        mOrder.clear();
        mAgain.clear();
        mNextPlace = 0;
        mNextRest = 0;
        mIsBehind = false;
        mIsStarted = false;
    }

    void WorldTeller::tellAgain(Id id)
    {
        CORE_ASSERT(!id.isNone());
        if (std::find(mAgain.begin(), mAgain.end(), id) == mAgain.end())
        {
            mAgain.push_back(id);
        }
    }

    void WorldTeller::tell(World* pWorld, const Ids& watched, double mostSeconds, Data& message)
    {
        CORE_ASSERT(message.isGroup());
        CORE_ASSERT(mostSeconds > 0.0);
        const Clock::time_point end = Clock::now() + std::chrono::duration_cast<Clock::duration>(std::chrono::duration<double>(mostSeconds));
        if (!mIsStarted || pWorld != mpWorld || (pWorld != nullptr && pWorld->getFile() != mFile))
        {
            clear();
            mIsStarted = true;
            mpWorld = pWorld;
            mFile = pWorld != nullptr ? pWorld->getFile() : std::string();
            message.set("there", pWorld != nullptr);
            message.set("file", mFile);
        }
        if (pWorld == nullptr)
        {
            return;
        }
        const Objects objects = pWorld->list();
        mTimes++;
        tellGone(objects, message);
        tellNew(objects, end, message);
        tellPlaces(objects, message);
        tellRest(*pWorld, objects, watched, end, message);
        CORE_ASSERT(mKnown.size() <= objects.size());
        CORE_ASSERT(mIsBehind || mKnown.size() == objects.size());
    }

    void WorldTeller::forget(std::uint64_t id)
    {
        const auto it = mKnown.find(id);
        if (it == mKnown.end())
        {
            return;
        }
        CORE_ASSERT(mOrder.contains(it->second.parent) || !mKnown.contains(it->second.parent));
        std::erase(mOrder[it->second.parent], id);
        mOrder.erase(id);
        mKnown.erase(it);
    }

    void WorldTeller::tellGone(const Objects& objects, Data& message)
    {
        for (const GameObject* pObject : objects)
        {
            const auto it = mKnown.find(pObject->getId().value);
            if (it != mKnown.end())
            {
                it->second.seen = mTimes;
            }
        }
        std::vector<std::uint64_t> gone;
        for (const std::pair<const std::uint64_t, Known>& known : mKnown)
        {
            if (known.second.seen != mTimes)
            {
                gone.push_back(known.first);
                message["gone"].add(writeId(Id{ known.first }));
            }
        }
        // Bounded: each time there are fewer known. Whatever was inside one goes there as well, so it's new if it's still here.
        while (!gone.empty())
        {
            std::for_each(gone.begin(), gone.end(), [this](std::uint64_t id) { forget(id); });
            gone.clear();
            for (const std::pair<const std::uint64_t, Known>& known : mKnown)
            {
                if (known.second.parent != 0 && !mKnown.contains(known.second.parent))
                {
                    gone.push_back(known.first);
                }
            }
        }
        CORE_ASSERT(mKnown.size() <= objects.size());
    }

    void WorldTeller::tellNew(const Objects& objects, Clock::time_point end, Data& message)
    {
        std::unordered_map<std::uint64_t, std::size_t> counts;
        mIsBehind = false;
        for (GameObject* pObject : objects)
        {
            const std::uint64_t id = pObject->getId().value;
            const std::uint64_t parent = getParent(*pObject);
            const std::size_t place = counts[parent]++;
            const std::vector<std::uint64_t>& there = mOrder[parent];
            const auto it = mKnown.find(id);
            if (it != mKnown.end() && place < there.size() && there[place] == id)
            {
                continue;
            }
            if (message.get("objects").getCount() > 0 && Clock::now() > end)
            {
                mIsBehind = true; // The rest come after these, so nothing is told before what it's inside
                return;
            }
            if (it != mKnown.end())
            {
                std::erase(mOrder[it->second.parent], id);
            }
            std::vector<std::uint64_t>& siblings = mOrder[parent];
            siblings.insert(siblings.begin() + (std::ptrdiff_t)std::min(place, siblings.size()), id);
            addObject(*pObject, World::describe(*pObject), place, message);
        }
        CORE_ASSERT(mKnown.size() == objects.size());
        CORE_ASSERT(!mIsBehind);
    }

    void WorldTeller::addObject(const GameObject& object, Data description, std::size_t place, Data& message)
    {
        CORE_ASSERT(description.isGroup());
        Known& known = mKnown[object.getId().value];
        known.parent = getParent(object);
        known.rest = findRest(description);
        known.seen = mTimes;
        notePlace(known, object);
        Data entry = Data::makeGroup();
        if (place != World::AT_END)
        {
            entry.set("place", (std::int64_t)place);
        }
        entry.set("data", std::move(description));
        message["objects"].add(std::move(entry));
        CORE_ASSERT(isThere(known, object));
    }

    bool WorldTeller::isThere(const Known& known, const GameObject& object)
    {
        const engine::Vector3 position = object.getPosition();
        const engine::Quaternion turn = object.getTurn();
        const engine::Vector3 scale = object.getScale();
        const bool isPlace = known.position.x == position.x && known.position.y == position.y && known.position.z == position.z;
        const bool isTurn = known.turn.x == turn.x && known.turn.y == turn.y && known.turn.z == turn.z && known.turn.w == turn.w;
        const bool isScale = known.scale.x == scale.x && known.scale.y == scale.y && known.scale.z == scale.z;
        return isPlace && isTurn && isScale && known.isActive == object.isActive();
    }

    void WorldTeller::notePlace(Known& known, const GameObject& object)
    {
        known.position = object.getPosition();
        known.turn = object.getTurn();
        known.scale = object.getScale();
        known.isActive = object.isActive();
    }

    std::size_t WorldTeller::findRest(const Data& description)
    {
        std::string text;
        for (std::size_t i = 0; i < description.getCount(); i++)
        {
            if (!objects::isPlaceName(description.getName(i)))
            {
                text.append(description.getName(i)).append(description.at(i).write(false));
            }
        }
        CORE_ASSERT(!text.empty());
        return std::hash<std::string>()(text);
    }

    void WorldTeller::tellPlaces(const Objects& objects, Data& message)
    {
        std::size_t count = 0;
        const std::size_t start = mNextPlace;
        for (std::size_t i = 0; i < objects.size() && count < MOST_PLACES; i++)
        {
            const std::size_t which = (start + i) % objects.size();
            const GameObject& object = *objects[which];
            const auto it = mKnown.find(object.getId().value);
            if (it == mKnown.end() || isThere(it->second, object))
            {
                continue;
            }
            notePlace(it->second, object);
            const engine::Vector3 position = object.getPosition();
            const engine::Quaternion turn = object.getTurn();
            const engine::Vector3 scale = object.getScale();
            Data entry = writeNumbers({ position.x, position.y, position.z, turn.x, turn.y, turn.z, turn.w, scale.x, scale.y, scale.z });
            entry.add(object.isActive());
            entry.add(writeId(object.getId()));
            message["places"].add(std::move(entry));
            count++;
            mNextPlace = which + 1;
        }
        CORE_ASSERT(count <= MOST_PLACES);
    }

    void WorldTeller::tellChanged(GameObject& object, Data& message)
    {
        const auto it = mKnown.find(object.getId().value);
        if (it == mKnown.end())
        {
            return; // It will be new
        }
        Data description = World::describe(object);
        if (findRest(description) != it->second.rest)
        {
            addObject(object, std::move(description), World::AT_END, message);
        }
        CORE_ASSERT(mKnown.contains(object.getId().value));
    }

    void WorldTeller::tellRest(const World& world, const Objects& objects, const Ids& watched, Clock::time_point end, Data& message)
    {
        for (const Id id : mAgain)
        {
            GameObject* pObject = objects::findObject(world, id);
            if (pObject != nullptr && mKnown.contains(id.value))
            {
                addObject(*pObject, World::describe(*pObject), World::AT_END, message);
            }
        }
        mAgain.clear();
        for (const Id id : watched)
        {
            if (GameObject* pObject = objects::findObject(world, id))
            {
                tellChanged(*pObject, message);
            }
        }
        for (std::size_t i = 0; i < objects.size() && Clock::now() < end; i++)
        {
            mNextRest = mNextRest < objects.size() ? mNextRest : 0;
            tellChanged(*objects[mNextRest], message);
            mNextRest++;
        }
        CORE_ASSERT(mNextRest <= objects.size() || objects.empty());
        CORE_ASSERT(mAgain.empty());
    }
}
