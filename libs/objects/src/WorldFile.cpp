#include <algorithm>
#include <filesystem>
#include <map>
#include <optional>
#include <unordered_map>
#include <utility>

#include <core/Assert.h>
#include <engine/Storage.h>
#include <engine/Tools.h>

#include "MissingComponent.h"
#include "Prefab.h"
#include "SceneWriter.h"
#include "objects/World.h"

// What a scene file has in it
namespace objects
{
    namespace
    {
        constexpr std::int64_t FORMAT = 1;

        std::string tidy(const std::string& path)
        {
            return std::filesystem::path(path).lexically_normal().generic_string();
        }

        std::map<std::string, core::Data>& getOpenScenes()
        {
            static std::map<std::string, core::Data> scenes;
            return scenes;
        }

        std::string findMistake(const core::Data& data)
        {
            if (!data.isGroup() || !data.get("objects").isList())
            {
                return "it isn't a scene";
            }
            if (data.get("format").getWhole(FORMAT) > FORMAT)
            {
                return "it was saved by a newer version of the engine";
            }
            return {};
        }
    }

    core::Data World::describe(GameObject& object)
    {
        core::Data data = core::Data::makeGroup();
        data.set("id", writeId(object.mId));
        if (object.mpParent != nullptr)
        {
            data.set("parent", writeId(object.mpParent->mId));
        }
        const core::Data values = object.save();
        for (std::size_t i = 0; i < values.getCount(); i++)
        {
            data.set(values.getName(i), values.at(i));
        }
        if (!object.mPrefab.empty())
        {
            data.set("prefab", object.mPrefab);
        }
        if (object.isPrefabMissing())
        {
            data.set("unread", object.mUnread);
        }
        core::Data components = core::Data::makeList();
        for (const std::unique_ptr<Component>& pComponent : object.mComponents)
        {
            core::Data component = core::Data::makeGroup();
            component.set("type", pComponent->mType);
            component.set("id", writeId(pComponent->mId));
            component.set("on", pComponent->mIsOn);
            component.set("values", pComponent->save());
            components.add(std::move(component));
        }
        data.set("components", std::move(components));
        CORE_ASSERT(data.has("id"));
        CORE_ASSERT(data.get("components").getCount() == object.mComponents.size());
        return data;
    }

    core::Data World::save() const
    {
        core::Data objects = core::Data::makeList();
        for (core::Data& entry : SceneWriter(*this).write(list()))
        {
            objects.add(std::move(entry));
        }
        CORE_ASSERT(objects.getCount() <= mObjects.size());
        core::Data data = core::Data::makeGroup();
        data.set("format", FORMAT);
        data.set("objects", std::move(objects));
        CORE_ASSERT(findMistake(data).empty());
        return data;
    }

    GameObject* World::restore(const core::Data& data, std::size_t place)
    {
        const Id id = readId(data.get("id").getText());
        Object* pFound = find(id);
        GameObject* pObject = pFound != nullptr ? pFound->as<GameObject>() : nullptr;
        Object* pAbove = find(readId(data.get("parent").getText()));
        GameObject* pParent = pAbove != nullptr ? pAbove->as<GameObject>() : nullptr;
        if (!data.isGroup() || (pFound != nullptr && pObject == nullptr))
        {
            return nullptr;
        }
        if (pObject == nullptr)
        {
            pObject = &make(id);
            link(*pObject, pParent, place);
        }
        else if ((pObject->mpParent != pParent || place != AT_END) && (pParent == nullptr || !pObject->holds(*pParent)))
        {
            unlink(*pObject);
            link(*pObject, pParent, place);
        }
        pObject->load(data);
        pObject->mPrefab = data.get("prefab").getText();
        pObject->mUnread = data.get("unread");
        restoreComponents(*pObject, data.get("components"));
        noteChange();
        CORE_ASSERT(find(pObject->mId) == pObject);
        return pObject;
    }

