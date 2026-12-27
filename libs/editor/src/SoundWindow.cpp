#include "SoundWindow.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <filesystem>

#include <IconsFontAwesome6.h>
#include <imgui_internal.h>
#include <misc/cpp/imgui_stdlib.h>

#include <core/Assert.h>
#include <engine/Tools.h>

#include "Look.h"
#include "Text.h"
#include "editor/Editor.h"
#include "editor/FileGuess.h"
#include "editor/Library.h"

namespace editor
{
    namespace
    {
        constexpr ImVec4 CHOSEN = { 0.20f, 0.42f, 0.74f, 1.0f };
        constexpr ImVec4 RECORDING = { 0.80f, 0.16f, 0.16f, 1.0f };
        constexpr float PANEL_WIDE = 280.0f;
        constexpr float PANEL_LEAST = 150.0f;
        constexpr float TO_FILE = 292.0f; // As wide as the buttons beside the tabs

        [[nodiscard]] bool isPressed(ImGuiKeyChord keys, bool isRepeated = false)
        {
            CORE_ASSERT(keys != 0);
            return ImGui::Shortcut(keys, ImGuiInputFlags_RouteFocused | (isRepeated ? ImGuiInputFlags_Repeat : ImGuiInputFlags_None));
        }

        void explain(const char* pHelp)
        {
            if (ImGui::IsItemHovered(ImGuiHoveredFlags_ForTooltip | ImGuiHoveredFlags_AllowWhenDisabled))
            {
                ImGui::SetTooltip("%s", pHelp);
            }
        }
    }

    SoundWindow::SoundWindow() : Window(TITLE, "Create/Sound Editor", "For recording, cutting and changing sounds, and for making new ones.")
    {
        mBeside = "Library";
    }

    SoundFiles& SoundWindow::getSounds() const
    {
        return getEditor().getSounds();
    }

    void SoundWindow::useLater(const std::string& command, const std::vector<std::pair<std::string, core::Data>>& values)
    {
        core::Data given = core::Data::makeGroup();
        std::for_each(values.begin(), values.end(), [&given](const std::pair<std::string, core::Data>& value) { given.set(value.first, value.second); });
        CORE_ASSERT(getEditor().getCommands().find(command) != nullptr);
        mLater.emplace_back([this, command, given]() { getEditor().use(command, given); });
    }

    void SoundWindow::tell(const Done& done)
    {
        constexpr float SECONDS = 4.0f;
        if (!done.isOk())
        {
            CORE_ASSERT(!done.getError().empty());
            mTold = startLarge(done.getError());
            mToldFor = SECONDS;
        }
    }

    void SoundWindow::startNew(const std::string& name, const std::string& thing)
    {
        mIsStarting = true;
        mNewName = name;
        mNewThing = thing;
        CORE_ASSERT(mIsStarting);
    }

    bool SoundWindow::hasKeys(int shortcut) const
    {
        constexpr std::array<int, 10> OWN = { ImGuiMod_Ctrl | ImGuiKey_Z, ImGuiMod_Ctrl | ImGuiKey_Y, ImGuiMod_Ctrl | ImGuiMod_Shift | ImGuiKey_Z, ImGuiMod_Ctrl | ImGuiKey_S, ImGuiMod_Ctrl | ImGuiKey_X, ImGuiMod_Ctrl | ImGuiKey_C, ImGuiMod_Ctrl | ImGuiKey_V, ImGuiMod_Ctrl | ImGuiKey_A, ImGuiKey_Delete, ImGuiKey_F };
        CORE_ASSERT(shortcut != 0);
        return getSounds().getShown() != nullptr && !mIsStarting && std::find(OWN.begin(), OWN.end(), shortcut) != OWN.end();
    }

    void SoundWindow::onSave(core::Data& data) const
    {
        CORE_ASSERT(data.isGroup());
        data.set("loops", mIsLooping);
        CORE_ASSERT(data.has("loops"));
    }

    void SoundWindow::onLoad(const core::Data& data)
    {
        CORE_ASSERT(!isPlaying());
        mIsLooping = data.get("loops").getFlag(false);
    }

