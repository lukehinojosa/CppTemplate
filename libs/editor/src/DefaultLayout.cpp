#include "DefaultLayout.h"

#include <array>
#include <initializer_list>

#include <imgui.h>
#include <imgui_internal.h>

#include <core/Assert.h>

namespace editor
{
    namespace
    {
        constexpr std::array<std::string_view, 9> TO_MAKE = { "Start", "Project", "Library", "Sound Editor", "Music Maker", "Scene", "Game", "Card", "Inspector" };
        constexpr std::array<std::string_view, 11> TO_DRAW = { "Start", "Project", "Library", "Pixel Editor", "Effect Editor", "Scene", "Game", "Card", "Inspector", "Tile Painter", "World Painter" };
        constexpr std::array<std::string_view, 9> TO_DESIGN = { "Start", "Hierarchy", "Scene", "Library", "Game", "Inspector", "Card", "Tile Painter", "World Painter" };
        constexpr std::array<std::string_view, 7> TO_CODE = { "Hierarchy", "Scene", "Start", "Game", "Project", "Console", "Inspector" };

        constexpr std::array<std::string_view, 2> MAKING = { "Card", "Start" };
        constexpr std::array<std::string_view, 1> CODING = { "Scene" };
        constexpr std::array<std::string_view, 2> DESIGNING = { "Inspector", "Start" };

        // As tabs of one place, with the first of them in front
        void fill(ImGuiID place, std::initializer_list<const char*> titles)
        {
            CORE_ASSERT(place != 0);
            CORE_ASSERT(titles.size() > 0);
            short order = 0;
            for (const char* pTitle : titles)
            {
                ImGui::DockBuilderDockWindow(pTitle, place);
                ImGuiWindow* pWindow = ImGui::FindWindowByName(pTitle);
                ImGuiWindowSettings* pKept = ImGui::FindWindowSettingsByID(ImHashStr(pTitle)); // Before it's opened the first time
                (pWindow != nullptr ? pWindow->DockOrder : pKept->DockOrder) = order++;
            }
            ImGui::DockBuilderGetNode(place)->SelectedTabId = ImHashStr("#TAB", 0, ImHashStr(*titles.begin()));
        }

        // What's being made in the middle, with its card beside it and the game below. Each share is of what's left at the time.
        void arrangeToMake(ImGuiID middle)
        {
            const ImGuiID start = ImGui::DockBuilderSplitNode(middle, ImGuiDir_Left, 0.18f, nullptr, &middle);
            const ImGuiID card = ImGui::DockBuilderSplitNode(middle, ImGuiDir_Right, 0.24f, nullptr, &middle);
            ImGuiID game = 0;
            const ImGuiID library = ImGui::DockBuilderSplitNode(middle, ImGuiDir_Up, 0.6f, nullptr, &game);
            CORE_ASSERT(game != 0);
            CORE_ASSERT(library != start);
            fill(start, { "Start", "Project", "Hierarchy" });
            fill(library, { "Library", "Packages", "Pixel Editor", "Effect Editor", "Sound Editor", "Music Maker", "Import", "Scene", "Event System", "Project Settings" });
            fill(game, { "Game", "Console", "Values" });
            fill(card, { "Card", "Stage", "Inspector", "Tile Painter", "World Painter", "Inspector (Debug)" });
        }

        // The level above, and below it what goes in it beside how it plays
        void arrangeToDesign(ImGuiID middle)
        {
            ImGuiID start = ImGui::DockBuilderSplitNode(middle, ImGuiDir_Left, 0.18f, nullptr, &middle);
            const ImGuiID hierarchy = ImGui::DockBuilderSplitNode(start, ImGuiDir_Down, 0.36f, nullptr, &start);
            const ImGuiID card = ImGui::DockBuilderSplitNode(middle, ImGuiDir_Right, 0.24f, nullptr, &middle);
            ImGuiID library = 0;
            const ImGuiID scene = ImGui::DockBuilderSplitNode(middle, ImGuiDir_Up, 0.54f, nullptr, &library);
            const ImGuiID game = ImGui::DockBuilderSplitNode(library, ImGuiDir_Right, 0.5f, nullptr, &library);
            CORE_ASSERT(library != 0);
            CORE_ASSERT(hierarchy != start);
            fill(start, { "Start" });
            fill(hierarchy, { "Hierarchy" });
            fill(scene, { "Scene", "Pixel Editor", "Effect Editor", "Sound Editor", "Music Maker", "Event System", "Import", "Project Settings" });
            fill(library, { "Library", "Project", "Packages" });
            fill(game, { "Game", "Console", "Values" });
            fill(card, { "Inspector", "Card", "Tile Painter", "World Painter", "Inspector (Debug)", "Stage" });
        }

        // Every window at hand
        void arrangeToCode(ImGuiID middle)
        {
            const ImGuiID hierarchy = ImGui::DockBuilderSplitNode(middle, ImGuiDir_Left, 0.11f, nullptr, &middle);
            const ImGuiID inspector = ImGui::DockBuilderSplitNode(middle, ImGuiDir_Right, 0.19f, nullptr, &middle);
            const ImGuiID console = ImGui::DockBuilderSplitNode(middle, ImGuiDir_Right, 0.20f, nullptr, &middle);
            const ImGuiID project = ImGui::DockBuilderSplitNode(middle, ImGuiDir_Right, 0.21f, nullptr, &middle);
            ImGuiID game = 0;
            const ImGuiID scene = ImGui::DockBuilderSplitNode(middle, ImGuiDir_Up, 0.5f, nullptr, &game);
            CORE_ASSERT(game != 0);
            CORE_ASSERT(scene != project);
            fill(hierarchy, { "Hierarchy" });
            fill(scene, { "Scene", "Event System", "Project Settings", "Import", "Library", "Packages", "Pixel Editor", "Effect Editor", "Sound Editor", "Music Maker", "Start" });
            fill(game, { "Game" });
            fill(project, { "Project" });
            fill(console, { "Console", "Values" });
            fill(inspector, { "Inspector", "Tile Painter", "World Painter", "Inspector (Debug)", "Stage", "Card" });
        }
    }

    void arrangeWindows(Role role, unsigned int dockSpace, const ImVec2& size)
    {
        CORE_ASSERT(dockSpace != 0);
        CORE_ASSERT(size.x > 0.0f && size.y > 0.0f);
        ImGui::DockBuilderRemoveNode(dockSpace);
        ImGui::DockBuilderAddNode(dockSpace, ImGuiDockNodeFlags_DockSpace);
        ImGui::DockBuilderSetNodeSize(dockSpace, size);
        switch (role)
        {
            case Role::ART:
            case Role::SOUND: arrangeToMake(dockSpace); break;
            case Role::DESIGN: arrangeToDesign(dockSpace); break;
            case Role::CODE: arrangeToCode(dockSpace); break;
        }
        ImGui::DockBuilderFinish(dockSpace);
    }

    std::span<const std::string_view> listFirstWindows(Role role)
    {
        CORE_ASSERT(!getRoles().empty());
        return role == Role::CODE ? std::span<const std::string_view>(TO_CODE) : role == Role::DESIGN ? std::span<const std::string_view>(TO_DESIGN) : role == Role::ART ? std::span<const std::string_view>(TO_DRAW) : std::span<const std::string_view>(TO_MAKE);
    }

    std::span<const std::string_view> listFrontWindows(Role role)
    {
        CORE_ASSERT(!getRoles().empty());
        return role == Role::CODE ? std::span<const std::string_view>(CODING) : role == Role::DESIGN ? std::span<const std::string_view>(DESIGNING) : std::span<const std::string_view>(MAKING);
    }
}
