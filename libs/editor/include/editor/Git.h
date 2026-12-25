#pragma once

#include <optional>
#include <string>
#include <vector>

#include <core/Result.h>

namespace editor
{
    // What Git says when it's asked something from inside a folder, or nothing when it couldn't be started or it failed
    std::optional<std::string> askGit(const std::string& folder, const std::vector<std::string>& arguments);

    // Whether Git keeps this folder
    [[nodiscard]] bool isInGit(const std::string& folder);
    // Whether Git gives scenes and prefabs to the engine command to merge, in this copy of the project
    [[nodiscard]] bool canGitMerge(const std::string& folder, const std::string& command);
    // Has it do so from now on. Which files is kept with the project, but how is only for this copy, as Git has it.
    [[nodiscard]] core::Result<bool> setUpGit(const std::string& folder, const std::string& command);
}