    SoundWindow::Done SoundWindow::play(std::optional<std::pair<std::size_t, std::size_t>> part)
    {
        const Open* pSound = getSounds().getShown();
        if (pSound == nullptr || isRecording())
        {
            return Done::failure(pSound == nullptr ? "no sound is open" : "it's recording");
        }
        const SoundMix& mix = pSound->draft.getMix();
        const SoundDraft::Chosen& chosen = pSound->draft.getChosen();
        const std::size_t end = mix.countFrames();
        const std::pair<std::size_t, std::size_t> rest = { chosen.from < end && !mIsLooping ? chosen.from : 0, end };
        mPlayedPart = part.value_or(chosen.isPart() ? std::pair<std::size_t, std::size_t>(chosen.from, chosen.to) : rest);
        if (mPlayedPart.first >= std::min(mPlayedPart.second, end))
        {
            return Done::failure("there's nothing to hear there");
        }
        mPlayed = pSound->path;
        mPlayedVersion = pSound->draft.getVersion();
        const bool isHeard = mPlayer.play(mix.render(SoundMix::Hearing::ALONE), mix.rate, mPlayedPart.first, mPlayedPart.second, mIsLooping);
        CORE_ASSERT(isHeard == mPlayer.isPlaying());
        return isHeard ? Done(true) : Done::failure("there's nothing to hear it with on this computer");
    }

    void SoundWindow::stop()
    {
        mPlayer.stop();
        mPlayed.clear();
        CORE_ASSERT(!isPlaying());
    }

    void SoundWindow::setLooping(bool isLooping)
    {
        const Open* pSound = getSounds().getShown();
        mIsLooping = isLooping;
        if (isPlaying() && pSound != nullptr && pSound->path == mPlayed)
        {
            mPlayer.change(pSound->draft.getMix().render(SoundMix::Hearing::ALONE), mPlayedPart.first, mPlayedPart.second, isLooping);
        }
        CORE_ASSERT(mIsLooping == isLooping);
    }

    SoundWindow::Done SoundWindow::startRecording()
    {
        const Open* pSound = getSounds().getShown();
        const bool isInto = pSound != nullptr && !mIsStarting;
        stop();
        Done started = mMicrophone.start(isInto ? pSound->draft.getMix().rate : SoundMix::USUAL_RATE);
        mRecordedAt = isInto ? pSound->draft.getChosen().from : 0;
        CORE_ASSERT(started.isOk() == isRecording());
        return started;
    }

    void SoundWindow::stopRecording()
    {
        Open* pSound = getSounds().getShown();
        std::vector<float> heard = mMicrophone.stop();
        CORE_ASSERT(!isRecording());
        if (heard.empty())
        {
            tell(Done::failure("nothing was heard"));
        }
        else if (pSound != nullptr && !mIsStarting)
        {
            const int rate = pSound->draft.getMix().rate;
            pSound->draft.addTrack("Recording", { std::move(heard) }, rate, mRecordedAt);
            mView.isAll = true;
        }
        else
        {
            mRecorded = std::move(heard);
            mIsNaming = true;
            mIsNewWanted = true;
            mNewName = mNewName.empty() ? "Recording" : mNewName;
        }
    }

    void SoundWindow::keepCopied(std::vector<synth::Sides> pieces, int rate)
    {
        CORE_ASSERT(rate > 0);
        mCopied = std::move(pieces);
        mCopiedRate = rate;
    }

    void SoundWindow::updateHeard(const Open& sound)
    {
        const SoundDraft& draft = sound.draft;
        constexpr float SOON = 0.15f; // Once nothing has moved for so long
        CORE_ASSERT(sound.path == mPlayed);
        if (draft.getVersion() == mPlayedVersion || mSettled < SOON)
        {
            return;
        }
        const SoundDraft::Chosen& chosen = draft.getChosen();
        const bool isWhole = mPlayedPart.first == 0 || !chosen.isPart();
        mPlayedPart = isWhole ? std::pair<std::size_t, std::size_t>(mPlayedPart.first, draft.getMix().countFrames()) : std::pair<std::size_t, std::size_t>(chosen.from, chosen.to);
        mPlayedVersion = draft.getVersion();
        mPlayer.change(draft.getMix().render(SoundMix::Hearing::ALONE), mPlayedPart.first, mPlayedPart.second, mIsLooping);
        CORE_ASSERT(mPlayedVersion == draft.getVersion());
    }

