#include <algorithm>
#include <array>
#include <cmath>
#include <limits>

#include <IconsFontAwesome6.h>
#include <imgui_internal.h>
#include <misc/cpp/imgui_stdlib.h>

#include <core/Assert.h>
#include <music/Harmony.h>
#include <music/Sounds.h>

#include "Look.h"
#include "MusicLook.h"
#include "MusicWindow.h"
#include "editor/Editor.h"

// The notes of a pattern, and drawing, moving and stretching them with the mouse
namespace editor
{
    namespace
    {
        constexpr float NAMES_WIDE = 104.0f; // The keys on the left
        constexpr float RULER = 16.0f;
        constexpr float LOUD_TALL = 46.0f; // How hard each note is, below the others
        constexpr float EDGE = 6.0f; // Pixels at a note's end that stretch it

        struct StepChoice
        {
            const char* pLabel;
            int ticks;
        };

        constexpr std::array<StepChoice, 6> STEPS = { { { "Whole Beats", music::BEAT }, { "Half Beats", music::BEAT / 2 }, { "Thirds of a Beat", music::BEAT / 3 }, { "Quarter Beats", music::BEAT / 4 }, { "Sixths of a Beat", music::BEAT / 6 }, { "Anywhere", 0 } } };
        constexpr std::array<const char*, 4> CHORDS = { "Notes", "Chords", "Fuller Chords", "Open Chords" };
    }

    int MusicWindow::snap(double tick, bool isNearest) const
    {
        const double step = mStep > 0 ? (double)mStep : 10.0;
        const double places = tick / step;
        CORE_ASSERT(step > 0.0);
        return (int)((isNearest ? std::round(places) : std::floor(places)) * step);
    }

    int MusicWindow::findRow(int key) const
    {
        const auto it = std::find(mRows.begin(), mRows.end(), key);
        return it != mRows.end() ? (int)(it - mRows.begin()) : -1;
    }

    void MusicWindow::drawPatterns(SongDraft& draft)
    {
        const std::vector<music::Pattern>& patterns = draft.getSong().patterns;
        CORE_ASSERT(draft.getPattern() < (int)patterns.size());
        int menu = -1;
        for (int i = 0; i < (int)patterns.size(); i++)
        {
            const float wide = ImGui::CalcTextSize(patterns[(std::size_t)i].name.c_str()).x + ImGui::GetStyle().FramePadding.x * 2.0f;
            i > 0 && ImGui::GetItemRectMax().x + 4.0f + wide < ImGui::GetWindowPos().x + ImGui::GetContentRegionMax().x ? ImGui::SameLine(0.0f, 4.0f) : void();
            ImGui::PushID(i);
            drawToggle(patterns[(std::size_t)i].name.c_str(), i == draft.getPattern(), "Right-click for its name and its length") ? draft.choosePattern(i) : void();
            menu = ImGui::IsItemClicked(ImGuiMouseButton_Right) ? i : menu;
            ImGui::PopID();
        }
        patterns.empty() ? void() : ImGui::SameLine(0.0f, 4.0f);
        const int bars = draft.getPattern() >= 0 ? patterns[(std::size_t)draft.getPattern()].bars : 2;
        ImGui::Button(ICON_FA_PLUS) ? tell(draft.addPattern({}, bars)) : void();
        drawHelp("Another pattern, with nothing in it yet");
        if (menu >= 0)
        {
            draft.choosePattern(menu);
            mNewName = draft.getSong().patterns[(std::size_t)menu].name;
            ImGui::OpenPopup("##pattern");
        }
        if (ImGui::BeginPopup("##pattern"))
        {
            draft.getPattern() >= 0 ? drawPatternMenu(draft, draft.getPattern()) : ImGui::CloseCurrentPopup();
            ImGui::EndPopup();
        }
    }

