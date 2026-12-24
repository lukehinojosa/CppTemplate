#include <algorithm>
#include <filesystem>
#include <optional>
#include <unordered_set>
#include <utility>

#include <core/Assert.h>
#include <engine/Tools.h>

#include "Prefab.h"
#include "SceneWriter.h"
#include "objects/World.h"

// Reading prefabs, and keeping their instances like them
namespace objects
{
    namespace
    {
        [[nodiscard]] bool hasText(const core::Data& list, const std::string& text)
        {
            for (std::size_t i = 0; i < list.getCount(); i++)
            {
                if (list.at(i).getText() == text)
                {
                    return true;
                }
            }
            return false;
        }

        // Itself, or what a component is on
        GameObject& getOwner(Object& object)
        {
            GameObject* pObject = object.as<GameObject>();
            CORE_ASSERT(!object.getId().isNone());
            return pObject != nullptr ? *pObject : static_cast<Component&>(object).getObject();
        }

        // What an instance has that isn't its prefab's, for one of its objects
        const core::Data& findChange(const core::Data& entry, const std::string& id)
        {
            const core::Data& changes = entry.get("changes");
            std::size_t i = 0;
            // Bounded: by how many there are
            while (i < changes.getCount() && changes.at(i).get("id").getText() != id)
            {
                i++;
            }
            CORE_ASSERT(!id.empty());
            return changes.at(i);
        }

        // In a list, with what was kept inside something whose prefab was missing right after it
        std::vector<core::Data> spread(const core::Data& objects)
        {
            std::vector<core::Data> entries;
            for (std::size_t i = 0; i < objects.getCount(); i++)
            {
                const core::Data inside = objects.at(i).get("inside");
                entries.push_back(objects.at(i));
                entries.back().remove("inside");
                for (std::size_t j = 0; j < inside.getCount(); j++)
                {
                    entries.push_back(inside.at(j));
                }
            }
            CORE_ASSERT(entries.size() >= objects.getCount());
            return entries;
        }
    }

    std::vector<std::string> findPrefabs(const core::Data& objects)
    {
        std::vector<std::string> paths;
        for (const core::Data& entry : spread(objects))
        {
            const std::string path = entry.get("prefab").getText();
            if (!path.empty() && std::find(paths.begin(), paths.end(), path) == paths.end())
            {
                paths.push_back(path);
            }
        }
        CORE_ASSERT(objects.getCount() > 0 || paths.empty());
        return paths;
    }

    const Prefab& World::getPrefab(const std::string& path) const
    {
        static const Prefab NONE;
        const auto it = mpPrefabs->prefabs.find(path);
        CORE_ASSERT(!NONE.isThere());
        return it != mpPrefabs->prefabs.end() ? it->second : NONE;
    }

    void World::readPrefabs(const std::vector<std::string>& paths)
    {
        // One that's being read, for the one before it
        struct Reading
        {
            std::string path = {};
            core::Data objects = {};
            std::vector<std::string> needs = {};
            std::size_t next = 0;
        };
        std::vector<Reading> readings;
        readings.push_back({ .needs = paths });
        // Bounded: each path is only read once
        while (!readings.empty())
        {
            Reading& last = readings.back();
            if (last.next == last.needs.size())
            {
                if (!last.path.empty())
                {
                    keepPrefab(last.path, last.objects);
                }
                readings.pop_back();
                continue;
            }
            const std::string path = last.needs[last.next++];
            if (path.empty() || mpPrefabs->prefabs.contains(path))
            {
                continue;
            }
            if (std::any_of(readings.begin(), readings.end(), [&path](const Reading& reading) { return reading.path == path; }))
            {
                engine::logWarning("OBJECTS: %s has itself inside it, so that's left out", path.c_str());
                continue;
            }
            const core::Result<core::Data> read = readScene(path);
            const core::Data objects = read.isOk() ? read.getValue().get("objects") : core::Data();
            if (objects.getCount() == 0)
            {
                engine::logWarning("OBJECTS: the prefab %s couldn't be read, as %s", path.c_str(), read.isOk() ? "there's nothing in it" : read.getError().c_str());
            }
            readings.push_back({ .path = path, .objects = objects, .needs = findPrefabs(objects) });
        }
        CORE_ASSERT(paths.empty() || !mpPrefabs->prefabs.empty() || paths.front().empty());
    }

