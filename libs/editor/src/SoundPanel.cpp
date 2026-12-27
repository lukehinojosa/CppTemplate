#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>

#include <IconsFontAwesome6.h>
#include <imgui_internal.h>

#include <core/Assert.h>

#include "Look.h"
#include "SoundWindow.h"
#include "editor/Editor.h"

// Beside the tracks: how loud it is, and what can be done to it
namespace editor
{
    void SoundWindow::drawPanel(SoundDraft& draft)
    {
        CORE_ASSERT(!draft.getMix().tracks.empty());
        ImGui::SeparatorText("How Loud");
        drawLoudness(draft);
        ImGui::SeparatorText("Change It");
        drawChanges(draft);
        CORE_ASSERT(ImGui::GetCurrentContext() != nullptr);
    }

    void SoundWindow::drawLoudness(SoundDraft& draft)
    {
        constexpr float LOW = -44.0f;
        constexpr float HIGH = -6.0f;
        constexpr float USUAL = 5.0f; // Either way
        constexpr float SILENT = -80.0f;
        constexpr float TALL = 10.0f;
        const float wide = ImGui::GetContentRegionAvail().x - 8.0f;
        const ImVec2 at = ImGui::GetCursorScreenPos();
        const auto findX = [at, wide](float loudness) { return at.x + wide * std::clamp((loudness - LOW) / (HIGH - LOW), 0.0f, 1.0f); };
        ImDrawList* pList = ImGui::GetWindowDrawList();
        const float off = mLoudness - SoundDraft::USUAL_LOUDNESS;
        const bool isSilent = mLoudness < SILENT;
        CORE_ASSERT(wide > 0.0f);
        pList->AddRectFilled({ at.x, at.y + 4.0f }, { at.x + wide, at.y + 4.0f + TALL }, ImGui::GetColorU32(ImGuiCol_FrameBg), 4.0f);
        pList->AddRectFilled({ findX(SoundDraft::USUAL_LOUDNESS - USUAL), at.y + 4.0f }, { findX(SoundDraft::USUAL_LOUDNESS + USUAL), at.y + 4.0f + TALL }, ImGui::GetColorU32({ HAPPENED_COLOR.x, HAPPENED_COLOR.y, HAPPENED_COLOR.z, 0.45f }), 4.0f);
        if (!isSilent)
        {
            pList->AddTriangleFilled({ findX(mLoudness), at.y + 2.0f + TALL }, { findX(mLoudness) + 6.0f, at.y + 14.0f + TALL }, { findX(mLoudness) - 6.0f, at.y + 14.0f + TALL }, IM_COL32_WHITE);
        }
        ImGui::Dummy({ wide, TALL + 18.0f });
        ImGui::SetItemTooltip("Green is as loud as a game's sounds usually are. This is %.1f, and they're around %.0f (LUFS).", mLoudness, SoundDraft::USUAL_LOUDNESS);
        const char* pWords = isSilent ? "Nothing to hear yet" : off < -USUAL * 2.0f ? "Much quieter than others" : off < -USUAL ? "Quieter than others" : off > USUAL * 2.0f ? "Much louder than others" : off > USUAL ? "Louder than others" : "About as loud as others";
        ImGui::TextUnformatted(pWords);
        ImGui::BeginDisabled(isSilent);
        ImGui::Button("As Loud as Others") ? tell(draft.matchLoudness()) : void();
        ImGui::EndDisabled();
        CORE_ASSERT(std::isfinite(mLoudness));
    }

    void SoundWindow::apply(SoundDraft& draft, const synth::Change& change, const std::vector<float>& values)
    {
        constexpr std::chrono::milliseconds LONG{ 60 };
        const std::chrono::steady_clock::time_point before = std::chrono::steady_clock::now();
        CORE_ASSERT(values.size() == change.settings.size());
        tell(draft.apply(change, values));
        mIsSlow = std::chrono::steady_clock::now() - before > LONG;
        CORE_ASSERT(draft.getTrial() == nullptr || draft.getTrial()->pChange == &change);
    }

