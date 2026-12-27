#include <algorithm>
#include <cmath>

#include <IconsFontAwesome6.h>
#include <imgui_internal.h>
#include <misc/cpp/imgui_stdlib.h>

#include <core/Assert.h>
#include <engine/FileChoices.h>
#include <music/Harmony.h>
#include <music/Sounds.h>

#include "Files.h"
#include "Look.h"
#include "MusicLook.h"
#include "MusicWindow.h"
#include "Text.h"
#include "editor/Editor.h"
#include "editor/SoundFiles.h"

// The instruments on the left, and what can be set about the chosen one and the song on the right
namespace editor
{
    void MusicWindow::drawInstruments(SongDraft& draft)
    {
        for (int i = 0; i < (int)draft.getSong().instruments.size(); i++)
        {
            ImGui::PushID(i);
            drawInstrument(draft, i);
            ImGui::PopID();
        }
        CORE_ASSERT(mAlone < 1000);
        ImGui::Button(ICON_FA_PLUS "  Add an Instrument...", { -1.0f, 0.0f }) ? ImGui::OpenPopup("##sounds") : void();
        if (ImGui::BeginPopup("##sounds"))
        {
            mNamed.clear();
            drawSounds(draft);
            ImGui::EndPopup();
        }
    }

    void MusicWindow::drawInstrument(SongDraft& draft, int which)
    {
        CORE_ASSERT(which >= 0 && which < (int)draft.getSong().instruments.size());
        music::Instrument instrument = draft.getSong().instruments[(std::size_t)which];
        const bool isChosen = draft.getInstrument() == which;
        const ImGuiStyle& style = ImGui::GetStyle();
        const float tall = ImGui::GetFrameHeight() * 2.0f + style.ItemSpacing.y + 10.0f;
        const ImVec2 at = ImGui::GetCursorScreenPos();
        const float wide = ImGui::GetContentRegionAvail().x;
        ImDrawList* pList = ImGui::GetWindowDrawList();
        pList->AddRectFilled(at, { at.x + wide, at.y + tall }, ImGui::GetColorU32(isChosen ? ImGuiCol_Header : ImGuiCol_FrameBg), 4.0f);
        pList->AddRectFilled(at, { at.x + 4.0f, at.y + tall }, getInstrumentColor(which, instrument.isOff ? 0.35f : 1.0f), 2.0f);
        ImGui::SetCursorScreenPos({ at.x + 10.0f, at.y + 4.0f });
        ImGui::BeginGroup();
        const float buttons = ImGui::CalcTextSize(ICON_FA_VOLUME_HIGH ICON_FA_HEADPHONES).x + ImGui::GetStyle().FramePadding.x * 4.0f + 2.0f;
        ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetStyleColorVec4(instrument.isOff ? ImGuiCol_TextDisabled : ImGuiCol_Text));
        ImGui::AlignTextToFramePadding();
        if (ImGui::Selectable(instrument.name.c_str(), false, ImGuiSelectableFlags_AllowOverlap, { wide - buttons - 28.0f, ImGui::GetFrameHeight() }))
        {
            draft.chooseInstrument(which);
        }
        ImGui::PopStyleColor();
        drawHelp(instrument.sound.c_str());
        ImGui::SameLine(wide - buttons - 16.0f);
        if (drawToggle(instrument.isOff ? ICON_FA_VOLUME_XMARK "###off" : ICON_FA_VOLUME_HIGH "###off", false, "Whether it's heard, in the game too"))
        {
            instrument.isOff = !instrument.isOff;
        }
        ImGui::SameLine(0.0f, 2.0f);
        if (drawToggle(ICON_FA_HEADPHONES, mAlone == which, "Hear only this one, here in the editor"))
        {
            mAlone = mAlone == which ? -1 : which;
        }
        ImGui::SetNextItemWidth(wide - 18.0f);
        float volume = instrument.volume * 100.0f;
        ImGui::SliderFloat("##volume", &volume, 0.0f, 150.0f, "Volume %.0f%%", ImGuiSliderFlags_AlwaysClamp);
        instrument.volume = volume / 100.0f;
        ImGui::EndGroup();
        ImGui::SetCursorScreenPos({ at.x, at.y + tall + style.ItemSpacing.y });
        ImGui::Dummy({ 0.0f, 0.0f });
        tell(draft.setInstrument(which, instrument, mGesture));
        CORE_ASSERT(tall > 0.0f);
    }

    // To add one, or for the chosen one to sound like instead
    void MusicWindow::drawSounds(SongDraft& draft)
    {
        const bool isOther = mNamed == "sound";
        const auto use = [this, &draft, isOther](const std::string& sound)
        {
            music::Instrument instrument = isOther ? draft.getSong().instruments[(std::size_t)draft.getInstrument()] : music::Instrument{};
            instrument.sound = sound;
            tell(isOther ? draft.setInstrument(draft.getInstrument(), instrument) : draft.addInstrument({}, sound));
            ImGui::CloseCurrentPopup();
        };
        const char* pGroup = "";
        ImGui::BeginChild("##list", { 300.0f, 380.0f });
        for (const music::SoundKind& kind : music::listSounds())
        {
            std::string(pGroup) != kind.pGroup ? ImGui::SeparatorText(kind.pGroup) : void();
            pGroup = kind.pGroup;
            ImGui::PushID(kind.pName);
            ImGui::SmallButton(ICON_FA_PLAY) ? hearSound(kind.pName) : void();
            drawHelp("Hear it");
            ImGui::SameLine();
            ImGui::Selectable(kind.pLabel) ? use(kind.pName) : void();
            drawHelp(kind.pHelp);
            ImGui::PopID();
        }
        ImGui::SeparatorText("Sounds of This Project");
        bool isAny = false;
        for (const ProjectFiles::Entry& entry : getEditor().getFiles().getAll())
        {
            if (!entry.isFolder && ProjectFiles::isAsset(entry.path) && hasEnding(entry.path, engine::SOUND_ENDINGS))
            {
                isAny = true;
                ImGui::Selectable((SoundFiles::getName(entry.path) + "##" + entry.path).c_str()) ? use(entry.path) : void();
                drawHelp("Any sound can be an instrument, higher and lower as the notes are");
            }
        }
        isAny ? void() : ImGui::TextDisabled("There are none yet");
        ImGui::EndChild();
        CORE_ASSERT(!music::listSounds().empty());
    }

    void MusicWindow::hearSound(const std::string& sound)
    {
        const music::SoundKind* pKind = music::findSound(sound);
        CORE_ASSERT(pKind != nullptr);
        if (pKind == nullptr || !mPlayer.open())
        {
            return;
        }
        music::Song song;
        song.tempo = 120.0f;
        song.instruments = { { .name = "One", .sound = sound } };
        song.patterns = { { .name = "One", .bars = 1 } };
        const int middle = (pKind->low + pKind->high) / 2 / 12 * 12;
        const std::array<int, 4> keys = pKind->isDrums ? std::array<int, 4>{ 36, 42, 38, 46 } : std::array<int, 4>{ middle, middle + 4, middle + 7, middle + 12 };
        for (int i = 0; i < (int)keys.size(); i++)
        {
            song.patterns[0].notes.push_back({ .start = i * music::BEAT / 2, .length = i == 3 ? music::BEAT * 2 : music::BEAT / 2, .key = keys[(std::size_t)i] });
        }
        mPlayer.setSong(song, 0);
        mPlayer.get().setClick(false);
        mPlayer.get().setRound(false);
        mPlayer.get().play();
        mpHeard = &listStarterSongs().front(); // Until something else is played
        mHeardVersion = -1;
        CORE_ASSERT(mHeardVersion < 0);
    }

    void MusicWindow::drawPanel(SongDraft& draft)
    {
        drawLining(draft);
        drawScale(draft);
        draft.getInstrument() >= 0 ? drawSound(draft) : void();
        drawGame(draft);
        CORE_ASSERT(ImGui::GetCurrentContext() != nullptr);
    }

    void MusicWindow::drawLining(SongDraft& draft)
    {
        const int which = draft.getPattern();
        CORE_ASSERT(which < (int)draft.getSong().patterns.size());
        if (which < 0 || mTapping.stage != Tapping::Stage::OFF)
        {
            return;
        }
        const music::Pattern& pattern = draft.getSong().patterns[(std::size_t)which];
        const int instrument = draft.getInstrument();
        const bool isPlayed = std::any_of(pattern.notes.begin(), pattern.notes.end(), [](const music::Note& note) { return note.late != 0; });
        if (!isPlayed)
        {
            return; // Notes that were drawn are on the beat already
        }
        ImGui::SeparatorText("Line It Up");
        float tight = pattern.tight;
        if (drawSlider("##tight", "As Played  /  On the Beat", tight, 0.0f, 1.0f, "How much of the timing they were played with is left. Nothing is lost, so it can be changed at any time."))
        {
            tell(draft.setPattern(which, pattern.name, pattern.bars, tight, mGesture));
        }
        if (drawSlider("##busy", "Simpler  /  Busier", mBusy, 0.0f, 1.0f, "Finds the beats again that this instrument's notes were meant for, as plain ones or as quick ones"))
        {
            tell(draft.lineUp(instrument, mBusy, mGesture));
        }
    }

    void MusicWindow::drawScale(SongDraft& draft)
    {
        music::Song song = draft.getSong();
        ImGui::SeparatorText("Notes That Fit");
        const float third = ImGui::GetContentRegionAvail().x * 0.32f;
        const music::Scale before = song.scale;
        ImGui::SetNextItemWidth(third);
        ImGui::BeginDisabled(song.scale.kind.empty());
        const std::string root = music::getKeyName(60 + song.scale.root);
        if (ImGui::BeginCombo("##root", root.substr(0, root.size() - 1).c_str()))
        {
            for (int i = 0; i < 12; i++)
            {
                const std::string name = music::getKeyName(60 + i);
                song.scale.root = ImGui::Selectable(name.substr(0, name.size() - 1).c_str(), i == song.scale.root) ? i : song.scale.root;
            }
            ImGui::EndCombo();
        }
        ImGui::EndDisabled();
        drawHelp("The note that feels like home");
        ImGui::SameLine(0.0f, 4.0f);
        ImGui::SetNextItemWidth(-1.0f);
        const std::span<const music::ScaleKind> kinds = music::listScales();
        const auto it = std::find_if(kinds.begin(), kinds.end(), [&song](const music::ScaleKind& kind) { return kind.pName == song.scale.kind; });
        if (ImGui::BeginCombo("##scale", it != kinds.end() ? it->pLabel : "All Notes"))
        {
            song.scale.kind = ImGui::Selectable("All Notes", song.scale.kind.empty()) ? std::string() : song.scale.kind;
            drawHelp("Nothing keeps you from playing any of them");
            for (const music::ScaleKind& kind : kinds)
            {
                song.scale.kind = ImGui::Selectable(kind.pLabel, kind.pName == song.scale.kind) ? kind.pName : song.scale.kind;
                drawHelp(kind.pHelp);
            }
            ImGui::EndCombo();
        }
        drawHelp(it != kinds.end() ? it->pHelp : "Choose a feeling, and only notes that go with it are put or played");
        song.scale != before ? draft.change(song, "Notes That Fit") : void();
        CORE_ASSERT(song.scale.root >= 0 && song.scale.root < 12);
    }

    void MusicWindow::drawSound(SongDraft& draft)
    {
        const int which = draft.getInstrument();
        music::Instrument instrument = draft.getSong().instruments[(std::size_t)which];
        const music::SoundKind* pKind = music::findSound(instrument.sound);
        ImGui::SeparatorText("Instrument");
        ImGui::SetNextItemWidth(-ImGui::GetFrameHeight() - 4.0f);
        std::string name = instrument.name;
        ImGui::InputText("##name", &name, ImGuiInputTextFlags_EnterReturnsTrue) || ImGui::IsItemDeactivatedAfterEdit() ? (void)(instrument.name = name) : void();
        ImGui::SameLine(0.0f, 4.0f);
        const bool isGone = ImGui::Button(ICON_FA_TRASH);
        drawHelp("Takes it out of the song, with all it plays");
        if (ImGui::Button(((pKind != nullptr ? std::string(pKind->pLabel) : SoundFiles::getName(instrument.sound)) + "  " ICON_FA_CHEVRON_DOWN "###sound").c_str(), { -1.0f, 0.0f }))
        {
            mNamed = "sound";
            ImGui::OpenPopup("##change");
        }
        drawHelp(pKind != nullptr ? pKind->pHelp : instrument.sound.c_str());
        float side = instrument.side;
        drawSlider("##side", std::abs(side) < 0.01f ? "In the Middle" : side < 0.0f ? "Left  %.0f%%" : "Right  %.0f%%", side, -1.0f, 1.0f, "Where it's heard from") ? (void)(instrument.side = side) : void();
        (void)drawSlider("##room", "Room  %.0f%%", instrument.room, 0.0f, 1.0f, "How much it echoes, from beside you to across a great hall");
        if (pKind == nullptr || !pKind->isDrums)
        {
            (void)drawSlider("##bright", "Darker  /  Brighter", instrument.bright, -1.0f, 1.0f, "In the middle it's as usual");
            (void)drawSlider("##soft", "Sharp Start  /  Soft Start", instrument.soft, -1.0f, 1.0f, "How quickly each note begins");
            (void)drawSlider("##ring", "Short  /  Rings On", instrument.ring, -1.0f, 1.0f, "How long notes go on once they're let go");
        }
        tell(draft.setInstrument(which, instrument, mGesture));
        if (ImGui::BeginPopup("##change"))
        {
            drawSounds(draft);
            ImGui::EndPopup();
        }
        isGone ? tell(draft.removeInstrument(which)) : void();
        mAlone = isGone ? -1 : mAlone;
        CORE_ASSERT(which >= 0);
    }

    void MusicWindow::drawGame(SongDraft& draft)
    {
        ImGui::SeparatorText("In the Game");
        const int which = draft.getInstrument();
        if (which >= 0)
        {
            music::Instrument instrument = draft.getSong().instruments[(std::size_t)which];
            const char* pLabel = instrument.from <= 0.0f ? "Always Heard" : "Heard From  %.0f%%";
            if (drawSlider("##from", pLabel, instrument.from, 0.0f, 1.0f, "How exciting it has to be in the game for this instrument to join in"))
            {
                tell(draft.setInstrument(which, instrument, mGesture));
            }
        }
        if (drawSlider("##intensity", "Calm  /  Exciting", mIntensity, 0.0f, 1.0f, "Try how it sounds as the game gets more exciting. A Music component has this as its intensity."))
        {
            mPlayer.get().setIntensity(mIntensity);
        }
        std::string heard;
        for (const music::Instrument& each : draft.getSong().instruments)
        {
            heard += !each.isOff && each.from <= mIntensity ? (heard.empty() ? "" : ", ") + each.name : "";
        }
        ImGui::PushTextWrapPos(0.0f);
        ImGui::TextDisabled("Heard now: %s", heard.empty() ? "nothing" : heard.c_str());
        ImGui::PopTextWrapPos();
        CORE_ASSERT(mIntensity >= 0.0f && mIntensity <= 1.0f);
        CORE_ASSERT(which < (int)draft.getSong().instruments.size());
    }
}