    void SoundWindow::onUpdate(float dt)
    {
        constexpr float FALLS = 0.88f;
        constexpr float SOON = 0.25f;
        const Open* pSound = getSounds().getShown();
        CORE_ASSERT(dt >= 0.0f);
        mMicrophone.update();
        mPlayer.update();
        mToldFor = std::max(0.0f, mToldFor - dt);
        mLevel = std::max(mLevel * FALLS, isRecording() ? mMicrophone.getLevel() : mPlayer.takeLevel());
        const int version = pSound != nullptr ? pSound->draft.getVersion() : -1;
        const bool isSame = version == mSeenVersion && ImGui::GetCurrentContext() != nullptr && ImGui::GetActiveID() == 0;
        mSettled = isSame ? mSettled + dt : 0.0f;
        mSeenVersion = version;
        if (!mPlayed.empty() && (pSound == nullptr || pSound->path != mPlayed))
        {
            stop();
        }
        else if (isPlaying() && pSound != nullptr && !mPlayed.empty())
        {
            updateHeard(*pSound);
        }
        if (isSeen() && pSound != nullptr && mSettled > SOON && (mMeasured != pSound->path || mMeasuredVersion != version))
        {
            mLoudness = SoundDraft::measure(pSound->draft.getMix());
            mMeasured = pSound->path;
            mMeasuredVersion = version;
        }
        CORE_ASSERT(mSettled >= 0.0f);
    }

