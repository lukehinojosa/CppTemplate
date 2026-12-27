#include <algorithm>
#include <array>
#include <cmath>

#include <IconsFontAwesome6.h>
#include <imgui_internal.h>

#include <core/Assert.h>
#include <music/Harmony.h>
#include <music/Sounds.h>

#include "Look.h"
#include "MusicLook.h"
#include "MusicWindow.h"
#include "editor/Editor.h"

// Playing notes in: with the space bar, the letters or a MIDI keyboard, and what's made of that
namespace editor
{
    namespace
    {
        constexpr int SPACE = -1; // Which key it was, apart from the letters
        constexpr int MIDI = 1000; // And from here on those of a MIDI keyboard

        // The white keys of a piano, or the steps of a scale, then the black ones between them
        constexpr std::array<ImGuiKey, 10> WHITE = { ImGuiKey_A, ImGuiKey_S, ImGuiKey_D, ImGuiKey_F, ImGuiKey_G, ImGuiKey_H, ImGuiKey_J, ImGuiKey_K, ImGuiKey_L, ImGuiKey_Semicolon };
        constexpr std::array<int, 10> WHITE_STEPS = { 0, 2, 4, 5, 7, 9, 11, 12, 14, 16 };
        constexpr std::array<std::pair<ImGuiKey, int>, 7> BLACK = { { { ImGuiKey_W, 1 }, { ImGuiKey_E, 3 }, { ImGuiKey_T, 6 }, { ImGuiKey_Y, 8 }, { ImGuiKey_U, 10 }, { ImGuiKey_O, 13 }, { ImGuiKey_P, 15 } } };

        bool hasNotes(const SongDraft& draft)
        {
            const int pattern = draft.getPattern();
            return pattern >= 0 && !draft.getSong().patterns[(std::size_t)pattern].notes.empty();
        }
    }

    void MusicWindow::startTapping(bool isReady)
    {
        SongDraft* pDraft = getDraft();
        if (!isReady || pDraft == nullptr || pDraft->getInstrument() < 0)
        {
            tell(Done::failure("add an instrument first"));
            return;
        }
        if (pDraft->getPattern() < 0)
        {
            (void)pDraft->addPattern({}, 2);
        }
        stop();
        const bool hadClick = mTapping.hasClick;
        mTapping = {};
        mTapping.hasClick = hadClick;
        mTapping.stage = Tapping::Stage::READY;
        mTapping.isOver = hasNotes(*pDraft);
        const music::SoundKind* pKind = music::findSound(pDraft->getSong().instruments[(std::size_t)pDraft->getInstrument()].sound);
        mTapping.key = isDrums(*pDraft) ? 38 : pKind != nullptr ? music::findFitting(pDraft->getSong().scale, (pKind->low + pKind->high) / 2) : 60;
        mPlayer.open() ? hear(*pDraft) : tell(Done::failure("there's nothing to hear it with on this computer, but it can be tapped all the same"));
        CORE_ASSERT(mTapping.stage == Tapping::Stage::READY);
    }

    // With the click it begins after a bar of counting. Without one it begins with the first tap.
    void MusicWindow::goTapping()
    {
        CORE_ASSERT(mTapping.stage != Tapping::Stage::OFF);
        const SongDraft* pDraft = getDraft();
        if (pDraft == nullptr)
        {
            return;
        }
        mTapping.taps.clear();
        mTapping.held.clear();
        mTapping.meant = {};
        mTapping.stage = Tapping::Stage::GOING;
        mTapping.isOver = mTapping.isOver && mTapping.hasClick;
        mTapping.zero = 1e18;
        mTapping.isZeroKnown = !mTapping.hasClick;
        if (mTapping.hasClick && mPlayer.open())
        {
            hear(*pDraft);
            mPlayer.get().setIntensity(1.0f);
            mPlayer.get().setClick(true);
            mPlayer.get().setRound(true);
            mPlayer.get().play(0, 1);
        }
        CORE_ASSERT(mTapping.taps.empty());
    }

