#include "MusicWindow.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <utility>

#include <IconsFontAwesome6.h>
#include <imgui_internal.h>
#include <misc/cpp/imgui_stdlib.h>

#include <core/Assert.h>
#include <music/Sounds.h>

#include "Files.h"
#include "Look.h"
#include "MusicLook.h"
#include "Text.h"
#include "editor/Editor.h"

// The window as a whole: its tabs, what plays the song, and its keys
namespace editor
{
    namespace
    {
        constexpr float TO_FILE = 212.0f; // As wide as the buttons beside the tabs
        constexpr float INSTRUMENTS_WIDE = 218.0f;
        constexpr float PANEL_WIDE = 236.0f;
        constexpr float TIMING_WIDE = 370.0f;

        [[nodiscard]] bool isPressed(ImGuiKeyChord keys, bool isRepeated = false)
        {
            CORE_ASSERT(keys != 0);
            return ImGui::Shortcut(keys, ImGuiInputFlags_RouteFocused | (isRepeated ? ImGuiInputFlags_Repeat : ImGuiInputFlags_None));
        }

        struct MeterChoice
        {
            const char* pLabel = "";
            music::Meter meter{};
        };

        constexpr std::array<MeterChoice, 9> METERS = { {
            { "4 beats to a bar", { 4, 2 } }, { "3 beats, a waltz", { 3, 2 } }, { "2 beats, a march", { 2, 2 } }, { "5 beats", { 5, 2 } }, { "6 beats", { 6, 2 } }, { "7 beats", { 7, 2 } },
            { "2 beats of three, a jig", { 2, 3 } }, { "3 beats of three", { 3, 3 } }, { "4 beats of three, a slow blues", { 4, 3 } },
        } };
    }

    ImU32 getInstrumentColor(int instrument, float strength)
    {
        constexpr std::array<ImVec4, 10> COLORS = { {
            { 0.36f, 0.66f, 1.00f, 1.0f }, { 0.47f, 0.84f, 0.55f, 1.0f }, { 0.94f, 0.62f, 0.36f, 1.0f }, { 0.81f, 0.53f, 0.94f, 1.0f }, { 0.93f, 0.46f, 0.57f, 1.0f },
            { 0.40f, 0.82f, 0.84f, 1.0f }, { 0.91f, 0.80f, 0.38f, 1.0f }, { 0.62f, 0.62f, 0.95f, 1.0f }, { 0.70f, 0.80f, 0.42f, 1.0f }, { 0.90f, 0.60f, 0.80f, 1.0f },
        } };
        ImVec4 color = COLORS[(std::size_t)std::max(instrument, 0) % COLORS.size()];
        CORE_ASSERT(strength >= 0.0f && strength <= 1.0f);
        color.w = strength;
        return ImGui::GetColorU32(color);
    }

    void drawHelp(const char* pHelp)
    {
        if (ImGui::IsItemHovered(ImGuiHoveredFlags_ForTooltip | ImGuiHoveredFlags_AllowWhenDisabled))
        {
            CORE_ASSERT(pHelp != nullptr);
            ImGui::SetTooltip("%s", pHelp);
        }
    }

    bool drawToggle(const char* pLabel, bool isOn, const char* pHelp)
    {
        ImGui::PushStyleColor(ImGuiCol_Button, isOn ? PRESSED_COLOR : ImGui::GetStyleColorVec4(ImGuiCol_FrameBg));
        const bool isClicked = ImGui::Button(pLabel);
        ImGui::PopStyleColor();
        CORE_ASSERT(pLabel != nullptr);
        drawHelp(pHelp);
        return isClicked;
    }

    bool drawSlider(const char* pName, const char* pLabel, float& value, float low, float high, const char* pHelp, bool isPercent)
    {
        const float times = isPercent ? 100.0f : 1.0f;
        float shown = value * times;
        CORE_ASSERT(low < high);
        ImGui::SetNextItemWidth(-1.0f);
        const bool isChanged = ImGui::SliderFloat(pName, &shown, low * times, high * times, pLabel, ImGuiSliderFlags_AlwaysClamp);
        value = isChanged ? shown / times : value;
        drawHelp(pHelp);
        CORE_ASSERT(std::isfinite(value));
        return isChanged;
    }

