#pragma once

#include <optional>
#include <string>
#include <vector>

#include <core/Data.h>
#include <core/Result.h>

#include "SceneNames.h"

namespace objects
{
    // Something in a scene that was changed in two ways, by the version that was here and the one merged into it. The file
    // keeps it until someone settles it, and has it as it was here meanwhile, so it still opens.
    struct Conflict
    {
        std::string object; // The Id of the object in the file
        std::vector<std::string> way{}; // To the value in that, or empty when it's about whole objects
        std::string name{}; // Such as "Pads/Post1"
        std::string what{}; // Such as "Light.intensity"
        core::Data here{}; // The value, or a list of the objects, which is empty where they were deleted
        core::Data there{};

        // What to choose in the editor: the object, or the part of a prefab that it's about
        const std::string& getShown() const { return way.size() > 1 && way.front() == "changes" ? way[1] : object; }
    };

    struct Conflicts
    {
        std::string here = "here"; // What the versions are called, such as the names of branches
        std::string there = "there";
        std::vector<Conflict> list{};
    };

    enum class Side
    {
        HERE,
        THERE
    };

    Conflicts readConflicts(const core::Data& scene);
    // Takes them out of the scene when there are none
    void writeConflicts(core::Data& scene, const Conflicts& conflicts);

    // The scene as one side has it, as far as the conflict goes. It can be changed to the other side again later.
    core::Result<core::Data> settle(const core::Data& scene, const Conflict& conflict, Side side);
    // Which side the scene has, or neither when it has been changed since
    std::optional<Side> findSide(const core::Data& scene, const Conflict& conflict);

    // What a value looks like to people: objects by name, and text without quotes
    std::string describeValue(const core::Data& value, const SceneNames& names);
    // The same for a side of a conflict
    std::string describeSide(const Conflict& conflict, Side side, const SceneNames& names);
    // What a way leads to, such as "Light.intensity"
    std::string describeWay(const std::vector<std::string>& way, const SceneNames& names);
}
