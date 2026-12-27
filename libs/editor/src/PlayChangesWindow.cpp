#include "PlayChangesWindow.h"

#include <algorithm>
#include <utility>

#include <IconsFontAwesome6.h>
#include <imgui.h>

#include <core/Assert.h>

#include "Look.h"

namespace editor
{
    namespace
    {
        void explain(const char* pText)
        {
            CORE_ASSERT(pText != nullptr);
            ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled));
            ImGui::TextWrapped("%s", pText);
            ImGui::PopStyleColor();
        }

        bool canKeep(const Editor::ShownChange& shown)
        {
            return !shown.isKept && shown.problem.empty();
        }
    }

    PlayChangesWindow::PlayChangesWindow() : Window("Play Changes", "Play Changes", "What was changed while the game played, to keep or forget.")
    {
        mBeside = "Inspector";
    }

    void PlayChangesWindow::ask(const std::string& command, const std::string& which)
    {
        CORE_ASSERT(!command.empty());
        CORE_ASSERT(!which.empty());
        mCommand = command;
        mGiven = core::Data::makeGroup();
        mGiven.set("which", which);
    }

    void PlayChangesWindow::onDraw()
    {
        const std::vector<Editor::ShownChange> all = getEditor().listPlayChanges(); // A copy, as choosing something can change it
        if (all.empty())
        {
            ImGui::TextDisabled("Nothing was changed while playing");
            explain("What you change in the Inspector, the Hierarchy or the Scene window while the game plays is gone once it stops. It's listed here, to keep what turned out well.");
            return;
        }
        drawTop(all);
        ImGui::BeginChild("##changes");
        std::size_t next = 0;
        for (std::size_t i = 0; i < all.size() && next < all.size(); i++)
        {
            next = drawObject(all, next);
        }
        ImGui::EndChild();
        CORE_ASSERT(next == all.size());
        const objects::Id wanted = std::exchange(mWanted, {});
        if (!wanted.isNone() && getEditor().getEditsWith(wanted).find(wanted) != nullptr) // It can be only in the game
        {
            getEditor().choose({ wanted });
            getEditor().use("view frame");
        }
        const std::string command = std::exchange(mCommand, {});
        if (!command.empty())
        {
            getEditor().use(command, std::exchange(mGiven, core::Data::makeGroup()));
        }
        CORE_ASSERT(mCommand.empty());
    }

    void PlayChangesWindow::drawTop(const std::vector<Editor::ShownChange>& all)
    {
        const bool isPlaying = getEditor().getPlayer().isPlaying();
        const std::ptrdiff_t left = std::count_if(all.begin(), all.end(), canKeep);
        CORE_ASSERT(!all.empty());
        if (isPlaying)
        {
            ImGui::TextWrapped("What you've changed while the game plays. Once it stops, choose what to keep.");
        }
        ImGui::BeginDisabled(isPlaying);
        ImGui::BeginDisabled(left == 0);
        if (ImGui::Button("Keep All"))
        {
            ask("play keep", "all");
        }
        ImGui::EndDisabled();
        ImGui::SameLine();
        if (ImGui::Button("Forget All"))
        {
            ask("play forget", "all");
        }
        ImGui::EndDisabled();
        ImGui::Separator();
        CORE_ASSERT((std::size_t)left <= all.size());
    }

    std::size_t PlayChangesWindow::drawObject(const std::vector<Editor::ShownChange>& all, std::size_t from)
    {
        const std::string& path = all[from].path;
        const objects::Id object = all[from].change.object; // As several can have the same name
        std::size_t to = from;
        std::string which;
        std::size_t left = 0;
        for (std::size_t i = from; i < all.size() && all[i].change.object == object; i++)
        {
            to = i + 1;
            which += canKeep(all[i]) ? (which.empty() ? "" : ",") + std::to_string(i + 1) : std::string();
            left += canKeep(all[i]) ? 1 : 0;
        }
        CORE_ASSERT(to > from);
        ImGui::PushID((int)from);
        ImGui::AlignTextToFramePadding();
        const float keep = ImGui::CalcTextSize("Keep").x + ImGui::GetStyle().FramePadding.x * 2.0f;
        const float width = ImGui::GetContentRegionAvail().x - keep - ImGui::GetStyle().ItemSpacing.x;
        if (ImGui::Selectable((path + "##name").c_str(), false, ImGuiSelectableFlags_None, { std::max(width, 1.0f), 0.0f }))
        {
            mWanted = all[from].change.object;
        }
        ImGui::SetItemTooltip("Shows it in the Scene window");
        if (left > 1)
        {
            drawKeep(which, false, {});
        }
        ImGui::Indent();
        for (std::size_t i = from; i < to; i++)
        {
            ImGui::PushID((int)i);
            drawChange(all[i], i);
            ImGui::PopID();
        }
        ImGui::Unindent();
        ImGui::Spacing();
        ImGui::PopID();
        CORE_ASSERT(left <= to - from);
        return to;
    }

    void PlayChangesWindow::drawChange(const Editor::ShownChange& shown, std::size_t which)
    {
        CORE_ASSERT(!shown.what.empty());
        const std::string value = shown.from.empty() ? shown.to : shown.from + " to " + shown.to;
        ImGui::AlignTextToFramePadding();
        ImGui::PushTextWrapPos(ImGui::GetContentRegionMax().x - ImGui::CalcTextSize("Keep").x - ImGui::GetStyle().FramePadding.x * 2.0f - ImGui::GetStyle().ItemSpacing.x);
        ImGui::TextUnformatted(value.empty() ? shown.what.c_str() : (shown.what + ": " + value).c_str());
        ImGui::PopTextWrapPos();
        drawKeep(std::to_string(which + 1), shown.isKept, shown.problem);
        if (!shown.problem.empty())
        {
            explain(("Can't be kept: " + shown.problem).c_str());
        }
        CORE_ASSERT(!shown.isKept || shown.problem.empty());
    }

    void PlayChangesWindow::drawKeep(const std::string& which, bool isKept, const std::string& problem)
    {
        const float width = ImGui::CalcTextSize("Keep").x + ImGui::GetStyle().FramePadding.x * 2.0f;
        CORE_ASSERT(!which.empty());
        ImGui::SameLine();
        ImGui::SetCursorPosX(ImGui::GetContentRegionMax().x - width);
        if (isKept)
        {
            ImGui::TextColored(PLAYING_COLOR, "%s", ICON_FA_CHECK);
            ImGui::SetItemTooltip("It's in the scene. Ctrl+Z takes it out again.");
            return;
        }
        ImGui::BeginDisabled(getEditor().getPlayer().isPlaying() || !problem.empty());
        if (ImGui::Button("Keep"))
        {
            ask("play keep", which);
        }
        ImGui::EndDisabled();
        CORE_ASSERT(width > 0.0f);
    }
}
