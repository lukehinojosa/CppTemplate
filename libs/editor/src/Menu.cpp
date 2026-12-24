#include "Menu.h"

#include <string>

#include <imgui.h>

#include <core/Assert.h>

namespace editor
{
    bool drawMenuItem(const MenuItem& item)
    {
        CORE_ASSERT(!item.path.empty());
        std::string_view left = item.path;
        int menusOpen = 0;
        bool isReached = true;
        std::size_t slash = left.find('/');
        // Bounded: each time leaves less of the path
        while (isReached && slash != std::string_view::npos)
        {
            isReached = ImGui::BeginMenu(std::string(left.substr(0, slash)).c_str());
            menusOpen += isReached ? 1 : 0;
            left.remove_prefix(slash + 1);
            slash = left.find('/');
        }
        bool isChosen = false;
        if (isReached)
        {
            CORE_ASSERT(!left.empty());
            if (item.startsSection)
            {
                ImGui::Separator();
            }
            isChosen = ImGui::MenuItem(std::string(left).c_str(), item.pShortcut, item.isOn, item.isEnabled);
        }
        for (int i = 0; i < menusOpen; i++)
        {
            ImGui::EndMenu();
        }
        return isChosen;
    }
}