    // The song's own place only moves in small jumps, so the clock goes by the earliest it was seen anywhere
    void MusicWindow::updateClock()
    {
        const music::Place place = mPlayer.get().getPlace();
        const SongDraft* pDraft = getDraft();
        if (mTapping.stage != Tapping::Stage::GOING || mTapping.isZeroKnown || !place.isPlaying || pDraft == nullptr)
        {
            return;
        }
        CORE_ASSERT(mTapping.hasClick);
        if (place.tick < 0.0)
        {
            mTapping.zero = std::min(mTapping.zero, ImGui::GetTime() - place.tick * pDraft->getSong().getSecondsPerTick());
            return;
        }
        mTapping.isZeroKnown = mTapping.zero < 1e17;
        CORE_ASSERT(mTapping.isZeroKnown);
    }

    void MusicWindow::cancelTapping()
    {
        if (mTapping.stage == Tapping::Stage::OFF)
        {
            return;
        }
        stop();
        mPlayer.get().setClick(mHasClick);
        mPlayer.get().letGoAll();
        mPlayer.get().setIntensity(mIntensity);
        mPlayer.get().setRound(mIsRound);
        mTapping.stage = Tapping::Stage::OFF;
        mSounding.clear();
        CORE_ASSERT(mSounding.empty());
    }

    void MusicWindow::finishTapping()
    {
        SongDraft* pDraft = getDraft();
        CORE_ASSERT(mTapping.stage == Tapping::Stage::GOING);
        stop();
        mPlayer.get().setClick(mHasClick);
        if (pDraft == nullptr || mTapping.taps.empty())
        {
            tell(Done::failure("nothing was played"));
            mTapping.stage = Tapping::Stage::READY;
            return;
        }
        for (const std::pair<const int, std::size_t>& each : mTapping.held)
        {
            music::Tap& tap = mTapping.taps[each.second];
            tap.length = std::max(ImGui::GetTime() - mTapping.zero - tap.at, 0.05);
        }
        mTapping.held.clear();
        mTapping.stage = Tapping::Stage::DONE;
        mTapping.gesture = mGesture + 1000000; // One step to undo, however often it's lined up again
        mTapping.before = pDraft->getSong();
        mTapping.pattern = pDraft->getPattern();
        mTapping.speed = 1.0f;
        lineUpTaps(*pDraft);
        CORE_ASSERT(mTapping.held.empty());
    }

    void MusicWindow::lineUpTaps(SongDraft& draft)
    {
        const music::Song& before = mTapping.before;
        const bool isFirst = std::all_of(before.patterns.begin(), before.patterns.end(), [](const music::Pattern& pattern) { return pattern.notes.empty(); });
        music::TimingWish wish{ .meter = before.meter, .busy = mTapping.busy, .canSwing = isFirst, .swing = before.swing, .speed = mTapping.speed };
        wish.tempo = mTapping.hasClick ? std::optional<float>(before.tempo) : std::nullopt;
        mTapping.meant = music::findMeant(mTapping.taps, wish);
        draft.choosePattern(mTapping.pattern);
        tell(draft.putMeant(before, mTapping.meant, draft.getInstrument(), mTapping.isOver, mTapping.gesture));
        mView.isAll = true;
        CORE_ASSERT(mTapping.stage == Tapping::Stage::DONE);
        CORE_ASSERT(mTapping.meant.tempo > 0.0f);
    }

