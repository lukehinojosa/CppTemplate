#include "Look.h"

#include <initializer_list>

#include <core/Assert.h>

namespace editor
{
    namespace
    {
        ImVec4 makeGray(float brightness)
        {
            CORE_ASSERT(brightness >= 0.0f && brightness <= 1.0f);
            return { brightness, brightness, brightness * 1.03f, 1.0f };
        }

        void setColors(ImGuiStyle& style)
        {
            ImVec4* pColors = style.Colors;
            const ImVec4 accent = { 0.17f, 0.36f, 0.62f, 1.0f };
            pColors[ImGuiCol_Text] = makeGray(0.84f);
            pColors[ImGuiCol_TextDisabled] = makeGray(0.50f);
            for (const ImGuiCol panel : { ImGuiCol_WindowBg, ImGuiCol_TabSelected, ImGuiCol_TabDimmedSelected })
            {
                pColors[panel] = makeGray(0.165f);
            }
            for (const ImGuiCol behind : { ImGuiCol_MenuBarBg, ImGuiCol_TitleBg, ImGuiCol_TitleBgActive, ImGuiCol_TitleBgCollapsed, ImGuiCol_Tab, ImGuiCol_TabDimmed,
                                           ImGuiCol_DockingEmptyBg })
            {
                pColors[behind] = makeGray(0.115f);
            }
            pColors[ImGuiCol_ChildBg] = { 0.0f, 0.0f, 0.0f, 0.0f };
            pColors[ImGuiCol_PopupBg] = makeGray(0.13f);
            pColors[ImGuiCol_Border] = makeGray(0.08f);
            pColors[ImGuiCol_Separator] = makeGray(0.08f);
            pColors[ImGuiCol_FrameBg] = makeGray(0.105f);
            pColors[ImGuiCol_FrameBgHovered] = makeGray(0.14f);
            pColors[ImGuiCol_FrameBgActive] = makeGray(0.14f);
            pColors[ImGuiCol_Button] = makeGray(0.25f);
            pColors[ImGuiCol_ButtonHovered] = makeGray(0.33f);
            pColors[ImGuiCol_ButtonActive] = accent;
            pColors[ImGuiCol_Header] = accent;
            pColors[ImGuiCol_HeaderHovered] = makeGray(0.28f);
            pColors[ImGuiCol_HeaderActive] = accent;
            pColors[ImGuiCol_TabHovered] = makeGray(0.22f);
            pColors[ImGuiCol_TabSelectedOverline] = PLAYING_COLOR;
            pColors[ImGuiCol_TabDimmedSelectedOverline] = makeGray(0.165f);
            pColors[ImGuiCol_SeparatorHovered] = accent;
            pColors[ImGuiCol_SeparatorActive] = PLAYING_COLOR;
            pColors[ImGuiCol_ResizeGrip] = { 0.0f, 0.0f, 0.0f, 0.0f };
            pColors[ImGuiCol_DockingPreview] = { PLAYING_COLOR.x, PLAYING_COLOR.y, PLAYING_COLOR.z, 0.45f };
            pColors[ImGuiCol_CheckMark] = PLAYING_COLOR;
            pColors[ImGuiCol_ModalWindowDimBg] = { 0.0f, 0.0f, 0.0f, 0.45f };
            CORE_ASSERT(pColors[ImGuiCol_Text].w > 0.0f);
        }
    }

    void styleEditor()
    {
        if (!CORE_ASSERT(ImGui::GetCurrentContext() != nullptr))
        {
            return;
        }
        ImGuiStyle& style = ImGui::GetStyle();
        style.WindowRounding = 4.0f;
        style.ChildRounding = 0.0f;
        style.PopupRounding = 4.0f;
        style.FrameRounding = 3.0f;
        style.GrabRounding = 3.0f;
        style.TabRounding = 3.0f;
        style.ScrollbarRounding = 4.0f;
        style.ScrollbarSize = 11.0f;
        style.WindowPadding = { 6.0f, 6.0f };
        style.FramePadding = { 6.0f, 3.0f };
        style.ItemSpacing = { 6.0f, 4.0f };
        style.WindowBorderSize = 1.0f;
        style.TabBarOverlineSize = 2.0f;
        style.DockingSeparatorSize = 2.0f;
        style.WindowTitleAlign = { 0.0f, 0.5f };
        style.WindowMenuButtonPosition = ImGuiDir_None;
        setColors(style);
    }
}
