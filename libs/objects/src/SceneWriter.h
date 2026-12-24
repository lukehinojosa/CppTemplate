#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "Prefab.h"
#include "objects/World.h"

namespace objects
{
    // Writes objects as scene files have them. Those from a prefab only say what's different about them.
    class SceneWriter
    {
    public:
        // One of them can be written out whole, as what's to be a prefab is
        explicit SceneWriter(const World& world, const GameObject* pWhole = nullptr) : mWorld(world), mpWhole(pWhole) {}

        // They have to be as World::list() has them
        std::vector<core::Data> write(const std::vector<GameObject*>& objects);
        // Every one that was written about, even those that were removed
        const std::unordered_set<std::uint64_t>& getIds() const { return mIds; }

    private:
        // The instance of a prefab that an object came with
        struct Owner
        {
            const GameObject* pInstance = nullptr;
            const Prefab* pPrefab = nullptr;
            std::size_t entry = 0;
        };

        // With what was kept of it, when its prefab was missing
        void writeInstance(GameObject& object, const std::string& path, const core::Data& unread);
        void writePart(GameObject& object, const core::Data& original, const Owner& owner);
        void noteChanges(GameObject& object, const core::Data& original, const Owner& owner);
        void noteRemoved(const Owner& owner);
        void noteId(Id id) { mIds.insert(id.value); }

        const World& mWorld;
        const GameObject* mpWhole;
        std::vector<core::Data> mEntries;
        std::unordered_map<const GameObject*, Owner> mOwners;
        std::vector<Owner> mInstances;
        std::unordered_set<std::uint64_t> mIds;
    };
}
