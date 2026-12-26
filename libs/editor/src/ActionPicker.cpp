#include "ActionPicker.h"

#include <algorithm>
#include <utility>

#include <IconsFontAwesome6.h>
#include <imgui.h>
#include <misc/cpp/imgui_stdlib.h>

#include <core/Assert.h>
#include <objects/Actions.h>
#include <objects/InputEvents.h>

#include "Icons.h"
#include "Text.h"
#include "editor/Editor.h"

namespace editor
{
    namespace
    {
        constexpr const char* POPUP = "##actions";
        constexpr std::size_t MOST_ROWS = 14; // Seen at once
        constexpr float WIDTH = 330.0f;
    }

    void ActionPicker::open(Editor& editor, objects::Id only, bool canAnnounce)
    {
        mRows.clear();
        mText.clear();
        mTitle.clear();
        mCanAnnounce = canAnnounce;
        for (const Edits* pEdits : editor.listEdits())
        {
            CORE_ASSERT(pEdits->getWorld() != nullptr);
            for (objects::GameObject* pObject : pEdits->getWorld()->list())
            {
                if (only.isNone() || pObject->getId() == only)
                {
                    mTitle = only.isNone() ? std::string() : pObject->getName() + " can";
                    addActions(*pObject, only.isNone() ? editor.namePath(*pObject) : std::string(), canAnnounce);
                }
            }
        }
        for (const Editor::ShownEvent& event : canAnnounce ? editor.listEvents() : std::vector<Editor::ShownEvent>())
        {
            if (!objects::isInputEvent(event.name))
            {
                mRows.push_back({ .picked = { .event = event.name }, .pIcon = ICON_FA_BULLHORN, .name = event.name, .label = "Announce", .help = "Tells of that event, for anyone who hears it", .isUsual = true });
            }
        }
        find();
        mIsNew = true;
        CORE_ASSERT(only.isNone() || !mRows.empty());
    }

    void ActionPicker::addActions(objects::GameObject& object, const std::string& name, bool canAnnounce)
    {
        const char* pIcon = getObjectIcon(object);
        CORE_ASSERT(pIcon != nullptr);
        for (const objects::Action& action : objects::listActions(object))
        {
            if (action.name == objects::ANNOUNCE && canAnnounce)
            {
                continue;
            }
            const std::string help = action.help + (action.takes.has_value() ? std::string(action.help.empty() ? "" : ". ") + "What it's given goes in With, in the Inspector" : std::string());
            mRows.push_back({ .picked = { .object = object.getId(), .action = action.name }, .pIcon = pIcon, .name = name, .label = labelAction(action.name), .help = help, .isUsual = action.isUsual });
        }
    }

    void ActionPicker::find()
    {
        const std::vector<std::string> words = splitWords(mText);
        mFound.clear();
        for (const Row& row : mRows)
        {
            const std::string spoken = row.label + " " + row.picked.action;
            const int score = words.empty() ? 1 : rateMatch(row.name.empty() ? spoken : row.name, row.name.empty() ? "" : spoken, "", words);
            if (score > 0)
            {
                mFound.push_back(row);
                mFound.back().score = score;
            }
        }
        std::stable_sort(mFound.begin(), mFound.end(), [](const Row& one, const Row& other) { return one.isUsual != other.isUsual ? other.isUsual : one.score > other.score; });
        const std::string event = makeEventName(mText);
        const bool isTaken = std::any_of(mRows.begin(), mRows.end(), [&event](const Row& row) { return row.picked.event == event; });
        if (mCanAnnounce && !event.empty() && !isTaken)
        {
            mFound.push_back({ .picked = { .event = event }, .pIcon = ICON_FA_BULLHORN, .name = event, .label = "Announce, as a new event", .help = "Tells of a new event by that name, for anyone who hears it", .isUsual = true });
        }
        CORE_ASSERT(mFound.size() <= mRows.size() + 1);
    }

    std::optional<ActionPicker::Picked> ActionPicker::draw()
    {
        std::optional<Picked> picked;
        if (std::exchange(mIsNew, false))
        {
            ImGui::OpenPopup(POPUP);
        }
        ImGui::SetNextWindowSize({ WIDTH, 0.0f });
        mIsOpen = ImGui::BeginPopup(POPUP);
        if (!mIsOpen)
        {
            return picked;
        }
        if (ImGui::IsWindowAppearing())
        {
            ImGui::SetKeyboardFocusHere();
        }
        if (!mTitle.empty())
        {
            ImGui::TextDisabled("%s", mTitle.c_str());
        }
        ImGui::SetNextItemWidth(-1.0f);
        if (ImGui::InputTextWithHint("##text", ICON_FA_MAGNIFYING_GLASS "  Find what to do", &mText))
        {
            find();
        }
        const bool isEntered = ImGui::IsKeyPressed(ImGuiKey_Enter, false) || ImGui::IsKeyPressed(ImGuiKey_KeypadEnter, false);
        const float height = ImGui::GetTextLineHeightWithSpacing() * (float)std::clamp<std::size_t>(mFound.size(), 1, MOST_ROWS);
        if (ImGui::BeginChild("##rows", { 0.0f, height }))
        {
            ImGuiListClipper clipper;
            clipper.Begin((int)mFound.size());
            while (clipper.Step()) // Bounded: the clipper goes through the rows once
            {
                for (int i = clipper.DisplayStart; i < clipper.DisplayEnd; i++)
                {
                    ImGui::PushID(i);
                    drawRow(mFound[(std::size_t)i], i == 0, picked);
                    ImGui::PopID();
                }
            }
            if (mFound.empty())
            {
                ImGui::TextDisabled("There's nothing like that");
            }
        }
        ImGui::EndChild();
        picked = !picked.has_value() && isEntered && !mFound.empty() ? std::optional<Picked>(mFound.front().picked) : picked;
        if (picked.has_value())
        {
            ImGui::CloseCurrentPopup();
        }
        ImGui::EndPopup();
        CORE_ASSERT(!picked.has_value() || !picked->action.empty() || !picked->event.empty());
        return picked;
    }

    void ActionPicker::drawRow(const Row& row, bool isFirst, std::optional<Picked>& picked) const
    {
        CORE_ASSERT(row.pIcon != nullptr);
        const ImVec2 start = ImGui::GetCursorScreenPos();
        const float right = start.x + ImGui::GetContentRegionAvail().x;
        if (ImGui::Selectable("##row", isFirst && !mText.empty()))
        {
            picked = row.picked;
        }
        if (!row.help.empty())
        {
            ImGui::SetItemTooltip("%s", row.help.c_str());
        }
        ImDrawList& list = *ImGui::GetWindowDrawList();
        const ImU32 plain = ImGui::GetColorU32(row.isUsual && !row.name.empty() ? ImGuiCol_TextDisabled : ImGuiCol_Text);
        const ImU32 faint = ImGui::GetColorU32(ImGuiCol_TextDisabled);
        list.AddText({ start.x + 4.0f, start.y }, plain, row.pIcon);
        const std::string& first = row.name.empty() ? row.label : row.name;
        const float end = row.name.empty() ? right : right - ImGui::CalcTextSize(row.label.c_str()).x - 6.0f;
        list.PushClipRect({ start.x + 28.0f, start.y }, { std::max(start.x + 28.0f, end - 8.0f), start.y + ImGui::GetTextLineHeight() + 2.0f }, true);
        list.AddText({ start.x + 28.0f, start.y }, plain, first.c_str());
        list.PopClipRect();
        if (!row.name.empty())
        {
            list.AddText({ end, start.y }, faint, row.label.c_str());
        }
        CORE_ASSERT(right > start.x);
    }
}