    void MusicWindow::noteDown(SongDraft& draft, int key, float loud, double ago)
    {
        constexpr double EARLY = 0.25; // Seconds before the first beat that still count
        const int which = key == SPACE ? mTapping.key : key >= MIDI ? key - MIDI : findTypedKey(draft, key);
        const int instrument = draft.getInstrument();
        if (instrument < 0 || which < 0 || which > 127)
        {
            return;
        }
        if (mTapping.stage == Tapping::Stage::OFF && !mPlayer.isOpen() && mPlayer.open())
        {
            hear(draft);
        }
        mPlayer.get().press(instrument, which, loud);
        mSounding[key] = which;
        if (mTapping.stage == Tapping::Stage::READY && !mTapping.hasClick)
        {
            goTapping();
        }
        if (mTapping.stage != Tapping::Stage::GOING)
        {
            return;
        }
        const double now = ImGui::GetTime() - ago;
        mTapping.zero = !mTapping.hasClick && mTapping.taps.empty() ? now : mTapping.zero;
        if (now < mTapping.zero - EARLY)
        {
            return; // While it's counting in
        }
        mTapping.held[key] = mTapping.taps.size();
        mTapping.taps.push_back({ .at = now - mTapping.zero, .length = 0.1, .key = which, .loud = loud });
        CORE_ASSERT(!mTapping.taps.empty());
    }

    void MusicWindow::noteUp(const SongDraft& draft, int key, double ago)
    {
        const auto it = mSounding.find(key);
        if (it == mSounding.end())
        {
            return;
        }
        draft.getInstrument() >= 0 ? mPlayer.get().letGo(draft.getInstrument(), it->second) : void();
        mSounding.erase(it);
        const auto held = mTapping.held.find(key);
        if (mTapping.stage == Tapping::Stage::GOING && held != mTapping.held.end())
        {
            CORE_ASSERT(held->second < mTapping.taps.size());
            music::Tap& tap = mTapping.taps[held->second];
            tap.length = std::max(ImGui::GetTime() - ago - mTapping.zero - tap.at, 0.03);
            mTapping.held.erase(held);
        }
        CORE_ASSERT(!mSounding.contains(key));
    }

    int MusicWindow::findTypedKey(const SongDraft& draft, int place) const
    {
        if (isDrums(draft))
        {
            const std::span<const music::DrumKind> drums = music::listDrums();
            const auto it = std::find_if(drums.begin(), drums.end(), [place](const music::DrumKind& drum) { return ImGuiKey_A + (drum.typed - 'a') == place; });
            return it != drums.end() ? it->key : -1;
        }
        const music::Song& song = draft.getSong();
        const music::SoundKind* pKind = draft.getInstrument() >= 0 ? music::findSound(song.instruments[(std::size_t)draft.getInstrument()].sound) : nullptr;
        const int middle = pKind != nullptr ? (pKind->low + pKind->high) / 2 / 12 * 12 : 60;
        const int home = middle + mOctave * 12;
        const auto white = std::find(WHITE.begin(), WHITE.end(), (ImGuiKey)place);
        CORE_ASSERT(home % 12 == 0);
        if (!song.scale.kind.empty()) // Then none of them can be wrong
        {
            return white != WHITE.end() ? music::climb(song.scale, home + song.scale.root, (int)(white - WHITE.begin())) : -1;
        }
        const auto black = std::find_if(BLACK.begin(), BLACK.end(), [place](const std::pair<ImGuiKey, int>& each) { return each.first == place; });
        return white != WHITE.end() ? home + WHITE_STEPS[(std::size_t)(white - WHITE.begin())] : black != BLACK.end() ? home + black->second : -1;
    }

    void MusicWindow::readPlaying(SongDraft& draft)
    {
        const bool isTapping = mTapping.stage == Tapping::Stage::READY || mTapping.stage == Tapping::Stage::GOING;
        const ImGuiIO& io = ImGui::GetIO();
        const bool isPlain = !io.KeyCtrl && !io.KeyAlt && !io.KeySuper;
        CORE_ASSERT(!io.WantTextInput);
        for (int key = ImGuiKey_A; key <= ImGuiKey_Z; key++)
        {
            isPlain && ImGui::IsKeyPressed((ImGuiKey)key, false) ? noteDown(draft, key, 0.8f, 0.0) : void();
            ImGui::IsKeyReleased((ImGuiKey)key) ? noteUp(draft, key, 0.0) : void();
        }
        isPlain && ImGui::IsKeyPressed(ImGuiKey_Semicolon, false) ? noteDown(draft, ImGuiKey_Semicolon, 0.8f, 0.0) : void();
        ImGui::IsKeyReleased(ImGuiKey_Semicolon) ? noteUp(draft, ImGuiKey_Semicolon, 0.0) : void();
        ImGui::IsKeyReleased(ImGuiKey_Space) ? noteUp(draft, SPACE, 0.0) : void();
        if (!isTapping)
        {
            return;
        }
        if (isPlain && ImGui::IsKeyPressed(ImGuiKey_Space, false))
        {
            mTapping.stage == Tapping::Stage::READY && mTapping.hasClick ? goTapping() : noteDown(draft, SPACE, 0.8f, 0.0);
        }
        if (mTapping.stage == Tapping::Stage::GOING && ImGui::IsKeyPressed(ImGuiKey_Enter, false))
        {
            finishTapping();
        }
        ImGui::IsKeyPressed(ImGuiKey_Escape, false) ? cancelTapping() : void();
        CORE_ASSERT(mSounding.size() < 1000);
    }

