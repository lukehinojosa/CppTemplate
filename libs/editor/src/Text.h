#pragma once

#include <string>
#include <string_view>

namespace editor
{
    // Whether it's anywhere in the text, in capitals or not
    [[nodiscard]] bool hasText(std::string_view text, std::string_view wanted);

    // Makes a name from code easier to read: "castsShadow" becomes "Casts shadow"
    std::string makeLabel(std::string_view name);
}
