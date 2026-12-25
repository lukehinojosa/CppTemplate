#include "RewindStrip.h"

#include <algorithm>

#include <IconsFontAwesome6.h>
#include <imgui.h>

#include <core/Assert.h>
#include <engine/Tools.h>
#include <objects/Rewinder.h>

namespace editor
{
    namespace
    {
        constexpr float EDGE = 8.0f;
        constexpr float LEAST_WIDTH = 220.0f;

        bool drawButton(const char* pIcon, const char* pTip, bool isEnabled)
        {
            CORE_ASSERT(pIcon != nullptr);
            CORE_ASSERT(pTip != nullptr);
            ImGui::BeginDisabled(!isEnabled);
            const bool isClicked = ImGui::Button(pIcon);
            ImGui::EndDisabled();
            if (ImGui::IsItemHovered(ImGuiHoveredFlags_ForTooltip | ImGuiHoveredFlags_AllowWhenDisabled))
            {
                ImGui::SetTooltip("%s", pTip);
            }
            ImGui::SameLine();
            return isClicked;
        }
    }

    std::optional<std::size_t> drawRewindStrip(const objects::Rewinder& rewinder, const ImVec2& corner, const ImVec2& end)
    {
        const std::size_t count = rewinder.getCount();
        const std::size_t shown = rewinder.getShown();
        const float height = ImGui::GetFrameHeight() + EDGE * 2.0f;
        if (count < 2 || end.x - corner.x < LEAST_WIDTH || end.y - corner.y < height * 2.0f)
        {
            return std::nullopt;
        }
        CORE_ASSERT(shown < count);
        const ImVec2 start = { corner.x, end.y - height };
        ImGui::GetWindowDrawList()->AddRectFilled(start, end, IM_COL32(20, 20, 22, 200));
        ImGui::SetCursorScreenPos({ start.x + EDGE, start.y + EDGE });
        std::optional<std::size_t> wanted;
        if (drawButton(ICON_FA_BACKWARD_STEP "###back", "One moment back (Ctrl+Alt+O)", shown > 0))
        {
            wanted = shown - 1;
        }
        const std::string text = engine::format("%.2f s ago", rewinder.getSecondsBack(shown));
        const ImGuiStyle& style = ImGui::GetStyle();
        const float button = ImGui::CalcTextSize(ICON_FA_FORWARD_STEP).x + style.FramePadding.x * 2.0f + style.ItemSpacing.x;
        const float after = button * 2.0f + ImGui::CalcTextSize("00.00 s ago").x + EDGE + style.ItemSpacing.x;
        ImGui::SetNextItemWidth(std::max(40.0f, end.x - after - ImGui::GetCursorScreenPos().x));
        float back = (float)-rewinder.getSecondsBack(shown); // So that the newest is on the right
        if (ImGui::SliderFloat("##moments", &back, (float)-rewinder.getSecondsBack(0), 0.0f, "", ImGuiSliderFlags_NoInput | ImGuiSliderFlags_AlwaysClamp))
        {
            wanted = rewinder.find((double)-back);
        }
        ImGui::SetItemTooltip("What the game did a moment ago. It plays on from what's shown.");
        ImGui::SameLine();
        if (drawButton(ICON_FA_FORWARD_STEP "###forward", "One moment forward", shown + 1 < count))
        {
            wanted = shown + 1;
        }
        if (drawButton(ICON_FA_FORWARD_FAST "###newest", "Back to where the game had come", shown + 1 < count))
        {
            wanted = count - 1;
        }
        ImGui::AlignTextToFramePadding();
        ImGui::TextUnformatted(text.c_str());
        CORE_ASSERT(!wanted.has_value() || *wanted < count);
        return wanted != shown ? wanted : std::nullopt;
    }
}