    MusicWindow::MusicWindow() : Window(TITLE, "Create/Music Maker", "For making music by drawing notes, playing them or tapping a beat, that follows what happens in the game.")
    {
        mBeside = "Scene";
    }

    SongFiles& MusicWindow::getSongs() const
    {
        return getEditor().getSongs();
    }

    SongDraft* MusicWindow::getDraft() const
    {
        Open* pSong = getSongs().getShown();
        return pSong != nullptr ? &pSong->draft : nullptr;
    }

    void MusicWindow::useLater(const std::string& command, const std::vector<std::pair<std::string, core::Data>>& values)
    {
        core::Data given = core::Data::makeGroup();
        std::for_each(values.begin(), values.end(), [&given](const std::pair<std::string, core::Data>& value) { given.set(value.first, value.second); });
        CORE_ASSERT(getEditor().getCommands().find(command) != nullptr);
        mLater.emplace_back([this, command, given]() { getEditor().use(command, given); });
    }

    void MusicWindow::tell(const Done& done)
    {
        constexpr float SECONDS = 4.0f;
        if (!done.isOk())
        {
            CORE_ASSERT(!done.getError().empty());
            mTold = startLarge(done.getError());
            mToldFor = SECONDS;
        }
    }

    void MusicWindow::startNew(const std::string& name)
    {
        cancelTapping();
        stop();
        mIsStarting = true;
        mNewName = name;
        CORE_ASSERT(mIsStarting);
    }

    bool MusicWindow::hasKeys(int shortcut) const
    {
        constexpr std::array<int, 10> OWN = { ImGuiMod_Ctrl | ImGuiKey_Z, ImGuiMod_Ctrl | ImGuiKey_Y, ImGuiMod_Ctrl | ImGuiMod_Shift | ImGuiKey_Z, ImGuiMod_Ctrl | ImGuiKey_S, ImGuiMod_Ctrl | ImGuiKey_X, ImGuiMod_Ctrl | ImGuiKey_C, ImGuiMod_Ctrl | ImGuiKey_V, ImGuiMod_Ctrl | ImGuiKey_A, ImGuiMod_Ctrl | ImGuiKey_D, ImGuiKey_Delete };
        const int key = shortcut & ~ImGuiMod_Mask_;
        const bool isLetter = (shortcut & ImGuiMod_Mask_) == 0 && ((key >= ImGuiKey_A && key <= ImGuiKey_Z) || key == ImGuiKey_Space);
        CORE_ASSERT(shortcut != 0);
        return getSongs().getShown() != nullptr && !mIsStarting && (isLetter || std::find(OWN.begin(), OWN.end(), shortcut) != OWN.end());
    }

    void MusicWindow::onSave(core::Data& data) const
    {
        CORE_ASSERT(data.isGroup());
        data.set("pattern", mIsPattern);
        data.set("round", mIsRound);
        data.set("step", mStep);
        CORE_ASSERT(data.has("round"));
    }

    void MusicWindow::onLoad(const core::Data& data)
    {
        CORE_ASSERT(mTapping.stage == Tapping::Stage::OFF);
        mIsPattern = data.get("pattern").getFlag(true);
        mIsRound = data.get("round").getFlag(true);
        mStep = (int)std::clamp<std::int64_t>(data.get("step").getWhole(mStep), 0, music::BEAT);
    }

    bool MusicWindow::isDrums(const SongDraft& draft) const
    {
        const int which = draft.getInstrument();
        const music::SoundKind* pKind = which >= 0 ? music::findSound(draft.getSong().instruments[(std::size_t)which].sound) : nullptr;
        return pKind != nullptr && pKind->isDrums;
    }

