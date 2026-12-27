#pragma once

#include <span>
#include <string_view>

#include "editor/Things.h"

struct ImVec2;

namespace editor
{
    // Puts every window where it is at first for whoever does that, inside of the dock space with that ID
    void arrangeWindows(Role role, unsigned int dockSpace, const ImVec2& size);

    // Those that are open then
    std::span<const std::string_view> listFirstWindows(Role role);

    // Those of them to bring forward once they're all there, one after another, as the last to open is in front until then
    std::span<const std::string_view> listFrontWindows(Role role);
}
