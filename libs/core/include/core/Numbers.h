#pragma once

#include <optional>
#include <string_view>
#include <utility>

// Numbers out of text, which is nothing unless all of the text is one that fits
namespace core
{
    [[nodiscard]] std::optional<int> readWhole(std::string_view text);
    [[nodiscard]] std::optional<float> readFraction(std::string_view text);

    // Two whole ones with something between them, such as "16x20" or "3,-4"
    [[nodiscard]] std::optional<std::pair<int, int>> readPair(std::string_view text, char between);
}