    void MusicWindow::hear(const SongDraft& draft)
    {
        CORE_ASSERT(mAlone < 1000);
        const std::string path = getSongs().getShown() != nullptr ? getSongs().getShown()->path : std::string();
        const bool isTapping = mTapping.stage == Tapping::Stage::GOING && !mTapping.isOver;
        const int pattern = mIsPattern || mTapping.stage != Tapping::Stage::OFF ? draft.getPattern() : -1;
        const int key = pattern + (isTapping ? 100000 : 0) + (mAlone + 1) * 1000000;
        if (mHeard == path && mHeardVersion == draft.getVersion() && mHeardPattern == key)
        {
            return;
        }
        music::Song song = draft.getSong();
        for (std::size_t i = 0; i < song.instruments.size() && mAlone >= 0; i++)
        {
            song.instruments[i].isOff = (int)i != mAlone;
        }
        if (isTapping) // Only the click
        {
            song.blocks.clear();
            song.parts.clear();
        }
        mPlayer.setFolder(getEditor().getFiles().getFolder());
        mPlayer.setSong(song, isTapping ? -1 : pattern);
        mHeard = path;
        mHeardVersion = draft.getVersion();
        mHeardPattern = key;
        CORE_ASSERT(mPlayer.get().hasScore());
    }

    MusicWindow::Done MusicWindow::play(bool isPattern, int bar)
    {
        const SongDraft* pDraft = getDraft();
        if (pDraft == nullptr || (isPattern && pDraft->getPattern() < 0))
        {
            return Done::failure(pDraft == nullptr ? "no song is open" : "it has no patterns");
        }
        if (!isPattern && pDraft->getSong().blocks.empty())
        {
            return Done::failure("the song is empty. Click in the row of patterns below to put some there");
        }
        if (!mPlayer.open())
        {
            return Done::failure("there's nothing to hear it with on this computer");
        }
        mpHeard = nullptr;
        mIsPattern = isPattern;
        hear(*pDraft);
        mPlayer.get().setIntensity(mIntensity);
        mPlayer.get().setClick(mHasClick);
        mPlayer.get().setRound(mIsRound);
        mPlayer.get().play(bar);
        CORE_ASSERT(mPlayer.isOpen());
        return true;
    }

    void MusicWindow::stop()
    {
        mPlayer.get().stop();
        mpHeard = nullptr;
        CORE_ASSERT(mpHeard == nullptr);
    }

    void MusicWindow::onUpdate(float dt)
    {
        CORE_ASSERT(dt >= 0.0f);
        mToldFor = std::max(0.0f, mToldFor - dt);
        mPlayer.update(dt);
        const SongDraft* pDraft = getDraft();
        if (!mPlayer.isOpen())
        {
            return;
        }
        if (!isOpen() || getEditor().getProject() == nullptr)
        {
            cancelTapping();
            stop();
            mPlayer.close();
            mTimesDrawn = 0;
            return;
        }
        if (mpHeard == nullptr && pDraft != nullptr)
        {
            const std::string path = getSongs().getShown()->path;
            path != mHeard && !mHeard.empty() && isPlaying() ? stop() : void();
            hear(*pDraft);
        }
        if (mFilesVersion != getEditor().getFiles().getVersion())
        {
            mFilesVersion = getEditor().getFiles().getVersion();
            mPlayer.forget();
            mHeardVersion = -1;
        }
        updateClock();
        CORE_ASSERT(mPlayer.get().hasScore());
    }

    void MusicWindow::onDraw()
    {
        CORE_ASSERT(mLater.empty());
        mHasFocus = ImGui::IsWindowFocused(ImGuiFocusedFlags_ChildWindows);
        mGesture += ImGui::GetActiveID() == 0 ? 1 : 0;
        if (getEditor().getProject() == nullptr)
        {
            ImGui::TextDisabled("There's no project open");
            return;
        }
        drawTabs();
        Open* pSong = getSongs().getShown();
        if (pSong == nullptr || mIsStarting)
        {
            drawStart();
        }
        else
        {
            // That takes a moment, in which clicks would be lost if it came with the first note
            mTimesDrawn++;
            mTimesDrawn == 2 ? (void)mPlayer.open() : void();
            readMidi(pSong->draft);
            drawWork(*pSong);
            readKeys(*pSong);
        }
        for (const std::function<void()>& act : std::exchange(mLater, {}))
        {
            act();
        }
        CORE_ASSERT(mLater.empty());
    }

