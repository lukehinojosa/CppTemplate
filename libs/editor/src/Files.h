#pragma once

#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

#include <core/Data.h>

namespace editor
{
    // When a file was last written to, or nought if it isn't there. Linux gives times below nought.
    std::int64_t getFileTime(const std::string& path);

    // All that's in a file, without a word in the log. Empty when it can't be read.
    std::string readWhole(const std::string& path);

    // Something short that only changes when what's in a file does, whatever its time says. Empty when it can't be read.
    std::string describeContents(const std::string& path);

    // The path of something in a project, once a file or folder that it is or is inside has moved
    std::string renamePath(const std::string& path, const std::string& from, const std::string& to);
    // The same for every path in what a scene or prefab has in it, or in the text of such a file
    core::Data renameFile(const core::Data& data, const std::string& from, const std::string& to);
    std::string renameInText(const std::string& text, const std::string& from, const std::string& to);

    // Whether a file's name ends in one of some endings, such as ".glb .obj"
    [[nodiscard]] bool hasEnding(const std::string& path, std::string_view endings);

    // Every file in a folder and those inside it with one of some endings, such as ".glb .obj", counted from there and by name
    std::vector<std::string> findFiles(const std::string& folder, std::string_view endings);
}