    void MusicWindow::readMidi(SongDraft& draft)
    {
        constexpr float OFTEN = 1.5f; // Seconds between looking for ones that were plugged in
        if (!mHasMidi)
        {
            return;
        }
        mSinceMidi += ImGui::GetIO().DeltaTime;
        if (mSinceMidi > OFTEN)
        {
            mSinceMidi = 0.0f;
            mpMidi != nullptr ? mpMidi->look() : (void)(mpMidi = std::make_unique<music::MidiInput>());
        }
        mPresses.clear();
        mpMidi->read(mPresses);
        for (const music::MidiPress& press : mPresses)
        {
            press.isDown ? noteDown(draft, MIDI + press.key, press.loud, press.ago) : noteUp(draft, MIDI + press.key, press.ago);
        }
        CORE_ASSERT(mpMidi != nullptr);
    }

    void MusicWindow::drawTapping(SongDraft& draft)
    {
        const bool isDone = mTapping.stage == Tapping::Stage::DONE;
        ImGui::PushFont(nullptr, ImGui::GetStyle().FontSizeBase * 1.3f);
        ImGui::TextUnformatted(isDone ? "Is this what you meant?" : isDrums(draft) ? "Tap your beat" : "Play your tune");
        ImGui::PopFont();
        ImGui::PushTextWrapPos(0.0f);
        if (isDone)
        {
            ImGui::TextUnformatted(mTapping.meant.says.c_str());
        }
        else
        {
            const bool isGoing = mTapping.stage == Tapping::Stage::GOING;
            const bool isCounting = isGoing && mTapping.hasClick && ImGui::GetTime() < mTapping.zero;
            const char* pGoing = isCounting ? "Listen to one bar of clicks, then come in." : "Go on for as long as you like. Enter ends it.";
            ImGui::TextDisabled("%s", isGoing ? pGoing : mTapping.hasClick ? "Press Space to start. It counts one bar, then you tap along with the click. Enter ends it." : "Press Space as you hear it in your head. Your speed is found from how you tap. Enter ends it.");
            ImGui::TextDisabled(isDrums(draft) ? "A is the kick, S the snare, D and F the hats, G a clap. A MIDI keyboard works too." : "The letters from A to L play other notes, as does a MIDI keyboard. Hold them for long ones.");
        }
        ImGui::PopTextWrapPos();
        drawTappingButtons(draft);
        drawTaps(draft, ImGui::GetContentRegionAvail());
        CORE_ASSERT(mTapping.stage != Tapping::Stage::OFF || mTapping.held.empty());
        CORE_ASSERT(ImGui::GetCurrentContext() != nullptr);
    }