    void MusicWindow::drawWork(Open& song)
    {
        SongDraft& draft = song.draft;
        drawElsewhere(song);
        drawTransport(draft);
        const float space = ImGui::GetStyle().ItemSpacing.x;
        const float hint = ImGui::GetTextLineHeightWithSpacing();
        const float room = ImGui::GetContentRegionAvail().x;
        const float tall = ImGui::GetContentRegionAvail().y - hint;
        const float below = std::clamp(tall * 0.3f, 96.0f, 210.0f);
        const float left = std::min(INSTRUMENTS_WIDE, room * 0.26f);
        const float right = std::min(PANEL_WIDE, room * 0.28f);
        ImGui::BeginChild("##instruments", { left, tall - below });
        drawInstruments(draft);
        ImGui::EndChild();
        ImGui::SameLine();
        ImGui::BeginChild("##pattern", { room - left - right - space * 2.0f, tall - below }, ImGuiChildFlags_None, ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse);
        if (mTapping.stage == Tapping::Stage::OFF)
        {
            drawPatterns(draft);
            drawNotes(draft);
        }
        else
        {
            drawTapping(draft);
        }
        ImGui::EndChild();
        ImGui::SameLine();
        ImGui::BeginChild("##panel", { right, tall - below });
        drawPanel(draft);
        ImGui::EndChild();
        ImGui::BeginChild("##timeline", { 0.0f, below - ImGui::GetStyle().ItemSpacing.y }, ImGuiChildFlags_None, ImGuiWindowFlags_HorizontalScrollbar);
        drawTimeline(draft);
        ImGui::EndChild();
        mToldFor > 0.0f ? ImGui::TextColored(WARNING_COLOR, "%s", mTold.c_str()) : ImGui::TextDisabled("%s", mTapping.stage == Tapping::Stage::OFF ? "Click: put a note    Right-click: take it out    Ctrl+drag: choose several    Letters: play    Space: hear it" : "Space, letters or a MIDI keyboard: play    Enter: done    Escape: cancel");
        CORE_ASSERT(room > 0.0f);
        CORE_ASSERT(!song.path.empty());
    }

    void MusicWindow::drawTransport(SongDraft& draft)
    {
        CORE_ASSERT(draft.getSong().tempo > 0.0f);
        const bool isHeard = isPlaying() && mTapping.stage == Tapping::Stage::OFF;
        ImGui::BeginDisabled(mTapping.stage == Tapping::Stage::GOING);
        if (ImGui::Button(isHeard ? ICON_FA_STOP "  Stop###play" : ICON_FA_PLAY "  Play###play", { 74.0f, 0.0f }))
        {
            isHeard ? stop() : tell(play(mIsPattern));
        }
        ImGui::EndDisabled();
        drawHelp("Space");
        ImGui::SameLine(0.0f, 4.0f);
        const bool isPattern = drawToggle("This Pattern", mIsPattern, "Hear only the pattern that's shown");
        ImGui::SameLine(0.0f, 2.0f);
        const bool isSong = drawToggle("Whole Song", !mIsPattern, "Hear the patterns in the order they're in below, as the game would");
        if ((isPattern && !mIsPattern) || (isSong && mIsPattern))
        {
            mIsPattern = isPattern;
            isHeard ? tell(play(mIsPattern)) : void();
        }
        ImGui::SameLine(0.0f, 4.0f);
        if (drawToggle(ICON_FA_REPEAT, mIsRound, "Goes round until it's stopped. A song's parts do as they would in the game."))
        {
            mIsRound = !mIsRound;
            mPlayer.get().setRound(mIsRound);
        }
        ImGui::SameLine(0.0f, 4.0f);
        if (drawToggle(ICON_FA_DRUM "  Click", mHasClick, "A click on each beat, a higher one where a bar starts"))
        {
            mHasClick = !mHasClick;
            mPlayer.get().setClick(mHasClick || (mTapping.stage == Tapping::Stage::GOING && mTapping.hasClick));
        }
        ImGui::SameLine();
        if (drawToggle(ICON_FA_HAND_POINTER "  Tap or Play It In", mTapping.stage != Tapping::Stage::OFF, "Tap a beat with the space bar, or play a tune on the letters or a MIDI keyboard. It's lined up with the beat for you."))
        {
            mTapping.stage == Tapping::Stage::OFF ? startTapping(true) : cancelTapping();
        }
        ImGui::SameLine();
        ImGui::GetContentRegionAvail().x < TIMING_WIDE ? ImGui::NewLine() : void(); // On a row of its own when there's no room
        drawTiming(draft);
        CORE_ASSERT(ImGui::GetCurrentContext() != nullptr);
    }

