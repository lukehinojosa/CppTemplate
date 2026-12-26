#pragma once

#include <functional>
#include <span>
#include <string>
#include <string_view>

namespace objects
{
    class GameObject;
}

namespace editor
{
    // Something that works at once to start from, made of plain shapes until there's art of it
    struct ReadyMade
    {
        std::string_view name; // As it's typed
        const char* pLabel = "";
        const char* pHelp = "";
        std::string_view kind; // Its usual category
        std::function<void(objects::GameObject& root, const std::string& view)> make{};
    };
    std::span<const ReadyMade> getReadyMades();
    // By its name or label, or null
    const ReadyMade* findReadyMade(std::string_view name);
}
