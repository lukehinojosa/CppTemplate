#include <algorithm>
#include <filesystem>
#include <map>
#include <utility>

#include <core/Assert.h>
#include <engine/Storage.h>
#include <engine/Tools.h>

#include "MissingComponent.h"
#include "objects/World.h"

// What a scene file has in it
namespace objects
{
    namespace
    {
        constexpr std::int64_t FORMAT = 1;

        using Ids = std::map<std::string, std::string>;

        std::string tidy(const std::string& path)
        {
            return std::filesystem::path(path).lexically_normal().generic_string();
        }

        std::map<std::string, core::Data>& getOpenScenes()
        {
            static std::map<std::string, core::Data> scenes;
            return scenes;
        }

        // Points references at the copies rather than at what they were copied from
        void renew(core::Data& values, const Ids& ids)
        {
            for (std::size_t i = 0; i < values.getCount(); i++)
            {
                const std::string name = values.getName(i);
                const core::Data& value = values.at(i);
                CORE_ASSERT(!name.empty());
                if (value.isList())
                {
                    core::Data list = core::Data::makeList();
                    for (std::size_t j = 0; j < value.getCount(); j++)
                    {
                        const auto it = ids.find(value.at(j).getText());
                        list.add(it != ids.end() ? core::Data(it->second) : value.at(j));
                    }
                    values.set(name, std::move(list));
                }
                else if (const auto it = ids.find(value.getText()); it != ids.end())
                {
                    values.set(name, it->second);
                }
            }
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
        for (GameObject* pObject : list())
        {
            objects.add(describe(*pObject));
        }
        CORE_ASSERT(objects.getCount() == mObjects.size());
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
        const core::Data& objects = data.get("objects");
        for (std::size_t i = 0; i < objects.getCount(); i++)
        {
            if (restore(objects.at(i)) == nullptr)
            {
                engine::logWarning("OBJECTS: number %d in the scene couldn't be read, so it's left out", (int)i + 1);
            }
        }
        CORE_ASSERT(mObjects.size() <= objects.getCount());
        return true;
    }

    core::Result<bool> World::loadFile(const std::string& path)
    {
        const core::Result<core::Data> read = readScene(path);
        return read.isOk() ? load(read.getValue()) : core::Result<bool>::failure(read.getError());
    }

    GameObject& World::copy(GameObject& object)
    {
        CORE_ASSERT(object.mpWorld == this);
        const std::vector<GameObject*> from = list(object);
        std::vector<core::Data> made;
        Ids ids;
        for (GameObject* pEach : from)
        {
            made.push_back(describe(*pEach));
            ids[writeId(pEach->mId)] = writeId(makeId());
            for (const std::unique_ptr<Component>& pComponent : pEach->mComponents)
            {
                ids[writeId(pComponent->mId)] = writeId(makeId());
            }
        }
        for (core::Data& data : made)
        {
            renew(data, ids);
            core::Data components = core::Data::makeList();
            for (std::size_t i = 0; i < data.get("components").getCount(); i++)
            {
                core::Data component = data.get("components").at(i);
                core::Data values = component.get("values");
                renew(component, ids);
                renew(values, ids);
                component.set("values", std::move(values));
                components.add(std::move(component));
            }
            data.set("components", std::move(components));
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
        return it != getOpenScenes().end() ? core::Result<core::Data>(it->second) : engine::readData(path);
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