    void MusicWindow::drawTiming(SongDraft& draft)
    {
        music::Song song = draft.getSong();
        const music::Song before = song;
        ImGui::SetNextItemWidth(118.0f);
        ImGui::SliderFloat("##tempo", &song.tempo, 50.0f, 200.0f, "%.0f beats/min");
        drawHelp("How fast it goes. Ctrl+click to type any speed from 30 to 300.");
        song.tempo = std::clamp(song.tempo, music::Song::SLOWEST, music::Song::FASTEST);
        ImGui::SameLine(0.0f, 4.0f);
        const auto it = std::find_if(METERS.begin(), METERS.end(), [&song](const MeterChoice& choice) { return choice.meter == song.meter; });
        const std::string shown = it != METERS.end() ? it->pLabel : std::to_string(song.meter.beats) + " beats";
        ImGui::SetNextItemWidth(138.0f);
        if (ImGui::BeginCombo("##meter", shown.c_str()))
        {
            for (const MeterChoice& choice : METERS)
            {
                song.meter = ImGui::Selectable(choice.pLabel, choice.meter == song.meter) ? choice.meter : song.meter;
            }
            ImGui::EndCombo();
        }
        drawHelp("How many beats there are before it feels like starting again");
        ImGui::SameLine(0.0f, 4.0f);
        float swing = song.swing.amount * 100.0f;
        ImGui::SetNextItemWidth(96.0f);
        ImGui::SliderFloat("##swing", &swing, 0.0f, 100.0f, swing > 0.5f ? "Swing %.0f%%" : "No Swing", ImGuiSliderFlags_AlwaysClamp);
        drawHelp("Has every second note come a little late, as in jazz. Right-click to choose which notes.");
        song.swing.amount = swing / 100.0f;
        if (ImGui::BeginPopupContextItem("##swinging"))
        {
            song.swing.step = ImGui::MenuItem("Eighths", nullptr, song.swing.step == music::BEAT / 2) ? music::BEAT / 2 : song.swing.step;
            song.swing.step = ImGui::MenuItem("Sixteenths", nullptr, song.swing.step == music::BEAT / 4) ? music::BEAT / 4 : song.swing.step;
            ImGui::EndPopup();
        }
        const music::Place place = mPlayer.get().getPlace();
        const int beat = std::max((int)std::floor(place.tick / music::BEAT), 0);
        if (place.isPlaying)
        {
            ImGui::SameLine();
            ImGui::AlignTextToFramePadding();
            ImGui::TextDisabled("Bar %d, beat %d", beat / song.meter.beats + 1, beat % song.meter.beats + 1);
        }
        song != before ? draft.change(song, "Timing", mGesture) : void();
        CORE_ASSERT(song.tempo > 0.0f);
        CORE_ASSERT(song.meter.beats > 0);
    }