    // What it was taken for can be changed until it's right
    void MusicWindow::drawTapped(SongDraft& draft)
    {
        const float half = (ImGui::GetContentRegionAvail().x - ImGui::GetStyle().ItemSpacing.x) * 0.5f;
        ImGui::BeginChild("##sliders", { half, ImGui::GetFrameHeight() });
        drawSlider("##busy", "Simpler  /  Busier", mTapping.busy, 0.0f, 1.0f, "Whether it's thought to be plain beats played in a hurry, or quick notes") ? lineUpTaps(draft) : void();
        ImGui::EndChild();
        ImGui::SameLine();
        ImGui::BeginChild("##tightness", { half, ImGui::GetFrameHeight() });
        const music::Pattern& pattern = draft.getSong().patterns[(std::size_t)draft.getPattern()];
        float tight = pattern.tight;
        drawSlider("##tight", "As Played  /  On the Beat", tight, 0.0f, 1.0f, "How much of your own timing is left. All the way to the right is exactly on the beat.") ? tell(draft.setPattern(draft.getPattern(), pattern.name, pattern.bars, tight, mTapping.gesture)) : void();
        ImGui::EndChild();
        const bool isHeard = isPlaying();
        ImGui::Button(isHeard ? ICON_FA_STOP "  Stop###hear" : ICON_FA_PLAY "  Hear It###hear") ? (isHeard ? stop() : tell(play(true))) : void();
        ImGui::SameLine();
        ImGui::Button(ICON_FA_CHECK "  Keep It") ? cancelTapping() : void();
        ImGui::SameLine();
        if (ImGui::Button("Try Again") && mTapping.stage == Tapping::Stage::DONE)
        {
            draft.getUndoName() == "Play In" ? (void)draft.undo() : void();
            startTapping(true);
        }
        if (!mTapping.hasClick && mTapping.stage == Tapping::Stage::DONE)
        {
            ImGui::SameLine();
            const bool isSlower = ImGui::Button("Half as Fast");
            drawHelp("The same beat, counted at half the speed");
            ImGui::SameLine();
            const bool isFaster = ImGui::Button("Twice as Fast");
            mTapping.speed *= isSlower ? 0.5f : isFaster ? 2.0f : 1.0f;
            isSlower || isFaster ? lineUpTaps(draft) : void();
        }
        CORE_ASSERT(mTapping.speed > 0.0f);
        CORE_ASSERT(mTapping.stage != Tapping::Stage::GOING);
    }

    void MusicWindow::drawTappingButtons(SongDraft& draft)
    {
        CORE_ASSERT(mTapping.stage != Tapping::Stage::OFF);
        if (mTapping.stage == Tapping::Stage::DONE)
        {
            drawTapped(draft);
            return;
        }
        const bool isGoing = mTapping.stage == Tapping::Stage::GOING;
        ImGui::BeginDisabled(isGoing);
        mTapping.hasClick = drawToggle("With a Click", mTapping.hasClick, "At the song's own speed") || mTapping.hasClick;
        ImGui::SameLine(0.0f, 2.0f);
        mTapping.hasClick = !drawToggle("My Own Speed", !mTapping.hasClick, "Just tap, and the speed is found from that") && mTapping.hasClick;
        if (hasNotes(draft) && mTapping.hasClick)
        {
            ImGui::SameLine();
            mTapping.isOver = drawToggle("Over What's There", mTapping.isOver, "The pattern goes round, and what you play is added to it. Off, it takes the place of what this instrument plays in it.") != mTapping.isOver;
        }
        if (isDrums(draft))
        {
            const music::DrumKind* pDrum = music::findDrum(mTapping.key);
            ImGui::SameLine();
            ImGui::SetNextItemWidth(150.0f);
            if (ImGui::BeginCombo("##space", (std::string("Space: ") + (pDrum != nullptr ? pDrum->pName : "")).c_str()))
            {
                for (const music::DrumKind& drum : music::listDrums())
                {
                    mTapping.key = ImGui::Selectable(drum.pName, drum.key == mTapping.key) ? drum.key : mTapping.key;
                }
                ImGui::EndCombo();
            }
        }
        ImGui::EndDisabled();
        ImGui::SameLine();
        if (ImGui::Button(isGoing ? ICON_FA_STOP "  Done###go" : ICON_FA_CIRCLE "  Start###go"))
        {
            isGoing ? finishTapping() : goTapping();
        }
        ImGui::SameLine();
        ImGui::Button("Cancel") ? cancelTapping() : void();
    }

