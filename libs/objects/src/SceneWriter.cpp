#include "SceneWriter.h"

#include <optional>
#include <string>
#include <utility>

#include <core/Assert.h>

namespace objects
{
    std::vector<core::Data> SceneWriter::write(const std::vector<GameObject*>& objects)
    {
        CORE_ASSERT(mEntries.empty());
        for (GameObject* pObject : objects)
        {
            const auto above = mOwners.find(pObject->getParent());
            const Owner owner = above != mOwners.end() ? above->second : Owner();
            const core::Data* pOriginal = owner.pInstance != nullptr ? World::findPart(*owner.pPrefab, *owner.pInstance, *pObject) : nullptr;
            const bool isInWhole = owner.pInstance != nullptr && owner.pInstance == mpWhole;
            const std::string path = pObject == mpWhole ? std::string() : isInWhole && pOriginal != nullptr && pOriginal->has("prefab") ? pOriginal->get("prefab").getText() : pObject->getPrefab();
            noteId(pObject->getId());
            for (const std::unique_ptr<Component>& pComponent : pObject->getComponents())
            {
                noteId(pComponent->getId());
            }
            if (!path.empty())
            {
                writeInstance(*pObject, path, isInWhole && pOriginal != nullptr ? pOriginal->get("unread") : pObject->mUnread);
            }
            else if (pOriginal != nullptr && !isInWhole)
            {
                writePart(*pObject, *pOriginal, owner);
            }
            else
            {
                core::Data data = World::describe(*pObject);
                data.remove("prefab");
                mEntries.push_back(std::move(data));
                const Prefab& prefab = mWorld.getPrefab(pObject->getPrefab());
                if (pObject == mpWhole && prefab.isThere())
                {
                    mOwners[pObject] = { pObject, &prefab, 0 };
                }
                else if (pOriginal != nullptr)
                {
                    mOwners[pObject] = owner;
                }
            }
        }
        for (const Owner& instance : mInstances)
        {
            noteRemoved(instance);
        }
        CORE_ASSERT(mEntries.size() <= objects.size());
        return std::move(mEntries);
    }

    void SceneWriter::writeInstance(GameObject& object, const std::string& path, const core::Data& unread)
    {
        const core::Data now = World::describe(object);
        const Prefab& prefab = mWorld.getPrefab(path);
        const bool isGone = !prefab.isThere() && !unread.isGroup(); // Since this was made, so all of it is written
        core::Data entry = unread.isGroup() ? unread : isGone ? now : core::Data::makeGroup();
        CORE_ASSERT(!path.empty());
        if (object.isPrefabMissing())
        {
            const auto note = [this](Id id) -> std::optional<std::string>
            {
                if (mWorld.find(id) == nullptr)
                {
                    noteId(id);
                }
                return std::nullopt;
            };
            CORE_ASSERT(renewIds(unread, note).isGroup());
        }
        for (const char* pName : { "id", "parent", "position", "turn" })
        {
            if (now.has(pName))
            {
                entry.set(pName, now.get(pName));
            }
        }
        if (!now.has("parent"))
        {
            entry.remove("parent");
        }
        entry.set("prefab", path);
        mEntries.push_back(std::move(entry));
        if (!prefab.isThere() || unread.isGroup())
        {
            return;
        }
        const Owner owner = { &object, &prefab, mEntries.size() - 1 };
        mInstances.push_back(owner);
        mOwners[&object] = owner;
        noteChanges(object, prefab.objects.front(), owner);
        CORE_ASSERT(mEntries.back().has("prefab"));
    }

    void SceneWriter::writePart(GameObject& object, const core::Data& original, const Owner& owner)
    {
        CORE_ASSERT(&object != owner.pInstance);
        mOwners[&object] = owner;
        noteChanges(object, original, owner);
        CORE_ASSERT(owner.entry < mEntries.size());
    }

    void SceneWriter::noteChanges(GameObject& object, const core::Data& original, const Owner& owner)
    {
        const bool isOutermost = &object == owner.pInstance;
        const Id own = readId(original.get("id").getText());
        core::Data now = World::describe(object);
        if (isOutermost) // Where it is was said already
        {
            now.set("position", original.get("position"));
            now.set("turn", original.get("turn"));
        }
        core::Data changes = findChanges(makeObject(*owner.pPrefab, original, owner.pInstance->getId()), now);
        for (std::size_t i = 0; i < changes.get("removed").getCount(); i++)
        {
            noteId(readId(changes.get("removed").at(i).getText()));
        }

        // Those it came with are first unless it says otherwise, and then what was added
        core::Data usual = core::Data::makeList();
        core::Data added = core::Data::makeList();
        core::Data order = core::Data::makeList();
        const auto children = owner.pPrefab->children.find(own.value);
        for (const Id child : children != owner.pPrefab->children.end() ? children->second : std::vector<Id>())
        {
            Object* pChild = mWorld.find(convertId(child, owner.pInstance->getId()));
            GameObject* pPart = pChild != nullptr ? pChild->as<GameObject>() : nullptr;
            if (pPart != nullptr && pPart->getParent() == &object)
            {
                usual.add(writeId(pPart->getId()));
            }
        }
        for (const GameObject* pChild : object.getChildren())
        {
            order.add(writeId(pChild->getId()));
            if (World::findPart(*owner.pPrefab, *owner.pInstance, *pChild) == nullptr)
            {
                added.add(writeId(pChild->getId()));
            }
        }
        for (std::size_t i = 0; i < added.getCount(); i++)
        {
            usual.add(added.at(i));
        }
        CORE_ASSERT(usual.getCount() == order.getCount());
        if (usual.write(false) != order.write(false))
        {
            changes.set("id", writeId(object.getId()));
            changes.set("children", std::move(order));
        }
        if (!changes.isNothing())
        {
            core::Data list = mEntries[owner.entry].get("changes");
            list.add(std::move(changes));
            mEntries[owner.entry].set("changes", std::move(list));
        }
        CORE_ASSERT(!own.isNone());
    }

    void SceneWriter::noteRemoved(const Owner& owner)
    {
        const Id instance = owner.pInstance->getId();
        const auto isKept = [this, &owner, instance](Id original)
        {
            Object* pFound = mWorld.find(original == owner.pPrefab->getOutermost() ? instance : convertId(original, instance));
            const auto it = mOwners.find(pFound != nullptr ? pFound->as<GameObject>() : nullptr);
            return it != mOwners.end() && it->second.pInstance == owner.pInstance;
        };
        core::Data removed = core::Data::makeList();
        CORE_ASSERT(owner.pPrefab->isThere());
        for (const core::Data& original : owner.pPrefab->objects)
        {
            const Id id = readId(original.get("id").getText());
            if (!isKept(id) && isKept(readId(original.get("parent").getText()))) // What was inside it went with it
            {
                noteId(convertId(id, instance));
                removed.add(writeId(convertId(id, instance)));
            }
        }
        if (removed.getCount() > 0)
        {
            mEntries[owner.entry].set("removed", std::move(removed));
        }
        CORE_ASSERT(owner.entry < mEntries.size());
    }
}
