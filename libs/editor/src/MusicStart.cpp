#include <algorithm>
#include <string>

#include <IconsFontAwesome6.h>
#include <imgui_internal.h>
#include <misc/cpp/imgui_stdlib.h>

#include <core/Assert.h>

#include "Look.h"
#include "MusicLook.h"
#include "MusicWindow.h"
#include "editor/Editor.h"

// What a new song can begin with: a beat that's tapped, a MIDI file, or one that's ready-made
namespace editor
{
    void MusicWindow::hearStarter(const StarterSong& starter)
    {
        const bool isSame = mpHeard == &starter && isPlaying();
        stop();
        if (isSame)
        {
            return;
        }
        if (!mPlayer.open())
        {
            tell(Done::failure("there's nothing to hear it with on this computer"));
            return;
        }
        CORE_ASSERT(starter.make != nullptr);
        mPlayer.setSong(starter.make());
        mPlayer.get().setIntensity(1.0f);
        mPlayer.get().setClick(false);
        mPlayer.get().setRound(false); // So that all its parts are heard
        mPlayer.get().play();
        mpHeard = &starter;
        mHeard.clear();
        mHeardVersion = -1;
        CORE_ASSERT(mpHeard != nullptr);
    }

    void MusicWindow::drawStart()
    {
        ImGui::BeginChild("##start");
        ImGui::Spacing();
        ImGui::PushFont(nullptr, ImGui::GetStyle().FontSizeBase * 1.45f);
        ImGui::TextUnformatted("Make some music");
        ImGui::PopFont();
        ImGui::PushTextWrapPos(0.0f);
        ImGui::TextDisabled("Tap the beat that's in your head, or begin with one that's near to what you want and change it from there.");
        ImGui::PopTextWrapPos();
        ImGui::Spacing();
        const auto begin = [this](bool isTapped)
        {
            mpNew = nullptr;
            mIsTapWanted = isTapped;
            mIsNewWanted = true;
        };
        ImGui::Button(ICON_FA_HAND_POINTER "  Tap a Beat") ? begin(true) : void();
        drawHelp("With the space bar. It's lined up for you.");
        ImGui::SameLine();
        ImGui::Button(ICON_FA_FOLDER_OPEN "  Open a File...") ? ImGui::OpenPopup("##open") : void();
        drawHelp("A song of this project, or a MIDI file from any other music program");
        ImGui::SameLine();
        ImGui::Button("Start With Nothing") ? begin(false) : void();
        if (getSongs().getShown() != nullptr)
        {
            ImGui::SameLine();
            if (ImGui::Button("Back"))
            {
                stop();
                mIsStarting = false;
            }
        }
        drawOpen();
        drawStarters();
        mToldFor > 0.0f ? ImGui::TextColored(WARNING_COLOR, "%s", mTold.c_str()) : void();
        drawNew();
        ImGui::EndChild();
        CORE_ASSERT(ImGui::GetCurrentContext() != nullptr);
    }

    void MusicWindow::drawStarters()
    {
        constexpr float WIDE = 236.0f;
        constexpr float TALL = 92.0f;
        const float space = ImGui::GetStyle().ItemSpacing.x;
        const int across = std::max((int)((ImGui::GetContentRegionAvail().x + space) / (WIDE + space)), 1);
        ImGui::SeparatorText("Ready-Made");
        CORE_ASSERT(!listStarterSongs().empty());
        int i = 0;
        for (const StarterSong& starter : listStarterSongs())
        {
            i % across > 0 ? ImGui::SameLine() : void();
            i++;
            ImGui::PushID(starter.pLabel);
            ImGui::PushStyleColor(ImGuiCol_ChildBg, ImGui::GetStyleColorVec4(ImGuiCol_FrameBg));
            ImGui::BeginChild("##card", { WIDE, TALL }, ImGuiChildFlags_AlwaysUseWindowPadding);
            ImGui::TextUnformatted(starter.pLabel);
            ImGui::PushTextWrapPos(0.0f);
            ImGui::TextDisabled("%s", starter.pHelp);
            ImGui::PopTextWrapPos();
            ImGui::SetCursorPosY(TALL - ImGui::GetFrameHeight() - ImGui::GetStyle().WindowPadding.y);
            const bool isHeard = mpHeard == &starter && isPlaying();
            ImGui::Button(isHeard ? ICON_FA_STOP "  Stop###hear" : ICON_FA_PLAY "  Hear It###hear") ? hearStarter(starter) : void();
            ImGui::SameLine(0.0f, 4.0f);
            if (ImGui::Button("Use It"))
            {
                mpNew = &starter;
                mIsTapWanted = false;
                mIsNewWanted = true;
            }
            drawHelp((std::string("A game can ask it for: ") + starter.pParts).c_str());
            ImGui::EndChild();
            ImGui::PopStyleColor();
            ImGui::PopID();
        }
        CORE_ASSERT(i == (int)listStarterSongs().size());
    }

    void MusicWindow::drawNew()
    {
        if (mIsNewWanted)
        {
            mNewName = !mNewName.empty() ? mNewName : mpNew != nullptr ? mpNew->pLabel : "My Song";
            ImGui::OpenPopup("Name it");
            mIsNewWanted = false;
        }
        if (!ImGui::BeginPopupModal("Name it", nullptr, ImGuiWindowFlags_AlwaysAutoResize))
        {
            return;
        }
        ImGui::IsWindowAppearing() ? ImGui::SetKeyboardFocusHere() : void();
        ImGui::SetNextItemWidth(260.0f);
        const bool isEntered = ImGui::InputText("##name", &mNewName, ImGuiInputTextFlags_EnterReturnsTrue | ImGuiInputTextFlags_AutoSelectAll);
        ImGui::TextDisabled("It's kept in assets/music");
        ImGui::BeginDisabled(mNewName.empty());
        if (ImGui::Button("Make It") || (isEntered && !mNewName.empty()))
        {
            std::vector<std::pair<std::string, core::Data>> given = { { "name", mNewName } };
            mpNew != nullptr ? given.push_back({ "from", std::string(mpNew->name) }) : void();
            stop();
            useLater("music new", given);
            mLater.emplace_back([this, isTapped = mIsTapWanted]()
            {
                const bool isThere = getSongs().getShown() != nullptr && SongFiles::getName(getSongs().getShown()->path) == SongFiles::getName(mNewName + ".song");
                mIsStarting = mIsStarting && !isThere;
                isThere && isTapped ? startTapping(true) : void();
                isThere ? mNewName.clear() : void();
            });
            ImGui::CloseCurrentPopup();
        }
        ImGui::EndDisabled();
        ImGui::SameLine();
        ImGui::Button("Cancel") || ImGui::IsKeyPressed(ImGuiKey_Escape) ? ImGui::CloseCurrentPopup() : void();
        ImGui::EndPopup();
        CORE_ASSERT(ImGui::GetCurrentContext() != nullptr);
    }
}
