#pragma once

#include <string>
#include <vector>

#include <core/Data.h>

#include "SceneNames.h"

namespace objects
{
    // A scene or prefab file that two people changed at once, each from the same one
    struct SceneVersions
    {
        core::Data base; // Which can be nothing, when both made a file by the same name
        core::Data here;
        core::Data there;
        std::string hereName = "here"; // Such as the branch
        std::string thereName = "there";
    };

    // Both people's changes in one file. Objects go by their Ids, and each value is taken from whoever changed it, so only a
    // value that both changed is a conflict; see readConflicts().
    core::Data mergeScenes(const SceneVersions& versions, const SceneNames::ReadFile& read);

    // What changed between two versions of a scene, one line each, such as "Pads/Lamp Light.intensity: 2.0 to 4.0"
    std::vector<std::string> compareScenes(const core::Data& before, const core::Data& after, const SceneNames::ReadFile& read);
}
