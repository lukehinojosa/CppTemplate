#include "StageWindow.h"

#include <algorithm>
#include <filesystem>

#include <IconsFontAwesome6.h>
#include <imgui.h>

#include <core/Assert.h>
#include <engine/Tools.h>
#include <objects/Character.h>
#include <objects/MoveNames.h>
#include <objects/Walker.h>

#include "Look.h"
#include "editor/Editor.h"
#include "editor/FileGuess.h"
#include "editor/Things.h"

namespace editor
{
    using engine::FeelChoices;

    namespace
    {
        // So that a path with spaces can be typed as well
        std::string quote(const std::string& text)
        {
            CORE_ASSERT(!text.empty());
            return text.find(' ') != std::string::npos ? "\"" + text + "\"" : text;
        }

        core::Data give(const char* pName, const std::string& value)
        {
            core::Data given = core::Data::makeGroup();
            CORE_ASSERT(pName != nullptr);
            given.set(pName, value);
            return given;
        }

        // A dark box with words in it, wherever the middle or the corner of it is to be
        void writeOver(const char* pText, ImVec2 at, ImVec2 share, ImU32 back)
        {
            constexpr ImVec2 EDGE = { 10.0f, 5.0f };
            const ImVec2 text = ImGui::CalcTextSize(pText);
            const ImVec2 size = { text.x + EDGE.x * 2.0f, text.y + EDGE.y * 2.0f };
            const ImVec2 from = { at.x - size.x * share.x, at.y - size.y * share.y };
            CORE_ASSERT(size.x > 0.0f && size.y > 0.0f);
            ImGui::GetWindowDrawList()->AddRectFilled(from, { from.x + size.x, from.y + size.y }, back, 5.0f);
            ImGui::GetWindowDrawList()->AddText({ from.x + EDGE.x, from.y + EDGE.y }, IM_COL32_WHITE, pText);
        }
    }

    StageWindow::StageWindow() : Window("Stage", "Stage")
    {
        mBeside = "Inspector";
    }

    void StageWindow::onDraw()
    {
        Stage& stage = getEditor().getStage();
        CORE_ASSERT(ImGui::GetCurrentContext() != nullptr);
        if (!stage.isOpen())
        {
            drawStart();
            return;
        }
        if (stage.getFile().empty())
        {
            ImGui::TextWrapped("This is the stage by itself. Whatever is tried out on it takes the place of what's grey.");
        }
        else
        {
            drawName(stage.getFile());
            drawMoves(stage);
            if (stage.findPlayed() != nullptr)
            {
                drawFeel(stage);
            }
        }
        drawBottom(stage);
        CORE_ASSERT(ImGui::GetWindowWidth() > 0.0f);
    }

    void StageWindow::drawStart()
    {
        CORE_ASSERT(!getEditor().getStage().isOpen());
        ImGui::TextWrapped("A stage is somewhere to try things out before they're in any scene. Choose Try It for a drawing or a model in the Project window, or have a look at one of the stages.");
        ImGui::Spacing();
        const std::vector<StageView>& views = getEditor().getStage().getViews();
        CORE_ASSERT(!views.empty());
        for (const StageView& view : views)
        {
            if (ImGui::Button(view.label.c_str(), { ImGui::GetContentRegionAvail().x, 0.0f }))
            {
                getEditor().use("stage open", give("view", view.name));
            }
            ImGui::SetItemTooltip("%s", view.help.c_str());
        }
    }

    void StageWindow::drawName(const std::string& path)
    {
        const std::string label = describeChoices(getEditor().getImporter().getChoices(path));
        CORE_ASSERT(!path.empty());
        ImGui::TextUnformatted(startLarge(std::filesystem::path(path).stem().string()).c_str());
        ImGui::TextDisabled("%s", label.empty() ? path.c_str() : label.c_str());
        ImGui::SetItemTooltip("%s", path.c_str());
        if (getEditor().getStage().isShownSmaller())
        {
            ImGui::TextWrapped("Too large for a hand, so it's shown smaller here.");
            if (ImGui::Button("Change Its Size"))
            {
                getEditor().reviewImports({ path });
            }
        }
    }