    void MusicWindow::drawPatternMenu(SongDraft& draft, int which)
    {
        CORE_ASSERT(which >= 0 && which < (int)draft.getSong().patterns.size());
        const music::Pattern pattern = draft.getSong().patterns[(std::size_t)which];
        ImGui::SetNextItemWidth(170.0f);
        ImGui::InputText("##name", &mNewName);
        ImGui::IsItemDeactivatedAfterEdit() ? tell(draft.setPattern(which, mNewName, pattern.bars, pattern.tight)) : void();
        int bars = pattern.bars;
        ImGui::SetNextItemWidth(110.0f);
        if (ImGui::InputInt(bars == 1 ? "bar" : "bars", &bars))
        {
            tell(draft.setPattern(which, pattern.name, std::clamp(bars, 1, 64), pattern.tight, mGesture));
            mView.isAll = true;
        }
        ImGui::Separator();
        if (ImGui::MenuItem("Copy It"))
        {
            tell(draft.copyPattern(which, {}));
        }
        const int instrument = draft.getInstrument();
        if (instrument >= 0 && ImGui::MenuItem(("Clear " + draft.getSong().instruments[(std::size_t)instrument].name).c_str()))
        {
            tell(draft.clear(which, instrument));
        }
        if (ImGui::MenuItem("Delete It"))
        {
            tell(draft.removePattern(which));
        }
        CORE_ASSERT(bars > -1000);
    }

    void MusicWindow::drawNotesBar(SongDraft& draft)
    {
        mIsChoosing = !drawToggle(ICON_FA_PENCIL "  Draw", !mIsChoosing, "Click to put a note, and drag to make it longer. Right-click takes one out.") && mIsChoosing;
        ImGui::SameLine(0.0f, 2.0f);
        mIsChoosing = drawToggle(ICON_FA_ARROW_POINTER "  Choose", mIsChoosing, "Drag around notes to choose them, then move them together") || mIsChoosing;
        if (!isDrums(draft))
        {
            ImGui::SameLine();
            ImGui::SetNextItemWidth(118.0f);
            ImGui::Combo("##chord", &mChord, CHORDS.data(), (int)CHORDS.size());
            drawHelp("What a click puts there. A chord is made of the notes that fit.");
            ImGui::SameLine();
            mIsFolded = drawToggle("Only What Fits", mIsFolded, "Shows only the keys of the notes that fit") != mIsFolded;
        }
        const auto it = std::find_if(STEPS.begin(), STEPS.end(), [this](const StepChoice& choice) { return choice.ticks == mStep; });
        ImGui::SameLine();
        ImGui::SetNextItemWidth(112.0f);
        if (ImGui::BeginCombo("##step", it != STEPS.end() ? it->pLabel : "Steps"))
        {
            for (const StepChoice& choice : STEPS)
            {
                mStep = ImGui::Selectable(choice.pLabel, choice.ticks == mStep) ? choice.ticks : mStep;
            }
            ImGui::EndCombo();
        }
        drawHelp("Where notes go when you draw or move them");
        ImGui::SameLine();
        ImGui::Button(ICON_FA_EXPAND) ? (void)(mView.isAll = true) : void();
        drawHelp("Shows all of it. The wheel moves up and down, with Shift sideways, and with Ctrl closer.");
        CORE_ASSERT(mStep >= 0);
        CORE_ASSERT(mChord >= 0 && mChord < (int)CHORDS.size());
    }

    // Drums have a row each, and other instruments one for each key they sound good at or already play
    void MusicWindow::listRows(const SongDraft& draft)
    {
        mRows.clear();
        const int which = draft.getInstrument();
        const music::Song& song = draft.getSong();
        CORE_ASSERT(which >= 0 && draft.getPattern() >= 0);
        const std::vector<music::Note>& notes = song.patterns[(std::size_t)draft.getPattern()].notes;
        const auto isPlayed = [&notes, which](int key) { return std::any_of(notes.begin(), notes.end(), [which, key](const music::Note& note) { return note.instrument == which && note.key == key; }); };
        if (isDrums(draft))
        {
            const std::span<const music::DrumKind> drums = music::listDrums();
            std::for_each(drums.begin(), drums.end(), [this](const music::DrumKind& drum) { mRows.push_back(drum.key); });
            for (int key = 0; key < 128; key++)
            {
                music::findDrum(key) == nullptr && isPlayed(key) ? mRows.push_back(key) : void();
            }
            return;
        }
        const music::SoundKind* pKind = music::findSound(song.instruments[(std::size_t)which].sound);
        const int low = pKind != nullptr ? pKind->low : 36;
        const int high = pKind != nullptr ? pKind->high : 84;
        for (int key = 127; key >= 0; key--)
        {
            const bool isNear = key >= low - 5 && key <= high + 5;
            const bool isWanted = !mIsFolded || music::doesFit(song.scale, key);
            (isNear && isWanted) || isPlayed(key) ? mRows.push_back(key) : void();
        }
        CORE_ASSERT(!mRows.empty());
    }

