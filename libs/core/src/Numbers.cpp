#include "core/Numbers.h"

#include <charconv>
#include <cmath>
#include <cstdlib>
#include <string>
#include <system_error>

#include "core/Assert.h"

namespace core
{
    std::optional<int> readWhole(std::string_view text)
    {
        int number = 0;
        const std::from_chars_result read = std::from_chars(text.data(), text.data() + text.size(), number);
        CORE_ASSERT(read.ptr <= text.data() + text.size());
        const bool isRead = read.ec == std::errc() && read.ptr == text.data() + text.size();
        CORE_ASSERT(!isRead || !text.empty());
        return isRead ? std::optional<int>(number) : std::nullopt;
    }

    std::optional<float> readFraction(std::string_view text)
    {
        // Not every compiler's from_chars reads these yet
        const std::string copy(text);
        char* pEnd = nullptr;
        const float number = std::strtof(copy.c_str(), &pEnd);
        CORE_ASSERT(pEnd != nullptr);
        const bool isRead = !copy.empty() && pEnd == copy.c_str() + copy.size() && std::isfinite(number);
        CORE_ASSERT(!isRead || !text.empty());
        return isRead ? std::optional<float>(number) : std::nullopt;
    }

    std::optional<std::pair<int, int>> readPair(std::string_view text, char between)
    {
        const std::size_t middle = text.find(between);
        CORE_ASSERT(between != '\0');
        CORE_ASSERT(between != '-'); // Which can be a number's own
        if (middle == std::string_view::npos)
        {
            return std::nullopt;
        }
        const std::optional<int> first = readWhole(text.substr(0, middle));
        const std::optional<int> second = readWhole(text.substr(middle + 1));
        return first.has_value() && second.has_value() ? std::optional<std::pair<int, int>>({ *first, *second }) : std::nullopt;
    }
}
