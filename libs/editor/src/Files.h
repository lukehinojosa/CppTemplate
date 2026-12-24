#pragma once

#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

namespace editor
{
    // When a file was last written to, or nought if it isn't there
    std::int64_t getFileTime(const std::string& path);

    // Every file in a folder and those inside it with one of some endings, such as ".glb .obj", counted from there and by name
    std::vector<std::string> findFiles(const std::string& folder, std::string_view endings);
}
