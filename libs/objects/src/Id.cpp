#include "objects/Id.h"

#include <array>
#include <charconv>
#include <cstddef>

#include <core/Assert.h>

namespace objects
{
    namespace
    {
        constexpr int HEXADECIMAL = 16;
        constexpr std::size_t DIGITS = 12;
    }

    std::string writeId(Id id)
    {
        std::array<char, DIGITS + 5> text{};
        const std::to_chars_result result = std::to_chars(text.data(), text.data() + text.size(), id.value, HEXADECIMAL);
        CORE_ASSERT(result.ec == std::errc());
        const std::string digits(text.data(), result.ptr);
        CORE_ASSERT(!digits.empty());
        return digits.size() < DIGITS ? std::string(DIGITS - digits.size(), '0') + digits : digits;
    }

    Id readId(std::string_view text)
    {
        Id id;
        const std::from_chars_result result = std::from_chars(text.data(), text.data() + text.size(), id.value, HEXADECIMAL);
        const bool isWhole = result.ec == std::errc() && result.ptr == text.data() + text.size();
        return isWhole && text.size() >= DIGITS ? id : Id{};
    }

    Id convertId(Id id, Id instance)
    {
        CORE_ASSERT(!instance.isNone());
        return { id.value ^ instance.value };
    }
}