    void SoundWindow::drawChanges(SoundDraft& draft)
    {
        const SoundDraft::Trial* pTrial = draft.getTrial();
        const SoundDraft::Chosen& chosen = draft.getChosen();
        ImGui::PushTextWrapPos(0.0f);
        chosen.isPart() ? ImGui::TextDisabled("Only the part that's chosen") : ImGui::TextDisabled("All of the track. Drag over a part to change only that.");
        ImGui::PopTextWrapPos();
        if (pTrial != nullptr)
        {
            drawTrial(draft);
            return;
        }
        constexpr float TWO_WIDE = 230.0f;
        const float room = ImGui::GetContentRegionAvail().x;
        const bool isPaired = room > TWO_WIDE;
        const float wide = isPaired ? (room - ImGui::GetStyle().ItemSpacing.x) * 0.5f : room;
        bool isLeft = true;
        for (const synth::Change& change : synth::listChanges())
        {
            isLeft ? void() : ImGui::SameLine();
            isLeft = !isLeft || !isPaired;
            if (ImGui::Button(change.pLabel, { wide, 0.0f }))
            {
                apply(draft, change, synth::listUsual(change));
            }
            ImGui::SetItemTooltip("%s", change.pHelp);
        }
        CORE_ASSERT(ImGui::GetCurrentContext() != nullptr);
    }

    void SoundWindow::drawTrial(SoundDraft& draft)
    {
        const SoundDraft::Trial& trial = *draft.getTrial();
        const synth::Change& change = *trial.pChange;
        bool isChanged = false;
        bool isLetGo = false;
        CORE_ASSERT(trial.values.size() <= change.settings.size());
        mValues = ImGui::GetActiveID() == 0 || mValues.size() != change.settings.size() ? trial.values : mValues; // Which a command can have changed
        mValues.resize(change.settings.size(), 0.0f);
        ImGui::PushFont(nullptr, ImGui::GetStyle().FontSizeBase * 1.15f);
        ImGui::TextUnformatted(change.pLabel);
        ImGui::PopFont();
        ImGui::PushTextWrapPos(0.0f);
        ImGui::TextDisabled("%s", change.pHelp);
        ImGui::PopTextWrapPos();
        for (std::size_t i = 0; i < change.settings.size(); i++)
        {
            const synth::ChangeSetting& setting = change.settings[i];
            ImGui::PushID((int)i);
            if (setting.pFormat == nullptr)
            {
                bool isOn = mValues[i] > 0.5f;
                isChanged = ImGui::Checkbox(setting.pLabel, &isOn) || isChanged;
                mValues[i] = isOn ? 1.0f : 0.0f;
                isLetGo = isLetGo || isChanged;
            }
            else
            {
                ImGui::TextUnformatted(setting.pLabel);
                ImGui::SetNextItemWidth(-1.0f);
                isChanged = ImGui::SliderFloat("##value", &mValues[i], setting.low, setting.high, setting.pFormat, ImGuiSliderFlags_AlwaysClamp) || isChanged;
                isLetGo = ImGui::IsItemDeactivatedAfterEdit() || isLetGo;
            }
            ImGui::SetItemTooltip("%s", setting.pHelp);
            ImGui::PopID();
        }
        ImGui::Spacing();
        const bool isHeard = ImGui::Button(ICON_FA_PLAY "  Hear It");
        ImGui::SameLine();
        const bool isKept = ImGui::Button("Done");
        ImGui::SetItemTooltip("Back to what else can be done to it. Ctrl+Z still undoes this.");
        ImGui::SameLine();
        const bool isUndone = ImGui::Button("Take It Away");
        if ((isChanged && !mIsSlow) || isLetGo)
        {
            apply(draft, change, mValues);
        }
        isHeard ? tell(play()) : void();
        isKept ? draft.endTrial() : void();
        isUndone ? (void)draft.undo() : void();
        CORE_ASSERT(ImGui::GetCurrentContext() != nullptr);
    }
}
