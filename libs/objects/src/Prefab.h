#pragma once

#include <cstddef>
#include <cstdint>
#include <functional>
#include <map>
#include <optional>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#include <core/Data.h>

#include "objects/Object.h"

namespace objects
{
    // What a prefab's file has in it. Any prefabs inside it are filled in, so all of its objects are here.
    struct Prefab
    {
        std::vector<core::Data> objects; // As World::describe() has them. The first holds all the others.
        std::unordered_map<std::uint64_t, std::size_t> places; // Of each of those, by its Id
        std::unordered_map<std::uint64_t, std::vector<Id>> children; // Of each of those, in order
        std::unordered_set<std::uint64_t> ids; // Theirs, and those of their components

        [[nodiscard]] bool isThere() const { return !objects.empty(); }
        // Null when there's none by that Id
        const core::Data* find(Id id) const;
        Id getOutermost() const;
        void add(core::Data object);
    };

    // Those that a world has read, by their paths. One that couldn't be read has nothing in it.
    struct PrefabStore
    {
        std::map<std::string, Prefab, std::less<>> prefabs;
    };

    // The Id in an instance of what has this one in the prefab, and back again. The outermost object of an instance has any Id.
    Id convertId(Id id, Id instance);

    // The same data with other Ids wherever it has some. Those it's given nothing for stay.
    core::Data renewIds(const core::Data& data, const std::function<std::optional<std::string>(Id id)>& renew);

    // One of a prefab's objects as a new instance has it
    core::Data makeObject(const Prefab& prefab, const core::Data& original, Id instance);

    // What was changed in an object since it was made, or nothing if it's the same, and those changes made again
    core::Data findChanges(const core::Data& original, const core::Data& now);
    void applyChanges(core::Data& object, const core::Data& changes);
}