    void MusicWindow::moveView(const SongDraft& draft)
    {
        const double end = (double)draft.getSong().patterns[(std::size_t)draft.getPattern()].bars * draft.getSong().meter.getBar();
        const bool isRolled = !isDrums(draft);
        const ImGuiIO& io = ImGui::GetIO();
        const std::string viewed = getSongs().getShown()->path + "#" + std::to_string(draft.getPattern()) + "#" + std::to_string(draft.getInstrument());
        const float rows = (float)mRows.size();
        if (mViewed != viewed)
        {
            // Around what it plays, or its middle, or the kick and the snare at the top
            const std::vector<music::Note>& notes = draft.getSong().patterns[(std::size_t)draft.getPattern()].notes;
            int sum = 0;
            int count = 0;
            for (const music::Note& note : notes)
            {
                const bool isIts = note.instrument == draft.getInstrument();
                sum += isIts ? findRow(note.key) : 0;
                count += isIts ? 1 : 0;
            }
            mView.top = (count > 0 ? (float)sum / (float)count : isRolled ? rows * 0.5f : 0.0f) - mView.size.y / mView.tall * 0.5f;
            mView.isAll = true;
            mViewed = viewed;
        }
        mView.tall = isRolled ? std::max(13.0f, mView.size.y / rows) : std::max(15.0f, mView.size.y / rows);
        const double least = (double)mView.size.x / end;
        if (ImGui::IsWindowHovered(ImGuiHoveredFlags_AllowWhenBlockedByActiveItem) && ImGui::IsMouseHoveringRect({ mView.corner.x - NAMES_WIDE, mView.corner.y }, { mView.corner.x + mView.size.x, mView.corner.y + mView.size.y }, false))
        {
            const double under = mView.findTick(io.MousePos.x);
            const float across = io.MouseWheelH + (io.KeyShift ? io.MouseWheel : 0.0f);
            if (io.KeyCtrl && io.MouseWheel != 0.0f)
            {
                mView.wide = std::clamp(mView.wide * std::pow(1.25, (double)io.MouseWheel), least, std::max(least, 1.5));
                mView.start = under - (double)(io.MousePos.x - mView.corner.x) / mView.wide;
                mView.isAll = false;
            }
            mView.start -= across * 60.0 / mView.wide;
            mView.top -= io.KeyCtrl || io.KeyShift ? 0.0f : io.MouseWheel * 3.0f;
        }
        mView.wide = mView.isAll ? least : std::max(mView.wide, least);
        mView.start = std::clamp(mView.start, 0.0, std::max(end - (double)mView.size.x / mView.wide, 0.0));
        mView.top = std::clamp(mView.top, 0.0f, std::max(rows - mView.size.y / mView.tall, 0.0f));
        CORE_ASSERT(mView.wide > 0.0);
        CORE_ASSERT(mView.top >= 0.0f);
    }

    void MusicWindow::drawRows(const SongDraft& draft)
    {
        constexpr std::array<bool, 12> IS_BLACK = { false, true, false, true, false, false, true, false, true, false, true, false };
        ImDrawList* pList = ImGui::GetWindowDrawList();
        const bool hasDrums = isDrums(draft);
        const music::Scale& scale = draft.getSong().scale;
        CORE_ASSERT(mView.tall > 0.0f);
        const float left = mView.corner.x - NAMES_WIDE;
        pList->PushClipRect({ left, mView.corner.y }, { mView.corner.x + mView.size.x, mView.corner.y + mView.size.y }, true);
        for (int i = std::max((int)mView.top, 0); i < (int)mRows.size(); i++)
        {
            const float y = mView.corner.y + ((float)i - mView.top) * mView.tall;
            if (y > mView.corner.y + mView.size.y)
            {
                break;
            }
            const int key = mRows[(std::size_t)i];
            const bool isDark = hasDrums ? i % 2 == 1 : IS_BLACK[(std::size_t)(key % 12)];
            const bool isHome = !hasDrums && !scale.kind.empty() && key % 12 == scale.root;
            const bool isHeld = std::any_of(mSounding.begin(), mSounding.end(), [key](const std::pair<const int, int>& each) { return each.second == key; });
            const ImU32 row = isHome ? IM_COL32(92, 168, 255, 26) : isDark ? IM_COL32(0, 0, 0, 60) : IM_COL32(255, 255, 255, 8);
            pList->AddRectFilled({ mView.corner.x, y }, { mView.corner.x + mView.size.x, y + mView.tall - 1.0f }, row);
            const bool isPiano = !hasDrums;
            const ImU32 face = isHeld ? ImGui::GetColorU32(PRESSED_COLOR) : !isPiano ? ImGui::GetColorU32(ImGuiCol_FrameBg) : isDark ? IM_COL32(32, 34, 38, 255) : IM_COL32(206, 209, 214, 255);
            pList->AddRectFilled({ left, y }, { mView.corner.x - 2.0f, y + mView.tall - 1.0f }, face, 2.0f);
            const music::DrumKind* pDrum = hasDrums ? music::findDrum(key) : nullptr;
            const bool isNamed = hasDrums || key % 12 == 0 || isHome || mIsFolded;
            const std::string name = pDrum != nullptr ? pDrum->pName : music::getKeyName(key);
            const ImU32 ink = isPiano && !isDark && !isHeld ? IM_COL32(40, 42, 48, 255) : ImGui::GetColorU32(ImGuiCol_Text);
            const ImVec4 room = { left, y, mView.corner.x - 4.0f, y + mView.tall };
            isNamed ? pList->AddText(nullptr, 0.0f, { left + 4.0f, y + (mView.tall - ImGui::GetTextLineHeight()) * 0.5f }, ink, name.c_str(), nullptr, 0.0f, &room) : void();
        }
        pList->PopClipRect();
        CORE_ASSERT(!mRows.empty());
    }

