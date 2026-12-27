#include <algorithm>
#include <cmath>
#include <utility>

#include <IconsFontAwesome6.h>
#include <imgui_internal.h>
#include <misc/cpp/imgui_stdlib.h>

#include <core/Assert.h>

#include "Look.h"
#include "SoundWindow.h"
#include "editor/Editor.h"
#include "editor/FileGuess.h"

// What a new sound can begin with: a recording, a file, or one of those that are ready-made
namespace editor
{
    namespace
    {
        constexpr ImVec4 CHOSEN = { 0.20f, 0.42f, 0.74f, 1.0f };
        constexpr ImU32 WAVE = IM_COL32(92, 168, 255, 255);

        // All of it, as wide and tall as that
        void drawWave(const std::vector<float>& samples, ImVec2 size)
        {
            const ImVec2 at = ImGui::GetCursorScreenPos();
            const float middle = at.y + size.y * 0.5f;
            const float peak = std::max(synth::findPeak({ samples }), 0.05f);
            ImDrawList* pList = ImGui::GetWindowDrawList();
            CORE_ASSERT(size.x > 0.0f && size.y > 0.0f);
            pList->AddRectFilled(at, { at.x + size.x, at.y + size.y }, ImGui::GetColorU32(ImGuiCol_FrameBg), 3.0f);
            const std::size_t each = std::max<std::size_t>((std::size_t)((float)samples.size() / size.x), 1);
            for (std::size_t i = 0; i * each < samples.size() && (float)i < size.x; i++)
            {
                const auto from = samples.begin() + (std::ptrdiff_t)(i * each);
                const auto found = std::minmax_element(from, samples.begin() + (std::ptrdiff_t)std::min((i + 1) * each, samples.size()));
                const float half = size.y * 0.46f / peak;
                pList->AddRectFilled({ at.x + (float)i, middle - *found.second * half }, { at.x + (float)i + 1.0f, middle - *found.first * half + 1.0f }, WAVE);
            }
            ImGui::Dummy(size);
            CORE_ASSERT(peak > 0.0f);
        }
    }

    void SoundWindow::drawStart()
    {
        ImGui::BeginChild("##start");
        ImGui::Spacing();
        ImGui::PushFont(nullptr, ImGui::GetStyle().FontSizeBase * 1.45f);
        ImGui::TextUnformatted("Make a sound");
        ImGui::PopFont();
        ImGui::PushTextWrapPos(0.0f);
        mNewThing.empty() ? ImGui::TextDisabled("Record one, or click the one that's nearest to what you have in mind and change it from there.") : ImGui::TextDisabled("It's given to %s.", startLarge(SoundFiles::getName(mNewThing)).c_str());
        ImGui::PopTextWrapPos();
        if (isRecording())
        {
            drawRecording();
        }
        else
        {
            ImGui::Button(ICON_FA_MICROPHONE "  Record One") ? tell(startRecording()) : void();
            ImGui::SetItemTooltip("With your microphone");
            ImGui::SameLine();
            ImGui::Button(ICON_FA_FOLDER_OPEN "  Open a File...") ? ImGui::OpenPopup("##open") : void();
            ImGui::SameLine();
            if (ImGui::Button("Start With Nothing"))
            {
                mpNew = nullptr;
                mIsNaming = false;
                mIsNewWanted = true;
            }
            if (getSounds().getShown() != nullptr)
            {
                ImGui::SameLine();
                mIsStarting = !ImGui::Button("Back") && mIsStarting;
            }
            drawOpen();
            drawRecorded();
            drawGallery();
        }
        mToldFor > 0.0f ? ImGui::TextColored(WARNING_COLOR, "%s", mTold.c_str()) : void();
        drawNew();
        ImGui::EndChild();
        CORE_ASSERT(ImGui::GetCurrentContext() != nullptr);
    }