    // As it was tapped above, and what it was taken for below
    void MusicWindow::drawTaps(const SongDraft& draft, ImVec2 size)
    {
        const ImVec2 at = ImGui::GetCursorScreenPos();
        ImDrawList* pList = ImGui::GetWindowDrawList();
        if (size.x < 40.0f || size.y < 40.0f)
        {
            return;
        }
        pList->PushClipRect(at, { at.x + size.x, at.y + size.y }, true);
        pList->AddRectFilled(at, { at.x + size.x, at.y + size.y }, ImGui::GetColorU32(ImGuiCol_FrameBg), 3.0f);
        const bool isDone = mTapping.stage == Tapping::Stage::DONE;
        const music::Meter& meter = draft.getSong().meter;
        const double beat = 60.0 / (isDone ? mTapping.meant.tempo : draft.getSong().tempo);
        const double end = isDone ? mTapping.meant.bars * meter.beats * beat : std::max(mTapping.stage == Tapping::Stage::GOING && mTapping.zero < 1e17 ? ImGui::GetTime() - mTapping.zero : 0.0, meter.beats * 2 * beat);
        const double from = isDone ? 0.0 : std::max(end - meter.beats * 4 * beat, 0.0);
        const double wide = (size.x - 24.0) / std::max(end - from, 0.1);
        const auto findX = [&at, from, wide](double seconds) { return at.x + 12.0f + (float)((seconds - from) * wide); };
        for (int i = (int)(from / beat); i * beat <= end + 0.001 && (isDone || mTapping.hasClick); i++)
        {
            pList->AddRectFilled({ findX(i * beat), at.y }, { findX(i * beat) + (i % meter.beats == 0 ? 2.0f : 1.0f), at.y + size.y }, ImGui::GetColorU32(ImGuiCol_Border));
        }
        const float high = at.y + size.y * 0.3f;
        const float low = at.y + size.y * 0.68f;
        const ImU32 played = IM_COL32(240, 158, 92, 255);
        const ImU32 meant = IM_COL32(92, 168, 255, 255);
        if (isDone)
        {
            const double perTick = beat / music::BEAT;
            for (const music::Note& note : mTapping.meant.notes)
            {
                const float x = findX((note.start + note.late) * perTick);
                const float to = findX(mTapping.meant.swing.move(note.start) * perTick);
                pList->AddLine({ x, high }, { to, low }, ImGui::GetColorU32(ImGuiCol_TextDisabled));
                pList->AddCircleFilled({ x, high }, 5.0f, played);
                pList->AddRectFilled({ to - 4.0f, low - 10.0f }, { to + 4.0f, low + 10.0f }, meant, 2.0f);
            }
            pList->AddText({ at.x + 12.0f, at.y + 6.0f }, ImGui::GetColorU32(ImGuiCol_TextDisabled), "As you played it");
            pList->AddText({ at.x + 12.0f, at.y + size.y - ImGui::GetTextLineHeight() - 6.0f }, ImGui::GetColorU32(ImGuiCol_TextDisabled), "On the beat");
        }
        for (std::size_t i = 0; i < mTapping.taps.size() && !isDone; i++)
        {
            pList->AddCircleFilled({ findX(mTapping.taps[i].at), high }, 6.0f, played);
        }
        const double now = ImGui::GetTime() - mTapping.zero;
        if (mTapping.stage == Tapping::Stage::GOING && mTapping.hasClick && now < 0.0 && now > -100.0)
        {
            const std::string count = std::to_string(meter.beats - std::min((int)(-now / beat), meter.beats - 1));
            ImGui::PushFont(nullptr, ImGui::GetStyle().FontSizeBase * 3.0f);
            pList->AddText({ at.x + size.x * 0.5f, at.y + size.y * 0.35f }, ImGui::GetColorU32(ImGuiCol_Text), count.c_str());
            ImGui::PopFont();
        }
        pList->PopClipRect();
        ImGui::Dummy(size);
        CORE_ASSERT(beat > 0.0);
        CORE_ASSERT(wide > 0.0);
    }
}
