#pragma once

#include <string_view>

namespace editor
{
    struct MenuItem
    {
        std::string_view path; // Such as "Play/Pause", through as many menus as there are parts before the last
        const char* pShortcut = nullptr;
        bool isOn = false;
        bool isEnabled = true;
        bool startsSection = false;
    };

    // Adds an item to a menu that's open, or to the menu bar, making the menus it's in. True when it's chosen.
    [[nodiscard]] bool drawMenuItem(const MenuItem& item);
}