    void MusicWindow::drawTab(Open& song, bool isMoved, const std::string& shown)
    {
        bool isOpen = true;
        const ImGuiTabItemFlags unsaved = song.draft.isSaved() ? ImGuiTabItemFlags_None : ImGuiTabItemFlags_UnsavedDocument;
        const ImGuiTabItemFlags front = isMoved && song.path == shown ? ImGuiTabItemFlags_SetSelected : ImGuiTabItemFlags_None;
        CORE_ASSERT(!song.path.empty());
        if (ImGui::BeginTabItem((SongFiles::getName(song.path) + "###" + song.path).c_str(), &isOpen, unsaved | front))
        {
            if (!isMoved && getSongs().getShown() != &song)
            {
                cancelTapping();
                getSongs().show(song);
            }
            ImGui::EndTabItem();
        }
        ImGui::SetItemTooltip("%s", song.path.c_str());
        mIsStarting = mIsStarting && !ImGui::IsItemClicked();
        if (isOpen)
        {
            return;
        }
        core::Data given = core::Data::makeGroup();
        given.set("in", song.path);
        given.set("discard", true);
        const std::string text = SongFiles::getName(song.path) + " has changes that aren't saved.";
        mLater.emplace_back([this, given, text, isSaved = song.draft.isSaved()]()
        {
            if (isSaved)
            {
                getEditor().use("music close", given);
                return;
            }
            getEditor().askFirst("Close it?", text, "Close Without Saving", { { "music close", given } });
        });
    }

    void MusicWindow::drawTabs()
    {
        SongFiles& songs = getSongs();
        const Open* pShown = songs.getShown();
        const std::string shown = pShown != nullptr ? pShown->path : std::string();
        const bool isMoved = shown != mShownTab; // By something other than the tabs
        ImGui::BeginChild("##tabs", { pShown != nullptr && !mIsStarting ? -TO_FILE : 0.0f, ImGui::GetFrameHeight() + 2.0f });
        if (ImGui::BeginTabBar("##songs", ImGuiTabBarFlags_AutoSelectNewTabs | ImGuiTabBarFlags_FittingPolicyScroll))
        {
            for (const std::unique_ptr<Open>& pSong : songs.getAll())
            {
                drawTab(*pSong, isMoved, shown);
            }
            const bool isNew = ImGui::TabItemButton(ICON_FA_PLUS "  New", ImGuiTabItemFlags_Trailing);
            const bool isOther = ImGui::TabItemButton("Open...", ImGuiTabItemFlags_Trailing);
            isNew ? startNew({}) : void();
            ImGui::EndTabBar();
            isOther ? ImGui::OpenPopup("##open") : void();
        }
        drawOpen();
        ImGui::EndChild();
        mIsStarting = mIsStarting && !isMoved; // Something else was opened
        mShownTab = songs.getShown() != nullptr ? songs.getShown()->path : std::string();
        if (pShown != nullptr && !mIsStarting)
        {
            ImGui::SameLine();
            drawFileButtons(*pShown);
        }
        CORE_ASSERT(ImGui::GetCurrentContext() != nullptr);
    }

    void MusicWindow::drawFileButtons(const Open& song)
    {
        const bool isSaved = song.draft.isSaved();
        CORE_ASSERT(!song.path.empty());
        ImGui::BeginDisabled(isSaved);
        ImGui::Button("Save") ? useLater("music save", { { "in", song.path } }) : void();
        ImGui::EndDisabled();
        drawHelp("Ctrl+S. It's heard in the game from then on, even while you play.");
        ImGui::SameLine(0.0f, 4.0f);
        const bool canPut = getEditor().getScene().isOpen() && !getEditor().getPlayer().isPlaying();
        ImGui::BeginDisabled(!canPut);
        if (ImGui::Button("Put It in the Scene"))
        {
            isSaved ? void() : useLater("music save", { { "in", song.path } });
            useLater("asset place", { { "path", song.path } });
        }
        ImGui::EndDisabled();
        drawHelp(canPut ? "It's heard while that scene is there. In the Global Scene it plays on from scene to scene." : "Open a scene first, and stop the game");
        ImGui::SameLine(0.0f, 4.0f);
        ImGui::Button(ICON_FA_ELLIPSIS) ? ImGui::OpenPopup("##more") : void();
        drawHelp("Save it as something else");
        if (ImGui::BeginPopup("##more"))
        {
            const std::string path = song.path.substr(0, song.path.size() - std::string_view(music::Song::ENDING).size());
            ImGui::MenuItem("Make a MIDI File") ? useLater("music export", { { "in", song.path }, { "path", path + ".mid" } }) : void();
            drawHelp("For another music program, or for a person to play from");
            ImGui::MenuItem("Make a Sound File") ? useLater("music export", { { "in", song.path }, { "path", path + ".wav" } }) : void();
            drawHelp("A .wav of the whole song once, as it's heard at its most exciting");
            ImGui::EndPopup();
        }
    }