    // Made into objects and back, so that values are written the same way as those of the instances they're compared with
    void World::keepPrefab(const std::string& path, const core::Data& objects)
    {
        CORE_ASSERT(!path.empty());
        World made;
        made.mpPrefabs = mpPrefabs;
        made.fill(objects);
        Prefab prefab;
        for (GameObject* pObject : !made.mRoots.empty() ? list(*made.mRoots.front()) : std::vector<GameObject*>())
        {
            prefab.add(describe(*pObject));
        }
        if (made.mRoots.size() > 1)
        {
            engine::logWarning("OBJECTS: %s has more than one object that isn't inside another, so only the first is used", path.c_str());
        }
        mpPrefabs->prefabs[path] = std::move(prefab);
        CORE_ASSERT(getPrefab(path).objects.size() <= made.getCount());
    }

    void World::fill(const core::Data& objects)
    {
        const std::vector<core::Data> entries = spread(objects);
        GameObject* pMissing = nullptr; // The last one whose prefab is
        for (std::size_t i = 0; i < entries.size(); i++)
        {
            const core::Data& entry = entries[i];
            const std::string parent = entry.get("parent").getText();
            if (pMissing != nullptr && !parent.empty() && find(readId(parent)) == nullptr) // It was inside that
            {
                core::Data inside = pMissing->mUnread.get("inside");
                inside.add(entry);
                pMissing->mUnread.set("inside", std::move(inside));
                continue;
            }
            const bool isInstance = entry.has("prefab") && !entry.has("components");
            GameObject* pObject = isInstance ? addInstance(entry, AT_END) : restore(entry);
            if (pObject == nullptr)
            {
                engine::logWarning("OBJECTS: number %d in the scene couldn't be read, so it's left out", (int)i + 1);
                continue;
            }
            pMissing = pObject->isPrefabMissing() ? pObject : pMissing;
        }
        for (const core::Data& entry : entries)
        {
            putChildrenInOrder(entry);
        }
        CORE_ASSERT(mObjects.size() >= mRoots.size());
    }

    GameObject& World::holdPlace(const core::Data& entry, std::size_t place)
    {
        const std::string path = entry.get("prefab").getText();
        CORE_ASSERT(!getPrefab(path).isThere());
        core::Data data = entry;
        data.set("name", std::filesystem::path(path).stem().string());
        data.set("unread", entry);
        data.set("components", core::Data::makeList());
        GameObject* pObject = restore(data, place);
        CORE_ASSERT(pObject != nullptr);
        return *pObject;
    }

    GameObject* World::addInstance(const core::Data& entry, std::size_t place)
    {
        const std::string path = entry.get("prefab").getText();
        const Id id = readId(entry.get("id").getText());
        if (id.isNone())
        {
            return nullptr;
        }
        if (Object* pFound = find(id)) // It has become part of the prefab of what it's inside
        {
            return pFound->as<GameObject>();
        }
        const Prefab& prefab = getPrefab(path);
        if (!prefab.isThere())
        {
            return &holdPlace(entry, place);
        }
        std::unordered_set<std::string> removed;
        GameObject* pInstance = nullptr;
        for (const core::Data& original : prefab.objects)
        {
            core::Data object = makeObject(prefab, original, id);
            const std::string own = object.get("id").getText();
            if (hasText(entry.get("removed"), own) || removed.contains(object.get("parent").getText()))
            {
                removed.insert(own);
                continue;
            }
            applyChanges(object, findChange(entry, own));
            if (pInstance != nullptr)
            {
                (void)restore(object);
                continue;
            }
            for (const char* pName : { "parent", "prefab", "position", "turn" })
            {
                if (entry.has(pName))
                {
                    object.set(pName, entry.get(pName));
                }
            }
            pInstance = restore(object, place);
            CORE_ASSERT(pInstance != nullptr);
        }
        CORE_ASSERT(pInstance == nullptr || pInstance->mPrefab == path);
        return pInstance;
    }

    void World::putChildrenInOrder(const core::Data& entry)
    {
        const core::Data& changes = entry.get("changes");
        for (std::size_t i = 0; i < changes.getCount(); i++)
        {
            const core::Data& children = changes.at(i).get("children");
            const Id parent = readId(changes.at(i).get("id").getText());
            for (std::size_t j = 0; j < children.getCount(); j++)
            {
                Object* pFound = find(readId(children.at(j).getText()));
                GameObject* pChild = pFound != nullptr ? pFound->as<GameObject>() : nullptr;
                if (pChild != nullptr && pChild->mpParent != nullptr && pChild->mpParent->mId == parent && !move(*pChild, pChild->mpParent, Keep::OWN_PLACE))
                {
                    CORE_ASSERT(false);
                }
            }
        }
        CORE_ASSERT(!entry.isNothing());
    }