    void MusicWindow::drawGrid(const SongDraft& draft)
    {
        const music::Meter& meter = draft.getSong().meter;
        ImDrawList* pList = ImGui::GetWindowDrawList();
        const int end = draft.getSong().patterns[(std::size_t)draft.getPattern()].bars * meter.getBar();
        const int fine = mStep > 0 ? mStep : meter.getStep();
        const int step = (double)fine * mView.wide >= 6.0 ? fine : (double)music::BEAT * mView.wide >= 6.0 ? music::BEAT : meter.getBar();
        CORE_ASSERT(step > 0);
        pList->PushClipRect({ mView.corner.x, mView.corner.y - RULER }, { mView.corner.x + mView.size.x, mView.corner.y + mView.size.y + LOUD_TALL }, true);
        for (int tick = (int)(mView.start / step) * step; tick <= end; tick += step)
        {
            const float x = mView.findX(tick);
            const bool isBar = tick % meter.getBar() == 0;
            const bool isBeat = tick % music::BEAT == 0;
            const ImU32 color = isBar ? IM_COL32(255, 255, 255, 90) : isBeat ? IM_COL32(255, 255, 255, 42) : IM_COL32(255, 255, 255, 16);
            pList->AddLine({ x, mView.corner.y - (isBar ? RULER : isBeat ? 5.0f : 0.0f) }, { x, mView.corner.y + mView.size.y + LOUD_TALL }, color);
            if (isBar && tick < end)
            {
                pList->AddText({ x + 4.0f, mView.corner.y - RULER }, ImGui::GetColorU32(ImGuiCol_TextDisabled), std::to_string(tick / meter.getBar() + 1).c_str());
            }
        }
        pList->PopClipRect();
        CORE_ASSERT(end > 0);
    }

    void MusicWindow::drawNote(const SongDraft& draft, std::size_t which, bool isGhost)
    {
        const music::Song& song = draft.getSong();
        const music::Pattern& pattern = song.patterns[(std::size_t)draft.getPattern()];
        const music::Note& note = pattern.notes[which];
        const int row = findRow(note.key);
        ImDrawList* pList = ImGui::GetWindowDrawList();
        CORE_ASSERT(which < pattern.notes.size());
        if (row < 0)
        {
            return;
        }
        const float y = mView.corner.y + ((float)row - mView.top) * mView.tall;
        const float x = mView.findX(note.start);
        const float wide = isDrums(draft) ? std::max(6.0f, std::min((float)((double)music::BEAT / 4 * mView.wide), 14.0f)) : std::max((float)(note.length * mView.wide) - 1.0f, 3.0f);
        if (y + mView.tall < mView.corner.y || y > mView.corner.y + mView.size.y)
        {
            return;
        }
        if (isGhost)
        {
            pList->AddRectFilled({ x, y + 2.0f }, { x + wide, y + mView.tall - 3.0f }, getInstrumentColor(note.instrument, 0.18f), 2.0f);
            return;
        }
        const bool isChosen = draft.isChosen(which);
        pList->AddRectFilled({ x, y + 1.0f }, { x + wide, y + mView.tall - 2.0f }, getInstrumentColor(note.instrument, 0.35f + note.loud * 0.65f), 2.0f);
        pList->AddRect({ x, y + 1.0f }, { x + wide, y + mView.tall - 2.0f }, isChosen ? IM_COL32_WHITE : IM_COL32(0, 0, 0, 90), 2.0f, 0, isChosen ? 2.0f : 1.0f);
        const float late = (float)(note.late * mView.wide);
        if (std::abs(late) > 1.5f && pattern.tight < 0.995f) // Where it's really heard
        {
            const float heard = x + late * (1.0f - pattern.tight);
            pList->AddLine({ heard, y + 1.0f }, { heard, y + mView.tall - 2.0f }, IM_COL32(240, 158, 92, 255), 2.0f);
        }
        CORE_ASSERT(wide > 0.0f);
    }