    void StageWindow::drawMoves(const Stage& stage)
    {
        const std::vector<Stage::Move> moves = stage.listMoves();
        const std::ptrdiff_t own = std::count_if(moves.begin(), moves.end(), [](const Stage::Move& move) { return move.isOwn; });
        CORE_ASSERT(own <= (std::ptrdiff_t)moves.size());
        if (moves.empty())
        {
            return;
        }
        ImGui::SeparatorText("Moves");
        if (own < (std::ptrdiff_t)moves.size())
        {
            ImGui::TextDisabled("%d of %d are yours", (int)own, (int)moves.size());
            ImGui::SetItemTooltip("They're found by their names, such as walk, jump or fall. Another stands in for each that isn't there yet.");
        }
        const bool isAnyUsual = std::any_of(moves.begin(), moves.end(), [](const Stage::Move& move) { return move.isOwn && objects::isUsualMove(move.plays); });
        if (stage.findPlayed() != nullptr && own > 0 && !isAnyUsual)
        {
            ImGui::TextWrapped("Call yours idle, walk or jump, and they're used by themselves.");
            if (ImGui::Button("Name Its Moves"))
            {
                getEditor().reviewImports({ stage.getFile() });
            }
        }
        if (!ImGui::BeginTable("##moves", 2, ImGuiTableFlags_SizingStretchProp))
        {
            return;
        }
        for (const Stage::Move& move : moves)
        {
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            ImGui::PushID(move.name.c_str());
            if (ImGui::Selectable(startLarge(move.name).c_str(), move.isOnNow, ImGuiSelectableFlags_SpanAllColumns | ImGuiSelectableFlags_AllowOverlap))
            {
                getEditor().use("stage move", give("name", move.name));
            }
            ImGui::PopID();
            ImGui::TableNextColumn();
            const std::string how = move.how + (move.isOnNow ? ", playing now" : "");
            ImGui::TextColored(move.isOnNow ? PLAYING_COLOR : move.isOwn ? HAPPENED_COLOR : ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled), "%s", how.c_str());
            if (!move.isOwn)
            {
                ImGui::PushID(move.name.c_str());
                ImGui::SameLine();
                if (ImGui::SmallButton("Ask for One"))
                {
                    getEditor().startAsking(stage.getFile(), Part::MOVES, move.name);
                }
                ImGui::SetItemTooltip("Lets whoever draws or models it know");
                ImGui::PopID();
            }
        }
        ImGui::EndTable();
    }

    void StageWindow::drawSlider(Stage& stage, const char* pLabel, std::optional<float> FeelChoices::* pValue, float least, float most, const char* pFormat)
    {
        CORE_ASSERT(least < most);
        FeelChoices feel;
        feel.*pValue = (stage.getFeel().*pValue).value_or(least);
        ImGui::SetNextItemWidth(std::max(60.0f, ImGui::GetContentRegionAvail().x - 60.0f));
        const bool isChanged = ImGui::SliderFloat(pLabel, &*(feel.*pValue), least, most, pFormat, ImGuiSliderFlags_AlwaysClamp);
        const bool isLetGo = ImGui::IsItemDeactivatedAfterEdit();
        if (isChanged || isLetGo)
        {
            const core::Result<bool> set = stage.setFeel(feel, !isLetGo);
            if (!set.isOk())
            {
                engine::logWarning("EDITOR: %s", set.getError().c_str());
            }
        }
    }

    void StageWindow::drawFeel(Stage& stage)
    {
        const FeelChoices feel = stage.getFeel();
        const objects::Character* pCharacter = stage.findPlayed()->getObject().get<objects::Character>();
        CORE_ASSERT(pCharacter != nullptr);
        ImGui::SeparatorText("How It Feels");
        drawSlider(stage, "Walks", &FeelChoices::walkSpeed, 0.5f, 12.0f, "%.1f m a second");
        if (pCharacter->seenFrom != objects::SeenFrom::ABOVE)
        {
            const std::string falls = startLarge(std::string(findFallWord(feel.gravity.value_or(pCharacter->gravity)).name));
            drawSlider(stage, "Jumps", &FeelChoices::jumpHeight, 0.0f, 6.0f, "%.1f m high");
            drawSlider(stage, "Falls", &FeelChoices::gravity, 6.0f, 45.0f, falls.c_str());
            const engine::Vector2 jumped = stage.findPlayed()->getLastJump();
            if (jumped.y > 0.0f)
            {
                ImGui::TextDisabled("The last jump went %.1f m up and %.1f m across", (double)jumped.y, (double)jumped.x);
            }
        }
        CORE_ASSERT(feel.walkSpeed.has_value());
        ImGui::TextDisabled("Kept with it, wherever it's put");
    }

    void StageWindow::drawBottom(const Stage& stage)
    {
        const bool hasScene = getEditor().getScene().isOpen();
        const std::string& path = stage.getFile();
        const std::string command = "engine stage open " + quote(stage.getView().name) + (path.empty() ? "" : " --with " + quote(path)); // Before a button closes it
        CORE_ASSERT(stage.isOpen());
        ImGui::Separator();
        if (getEditor().getLibrary().find(path) != nullptr)
        {
            if (ImGui::Button("Open Its Card", { ImGui::GetContentRegionAvail().x, 0.0f }))
            {
                getEditor().showCard(path);
            }
            ImGui::SetItemTooltip("All that it's made of, to add sounds, effects and the rest");
        }
        if (!path.empty())
        {
            ImGui::BeginDisabled(!hasScene);
            if (ImGui::Button(ICON_FA_CUBE "  Put It in the Scene", { ImGui::GetContentRegionAvail().x, 0.0f }))
            {
                getEditor().use("stage place");
            }
            ImGui::EndDisabled();
            if (ImGui::IsItemHovered(ImGuiHoveredFlags_AllowWhenDisabled))
            {
                ImGui::SetTooltip("%s", hasScene ? "Goes back to the scene, and puts it where the Scene window looks" : "There's no scene open");
            }
        }
        if (stage.isOpen() && ImGui::Button("Back to Editing", { ImGui::GetContentRegionAvail().x, 0.0f }))
        {
            getEditor().use("stage close");
        }
        ImGui::PushTextWrapPos(0.0f);
        ImGui::TextDisabled("%s", command.c_str());
        ImGui::PopTextWrapPos();
        if (ImGui::IsItemClicked())
        {
            ImGui::SetClipboardText(command.c_str());
        }
        ImGui::SetItemTooltip("The same from a terminal. Click to copy.");
    }

    void drawStageRow(Editor& editor)
    {
        const std::vector<StageView> views = editor.getStage().getViews();
        const std::string file = editor.getStage().getFile();
        const std::string shown = editor.getStage().getView().name;
        const float right = ImGui::GetWindowPos().x + ImGui::GetWindowWidth() - ImGui::GetStyle().WindowPadding.x;
        CORE_ASSERT(editor.getStage().isOpen());
        ImGui::SetCursorPosX(ImGui::GetCursorPosX() + ImGui::GetStyle().WindowPadding.x);
        for (const StageView& view : views)
        {
            const float wide = ImGui::CalcTextSize(view.label.c_str()).x + ImGui::GetStyle().FramePadding.x * 2.0f;
            if (&view != views.data())
            {
                ImGui::SameLine(0.0f, 5.0f);
                if (ImGui::GetCursorScreenPos().x + wide > right)
                {
                    ImGui::NewLine();
                    ImGui::SetCursorPosX(ImGui::GetCursorPosX() + ImGui::GetStyle().WindowPadding.x);
                }
            }
            ImGui::PushStyleColor(ImGuiCol_Button, view.name == shown ? ImVec4(0.20f, 0.42f, 0.74f, 1.0f) : ImGui::GetStyleColorVec4(ImGuiCol_FrameBg));
            const bool isPressed = ImGui::Button(view.label.c_str());
            ImGui::PopStyleColor();
            ImGui::SetItemTooltip("%s", view.help.c_str());
            if (isPressed)
            {
                core::Data given = give("view", view.name);
                given.set("with", file);
                editor.use("stage open", given);
            }
        }
        ImGui::SameLine(0.0f, 5.0f);
        if (ImGui::Button("+ Your own"))
        {
            editor.askName("A stage of your own", "stage new");
        }
        ImGui::SetItemTooltip("Makes a scene in assets/stages from this one, to change as you like");
        CORE_ASSERT(!views.empty());
    }

    void drawStageNotes(Editor& editor, const ImVec2& from, const ImVec2& to)
    {
        constexpr float EDGE = 10.0f;
        constexpr ImU32 DARK = IM_COL32(0, 0, 0, 160);
        const Stage& stage = editor.getStage();
        CORE_ASSERT(stage.isOpen());
        CORE_ASSERT(from.x <= to.x && from.y <= to.y);
        if (!stage.getNote().empty())
        {
            writeOver(stage.getNote().c_str(), { (from.x + to.x) * 0.5f, from.y + EDGE }, { 0.5f, 0.0f }, IM_COL32(34, 110, 62, 230));
        }
        const objects::World* pWorld = editor.getPlayer().getWorld();
        const objects::Walker* pWalker = pWorld != nullptr ? pWorld->findComponent<objects::Walker>() : nullptr;
        const bool isLooking = pWalker == nullptr;
        const bool isAbove = pWalker != nullptr && pWalker->getObject().get<objects::Character>() != nullptr && pWalker->getObject().get<objects::Character>()->seenFrom == objects::SeenFrom::ABOVE;
        const bool canTurn = pWalker != nullptr && (pWalker->view == objects::Walker::View::BEHIND || pWalker->view == objects::Walker::View::EYES);
        std::string hints = isLooking ? "Drag  Look round it     Wheel  Closer" : "W A S D  Walk     Shift  Run";
        hints += isLooking || isAbove ? "" : "     Space  Jump";
        hints += canTurn ? "     Click  Look around" : "";
        hints += "     Esc  Back to editing";
        writeOver(hints.c_str(), { from.x + EDGE, to.y - EDGE }, { 0.0f, 1.0f }, DARK);
    }
}