    void World::restoreComponents(GameObject& object, const core::Data& list)
    {
        std::vector<std::unique_ptr<Component>>& components = object.mComponents;
        for (std::size_t i = 0; i < list.getCount(); i++)
        {
            const core::Data& data = list.at(i);
            const std::string type = data.get("type").getText();
            const Id id = readId(data.get("id").getText());
            auto it = std::find_if(components.begin() + (std::ptrdiff_t)std::min(i, components.size()), components.end(), [id, &type](const std::unique_ptr<Component>& pEach) { return pEach->mId == id && pEach->mType == type; });
            if (it == components.end())
            {
                const ComponentType* pType = findComponentType(type);
                if (pType == nullptr)
                {
                    engine::logWarning("OBJECTS: %s has a %s, which there's no code for, so it does nothing", object.mName.c_str(), type.c_str());
                }
                (void)object.addComponent(pType != nullptr ? pType->make() : std::make_unique<MissingComponent>(), type, id); // Found again below
                it = components.end() - 1;
            }
            (*it)->mIsOn = data.get("on").getFlag(true);
            (*it)->load(data.get("values"));
            std::rotate(components.begin() + (std::ptrdiff_t)i, it, it + 1); // To where the list has it
        }
        for (std::size_t i = list.getCount(); i < components.size(); i++)
        {
            components[i]->mIsGoing = true;
            mHasGoing = true;
        }
        sweep();
        CORE_ASSERT(mCalls > 0 || components.size() == list.getCount());
    }

    core::Result<bool> World::load(const core::Data& data)
    {
        const std::string mistake = findMistake(data);
        if (!mistake.empty())
        {
            return core::Result<bool>::failure(mistake);
        }
        CORE_ASSERT(!mIsPlaying);
        clear();
        mpPrefabs = std::make_shared<PrefabStore>(); // As the files may have changed
        readPrefabs(findPrefabs(data.get("objects")));
        fill(data.get("objects"));
        return true;
    }

    core::Result<bool> World::loadFile(const std::string& path)
    {
        const core::Result<core::Data> read = readScene(path);
        core::Result<bool> loaded = read.isOk() ? load(read.getValue()) : core::Result<bool>::failure(read.getError());
        mFile = loaded.isOk() ? path : mFile;
        return loaded;
    }

    GameObject& World::copy(GameObject& object)
    {
        CORE_ASSERT(object.mpWorld == this);
        const std::vector<GameObject*> from = list(object);
        std::unordered_map<std::uint64_t, Id> ids;
        for (const GameObject* pEach : from)
        {
            const GameObject* pInstance = findInstance(*pEach);
            const Id copied = pInstance != nullptr && ids.contains(pInstance->mId.value) ? ids.at(pInstance->mId.value) : Id();
            const Id id = pInstance != nullptr && !copied.isNone() ? convertId(convertId(pEach->mId, pInstance->mId), copied) : makeId();
            ids[pEach->mId.value] = id;
            // What came with a prefab is known by where it is in that, so the copy's is as well
            const Id now = pInstance == pEach ? id : copied;
            const Prefab* pPrefab = pInstance != nullptr && !now.isNone() ? &getPrefab(pInstance->mPrefab) : nullptr;
            for (const std::unique_ptr<Component>& pComponent : pEach->mComponents)
            {
                const bool isPart = pPrefab != nullptr && pPrefab->ids.contains(convertId(pComponent->mId, pInstance->mId).value);
                ids[pComponent->mId.value] = isPart ? convertId(convertId(pComponent->mId, pInstance->mId), now) : makeId();
            }
        }
        std::vector<core::Data> made;
        for (GameObject* pEach : from)
        {
            const auto renew = [this, &ids, pEach](Id id) -> std::optional<std::string>
            {
                const auto it = ids.find(id.value);
                if (it == ids.end() && pEach->isPrefabMissing() && find(id) == nullptr) // Part of what's missing
                {
                    return writeId(convertId(convertId(id, pEach->mId), ids.at(pEach->mId.value)));
                }
                return it != ids.end() ? std::optional<std::string>(writeId(it->second)) : std::nullopt;
            };
            made.push_back(renewIds(describe(*pEach), renew));
        }
        GameObject* pCopy = restore(made.front(), findPlace(object) + 1);
        for (std::size_t i = 1; i < made.size(); i++)
        {
            (void)restore(made[i]); // They were fine a moment ago
        }
        CORE_ASSERT(pCopy != nullptr);
        return *pCopy;
    }

    core::Result<core::Data> readScene(const std::string& path)
    {
        const auto it = getOpenScenes().find(tidy(path));
        core::Result<core::Data> read = it != getOpenScenes().end() ? core::Result<core::Data>(it->second) : engine::readData(path);
        if (read.isOk() && read.getValue().has("conflicts"))
        {
            engine::logWarning("OBJECTS: %s was changed in two ways and isn't settled yet; the editor's Conflicts window is for that", path.c_str());
        }
        return read;
    }

    void setOpenScene(const std::string& path, const core::Data& data)
    {
        CORE_ASSERT(!path.empty());
        if (data.isNothing())
        {
            getOpenScenes().erase(tidy(path));
            return;
        }
        getOpenScenes()[tidy(path)] = data;
        CORE_ASSERT(findMistake(data).empty());
    }
}