    void MusicWindow::drawLoudness(SongDraft& draft, ImVec2 corner, ImVec2 size)
    {
        ImDrawList* pList = ImGui::GetWindowDrawList();
        const std::vector<music::Note>& notes = draft.getSong().patterns[(std::size_t)draft.getPattern()].notes;
        pList->AddRectFilled(corner, { corner.x + size.x, corner.y + size.y }, IM_COL32(0, 0, 0, 50));
        pList->AddText({ corner.x - NAMES_WIDE + 4.0f, corner.y + 4.0f }, ImGui::GetColorU32(ImGuiCol_TextDisabled), "How Hard");
        ImGui::SetCursorScreenPos(corner);
        ImGui::InvisibleButton("##loud", size);
        ImGui::IsItemHovered() && !ImGui::IsItemActive() ? ImGui::SetTooltip("Drag up or down for how hard each note is played") : void();
        const float mouse = ImGui::GetIO().MousePos.x;
        std::vector<std::size_t> under;
        float nearest = 8.0f;
        pList->PushClipRect(corner, { corner.x + size.x, corner.y + size.y }, true);
        for (std::size_t i = 0; i < notes.size(); i++)
        {
            if (notes[i].instrument != draft.getInstrument())
            {
                continue;
            }
            const float x = mView.findX(notes[i].start) + 3.0f;
            const float away = std::abs(mouse - x);
            away < nearest - 0.5f ? under.clear() : void();
            away <= nearest + 0.5f && away < 8.0f ? under.push_back(i) : void();
            nearest = std::min(nearest, away);
            const float top = corner.y + size.y * (1.0f - notes[i].loud);
            const ImU32 color = draft.isChosen(i) ? IM_COL32_WHITE : getInstrumentColor(notes[i].instrument);
            pList->AddLine({ x, corner.y + size.y }, { x, top }, color, 3.0f);
            pList->AddCircleFilled({ x, top }, 3.5f, color);
        }
        pList->PopClipRect();
        if (ImGui::IsItemActive() && !under.empty())
        {
            const bool isOfChosen = std::any_of(under.begin(), under.end(), [&draft](std::size_t which) { return draft.isChosen(which); });
            isOfChosen ? void() : draft.chooseNotes(under);
            mLoud = std::clamp(1.0f - (ImGui::GetIO().MousePos.y - corner.y) / size.y, 0.02f, 1.0f);
            tell(draft.setLoudness(mLoud, mGesture));
        }
        CORE_ASSERT(size.x > 0.0f);
        CORE_ASSERT(mLoud > 0.0f && mLoud <= 1.0f);
    }

    std::optional<std::size_t> MusicWindow::findNote(const SongDraft& draft, ImVec2 at) const
    {
        const std::vector<music::Note>& notes = draft.getSong().patterns[(std::size_t)draft.getPattern()].notes;
        const int row = (int)std::floor((at.y - mView.corner.y) / mView.tall + mView.top);
        const bool hasDrums = isDrums(draft);
        CORE_ASSERT(mView.tall > 0.0f);
        for (std::size_t i = notes.size(); i-- > 0;)
        {
            const music::Note& note = notes[i];
            const float left = mView.findX(note.start);
            const float right = hasDrums ? left + std::max(6.0f, std::min((float)((double)music::BEAT / 4 * mView.wide), 14.0f)) : std::max(mView.findX(note.getEnd()), left + 5.0f);
            if (note.instrument == draft.getInstrument() && row >= 0 && row < (int)mRows.size() && mRows[(std::size_t)row] == note.key && at.x >= left - 1.0f && at.x <= right)
            {
                return i;
            }
        }
        return std::nullopt;
    }

