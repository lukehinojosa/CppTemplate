#include "ToolLook.h"

#include <initializer_list>

#include <imgui.h>
#include <rlImGui.h>

#include <core/Assert.h>

#include "files/Roboto.h"

namespace engine
{
    namespace
    {
        constexpr float LETTER_SIZE = 15.0f;

        ImVec4 fade(const ImVec4& color, float opacity)
        {
            return { color.x, color.y, color.z, opacity };
        }

        void setColors(ImGuiStyle& style)
        {
            const ImVec4 accent = { 0.36f, 0.49f, 1.0f, 1.0f };
            const ImVec4 white = { 1.0f, 1.0f, 1.0f, 1.0f };
            const ImVec4 panel = { 0.067f, 0.075f, 0.11f, 1.0f };
            ImVec4* pColors = style.Colors;
            pColors[ImGuiCol_Text] = { 0.92f, 0.93f, 0.97f, 1.0f };
            pColors[ImGuiCol_TextDisabled] = { 0.55f, 0.57f, 0.66f, 1.0f };
            pColors[ImGuiCol_WindowBg] = fade(panel, 0.94f);
            pColors[ImGuiCol_PopupBg] = fade(panel, 0.98f);
            pColors[ImGuiCol_Border] = fade(white, 0.10f);
            pColors[ImGuiCol_Separator] = fade(white, 0.10f);
            pColors[ImGuiCol_TitleBg] = panel;
            pColors[ImGuiCol_TitleBgActive] = { 0.11f, 0.125f, 0.19f, 1.0f };
            pColors[ImGuiCol_TitleBgCollapsed] = fade(panel, 0.8f);
            pColors[ImGuiCol_ScrollbarBg] = fade(white, 0.0f);
            // Things to press are lighter than the window, and the accent shows what's in use
            for (const ImGuiCol rest : { ImGuiCol_Button, ImGuiCol_FrameBg, ImGuiCol_Header, ImGuiCol_Tab })
            {
                pColors[rest] = fade(white, 0.07f);
            }
            for (const ImGuiCol hovered : { ImGuiCol_ButtonHovered, ImGuiCol_FrameBgHovered, ImGuiCol_HeaderHovered, ImGuiCol_TabHovered })
            {
                pColors[hovered] = fade(accent, 0.45f);
            }
            for (const ImGuiCol active : { ImGuiCol_ButtonActive, ImGuiCol_FrameBgActive, ImGuiCol_HeaderActive, ImGuiCol_TabSelected })
            {
                pColors[active] = fade(accent, 0.75f);
            }
            pColors[ImGuiCol_CheckMark] = accent;
            pColors[ImGuiCol_SliderGrab] = accent;
            pColors[ImGuiCol_SliderGrabActive] = white;
            pColors[ImGuiCol_PlotLines] = accent;
            pColors[ImGuiCol_PlotHistogram] = accent;
            CORE_ASSERT(pColors[ImGuiCol_Text].w > 0.0f);
            CORE_ASSERT(pColors[ImGuiCol_WindowBg].w > 0.0f);
        }
    }

    void styleTools()
    {
        if (!CORE_ASSERT(ImGui::GetCurrentContext() != nullptr))
        {
            return;
        }
        ImGuiIO& io = ImGui::GetIO();
        ImFontConfig config;
        config.FontDataOwnedByAtlas = false;
        io.FontDefault = io.Fonts->AddFontFromMemoryTTF(const_cast<unsigned char*>(files::ROBOTO), (int)sizeof(files::ROBOTO), LETTER_SIZE, &config);
        rlImGuiAddIcons();
        CORE_ASSERT(io.FontDefault != nullptr);

        ImGuiStyle& style = ImGui::GetStyle();
        style.WindowRounding = 10.0f;
        style.PopupRounding = 8.0f;
        style.FrameRounding = 6.0f;
        style.GrabRounding = 5.0f;
        style.TabRounding = 6.0f;
        style.ScrollbarRounding = 6.0f;
        style.WindowPadding = { 12.0f, 10.0f };
        style.ItemSpacing = { 8.0f, 5.0f };
        style.WindowTitleAlign = { 0.5f, 0.5f };
        setColors(style);
    }
}
