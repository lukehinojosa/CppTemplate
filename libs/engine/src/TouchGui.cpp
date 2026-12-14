#include "engine/TouchGui.h"

#include <cmath>

#include <imgui.h>
#include <imgui_internal.h>

#include "engine/Touch.h"

namespace engine
{
    namespace
    {
        constexpr float HINT_HOLD = 0.4f; // seconds
    }

    bool wantsHint()
    {
        return ImGui::IsItemHovered() && (!touch().pointer().visible || ImGui::GetIO().MouseDownDuration[0] > HINT_HOLD);
    }

    TouchStyle::TouchStyle()
    {
        if (!touch().isPrimary())
        {
            return;
        }
        ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, { 6.0f, 8.0f });
        ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, { 8.0f, 7.0f });
        ImGui::PushStyleVar(ImGuiStyleVar_ScrollbarSize, 8.0f);
        mPushed = 3;
    }

    TouchStyle::~TouchStyle()
    {
        ImGui::PopStyleVar(mPushed);
    }

    void scrollByTouch(bool overItems)
    {
        static ImGuiID scrolling = 0;
        ImGuiWindow* pWindow = ImGui::GetCurrentWindow();
        if (!touch().pointer().down)
        {
            if (scrolling == pWindow->ID)
            {
                scrolling = 0;
            }
            return;
        }
        if (scrolling == 0 && pWindow->ScrollMax.y > 0.0f && ImGui::IsMouseDragging(ImGuiMouseButton_Left) &&
            ImGui::IsWindowHovered(ImGuiHoveredFlags_ChildWindows | ImGuiHoveredFlags_AllowWhenBlockedByActiveItem))
        {
            // Holding a panel's background counts as ImGui moving the window, which isn't an item
            const ImGuiContext& context = *ImGui::GetCurrentContext();
            const bool onItem = context.ActiveId != 0 && (context.ActiveIdWindow == nullptr || context.ActiveId != context.ActiveIdWindow->MoveId);
            const ImVec2 dragged = ImGui::GetMouseDragDelta(ImGuiMouseButton_Left);
            if (!onItem || (overItems && std::abs(dragged.y) > std::abs(dragged.x)))
            {
                scrolling = pWindow->ID;
                if (onItem)
                {
                    ImGui::ClearActiveID();
                }
            }
        }
        if (scrolling == pWindow->ID)
        {
            ImGui::SetScrollY(ImGui::GetScrollY() - touch().drag().y);
        }
    }
}