    // While it goes on
    void SoundWindow::drawRecording()
    {
        const std::vector<float>& heard = mMicrophone.getHeard();
        const bool isAlone = getSounds().getShown() == nullptr || mIsStarting;
        CORE_ASSERT(isRecording());
        if (isAlone)
        {
            ImGui::Button(ICON_FA_STOP "  Stop Recording") ? stopRecording() : void();
            ImGui::SameLine();
            drawMeter(mLevel);
            ImGui::SameLine();
        }
        ImGui::TextColored(FAILURE_COLOR, "Recording with %s, %.1f s", mMicrophone.getName().c_str(), (float)heard.size() / (float)SoundMix::USUAL_RATE);
        drawWave(heard, { std::max(ImGui::GetContentRegionAvail().x - 16.0f, 60.0f), 70.0f });
        CORE_ASSERT(ImGui::GetCurrentContext() != nullptr);
    }

    // One that has no name yet
    void SoundWindow::drawRecorded()
    {
        if (mRecorded.empty())
        {
            return;
        }
        ImGui::SeparatorText("Your Recording");
        drawWave(mRecorded, { std::min(ImGui::GetContentRegionAvail().x - 16.0f, 420.0f), 50.0f });
        if (ImGui::Button(isPlaying() ? ICON_FA_STOP "  Stop###hear" : ICON_FA_PLAY "  Hear It###hear"))
        {
            const bool isHeard = isPlaying();
            stop();
            isHeard || mPlayer.play({ mRecorded }, SoundMix::USUAL_RATE, 0, mRecorded.size(), false) ? void() : tell(Done::failure("there's nothing to hear it with on this computer"));
        }
        ImGui::SameLine();
        if (ImGui::Button("Use It..."))
        {
            mIsNaming = true;
            mIsNewWanted = true;
        }
        ImGui::SameLine();
        if (ImGui::Button("Throw It Away"))
        {
            stop();
            mRecorded.clear();
        }
        CORE_ASSERT(ImGui::GetCurrentContext() != nullptr);
    }

    void SoundWindow::hearStarter()
    {
        CORE_ASSERT(mpNew != nullptr);
        mStarter = makeStarter(*mpNew, mWay);
        stop();
        mPlayer.play(mStarter, SoundMix::USUAL_RATE, 0, mStarter.front().size(), false) ? void() : tell(Done::failure("there's nothing to hear it with on this computer"));
        CORE_ASSERT(!mStarter.empty());
    }

    void SoundWindow::drawGallery()
    {
        constexpr float WIDE = 112.0f;
        const float below = mpNew != nullptr ? ImGui::GetTextLineHeightWithSpacing() + 4.0f * ImGui::GetFrameHeightWithSpacing() + 10.0f : 0.0f;
        ImGui::BeginChild("##gallery", { 0.0f, -std::max(below, 4.0f) });
        const char* pGroup = "";
        for (const StarterSound& starter : listStarterSounds())
        {
            const bool isNewGroup = std::string_view(pGroup) != starter.pGroup;
            isNewGroup ? ImGui::SeparatorText(starter.pGroup) : void();
            const float next = ImGui::GetItemRectMax().x + ImGui::GetStyle().ItemSpacing.x + WIDE;
            isNewGroup || next > ImGui::GetWindowPos().x + ImGui::GetContentRegionMax().x ? void() : ImGui::SameLine();
            pGroup = starter.pGroup;
            ImGui::PushStyleColor(ImGuiCol_Button, mpNew == &starter ? CHOSEN : ImGui::GetStyleColorVec4(ImGuiCol_Button));
            if (ImGui::Button(starter.pLabel, { WIDE, 30.0f }))
            {
                mWay.seed = 0;
                mpNew = &starter;
                hearStarter();
            }
            ImGui::PopStyleColor();
            ImGui::SetItemTooltip("%s", starter.pHelp);
        }
        ImGui::EndChild();
        mpNew != nullptr ? drawWay() : void();
        CORE_ASSERT(ImGui::GetCurrentContext() != nullptr);
    }

