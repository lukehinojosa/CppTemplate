#pragma once

#include <array>
#include <optional>
#include <span>
#include <string_view>

#include "Things.h"

namespace editor
{
    // Something that people come to the editor to do, in their own words, with how it's done and where to press. The Start
    // window lists them for whoever works there, and the search finds them by what other programs call the same thing.
    struct Task
    {
        // One of the editor's commands
        struct Button
        {
            const char* pLabel = nullptr; // None when that's null
            const char* pCommand = nullptr;
            const char* pValue = nullptr; // What it's given, by name
            const char* pTo = nullptr;
            bool isNamed = false; // It asks for a name first
        };
        static constexpr std::size_t MOST_STEPS = 4;

        std::string_view name; // As it's typed, such as "bring-art"
        std::optional<Role> role; // Whose it is, or nothing for anyone's
        const char* pTitle;
        const char* pWords; // What else it might be called
        std::array<const char*, MOST_STEPS> steps; // Null for the rest
        Button button{};
        const char* pWindow = nullptr; // Where to look then
    };
    std::span<const Task> getTasks();
    // By its name, or null
    const Task* findTask(std::string_view name);
}