    void MusicWindow::putNew(SongDraft& draft, int tick, int key)
    {
        const bool hasDrums = isDrums(draft);
        const int instrument = draft.getInstrument();
        const int length = hasDrums ? music::BEAT / 4 : mLength;
        CORE_ASSERT(key >= 0 && key < 128);
        std::vector<int> keys = { key };
        if (!hasDrums && mChord > 0)
        {
            keys = music::buildChord(draft.getSong().scale, key, mChord == 1 ? music::ChordKind::THREE : mChord == 2 ? music::ChordKind::FOUR : music::ChordKind::TWO);
        }
        std::vector<music::Note> notes;
        for (const int each : keys)
        {
            each < 128 ? notes.push_back({ .start = tick, .length = length, .key = each, .loud = mLoud, .instrument = instrument }) : void();
        }
        tell(draft.putNotes(notes, "Put Note", mGesture));
        if (!isPlaying() && mPlayer.open())
        {
            hear(draft);
            std::for_each(keys.begin(), keys.end(), [this, instrument](int each) { mPlayer.get().press(instrument, each, mLoud); });
            mHeldKeys = keys;
        }
        CORE_ASSERT(!keys.empty());
    }

    void MusicWindow::clickNotes(SongDraft& draft)
    {
        const ImGuiIO& io = ImGui::GetIO();
        const std::optional<std::size_t> under = findNote(draft, io.MousePos);
        const std::vector<music::Note>& notes = draft.getSong().patterns[(std::size_t)draft.getPattern()].notes;
        const int row = (int)std::floor((io.MousePos.y - mView.corner.y) / mView.tall + mView.top);
        if (row < 0 || row >= (int)mRows.size())
        {
            return;
        }
        const int key = mRows[(std::size_t)row];
        mHeld = {};
        mHeld.from = io.MousePos;
        mHeld.tick = (int)mView.findTick(io.MousePos.x);
        mHeld.key = row;
        if (under.has_value())
        {
            const music::Note note = notes[*under];
            const bool isEnd = !isDrums(draft) && io.MousePos.x > mView.findX(note.getEnd()) - EDGE && note.length * mView.wide > EDGE * 2.0;
            if (io.KeyCtrl)
            {
                std::vector<std::size_t> chosen = draft.getNotes();
                draft.isChosen(*under) ? (void)std::erase(chosen, *under) : chosen.push_back(*under);
                draft.chooseNotes(std::move(chosen));
                return;
            }
            draft.isChosen(*under) ? void() : draft.chooseNotes({ *under });
            mHeld.what = isEnd ? Hold::STRETCH : Hold::MOVE;
            mHeld.tick = isEnd ? note.length : note.start;
            mLoud = note.loud;
            mLength = note.length;
            return;
        }
        if (mIsChoosing || io.KeyCtrl)
        {
            mHeld.what = Hold::BOX;
            draft.chooseNotes({});
            return;
        }
        const int at = std::max(snap(mView.findTick(io.MousePos.x), false), 0);
        putNew(draft, at, key);
        mHeld.what = isDrums(draft) ? Hold::NOTHING : Hold::STRETCH;
        mHeld.tick = mLength;
        CORE_ASSERT(at >= 0);
        CORE_ASSERT(key >= 0);
    }