    // How the one that was clicked is to differ
    void SoundWindow::drawWay()
    {
        bool isChanged = false;
        ImGui::SeparatorText(mpNew->pLabel);
        const auto slide = [&isChanged](const char* pLabel, float& value, float low, float high, const char* pFormat, const char* pHelp)
        {
            CORE_ASSERT(low < high);
            ImGui::SetNextItemWidth(200.0f);
            ImGui::SliderFloat(pLabel, &value, low, high, pFormat, ImGuiSliderFlags_AlwaysClamp);
            isChanged = ImGui::IsItemDeactivatedAfterEdit() || isChanged;
            ImGui::SetItemTooltip("%s", pHelp);
        };
        ImGui::BeginGroup();
        slide("Pitch", mWay.steps, -24.0f, 24.0f, "%+.0f", "Higher or deeper, by so many keys of a piano");
        slide("Length", mWay.length, 0.25f, 4.0f, "%.2f times", "Longer or shorter");
        slide("Bright", mWay.bright, -1.0f, 1.0f, "%+.2f", "Sharper, or as from farther off");
        slide("Crunchy", mWay.crunchy, 0.0f, 1.0f, "%.2f", "As from an old game console");
        ImGui::EndGroup();
        ImGui::SameLine(0.0f, 20.0f);
        ImGui::BeginGroup();
        mStarter.empty() ? void() : drawWave(mStarter.front(), { std::clamp(ImGui::GetContentRegionAvail().x - 8.0f, 60.0f, 420.0f), 54.0f });
        ImGui::Button(ICON_FA_PLAY "  Again") ? hearStarter() : void();
        ImGui::SameLine();
        if (ImGui::Button(ICON_FA_DICE "  Another Like It"))
        {
            mWay.seed++;
            isChanged = true;
        }
        ImGui::SetItemTooltip("A little different each time. A few that differ sound better than the same one over and over.");
        ImGui::SameLine();
        if (ImGui::Button("Use This One..."))
        {
            mNewName = mNewName.empty() || findStarterSound(mNewName) != nullptr ? mpNew->pLabel : mNewName;
            mIsNaming = false;
            mIsNewWanted = true;
        }
        ImGui::EndGroup();
        isChanged ? hearStarter() : void();
        CORE_ASSERT(mpNew != nullptr);
    }

    void SoundWindow::useNew()
    {
        CORE_ASSERT(!mNewName.empty());
        if (mIsNaming)
        {
            SoundMix mix;
            mix.tracks.push_back({ .name = "Recording" });
            SoundMix::put(mix.tracks.front(), 0, { mRecorded });
            mLater.emplace_back([this, mix, name = mNewName, thing = mNewThing]()
            {
                const core::Result<core::Data> made = getEditor().addSound(name, mix, thing);
                made.isOk() ? mRecorded.clear() : tell(Done::failure(made.getError()));
                mIsStarting = mIsStarting && !made.isOk();
            });
        }
        else
        {
            const std::string from = mpNew != nullptr ? std::string(mpNew->name) : std::string();
            useLater("sound new", { { "name", mNewName }, { "from", from }, { "pitch", (double)mWay.steps }, { "length", (double)mWay.length }, { "bright", (double)mWay.bright }, { "crunchy", (double)mWay.crunchy }, { "seed", (int)mWay.seed }, { "for", mNewThing } });
            mIsStarting = false;
        }
        stop();
    }

    void SoundWindow::drawNew()
    {
        if (std::exchange(mIsNewWanted, false))
        {
            ImGui::OpenPopup("##new");
        }
        if (!ImGui::BeginPopup("##new"))
        {
            return;
        }
        ImGui::TextUnformatted("What's it called?");
        ImGui::IsWindowAppearing() ? ImGui::SetKeyboardFocusHere() : void();
        ImGui::SetNextItemWidth(260.0f);
        const bool isEntered = ImGui::InputTextWithHint("##name", "Its name, such as Dragon Roar", &mNewName, ImGuiInputTextFlags_EnterReturnsTrue | ImGuiInputTextFlags_AutoSelectAll);
        const bool isFine = ProjectFiles::isNameFine(mNewName);
        ImGui::BeginDisabled(!isFine);
        if (ImGui::Button("Make It") || (isEntered && isFine))
        {
            useNew();
            mNewThing.clear();
            mNewName.clear();
            ImGui::CloseCurrentPopup();
        }
        ImGui::EndDisabled();
        ImGui::EndPopup();
        CORE_ASSERT(ImGui::GetCurrentContext() != nullptr);
    }
}
