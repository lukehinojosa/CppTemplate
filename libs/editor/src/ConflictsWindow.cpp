#include "ConflictsWindow.h"

#include <algorithm>
#include <utility>

#include <IconsFontAwesome6.h>
#include <imgui.h>

#include <core/Assert.h>

#include "Look.h"
#include "editor/Editor.h"

namespace editor
{
    ConflictsWindow::ConflictsWindow() : Window("Conflicts", "Conflicts", "What two people changed at once in a scene, to choose which stays.") {}

    void ConflictsWindow::look()
    {
        OpenScene& scene = getEditor().getUnsettled();
        const int version = scene.getWorld().getVersion();
        const core::Data now = scene.getWorld().save();
        if (mpNames == nullptr || mVersion != version || mPath != scene.getPath())
        {
            mpNames = std::make_unique<objects::SceneNames>(Settling::findNames(now, scene.getWorld().getGlobal()));
            mVersion = version;
            mPath = scene.getPath();
        }
        mStandings = scene.getSettling().findStandings(now);
        CORE_ASSERT(mpNames != nullptr);
        CORE_ASSERT(mStandings.size() == scene.getSettling().getConflicts().list.size());
    }

    void ConflictsWindow::settle(const std::string& which, const std::string& side)
    {
        CORE_ASSERT(!which.empty());
        CORE_ASSERT(!side.empty());
        mCommand = "scene settle";
        mGiven = core::Data::makeGroup();
        mGiven.set("which", which);
        mGiven.set("side", side);
    }

    void ConflictsWindow::act()
    {
        const std::string command = std::exchange(mCommand, {});
        CORE_ASSERT(mCommand.empty());
        if (!command.empty())
        {
            getEditor().use(command, std::exchange(mGiven, core::Data::makeGroup()));
        }
    }

    void ConflictsWindow::onDraw()
    {
        OpenScene& scene = getEditor().getUnsettled();
        if (!scene.isOpen() || scene.getSettling().isEmpty())
        {
            ImGui::TextDisabled("There's nothing to settle");
            ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled));
            ImGui::TextWrapped("When Git merges a scene that two people have both changed, anything they changed in two ways is listed here.");
            ImGui::PopStyleColor();
            return;
        }
        look();
        const std::size_t count = mStandings.size();
        ImGui::BeginDisabled(getEditor().getPlayer().isPlaying());
        drawTop();
        ImGui::BeginChild("##conflicts");
        for (std::size_t i = 0; i < count; i++)
        {
            ImGui::PushID((int)i);
            drawConflict(i);
            ImGui::PopID();
        }
        ImGui::EndChild();
        ImGui::EndDisabled();
        CORE_ASSERT(count > 0);
        CORE_ASSERT(mStandings.size() == count);
        act();
    }

    void ConflictsWindow::drawTop()
    {
        const objects::Conflicts& conflicts = getEditor().getUnsettled().getSettling().getConflicts();
        const std::size_t left = (std::size_t)std::count_if(mStandings.begin(), mStandings.end(), [](const Settling::Standing& standing) { return !standing.isSettled; });
        CORE_ASSERT(left <= mStandings.size());
        if (left == 0)
        {
            ImGui::TextWrapped("All settled. Save the scene, and then tell Git with: git add");
            if (ImGui::Button("Save"))
            {
                mCommand = "scene save";
                mGiven = core::Data::makeGroup();
            }
            ImGui::Separator();
            return;
        }
        ImGui::TextWrapped("%d of %d left to settle. Until then the scene is as it was in %s.", (int)left, (int)mStandings.size(), conflicts.here.c_str());
        const std::string here = "Take all from " + conflicts.here + "##here";
        const std::string there = "Take all from " + conflicts.there + "##there";
        if (ImGui::Button(here.c_str()))
        {
            settle("all", "here");
        }
        const float width = ImGui::CalcTextSize(there.c_str(), nullptr, true).x + ImGui::GetStyle().FramePadding.x * 2.0f;
        if (ImGui::GetItemRectMax().x + ImGui::GetStyle().ItemSpacing.x + width < ImGui::GetWindowPos().x + ImGui::GetContentRegionMax().x)
        {
            ImGui::SameLine();
        }
        if (ImGui::Button(there.c_str()))
        {
            settle("all", "there");
        }
        ImGui::Separator();
        CORE_ASSERT(!conflicts.list.empty());
    }

    void ConflictsWindow::drawConflict(std::size_t which)
    {
        Editor& editor = getEditor();
        const objects::Conflicts& conflicts = editor.getUnsettled().getSettling().getConflicts();
        if (!CORE_ASSERT(which < mStandings.size() && which < conflicts.list.size()))
        {
            return;
        }
        const objects::Conflict& conflict = conflicts.list[which];
        const Settling::Standing& standing = mStandings[which];
        ImGui::AlignTextToFramePadding();
        ImGui::TextColored(standing.isSettled ? PLAYING_COLOR : WARNING_COLOR, "%s", standing.isSettled ? ICON_FA_CHECK : ICON_FA_TRIANGLE_EXCLAMATION);
        ImGui::SameLine();
        if (ImGui::Selectable((conflict.name + "##name").c_str()))
        {
            const objects::Id id = objects::readId(conflict.getShown());
            if (editor.getUnsettled().getEdits().find(id) != nullptr) // It can be deleted on this side
            {
                editor.getUnsettled().getEdits().choose({ id });
                editor.use("view frame");
            }
        }
        ImGui::SetItemTooltip("Shows it in the Scene window");
        ImGui::Indent();
        if (!conflict.what.empty())
        {
            ImGui::TextDisabled("%s", conflict.what.c_str());
        }
        drawChoice(which, objects::Side::HERE);
        drawChoice(which, objects::Side::THERE);
        if (!standing.side.has_value() && ImGui::RadioButton("As it is now", standing.isSettled))
        {
            settle(std::to_string(which + 1), "now");
        }
        ImGui::Unindent();
        ImGui::Spacing();
        CORE_ASSERT(!conflict.object.empty());
    }

    void ConflictsWindow::drawChoice(std::size_t which, objects::Side side)
    {
        const objects::Conflicts& conflicts = getEditor().getUnsettled().getSettling().getConflicts();
        const bool isHere = side == objects::Side::HERE;
        if (which >= conflicts.list.size())
        {
            return;
        }
        const std::string value = objects::describeSide(conflicts.list[which], side, *mpNames);
        const std::string label = value + "##" + (isHere ? "here" : "there");
        CORE_ASSERT(!value.empty());
        if (ImGui::RadioButton(label.c_str(), mStandings[which].isSettled && mStandings[which].side == side))
        {
            settle(std::to_string(which + 1), isHere ? "here" : "there");
        }
        ImGui::SameLine();
        ImGui::TextDisabled("%s", (isHere ? conflicts.here : conflicts.there).c_str());
        CORE_ASSERT(mpNames != nullptr);
    }
}