    void MusicWindow::dragNotes(SongDraft& draft)
    {
        const ImGuiIO& io = ImGui::GetIO();
        const double along = (double)(io.MousePos.x - mHeld.from.x) / mView.wide;
        const bool isFar = std::abs(io.MousePos.x - mHeld.from.x) + std::abs(io.MousePos.y - mHeld.from.y) > 4.0f;
        if (mHeld.what == Hold::STRETCH && (isFar || mHeld.movedTicks != 0))
        {
            const int step = mStep > 0 ? mStep : 10;
            const int length = std::max(snap(mHeld.tick + along, true), step);
            const int by = length - mHeld.tick - mHeld.movedTicks;
            by != 0 ? tell(draft.stretchNotes(by, mGesture)) : void();
            mHeld.movedTicks += by;
            mLength = length;
        }
        if (mHeld.what == Hold::MOVE && (isFar || mHeld.movedTicks != 0 || mHeld.movedKeys != 0))
        {
            const int row = std::clamp((int)std::floor((io.MousePos.y - mView.corner.y) / mView.tall + mView.top), 0, (int)mRows.size() - 1);
            const int keys = mRows[(std::size_t)row] - mRows[(std::size_t)std::clamp(mHeld.key, 0, (int)mRows.size() - 1)] - mHeld.movedKeys;
            const int ticks = snap(mHeld.tick + along, true) - mHeld.tick - mHeld.movedTicks;
            ticks != 0 || keys != 0 ? tell(draft.moveNotes(ticks, keys, mGesture)) : void();
            mHeld.movedTicks += ticks;
            mHeld.movedKeys += keys;
        }
        if (mHeld.what == Hold::BOX)
        {
            const ImVec2 low = { std::min(mHeld.from.x, io.MousePos.x), std::min(mHeld.from.y, io.MousePos.y) };
            const ImVec2 high = { std::max(mHeld.from.x, io.MousePos.x), std::max(mHeld.from.y, io.MousePos.y) };
            const std::vector<music::Note>& notes = draft.getSong().patterns[(std::size_t)draft.getPattern()].notes;
            std::vector<std::size_t> chosen;
            for (std::size_t i = 0; i < notes.size(); i++)
            {
                const float top = mView.corner.y + ((float)findRow(notes[i].key) - mView.top) * mView.tall;
                const bool isIn = notes[i].instrument == draft.getInstrument() && mView.findX(notes[i].start) < high.x && mView.findX(notes[i].getEnd()) > low.x && top < high.y && top + mView.tall > low.y;
                isIn ? chosen.push_back(i) : void();
            }
            draft.chooseNotes(std::move(chosen));
            ImGui::GetWindowDrawList()->AddRectFilled(low, high, IM_COL32(92, 168, 255, 40));
            ImGui::GetWindowDrawList()->AddRect(low, high, IM_COL32(92, 168, 255, 200));
        }
        CORE_ASSERT(mView.wide > 0.0);
        CORE_ASSERT(!mRows.empty());
    }

    void MusicWindow::showHovered(const SongDraft& draft)
    {
        const ImVec2 mouse = ImGui::GetIO().MousePos;
        const std::optional<std::size_t> under = findNote(draft, mouse);
        const std::vector<music::Note>& notes = draft.getSong().patterns[(std::size_t)draft.getPattern()].notes;
        if (!under.has_value())
        {
            const int row = (int)std::floor((mouse.y - mView.corner.y) / mView.tall + mView.top);
            const int at = snap(mView.findTick(mouse.x), false);
            if (!mIsChoosing && !ImGui::GetIO().KeyCtrl && row >= 0 && row < (int)mRows.size() && at >= 0)
            {
                const float y = mView.corner.y + ((float)row - mView.top) * mView.tall;
                const float wide = isDrums(draft) ? 8.0f : (float)(mLength * mView.wide);
                ImGui::GetWindowDrawList()->AddRect({ mView.findX(at), y + 1.0f }, { mView.findX(at) + wide, y + mView.tall - 2.0f }, getInstrumentColor(draft.getInstrument(), 0.7f), 2.0f);
            }
            return;
        }
        const music::Note& note = notes[*under];
        const bool isEnd = !isDrums(draft) && mouse.x > mView.findX(note.getEnd()) - EDGE && note.length * mView.wide > EDGE * 2.0;
        ImGui::SetMouseCursor(isEnd ? ImGuiMouseCursor_ResizeEW : ImGuiMouseCursor_Hand);
        std::vector<int> together;
        std::for_each(notes.begin(), notes.end(), [&note, &together](const music::Note& each) { each.start == note.start && each.instrument == note.instrument ? together.push_back(each.key) : void(); });
        const std::string chord = isDrums(draft) ? std::string() : music::nameChord(together);
        const music::DrumKind* pDrum = isDrums(draft) ? music::findDrum(note.key) : nullptr;
        ImGui::SetTooltip("%s%s%s", pDrum != nullptr ? pDrum->pName : music::getKeyName(note.key).c_str(), chord.empty() ? "" : ", in the chord ", chord.c_str());
        CORE_ASSERT(*under < notes.size());
        CORE_ASSERT(note.length > 0);
    }

