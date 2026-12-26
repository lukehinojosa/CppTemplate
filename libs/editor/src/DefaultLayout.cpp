#include "DefaultLayout.h"

#include <imgui.h>
#include <imgui_internal.h>

#include <core/Assert.h>

namespace editor
{
    void arrangeWindows(unsigned int dockSpace, const ImVec2& size)
    {
        CORE_ASSERT(dockSpace != 0);
        CORE_ASSERT(size.x > 0.0f && size.y > 0.0f);
        ImGui::DockBuilderRemoveNode(dockSpace);
        ImGui::DockBuilderAddNode(dockSpace, ImGuiDockNodeFlags_DockSpace);
        ImGui::DockBuilderSetNodeSize(dockSpace, size);

        // Each share is of what's left at the time
        ImGuiID middle = dockSpace;
        const ImGuiID hierarchy = ImGui::DockBuilderSplitNode(middle, ImGuiDir_Left, 0.11f, nullptr, &middle);
        const ImGuiID inspector = ImGui::DockBuilderSplitNode(middle, ImGuiDir_Right, 0.19f, nullptr, &middle);
        const ImGuiID console = ImGui::DockBuilderSplitNode(middle, ImGuiDir_Right, 0.20f, nullptr, &middle);
        const ImGuiID project = ImGui::DockBuilderSplitNode(middle, ImGuiDir_Right, 0.21f, nullptr, &middle);
        ImGuiID game = 0;
        const ImGuiID scene = ImGui::DockBuilderSplitNode(middle, ImGuiDir_Up, 0.5f, nullptr, &game);
        ImGui::DockBuilderDockWindow("Hierarchy", hierarchy);
        ImGui::DockBuilderDockWindow("Scene", scene);
        ImGui::DockBuilderDockWindow("Event System", scene);
        ImGui::DockBuilderDockWindow("Project Settings", scene);
        ImGui::DockBuilderDockWindow("Import", scene);
        ImGui::DockBuilderDockWindow("Library", scene);
        ImGui::DockBuilderDockWindow("Game", game);
        ImGui::DockBuilderDockWindow("Project", project);
        ImGui::DockBuilderDockWindow("Console", console);
        ImGui::DockBuilderDockWindow("Values", console);
        ImGui::DockBuilderDockWindow("Inspector", inspector);
        ImGui::DockBuilderDockWindow("Inspector (Debug)", inspector);
        ImGui::DockBuilderDockWindow("Stage", inspector);
        ImGui::DockBuilderDockWindow("Card", inspector);
        // In front of the tab beside each
        ImGui::DockBuilderGetNode(scene)->SelectedTabId = ImHashStr("#TAB", 0, ImHashStr("Scene"));
        ImGui::DockBuilderGetNode(console)->SelectedTabId = ImHashStr("#TAB", 0, ImHashStr("Console"));
        ImGui::DockBuilderGetNode(inspector)->SelectedTabId = ImHashStr("#TAB", 0, ImHashStr("Inspector"));
        ImGui::DockBuilderFinish(dockSpace);
    }
}
