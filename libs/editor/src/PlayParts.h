#pragma once

#include <array>
#include <cstddef>
#include <string>
#include <string_view>

#include "editor/PlayChanges.h"

// The descriptions of objects that changes made while playing are found in, and put in
namespace editor
{
    constexpr std::array<const char*, 3> PLACE_NAMES = { "position", "turn", "scale" };
    // What a description has that isn't one of the object's values
    constexpr std::array<std::string_view, 5> OTHER_NAMES = { "id", "parent", "prefab", "unread", "components" };

    [[nodiscard]] bool isPlaceName(std::string_view name);
    objects::GameObject* findObject(const objects::World& world, objects::Id id);
    objects::Id getParent(const ObjectState& state);
    // By its Id, or how many there are when it has none
    std::size_t findEntry(const core::Data& components, const std::string& id);

    // Where an object is comes back slightly different after going through the world's axes, so that's compared roughly
    [[nodiscard]] bool isSamePart(double before, double after, bool isRough);
    // The value as it is now, with those parts that were changed
    core::Data mergeParts(const core::Data& now, const PlayChange& change);
    void changeComponent(core::Data& component, const PlayChange& change);
    // Anything but adding or removing objects
    void changeState(ObjectState& state, const PlayChange& change);
}
