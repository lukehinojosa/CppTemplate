#include "EmptyWindow.h"

#include <utility>

#include <imgui.h>

#include <core/Assert.h>

namespace editor
{
    EmptyWindow::EmptyWindow(std::string title, std::string place, std::string text) : Window(std::move(title), std::move(place)), mText(std::move(text))
    {
        CORE_ASSERT(!mText.empty());
    }

    void EmptyWindow::onDraw()
    {
        ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled));
        ImGui::TextWrapped("%s", mText.c_str());
        ImGui::PopStyleColor();
    }
}
