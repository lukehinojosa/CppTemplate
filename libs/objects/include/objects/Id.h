#pragma once

#include <cstdint>
#include <string>
#include <string_view>

namespace objects
{
    // What something is known by for as long as it lasts, in files as well. It stays the same when it's renamed or moved.
    struct Id
    {
        std::uint64_t value = 0; // 0 is none

        [[nodiscard]] bool isNone() const { return value == 0; }
        friend bool operator==(Id, Id) = default;
    };

    // In front of the name or path of something in the Global scene
    inline constexpr std::string_view GLOBAL_NAME = "Global:";

    // As files have it, such as "3f09a1c4be27", and back again. None when it isn't one.
    std::string writeId(Id id);
    Id readId(std::string_view text);

    // The Id in an instance of what has this one in the prefab, and back again. The outermost object of an instance has any Id.
    Id convertId(Id id, Id instance);
}
