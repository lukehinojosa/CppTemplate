#include "ValuesWindow.h"

#include <cfloat>
#include <utility>

#include <IconsFontAwesome6.h>
#include <imgui.h>
#include <misc/cpp/imgui_stdlib.h>

#include <core/Assert.h>

#include "Look.h"
#include "Text.h"

namespace editor
{
    namespace
    {
        constexpr int COLUMNS = 4;

        void explain(const char* pText)
        {
            CORE_ASSERT(pText != nullptr);
            ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled));
            ImGui::TextWrapped("%s", pText);
            ImGui::PopStyleColor();
        }
    }

    ValuesWindow::ValuesWindow() : Window("Values", "Values", "What the game keeps by name, such as a score, and what it saves."), mValues([](std::string_view) { return std::vector<std::string>(); })
    {
        mBeside = "Console";
    }

    // Only when it may have changed, as nothing else writes it while the game is stopped
    void ValuesWindow::onUpdate(float /*dt*/)
    {
        const bool isStill = isSeen() && !getEditor().getPlayer().isPlaying();
        if (isStill && !mIsRead)
        {
            getEditor().readSaved();
        }
        mIsRead = isStill;
    }

    void ValuesWindow::onDraw()
    {
        if (getEditor().getProject() == nullptr)
        {
            ImGui::TextDisabled("No project is open");
            return;
        }
        const std::vector<Editor::ShownValue> all = getEditor().listNamedValues();
        drawTop(getEditor().getSaved().getAll().getCount() > 0);
        if (all.empty())
        {
            explain("Nothing here is published by name yet. Add a Value to an object, or give a component of your own a publish(), and anything can show it.");
        }
        else if (ImGui::BeginTable("##values", COLUMNS, ImGuiTableFlags_Resizable | ImGuiTableFlags_RowBg | ImGuiTableFlags_ScrollY | ImGuiTableFlags_BordersInnerV))
        {
            ImGui::TableSetupScrollFreeze(0, 1);
            ImGui::TableSetupColumn("Name");
            ImGui::TableSetupColumn(getEditor().getPlayer().isPlaying() ? "Now" : "At the start");
            ImGui::TableSetupColumn("Saved");
            ImGui::TableSetupColumn("From");
            ImGui::TableHeadersRow();
            for (const Editor::ShownValue& value : all)
            {
                if (hasText(value.name, mSearch))
                {
                    drawRow(value);
                }
            }
            ImGui::EndTable();
        }
        act();
    }

    void ValuesWindow::act()
    {
        if (!mChanged.empty())
        {
            const objects::World* pWorld = !getEditor().listEdits().empty() ? getEditor().listEdits().front()->getWorld() : nullptr;
            const bool isSet = pWorld != nullptr && pWorld->setValue(mChanged, mChangedTo);
            CORE_ASSERT(isSet);
            mChanged.clear();
        }
        if (!mForgotten.empty())
        {
            core::Data given = core::Data::makeGroup();
            given.set("name", std::exchange(mForgotten, std::string()));
            getEditor().use("value forget", given);
        }
        CORE_ASSERT(mForgotten.empty());
    }

    void ValuesWindow::drawTop(bool hasSaved)
    {
        constexpr const char* FORGET = "Forget All";
        const float button = ImGui::CalcTextSize(FORGET).x + ImGui::GetStyle().FramePadding.x * 2.0f;
        const bool isPlaying = getEditor().getPlayer().isPlaying();
        ImGui::SetNextItemWidth(-button - ImGui::GetStyle().ItemSpacing.x);
        ImGui::InputTextWithHint("##search", ICON_FA_MAGNIFYING_GLASS "  Search", &mSearch);
        ImGui::SameLine();
        ImGui::BeginDisabled(isPlaying || !hasSaved);
        if (ImGui::Button(FORGET))
        {
            core::Data given = core::Data::makeGroup();
            given.set("all", true);
            getEditor().askFirst("Forget what's saved", "The game starts next time as if it had never been played. This can't be undone.", "Forget All", { { "value forget", given } });
        }
        ImGui::EndDisabled();
        if (ImGui::IsItemHovered(ImGuiHoveredFlags_AllowWhenDisabled | ImGuiHoveredFlags_ForTooltip))
        {
            ImGui::SetTooltip("%s", isPlaying ? "Stop the game first, as it still has them" : "Everything the game has saved by name");
        }
        CORE_ASSERT(button > 0.0f);
    }

    void ValuesWindow::drawRow(const Editor::ShownValue& value)
    {
        CORE_ASSERT(!value.name.empty());
        ImGui::PushID(value.name.c_str());
        ImGui::TableNextRow();
        ImGui::TableNextColumn();
        ImGui::AlignTextToFramePadding();
        ImGui::TextUnformatted(value.name.c_str());
        if (value.published.has_value() && !value.published->property.hints.help.empty())
        {
            ImGui::SetItemTooltip("%s", std::string(value.published->property.hints.help).c_str());
        }
        ImGui::TableNextColumn();
        drawValue(value);
        ImGui::TableNextColumn();
        drawSaved(value);
        ImGui::TableNextColumn();
        drawOwner(value);
        ImGui::PopID();
        CORE_ASSERT(ImGui::TableGetColumnIndex() == COLUMNS - 1);
    }

    void ValuesWindow::drawValue(const Editor::ShownValue& value)
    {
        if (!value.published.has_value())
        {
            return;
        }
        const objects::NamedValue& published = *value.published;
        const objects::World& world = published.pOwner->getWorld();
        const std::string full = published.full > 0.0 ? "of " + objects::showValue(core::Data(published.full)) : std::string();
        if (!getEditor().getPlayer().isPlaying())
        {
            ImGui::TextDisabled("%s %s", objects::showValue(published.property.read()).c_str(), full.c_str());
            ImGui::SetItemTooltip("As the scene has it, so it's changed in the Inspector");
            return;
        }
        CORE_ASSERT(published.property.read != nullptr);
        ImGui::BeginDisabled(!published.pOwner->isInUse());
        const ValueEditor::Answer answer = mValues.draw(published.property, world);
        ImGui::EndDisabled();
        if (!full.empty())
        {
            ImGui::SetItemTooltip("%s", full.c_str());
        }
        if (answer.value.has_value())
        {
            mChanged = value.name;
            mChangedTo = answer.axis < 0 ? *answer.value : core::Data::makeList();
            const core::Data now = published.property.read();
            for (std::size_t i = 0; answer.axis >= 0 && i < now.getCount(); i++) // Only one part of it was given
            {
                mChangedTo.add((int)i == answer.axis ? *answer.value : now.at(i));
            }
        }
    }

    void ValuesWindow::drawSaved(const Editor::ShownValue& value)
    {
        const bool isPlaying = getEditor().getPlayer().isPlaying();
        if (value.saved.isNothing())
        {
            ImGui::TextDisabled("%s", value.published.has_value() && value.published->isSaved ? "not yet" : "");
            return;
        }
        ImGui::AlignTextToFramePadding();
        ImGui::BeginDisabled(isPlaying);
        if (ImGui::SmallButton(ICON_FA_XMARK))
        {
            mForgotten = value.name;
        }
        ImGui::EndDisabled();
        ImGui::SetItemTooltip("Forget it");
        ImGui::SameLine();
        ImGui::TextUnformatted(objects::showValue(value.saved).c_str());
        CORE_ASSERT(!isPlaying || mForgotten.empty());
    }

    void ValuesWindow::drawOwner(const Editor::ShownValue& value)
    {
        if (!value.published.has_value())
        {
            ImGui::TextDisabled("Nothing here");
            ImGui::SetItemTooltip("It was saved by another scene, or by a value that's gone");
            return;
        }
        const objects::Component& owner = *value.published->pOwner;
        CORE_ASSERT(!owner.getType().empty());
        if (ImGui::Selectable(getEditor().namePath(owner.getObject()).c_str()))
        {
            getEditor().choose({ owner.getObject().getId() });
        }
        ImGui::SetItemTooltip("Its %s. Click to choose it.", makeLabel(owner.getType()).c_str());
    }
}