    void MusicWindow::drawOpen()
    {
        ImGui::SetNextWindowSize({ 360.0f, 320.0f });
        if (!ImGui::BeginPopup("##open"))
        {
            return;
        }
        if (ImGui::IsWindowAppearing())
        {
            mSearch.clear();
            ImGui::SetKeyboardFocusHere();
        }
        ImGui::SetNextItemWidth(-1.0f);
        ImGui::InputTextWithHint("##search", ICON_FA_MAGNIFYING_GLASS "  Search the project's songs", &mSearch);
        if (ImGui::Selectable(ICON_FA_FOLDER_OPEN "  Bring in a MIDI file from this computer..."))
        {
            useLater("asset browse", {});
        }
        ImGui::Separator();
        ImGui::BeginChild("##files");
        bool isAny = false;
        for (const ProjectFiles::Entry& entry : getEditor().getFiles().getAll())
        {
            const bool isMidi = hasEnding(entry.path, ".mid .midi");
            if (entry.isFolder || (!SongFiles::isOne(entry.path) && !isMidi) || !ProjectFiles::isAsset(entry.path) || !hasText(entry.path, mSearch))
            {
                continue;
            }
            isAny = true;
            if (ImGui::Selectable((SongFiles::getName(entry.path) + (isMidi ? "  (MIDI)" : "") + "##" + entry.path).c_str()))
            {
                isMidi ? useLater("music new", { { "name", SongFiles::getName(entry.path) }, { "from", entry.path } }) : useLater("music open", { { "path", entry.path } });
                mIsStarting = false;
                ImGui::CloseCurrentPopup();
            }
            drawHelp(entry.path.c_str());
        }
        isAny ? void() : ImGui::TextDisabled("There are none yet");
        ImGui::EndChild();
        ImGui::EndPopup();
        CORE_ASSERT(ImGui::GetCurrentContext() != nullptr);
    }

    void MusicWindow::drawElsewhere(Open& song)
    {
        CORE_ASSERT(!song.path.empty());
        if (!song.isChangedElsewhere)
        {
            return;
        }
        ImGui::TextColored(WARNING_COLOR, "Another program saved this too, while you had changes here.");
        ImGui::SameLine();
        if (ImGui::SmallButton("Use That One"))
        {
            tell(getSongs().takeOther(song));
        }
        ImGui::SameLine();
        if (ImGui::SmallButton("Keep Mine") && song.isChangedElsewhere)
        {
            SongFiles::keepOwn(song);
        }
        CORE_ASSERT(getSongs().find(song.path) == &song);
    }

    void MusicWindow::readKeys(Open& song)
    {
        SongDraft& draft = song.draft;
        if (!mHasFocus || ImGui::GetIO().WantTextInput)
        {
            mSounding.empty() ? void() : mPlayer.get().letGoAll();
            mSounding.clear();
            return;
        }
        readPlaying(draft);
        if (ImGui::GetActiveID() != 0 || mTapping.stage == Tapping::Stage::GOING)
        {
            return;
        }
        if (isPressed(ImGuiMod_Ctrl | ImGuiKey_S) && !draft.isSaved())
        {
            useLater("music save", { { "in", song.path } });
        }
        if (isPressed(ImGuiMod_Ctrl | ImGuiKey_Z, true) && !draft.undo())
        {
            tell(Done::failure("there's nothing to undo"));
        }
        if ((isPressed(ImGuiMod_Ctrl | ImGuiKey_Y, true) || isPressed(ImGuiMod_Ctrl | ImGuiMod_Shift | ImGuiKey_Z, true)) && !draft.redo())
        {
            tell(Done::failure("there's nothing to do again"));
        }
        if (mTapping.stage == Tapping::Stage::OFF)
        {
            isPressed(ImGuiKey_Space) ? (isPlaying() ? stop() : tell(play(mIsPattern))) : void();
            readNoteKeys(draft);
        }
        CORE_ASSERT(getSongs().find(song.path) == &song);
    }