    void SoundWindow::onDraw()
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
        Open* pSound = getSounds().getShown();
        if (pSound == nullptr || mIsStarting)
        {
            drawStart();
        }
        else
        {
            drawWork(*pSound);
            readKeys(*pSound);
        }
        for (const std::function<void()>& act : std::exchange(mLater, {}))
        {
            act();
        }
        CORE_ASSERT(mLater.empty());
    }

    void SoundWindow::drawWork(Open& sound)
    {
        drawElsewhere(sound);
        drawPlaying(sound);
        drawEdits(sound.draft);
        CORE_ASSERT(!sound.path.empty());
        const float hint = ImGui::GetTextLineHeightWithSpacing();
        const float room = ImGui::GetContentRegionAvail().x;
        const float wide = std::max(240.0f, room - std::clamp(room * 0.33f, PANEL_LEAST, PANEL_WIDE) - ImGui::GetStyle().ItemSpacing.x);
        ImGui::BeginChild("##middle", { wide, 0.0f }, ImGuiChildFlags_None, ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse);
        if (ImGui::BeginChild("##sound", { 0.0f, -hint }, ImGuiChildFlags_None, ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse))
        {
            drawTracks(sound.draft);
        }
        ImGui::EndChild();
        mToldFor > 0.0f ? ImGui::TextColored(WARNING_COLOR, "%s", mTold.c_str()) : ImGui::TextDisabled("Drag: choose a part    Bar on top: move it or trim its ends    Dots: fades    Wheel: closer");
        ImGui::EndChild();
        ImGui::SameLine();
        if (ImGui::BeginChild("##panel"))
        {
            drawPanel(sound.draft);
        }
        ImGui::EndChild();
        CORE_ASSERT(ImGui::GetCurrentContext() != nullptr);
    }

    void SoundWindow::drawMeter(float level) const
    {
        constexpr ImVec2 SIZE = { 110.0f, 8.0f };
        constexpr float QUIETEST = -48.0f; // Decibels
        const ImVec2 at = { ImGui::GetCursorScreenPos().x, ImGui::GetCursorScreenPos().y + (ImGui::GetFrameHeight() - SIZE.y) * 0.5f };
        const float decibels = 20.0f * std::log10(std::max(level, 0.0001f));
        const float part = std::clamp(1.0f - decibels / QUIETEST, 0.0f, 1.0f);
        const ImU32 color = level > 0.98f ? ImGui::GetColorU32(FAILURE_COLOR) : level > 0.7f ? ImGui::GetColorU32(WARNING_COLOR) : ImGui::GetColorU32(HAPPENED_COLOR);
        ImGui::GetWindowDrawList()->AddRectFilled(at, { at.x + SIZE.x, at.y + SIZE.y }, ImGui::GetColorU32(ImGuiCol_FrameBg), 3.0f);
        ImGui::GetWindowDrawList()->AddRectFilled(at, { at.x + SIZE.x * part, at.y + SIZE.y }, color, 3.0f);
        ImGui::Dummy({ SIZE.x, ImGui::GetFrameHeight() });
        ImGui::SetItemTooltip("How loud it is just now. Red is too loud.");
        CORE_ASSERT(part >= 0.0f && part <= 1.0f);
    }

    void SoundWindow::drawPlaying(const Open& sound)
    {
        const bool isHeard = isPlaying();
        const float rate = (float)sound.draft.getMix().rate;
        CORE_ASSERT(rate > 0.0f);
        ImGui::BeginDisabled(isRecording());
        if (ImGui::Button(isHeard ? ICON_FA_STOP "  Stop###play" : ICON_FA_PLAY "  Play###play", { 74.0f, 0.0f }))
        {
            isHeard ? stop() : tell(play());
        }
        ImGui::EndDisabled();
        explain("Space. What's chosen, or all of it from where you clicked.");
        ImGui::SameLine(0.0f, 4.0f);
        ImGui::PushStyleColor(ImGuiCol_Button, mIsLooping ? CHOSEN : ImGui::GetStyleColorVec4(ImGuiCol_FrameBg));
        ImGui::Button(ICON_FA_REPEAT "  Over and Over") ? setLooping(!mIsLooping) : void();
        ImGui::PopStyleColor();
        ImGui::SetItemTooltip("Goes on until it's stopped, to hear how it loops");
        ImGui::SameLine(0.0f, 4.0f);
        ImGui::PushStyleColor(ImGuiCol_Button, isRecording() ? RECORDING : ImGui::GetStyleColorVec4(ImGuiCol_Button));
        if (ImGui::Button(isRecording() ? ICON_FA_STOP "  Stop Recording###record" : ICON_FA_MICROPHONE "  Record###record"))
        {
            isRecording() ? stopRecording() : tell(startRecording());
        }
        ImGui::PopStyleColor();
        explain("With your microphone, onto a track of its own that starts where you clicked");
        ImGui::SameLine();
        const float place = isRecording() ? (float)(mRecordedAt + mMicrophone.getHeard().size()) : isHeard ? (float)mPlayer.getPlace() : (float)sound.draft.getChosen().from;
        ImGui::AlignTextToFramePadding();
        ImGui::Text("%.2f", place / rate);
        ImGui::SameLine(0.0f, 4.0f);
        ImGui::TextDisabled("of %.2f s", sound.draft.getMix().getSeconds());
        ImGui::SameLine();
        drawMeter(mLevel);
    }

    void SoundWindow::drawEdits(SoundDraft& draft)
    {
        const SoundDraft::Chosen& chosen = draft.getChosen();
        const bool isPart = chosen.isPart();
        const auto offer = [this](const char* pLabel, const char* pHelp, bool canUse, const std::function<Done()>& act)
        {
            CORE_ASSERT(act != nullptr);
            ImGui::BeginDisabled(!canUse);
            ImGui::Button(pLabel) ? tell(act()) : void();
            ImGui::EndDisabled();
            explain(pHelp);
            ImGui::SameLine(0.0f, 4.0f);
        };
        const auto copy = [this, &draft]()
        {
            keepCopied(draft.copy(), draft.getMix().rate);
            return Done(true);
        };
        const auto cut = [&draft, copy]()
        {
            (void)copy();
            return draft.remove();
        };
        offer("Cut", "Ctrl+X. What follows moves up.", isPart, cut);
        offer("Copy", "Ctrl+C", isPart, copy);
        offer("Paste", "Ctrl+V. Over what's chosen, or where you clicked. What follows moves along if there's no room.", !mCopied.empty(), [this, &draft]() { return paste(draft); });
        offer("Delete", "Delete. What follows moves up.", isPart, [&draft]() { return draft.remove(); });
        offer("Keep Only This", "Cuts off all that's before and after it", isPart, [&draft]() { return draft.keepOnly(); });
        offer("Silence", "Leaves a gap, so that all the rest stays where it is", isPart, [&draft]() { return draft.silence(); });
        offer("Split", "Makes two pieces of it where you clicked, or around what's chosen, to move them apart", true, [&draft]() { return draft.split(); });
        ImGui::BeginDisabled(draft.getUndoName().empty());
        ImGui::Button(ICON_FA_ROTATE_LEFT) ? (void)draft.undo() : void();
        ImGui::EndDisabled();
        explain(("Ctrl+Z. " + (draft.getUndoName().empty() ? std::string("There's nothing to undo") : "Undo " + draft.getUndoName())).c_str());
        ImGui::SameLine(0.0f, 4.0f);
        ImGui::BeginDisabled(draft.getRedoName().empty());
        ImGui::Button(ICON_FA_ROTATE_RIGHT) ? (void)draft.redo() : void();
        ImGui::EndDisabled();
        explain(("Ctrl+Y. " + (draft.getRedoName().empty() ? std::string("There's nothing to do again") : "Do again: " + draft.getRedoName())).c_str());
    }

    void SoundWindow::drawTab(Open& sound, bool isMoved, const std::string& shown)
    {
        bool isOpen = true;
        const ImGuiTabItemFlags unsaved = sound.draft.isSaved() ? ImGuiTabItemFlags_None : ImGuiTabItemFlags_UnsavedDocument;
        const ImGuiTabItemFlags front = isMoved && sound.path == shown ? ImGuiTabItemFlags_SetSelected : ImGuiTabItemFlags_None;
        CORE_ASSERT(!sound.path.empty());
        if (ImGui::BeginTabItem((SoundFiles::getName(sound.path) + "###" + sound.path).c_str(), &isOpen, unsaved | front))
        {
            !isMoved && getSounds().getShown() != &sound && !isRecording() ? getSounds().show(sound) : void();
            ImGui::EndTabItem();
        }
        ImGui::SetItemTooltip("%s", sound.path.c_str());
        mIsStarting = mIsStarting && !ImGui::IsItemClicked();
        if (isOpen)
        {
            return;
        }
        core::Data given = core::Data::makeGroup();
        given.set("in", sound.path);
        given.set("discard", true);
        const std::string text = SoundFiles::getName(sound.path) + " has changes that aren't saved.";
        mLater.emplace_back([this, given, text, isSaved = sound.draft.isSaved()]()
        {
            if (isSaved)
            {
                getEditor().use("sound close", given);
                return;
            }
            getEditor().askFirst("Close it?", text, "Close Without Saving", { { "sound close", given } });
        });
    }

    void SoundWindow::drawTabs()
    {
        SoundFiles& sounds = getSounds();
        const Open* pShown = sounds.getShown();
        const std::string shown = pShown != nullptr ? pShown->path : std::string();
        const bool isMoved = shown != mShownTab; // By something other than the tabs
        ImGui::BeginChild("##tabs", { pShown != nullptr && !mIsStarting ? -TO_FILE : 0.0f, ImGui::GetFrameHeight() + 2.0f });
        if (ImGui::BeginTabBar("##sounds", ImGuiTabBarFlags_AutoSelectNewTabs | ImGuiTabBarFlags_FittingPolicyScroll))
        {
            for (const std::unique_ptr<Open>& pSound : sounds.getAll())
            {
                drawTab(*pSound, isMoved, shown);
            }
            const bool isNew = ImGui::TabItemButton(ICON_FA_PLUS "  New", ImGuiTabItemFlags_Trailing);
            const bool isOther = ImGui::TabItemButton("Open...", ImGuiTabItemFlags_Trailing);
            isNew && !isRecording() ? startNew({}, {}) : void();
            ImGui::EndTabBar();
            isOther ? ImGui::OpenPopup("##open") : void();
        }
        drawOpen();
        ImGui::EndChild();
        mIsStarting = mIsStarting && !isMoved; // Something else was opened
        mShownTab = sounds.getShown() != nullptr ? sounds.getShown()->path : std::string();
        if (pShown != nullptr && !mIsStarting)
        {
            ImGui::SameLine();
            drawFileButtons(*pShown);
        }
        CORE_ASSERT(ImGui::GetCurrentContext() != nullptr);
    }

    std::string SoundWindow::saveLater(const Open& sound)
    {
        const bool canSave = SoundMix::canSave(sound.path);
        CORE_ASSERT(!sound.path.empty());
        sound.draft.isSaved() ? void() : useLater("sound save", { { "in", sound.path } });
        return canSave || sound.draft.isSaved() ? sound.path : std::filesystem::path(sound.path).replace_extension(".wav").generic_string();
    }

    void SoundWindow::drawFileButtons(const Open& sound)
    {
        const bool isSaved = sound.draft.isSaved();
        CORE_ASSERT(!sound.path.empty());
        ImGui::BeginDisabled(isSaved);
        ImGui::Button("Save") ? (void)saveLater(sound) : void();
        ImGui::EndDisabled();
        explain(SoundMix::canSave(sound.path) ? "Ctrl+S. It's heard in the game from then on, even while you play." : "Ctrl+S. It becomes a .wav, wherever it's used.");
        ImGui::SameLine();
        const bool canPut = getEditor().getScene().isOpen() && !getEditor().getPlayer().isPlaying();
        ImGui::BeginDisabled(!canPut);
        if (ImGui::Button("Put It in the Scene"))
        {
            const std::string path = saveLater(sound);
            useLater("asset place", { { "path", path } });
            mLater.emplace_back([this]() { getEditor().show(*getEditor().find("Scene")); });
        }
        ImGui::EndDisabled();
        explain(canPut ? "Where the Scene window looks. Or drop its file from the Project window anywhere." : "Open a scene first, and stop the game");
        ImGui::SameLine();
        ImGui::Button("Give It to...") ? ImGui::OpenPopup("##give") : void();
        ImGui::SetItemTooltip("Something in the Library that makes this sound");
        drawGiving(sound);
    }

    void SoundWindow::drawGiving(const Open& sound)
    {
        ImGui::SetNextWindowSize({ 300.0f, 320.0f });
        if (!ImGui::BeginPopup("##give"))
        {
            return;
        }
        if (ImGui::IsWindowAppearing())
        {
            mSearch.clear();
            ImGui::SetKeyboardFocusHere();
        }
        ImGui::SetNextItemWidth(-1.0f);
        ImGui::InputTextWithHint("##search", ICON_FA_MAGNIFYING_GLASS "  Search the Library", &mSearch);
        ImGui::BeginChild("##things");
        for (const Thing& thing : getEditor().getLibrary().getThings())
        {
            if (!hasText(thing.name, mSearch) || !ImGui::Selectable((thing.name + "##" + thing.path).c_str()))
            {
                continue;
            }
            const std::string path = saveLater(sound);
            useLater("thing add", { { "name", thing.path }, { "part", "sounds" }, { "what", path } });
            mLater.emplace_back([this]() { getEditor().show(*getEditor().find("Card")); });
            ImGui::CloseCurrentPopup();
        }
        getEditor().getLibrary().getThings().empty() ? ImGui::TextDisabled("There's nothing in the Library yet") : void();
        ImGui::EndChild();
        ImGui::EndPopup();
        CORE_ASSERT(ImGui::GetCurrentContext() != nullptr);
    }

    void SoundWindow::drawOpen()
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
        ImGui::InputTextWithHint("##search", ICON_FA_MAGNIFYING_GLASS "  Search the project's sounds", &mSearch);
        if (ImGui::Selectable(ICON_FA_FOLDER_OPEN "  Bring in one from this computer..."))
        {
            useLater("asset browse", {});
        }
        ImGui::Separator();
        ImGui::BeginChild("##files");
        drawOthers("sound open");
        ImGui::EndChild();
        ImGui::EndPopup();
        CORE_ASSERT(ImGui::GetCurrentContext() != nullptr);
    }

    void SoundWindow::drawOthers(const std::string& command)
    {
        bool isAny = false;
        for (const ProjectFiles::Entry& entry : getEditor().getFiles().getAll())
        {
            if (entry.isFolder || !SoundFiles::isOne(entry.path) || !ProjectFiles::isAsset(entry.path) || !hasText(entry.path, mSearch))
            {
                continue;
            }
            isAny = true;
            ImGui::PushID(entry.path.c_str());
            if (ImGui::Selectable(SoundFiles::getName(entry.path).c_str(), false, ImGuiSelectableFlags_None, { 180.0f, 0.0f }))
            {
                useLater(command, { { "path", entry.path } });
                mIsStarting = false;
                ImGui::CloseCurrentPopup();
            }
            ImGui::SameLine();
            ImGui::TextDisabled("%s", ProjectFiles::findFolder(entry.path).c_str());
            ImGui::PopID();
        }
        isAny ? void() : ImGui::TextDisabled("There are none yet");
        CORE_ASSERT(getEditor().getProject() != nullptr);
    }

    void SoundWindow::drawElsewhere(Open& sound)
    {
        CORE_ASSERT(!sound.path.empty());
        if (!sound.isChangedElsewhere)
        {
            return;
        }
        ImGui::TextColored(WARNING_COLOR, "Another program saved this too, while you had changes here.");
        ImGui::SameLine();
        if (ImGui::SmallButton("Use That One"))
        {
            tell(getSounds().takeOther(sound));
        }
        ImGui::SameLine();
        if (ImGui::SmallButton("Keep Mine") && sound.isChangedElsewhere)
        {
            SoundFiles::keepOwn(sound);
        }
        CORE_ASSERT(getSounds().find(sound.path) == &sound);
    }

    void SoundWindow::readKeys(Open& sound)
    {
        SoundDraft& draft = sound.draft;
        if (!mHasFocus || ImGui::GetIO().WantTextInput || ImGui::GetActiveID() != 0)
        {
            return;
        }
        if (isPressed(ImGuiMod_Ctrl | ImGuiKey_S) && !draft.isSaved())
        {
            (void)saveLater(sound);
        }
        if (isPressed(ImGuiKey_Space))
        {
            isRecording() ? stopRecording() : isPlaying() ? stop() : tell(play());
        }
        if (isPressed(ImGuiMod_Ctrl | ImGuiKey_Z, true) && !draft.undo())
        {
            tell(Done::failure("there's nothing to undo"));
        }
        if ((isPressed(ImGuiMod_Ctrl | ImGuiKey_Y, true) || isPressed(ImGuiMod_Ctrl | ImGuiMod_Shift | ImGuiKey_Z, true)) && !draft.redo())
        {
            tell(Done::failure("there's nothing to do again"));
        }
        readEditKeys(draft);
        CORE_ASSERT(getSounds().find(sound.path) == &sound);
    }

    void SoundWindow::readEditKeys(SoundDraft& draft)
    {
        const bool isCut = isPressed(ImGuiMod_Ctrl | ImGuiKey_X);
        if ((isCut || isPressed(ImGuiMod_Ctrl | ImGuiKey_C)) && draft.getChosen().isPart())
        {
            keepCopied(draft.copy(), draft.getMix().rate);
        }
        isCut || isPressed(ImGuiKey_Delete) ? tell(draft.remove()) : void();
        isPressed(ImGuiMod_Ctrl | ImGuiKey_V) ? tell(paste(draft)) : void();
        if (isPressed(ImGuiMod_Ctrl | ImGuiKey_A))
        {
            draft.choose({ 0, (int)draft.getMix().tracks.size() - 1, 0, draft.getMix().countFrames() });
        }
        if (isPressed(ImGuiKey_F))
        {
            mView.isAll = true;
        }
        CORE_ASSERT(mView.wide >= 0.0);
    }
}