    void MusicWindow::drawNotes(SongDraft& draft)
    {
        if (draft.getPattern() < 0 || draft.getInstrument() < 0)
        {
            ImGui::TextDisabled(draft.getInstrument() < 0 ? "Add an instrument on the left" : "Press + for a pattern to put notes in");
            return;
        }
        drawNotesBar(draft);
        listRows(draft);
        const ImVec2 at = ImGui::GetCursorScreenPos();
        const ImVec2 room = ImGui::GetContentRegionAvail();
        if (room.x < NAMES_WIDE + 40.0f || room.y < RULER + LOUD_TALL + 30.0f)
        {
            return;
        }
        mView.corner = { at.x + NAMES_WIDE, at.y + RULER };
        mView.size = { room.x - NAMES_WIDE, room.y - RULER - LOUD_TALL };
        moveView(draft);
        drawRows(draft);
        drawGrid(draft);
        ImGui::SetCursorScreenPos(mView.corner);
        ImGui::InvisibleButton("##notes", mView.size, ImGuiButtonFlags_MouseButtonLeft | ImGuiButtonFlags_MouseButtonRight);
        const bool isHovered = ImGui::IsItemHovered();
        const bool isActive = ImGui::IsItemActive();
        ImGui::IsItemClicked(ImGuiMouseButton_Left) ? clickNotes(draft) : void();
        isActive && ImGui::IsMouseDown(ImGuiMouseButton_Left) ? dragNotes(draft) : void();
        if (isActive && ImGui::IsMouseDown(ImGuiMouseButton_Right))
        {
            const std::optional<std::size_t> under = findNote(draft, ImGui::GetIO().MousePos);
            under.has_value() ? draft.chooseNotes({ *under }) : void();
            under.has_value() ? tell(draft.removeNotes()) : void();
        }
        if (!isActive && !mHeldKeys.empty())
        {
            std::for_each(mHeldKeys.begin(), mHeldKeys.end(), [this, &draft](int key) { mPlayer.get().letGo(draft.getInstrument(), key); });
            mHeldKeys.clear();
        }
        ImDrawList* pList = ImGui::GetWindowDrawList();
        pList->PushClipRect(mView.corner, { mView.corner.x + mView.size.x, mView.corner.y + mView.size.y }, true);
        const std::vector<music::Note>& notes = draft.getSong().patterns[(std::size_t)draft.getPattern()].notes;
        for (const bool isGhost : { true, false })
        {
            for (std::size_t i = 0; i < notes.size(); i++)
            {
                const bool isOther = notes[i].instrument != draft.getInstrument();
                const bool isShown = isOther == isGhost && !(isOther && isDrums(draft));
                isShown ? drawNote(draft, i, isGhost) : void();
            }
        }
        const music::Place place = mPlayer.get().getPlace();
        const float now = mView.findX(place.tick);
        place.isPlaying && mIsPattern && mpHeard == nullptr ? pList->AddLine({ now, mView.corner.y }, { now, mView.corner.y + mView.size.y }, ImGui::GetColorU32(PLAYING_COLOR), 2.0f) : void();
        isHovered && !isActive ? showHovered(draft) : void();
        pList->PopClipRect();
        drawKeys(draft, at);
        drawLoudness(draft, { mView.corner.x, mView.corner.y + mView.size.y + 2.0f }, { mView.size.x, LOUD_TALL - 2.0f });
        CORE_ASSERT(mView.size.x > 0.0f);
        CORE_ASSERT(mView.size.y > 0.0f);
    }

    // The keys on the left can be played with the mouse
    void MusicWindow::drawKeys(SongDraft& draft, ImVec2 corner)
    {
        CORE_ASSERT(!mRows.empty());
        ImGui::SetCursorScreenPos({ corner.x, mView.corner.y });
        ImGui::InvisibleButton("##keys", { NAMES_WIDE - 2.0f, mView.size.y });
        const int row = (int)std::floor((ImGui::GetIO().MousePos.y - mView.corner.y) / mView.tall + mView.top);
        const int key = ImGui::IsItemActive() && row >= 0 && row < (int)mRows.size() ? mRows[(std::size_t)row] : -1;
        const bool isSame = !mHeldKeys.empty() && mHeldKeys.front() == key;
        if (key >= 0 && !isSame && mPlayer.open())
        {
            hear(draft);
            std::for_each(mHeldKeys.begin(), mHeldKeys.end(), [this, &draft](int each) { mPlayer.get().letGo(draft.getInstrument(), each); });
            mPlayer.get().press(draft.getInstrument(), key, 0.8f);
            mHeldKeys = { key };
        }
        CORE_ASSERT(key < 128);
    }
}