    GameObject* World::addPrefab(const std::string& path, GameObject* pParent)
    {
        CORE_ASSERT(!path.empty());
        CORE_ASSERT(pParent == nullptr || pParent->mpWorld == this);
        readPrefabs(std::vector<std::string>{ path });
        const Prefab& prefab = getPrefab(path);
        if (!prefab.isThere())
        {
            return nullptr;
        }
        core::Data entry = core::Data::makeGroup();
        entry.set("id", writeId(makeId()));
        entry.set("prefab", path);
        if (pParent != nullptr)
        {
            entry.set("parent", writeId(pParent->mId));
        }
        return addInstance(entry, AT_END);
    }

    const core::Data* World::findPart(const Prefab& prefab, const GameObject& instance, const GameObject& object)
    {
        if (!prefab.isThere() || object.mpParent == nullptr || &object == &instance)
        {
            return nullptr;
        }
        CORE_ASSERT(object.mpWorld == instance.mpWorld);
        const core::Data* pOriginal = prefab.find(convertId(object.mId, instance.mId));
        const Id parent = object.mpParent == &instance ? prefab.getOutermost() : convertId(object.mpParent->mId, instance.mId);
        CORE_ASSERT(!parent.isNone());
        return pOriginal != nullptr && readId(pOriginal->get("parent").getText()) == parent ? pOriginal : nullptr;
    }

    GameObject* World::findInstance(const GameObject& object) const
    {
        GameObject* pInstance = const_cast<GameObject*>(&object);
        // Bounded: by how many it's inside
        while (pInstance != nullptr && pInstance->mPrefab.empty())
        {
            pInstance = pInstance->mpParent;
        }
        if (pInstance == nullptr)
        {
            return nullptr;
        }
        const Prefab& prefab = getPrefab(pInstance->mPrefab);
        const GameObject* pEach = &object;
        // Bounded: by how many it's inside, as that is one of them
        while (pEach != pInstance)
        {
            if (findPart(prefab, *pInstance, *pEach) == nullptr) // It was added there, or moved from somewhere else
            {
                return nullptr;
            }
            pEach = pEach->mpParent;
        }
        CORE_ASSERT(!pInstance->mPrefab.empty());
        return pInstance;
    }

    core::Data World::findOriginal(const GameObject& object) const
    {
        const GameObject* pInstance = findInstance(object);
        if (pInstance == nullptr || !getPrefab(pInstance->mPrefab).isThere())
        {
            return {};
        }
        const Prefab& prefab = getPrefab(pInstance->mPrefab);
        const core::Data* pOriginal = pInstance == &object ? &prefab.objects.front() : prefab.find(convertId(object.mId, pInstance->mId));
        CORE_ASSERT(pOriginal != nullptr);
        return makeObject(prefab, *pOriginal, pInstance->mId);
    }

    Id World::findOriginalId(Object& object) const
    {
        const GameObject* pInstance = findInstance(getOwner(object));
        if (pInstance == nullptr || !getPrefab(pInstance->mPrefab).isThere())
        {
            return {};
        }
        const Prefab& prefab = getPrefab(pInstance->mPrefab);
        CORE_ASSERT(!prefab.objects.empty());
        const Id id = &object == pInstance ? prefab.getOutermost() : convertId(object.getId(), pInstance->mId);
        return prefab.ids.contains(id.value) ? id : Id();
    }

    core::Data World::convertValue(const GameObject& instance, const core::Data& value) const
    {
        CORE_ASSERT(!instance.mPrefab.empty());
        const auto renew = [this, &instance](Id id) -> std::optional<std::string>
        {
            Object* pFound = find(id);
            if (pFound == nullptr)
            {
                return std::nullopt;
            }
            const Id original = findInstance(getOwner(*pFound)) == &instance ? findOriginalId(*pFound) : Id();
            return original.isNone() ? std::string() : writeId(original);
        };
        return renewIds(value, renew);
    }