    void MusicWindow::readNoteKeys(SongDraft& draft)
    {
        CORE_ASSERT(mStep >= 0);
        const bool isCut = isPressed(ImGuiMod_Ctrl | ImGuiKey_X);
        const bool isAgain = isPressed(ImGuiMod_Ctrl | ImGuiKey_D);
        const int step = mStep > 0 ? mStep : draft.getSong().meter.getStep();
        if (draft.getPattern() < 0)
        {
            return;
        }
        const std::vector<music::Note>& notes = draft.getSong().patterns[(std::size_t)draft.getPattern()].notes;
        if ((isCut || isAgain || isPressed(ImGuiMod_Ctrl | ImGuiKey_C)) && !draft.getNotes().empty())
        {
            mCopied.clear();
            std::for_each(draft.getNotes().begin(), draft.getNotes().end(), [this, &notes](std::size_t which) { mCopied.push_back(notes[which]); });
        }
        isCut || isPressed(ImGuiKey_Delete) ? tell(draft.removeNotes()) : void();
        if ((isAgain || isPressed(ImGuiMod_Ctrl | ImGuiKey_V)) && !mCopied.empty())
        {
            tell(pasteNotes(draft));
        }
        if (isPressed(ImGuiMod_Ctrl | ImGuiKey_A))
        {
            std::vector<std::size_t> all;
            for (std::size_t i = 0; i < notes.size(); i++)
            {
                notes[i].instrument == draft.getInstrument() ? all.push_back(i) : void();
            }
            draft.chooseNotes(std::move(all));
        }
        if (!draft.getNotes().empty())
        {
            isPressed(ImGuiKey_LeftArrow, true) ? tell(draft.moveNotes(-step, 0)) : void();
            isPressed(ImGuiKey_RightArrow, true) ? tell(draft.moveNotes(step, 0)) : void();
            isPressed(ImGuiKey_UpArrow, true) ? tell(draft.moveNotes(0, 1)) : void();
            isPressed(ImGuiKey_DownArrow, true) ? tell(draft.moveNotes(0, -1)) : void();
        }
        CORE_ASSERT(step > 0);
    }

    // After the copied ones' own place, by as many whole beats as they take
    MusicWindow::Done MusicWindow::pasteNotes(SongDraft& draft)
    {
        CORE_ASSERT(!mCopied.empty());
        const int end = draft.getSong().patterns[(std::size_t)draft.getPattern()].bars * draft.getSong().meter.getBar();
        int first = mCopied.front().start;
        int last = 0;
        for (const music::Note& note : mCopied)
        {
            first = std::min(first, note.start);
            last = std::max(last, note.getEnd());
        }
        const int beats = std::max((last - first / music::BEAT * music::BEAT + music::BEAT - 1) / music::BEAT, 1);
        std::vector<music::Note> pasted = mCopied;
        for (music::Note& note : pasted)
        {
            note.start += beats * music::BEAT;
            note.instrument = draft.getInstrument();
        }
        std::erase_if(pasted, [end](const music::Note& note) { return note.start >= end; });
        if (pasted.empty())
        {
            return Done::failure("there's no more room after them. Make the pattern longer first");
        }
        const Done done = draft.putNotes(pasted, "Paste Notes");
        mCopied = done.isOk() ? pasted : mCopied; // So that the next one goes after these
        CORE_ASSERT(end > 0);
        return done;
    }
}
