#pragma once

#include <array>
#include <cstddef>
#include <string>
#include <string_view>
#include <vector>

#include <core/Data.h>

#include "World.h"

namespace objects
{
    // An object as it was at some moment, without what's inside it
    struct ObjectState
    {
        Id id;
        core::Data data;
        std::size_t place = 0; // Among its parent's children
    };
    // In the order a world lists them, so each comes after what it's inside
    using ObjectStates = std::vector<ObjectState>;

    // Something that was changed by hand in a world, apart from what the game in it does. It can be done in another world with
    // the same objects as well: in the scene that a game was made from, or in a game that runs somewhere else.
    struct HandChange
    {
        enum class Kind
        {
            VALUE,
            ADDED, // An object, with what's inside it
            REMOVED,
            MOVED, // Inside another, out of it, or among those beside it
            COMPONENT_ADDED,
            COMPONENT_REMOVED
        };

        Kind kind = Kind::VALUE;
        std::string scene{}; // The file its world was read from, or empty
        Id object{};
        std::string path{}; // As that was called then
        Id component{}; // None when it's about the object itself
        std::string type{}; // Of that, such as "Light", or "Light:2" for the second
        std::string value{}; // Such as "intensity"
        core::Data was{}; // Before that
        core::Data data{}; // What that was set to, or the whole component, or the place of what was moved
        std::vector<bool> parts{}; // Of a vector, those that were set, as the game can move an object along the others
        Id parent{}; // What it's inside, for where it is
        std::size_t place = 0; // Among those inside that
        bool isElsewhere = false; // It's inside something else, rather than only in another order
        bool isPlaced = false; // Where it is there was set by hand as well
        ObjectStates states{}; // Those that were added or removed, the outermost first
    };

    // Whether what it did is there already
    [[nodiscard]] bool isKept(const World& world, const HandChange& change);
    // Why it can't be made there, or empty
    std::string findKeepProblem(const World& world, const HandChange& change);
    // Whether a value is still what it was before it was changed, or anything else hasn't been done there
    [[nodiscard]] bool isStillBefore(const World& world, const HandChange& change);
    // What a value would be there once it's kept
    core::Data findKeptValue(const World& world, const HandChange& change);
    core::Data readKeptValue(const World& world, const HandChange& change);
    // Only when there's no problem
    void keepChange(World& world, const HandChange& change);

    // For sending one to another program. What can't be read has no object.
    core::Data writeChange(const HandChange& change);
    HandChange readChange(const core::Data& data);

    // What an object or a component lists in visit(), and whether it's on when it's a component
    Properties listValues(Object& object);
    // Sets those that are given by their names, as those are listed
    void setValues(Object& object, const core::Data& values);

    constexpr std::array<const char*, 3> PLACE_NAMES = { "position", "turn", "scale" };
    // What a description has that isn't one of the object's values
    constexpr std::array<std::string_view, 5> OTHER_NAMES = { "id", "parent", "prefab", "unread", "components" };

    [[nodiscard]] bool isPlaceName(std::string_view name);
    GameObject* findObject(const World& world, Id id);
    Id getParent(const ObjectState& state);
    // By its Id, or how many there are when it has none
    std::size_t findEntry(const core::Data& components, const std::string& id);

    // Where an object is comes back slightly different after going through the world's axes, so that's compared roughly
    [[nodiscard]] bool isSamePart(double before, double after, bool isRough);
    // The value as it is now, with those parts that were changed
    core::Data mergeParts(const core::Data& now, const HandChange& change);
    void changeComponent(core::Data& component, const HandChange& change);
    // Anything but adding or removing objects
    void changeState(ObjectState& state, const HandChange& change);
}