    core::Data World::describeChanges(GameObject& instance) const
    {
        CORE_ASSERT(!instance.mPrefab.empty());
        core::Data entries = core::Data::makeList();
        for (core::Data& entry : SceneWriter(*this).write(list(instance)))
        {
            entries.add(std::move(entry));
        }
        CORE_ASSERT(entries.getCount() > 0);
        return entries;
    }

    bool World::isChanged(GameObject& instance) const
    {
        const core::Data entries = describeChanges(instance);
        const core::Data& own = entries.at(0);
        if (entries.getCount() > 1 || own.has("removed"))
        {
            return true;
        }
        const core::Data& changes = own.get("changes");
        CORE_ASSERT(own.has("prefab"));
        for (std::size_t i = 0; i < changes.getCount(); i++)
        {
            const core::Data& change = changes.at(i);
            const bool isOnlyName = change.getCount() == 2 && change.get("values").getCount() == 1 && change.get("values").has("name");
            if (!isOnlyName || readId(change.get("id").getText()) != instance.mId)
            {
                return true;
            }
        }
        return false;
    }

    core::Data World::makePrefab(GameObject& object) const
    {
        SceneWriter writer(*this, &object);
        const std::vector<core::Data> entries = writer.write(list(object));
        const Prefab& prefab = getPrefab(object.mPrefab);
        const Id outermost = prefab.isThere() ? prefab.getOutermost() : makeId();
        const auto renew = [this, &object, &writer, outermost](Id id) -> std::optional<std::string>
        {
            if (id == object.mId)
            {
                return writeId(outermost);
            }
            if (writer.getIds().contains(id.value))
            {
                return writeId(convertId(id, object.mId));
            }
            return find(id) != nullptr ? std::optional<std::string>(std::string()) : std::nullopt; // Nothing outside can be pointed at
        };
        core::Data objects = core::Data::makeList();
        for (std::size_t i = 0; i < entries.size(); i++)
        {
            core::Data entry = entries[i];
            if (i == 0) // What an instance is called and where it is have nothing to do with the others
            {
                entry.set("name", prefab.isThere() ? prefab.objects.front().get("name") : entry.get("name"));
                entry.remove("parent");
                entry.set("position", prefab.isThere() ? prefab.objects.front().get("position") : writeValue(engine::Vector3{}));
                entry.set("turn", prefab.isThere() ? prefab.objects.front().get("turn") : entry.get("turn"));
            }
            objects.add(renewIds(entry, renew));
        }
        core::Data data = core::Data::makeGroup();
        data.set("format", 1);
        data.set("objects", std::move(objects));
        CORE_ASSERT(!entries.empty());
        return data;
    }

    void World::linkPrefab(GameObject& object, const std::string& path)
    {
        CORE_ASSERT(object.mpWorld == this);
        CORE_ASSERT(!path.empty());
        mpPrefabs->prefabs.erase(path); // As it has been written since
        readPrefabs(std::vector<std::string>{ path });
        object.mPrefab = path;
        object.mUnread = {};
        const Prefab& prefab = getPrefab(path);
        for (GameObject* pInside : list(object))
        {
            if (pInside != &object && prefab.find(convertId(pInside->mId, object.mId)) != nullptr)
            {
                pInside->mPrefab.clear(); // That's part of this one now
            }
        }
        noteChange();
    }

    void World::unlinkPrefab(GameObject& object)
    {
        CORE_ASSERT(object.mpWorld == this);
        const Prefab& prefab = getPrefab(object.mPrefab);
        std::vector<std::pair<GameObject*, std::string>> inside; // Which go back to being instances of their own
        for (GameObject* pInside : list(object))
        {
            const core::Data* pOriginal = findInstance(*pInside) == &object && pInside != &object ? prefab.find(convertId(pInside->mId, object.mId)) : nullptr;
            if (pOriginal != nullptr && pOriginal->has("prefab") && !pOriginal->has("unread"))
            {
                inside.emplace_back(pInside, pOriginal->get("prefab").getText());
            }
        }
        object.mPrefab.clear();
        object.mUnread = {};
        for (const std::pair<GameObject*, std::string>& each : inside)
        {
            each.first->mPrefab = each.second;
        }
        noteChange();
        CORE_ASSERT(object.mPrefab.empty());
    }

