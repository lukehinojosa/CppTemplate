#include "editor/Editor.h"

#include <cmath>
#include <filesystem>
#include <utility>

#include <imgui.h>

#include <core/Assert.h>
#include <engine/Tools.h>

// Connecting to a game that runs by itself, on this computer or in a headset
namespace editor
{
    using Outcome = core::Result<core::Data>;

    namespace
    {
        constexpr float SECONDS_TO_WAIT = 30.0f; // A game takes a while to start in a headset
        constexpr std::size_t MOST_WATCHED = 32;
    }

    Outcome Editor::connectGame(bool isOnDevice)
    {
        CORE_ASSERT(mpProject != nullptr);
        if (mPlayer.isPlaying())
        {
            return Outcome::failure(mPlayer.isRemote() ? "it's connected to a game already" : "the game that plays here has to stop first");
        }
        prepareToPlay();
        mConnectTrouble.clear();
        if (!mPlayer.connect())
        {
            return Outcome::failure("this computer lets nothing listen for the game");
        }
        const core::Result<bool> started = mLink.start(mWorkplace, *mpProject, mPlayer.getRemote().getDoor(), isOnDevice);
        if (!started.isOk())
        {
            mPlayer.stop();
            return Outcome::failure(started.getError());
        }
        engine::logInfo("EDITOR: waiting for %s", mpProject->name.c_str());
        return describeConnection();
    }

    std::optional<Outcome> Editor::finishConnecting() const
    {
        if (mPlayer.getState() == Player::State::STARTING)
        {
            return std::nullopt;
        }
        CORE_ASSERT(mPlayer.isPlaying() || !mPlayer.isRemote());
        return mPlayer.isRemote() ? Outcome(describeConnection()) : Outcome::failure(mConnectTrouble.empty() ? "it was stopped first" : mConnectTrouble);
    }

    core::Data Editor::describeConnection() const
    {
        const remote::Status& status = mPlayer.getRemote().getStatus();
        CORE_ASSERT(mPlayer.isRemote());
        core::Data data = core::Data::makeGroup();
        data.set("game", status.title);
        data.set("on", mLink.isOnDevice() ? "a headset or phone" : "this computer");
        data.set("in VR", status.isInHeadset);
        data.set("frames a second", status.frameSeconds > 0.0 ? std::round(10.0 / status.frameSeconds) / 10.0 : 0.0);
        data.set("eye", objects::writeValue(status.eye.position));
        data.set("facing", objects::writeValue(status.eye.forward));
        CORE_ASSERT(data.has("game"));
        return data;
    }

    void Editor::updateConnection(bool wasRemote)
    {
        remote::RemoteGame& game = mPlayer.getRemote();
        mLink.update(ImGui::GetIO().DeltaTime, mLog);
        for (const remote::RemoteGame::Line& line : game.takeLines())
        {
            mLog.onLine(line.level, line.text.c_str());
        }
        if (mPlayer.isRemote() && mPlayer.getState() == Player::State::STARTING)
        {
            const bool isLate = mLink.getSeconds() > SECONDS_TO_WAIT;
            if (isLate || !mLink.getTrouble().empty())
            {
                mConnectTrouble = !mLink.getTrouble().empty() ? mLink.getTrouble() : "no game answered; " + mpProject->name + " has to be running" + (mLink.isOnDevice() ? " in the headset or on the phone" : " on this computer, from this build");
                mPlayer.stop();
                engine::logWarning("EDITOR: %s", mConnectTrouble.c_str());
            }
        }
        if (mPlayer.isRemote())
        {
            Edits::Ids chosen = getChosenEdits().getChosen();
            chosen.resize(std::min(chosen.size(), MOST_WATCHED));
            game.watch(chosen);
            return;
        }
        if (wasRemote && !game.getTrouble().empty())
        {
            mConnectTrouble = game.getTrouble();
            engine::logWarning("EDITOR: %s", mConnectTrouble.c_str());
        }
        mLink.stop();
        CORE_ASSERT(!mLink.isOn());
    }

    std::string Editor::describeState() const
    {
        if (mBuilder.isBuilding() || mBuild.hasFailed)
        {
            return mBuilder.isBuilding() ? "Building " + mBuilder.getProgress() : "Build failed";
        }
        std::string state = getName(mPlayer.getState());
        if (!mPlayer.isRemote())
        {
            const std::string what = mStage.getFile().empty() ? "on" : std::filesystem::path(mStage.getFile()).filename().string() + " on";
            const std::string stage = mStage.isOpen() ? " " + what + " a stage (" + mStage.getView().label + "). Nothing here changes your game." : std::string();
            return state + stage + describeVr();
        }
        const remote::Status& status = mPlayer.getRemote().getStatus();
        CORE_ASSERT(status.frameSeconds >= 0.0);
        const std::string rate = status.frameSeconds > 0.0 ? engine::format(", %.0f frames a second", 1.0 / status.frameSeconds) : std::string();
        return mPlayer.getState() == Player::State::STARTING ? "Waiting for the game" : state + (status.isInHeadset ? " in the headset" : " by itself") + rate;
    }

    void Editor::addConnectCommands()
    {
        const auto canConnect = [this]() { return mCode.isLoaded() && !mPlayer.isPlaying(); };
        const auto connect = [this](const core::Data& given) { return connectGame(given.get("headset").getFlag()); };
        const auto connectDevice = [this](const core::Data&) { return connectGame(true); };
        const auto finish = [this](const core::Data&) { return finishConnecting(); };
        mCommands.add({ .name = "play connect",
                        .help = "Shows and changes the open project's game while it runs by itself: on this computer, or in a headset or on a phone that's plugged in, starting it there. \"play stop\" lets go of it again.",
                        .run = connect,
                        .arguments = { { "headset", "whether it's in a headset or on a phone", false, Argument::Kind::FLAG } },
                        .menu = "Play/Connect to the Game on This Computer",
                        .startsSection = true,
                        .finish = finish,
                        .canRun = canConnect });
        mCommands.add({ .name = "play connect_headset",
                        .help = "The same as \"play connect --headset\"",
                        .run = connectDevice,
                        .menu = "Play/Connect to the Game in the Headset",
                        .finish = finish,
                        .canRun = canConnect });
        CORE_ASSERT(mCommands.find("play connect") != nullptr);
        CORE_ASSERT(mCommands.find("play connect_headset") != nullptr);
    }
}