    GameObject* World::resetPrefab(GameObject& instance)
    {
        if (!CORE_ASSERT(instance.mpWorld == this) || !getPrefab(instance.mPrefab).isThere())
        {
            return nullptr;
        }
        const core::Data now = describe(instance);
        core::Data entry = core::Data::makeGroup();
        for (const char* pName : { "id", "parent", "prefab", "position", "turn" })
        {
            if (now.has(pName))
            {
                entry.set(pName, now.get(pName));
            }
        }
        const std::size_t place = findPlace(instance);
        const std::string name = instance.mName;
        remove(instance);
        CORE_ASSERT(find(readId(entry.get("id").getText())) == nullptr);
        GameObject* pReset = addInstance(entry, place);
        if (CORE_ASSERT(pReset != nullptr))
        {
            pReset->setName(name);
        }
        return pReset;
    }

    std::vector<std::string> World::listPrefabs() const
    {
        std::vector<std::string> paths;
        const auto add = [&paths](const std::string& path)
        {
            if (!path.empty() && std::find(paths.begin(), paths.end(), path) == paths.end())
            {
                paths.push_back(path);
            }
        };
        for (const std::unique_ptr<GameObject>& pObject : mObjects)
        {
            CORE_ASSERT(pObject != nullptr);
            add(pObject->mPrefab);
        }
        for (std::size_t i = 0; i < paths.size(); i++) // More come up as it goes
        {
            for (const core::Data& object : getPrefab(paths[i]).objects)
            {
                add(object.get("prefab").getText());
            }
        }
        return paths;
    }

    void World::readPrefabs()
    {
        std::vector<std::string> paths;
        for (const std::unique_ptr<GameObject>& pObject : mObjects)
        {
            CORE_ASSERT(pObject != nullptr);
            paths.push_back(pObject->mPrefab);
        }
        readPrefabs(paths);
    }

    void World::readPrefabsAgain()
    {
        mpPrefabs = std::make_shared<PrefabStore>();
        readPrefabs();
        CORE_ASSERT(mpPrefabs != nullptr);
    }

    void World::reloadPrefabs(const std::vector<core::Data*>& kept)
    {
        CORE_ASSERT(!mIsPlaying);
        const std::shared_ptr<PrefabStore> pBefore = mpPrefabs;
        const core::Data now = save(); // With what was changed, going by how they were
        const core::Result<bool> loaded = load(now);
        CORE_ASSERT(loaded.isOk());
        std::map<std::uint64_t, std::string> instances;
        for (const std::unique_ptr<GameObject>& pObject : mObjects)
        {
            if (!pObject->mPrefab.empty())
            {
                instances[pObject->mId.value] = pObject->mPrefab;
            }
        }
        for (const core::Data* pKept : kept)
        {
            const std::string path = pKept->get("prefab").getText();
            if (!path.empty())
            {
                instances[readId(pKept->get("id").getText()).value] = path;
                readPrefabs(std::vector<std::string>{ path });
            }
        }
        for (core::Data* pKept : kept)
        {
            renew(*pKept, *pBefore, instances);
        }
    }

    void World::renew(core::Data& description, const PrefabStore& before, const std::map<std::uint64_t, std::string>& instances) const
    {
        const Id id = readId(description.get("id").getText());
        const Id parent = readId(description.get("parent").getText());
        CORE_ASSERT(!id.isNone());
        for (const std::pair<const std::uint64_t, std::string>& each : instances)
        {
            const Id instance = { each.first };
            const auto was = before.prefabs.find(each.second);
            const Prefab& now = getPrefab(each.second);
            if (was == before.prefabs.end() || !was->second.isThere() || !now.isThere())
            {
                continue;
            }
            const bool isOutermost = id == instance;
            const core::Data* pWas = isOutermost ? &was->second.objects.front() : was->second.find(convertId(id, instance));
            const core::Data* pNow = isOutermost ? &now.objects.front() : now.find(convertId(id, instance));
            const Id above = parent == instance ? was->second.getOutermost() : convertId(parent, instance);
            if (pWas == nullptr || pNow == nullptr || (!isOutermost && readId(pWas->get("parent").getText()) != above))
            {
                continue;
            }
            core::Data renewed = makeObject(now, *pNow, instance);
            applyChanges(renewed, findChanges(makeObject(was->second, *pWas, instance), description));
            for (const char* pName : { "parent", "prefab", "position", "turn" })
            {
                if (description.has(pName) && (isOutermost || pName == std::string_view("parent")))
                {
                    renewed.set(pName, description.get(pName));
                }
            }
            description = std::move(renewed);
            break;
        }
        CORE_ASSERT(readId(description.get("id").getText()) == id);
    }
}
