#include <imgui.h>

#include <core/Assert.h>

#include "editor/Editor.h"

// What the editor itself can be told to do. Windows add their own in onCommands().
namespace editor
{
    namespace
    {
        using Outcome = core::Result<core::Data>;

        constexpr std::int64_t MOST_STEPS = 100000; // In one go, about half an hour of the game
    }

    void Editor::addCommands()
    {
        const auto status = [this](const core::Data&) -> Outcome { return describeStatus(); };
        const auto quit = [this](const core::Data&) -> Outcome
        {
            close();
            return core::Data();
        };
        const auto finishQuit = [](const core::Data&) -> std::optional<Outcome> { return std::nullopt; }; // See stopListening()
        mCommands.add({ .name = "editor status", .help = "Says which project is open and whether it's running", .run = status });
        addSceneCommands();
        addGlobalCommands();
        addProjectCommands();
        const Argument discard = { "discard", "whether to give up changes that aren't saved", false, Argument::Kind::FLAG };
        mCommands.add({ .name = "editor quit", .help = "Closes the editor", .run = quit, .arguments = { discard }, .menu = "File/Quit", .startsSection = true, .finish = finishQuit, .losesChanges = true, .losesGlobal = true });
        addEditCommands();
        addSearchCommands();
        addObjectCommands();
        addChosenCommands();
        addComponentCommands();
        addConflictCommands();
        addPrefabCommands();
        addAssetCommands();
        addSettingsCommands();
        addValueCommands();
        addEventCommands();
        addReleaseCommands();
        addPackageCommands();
        addPackageListing();
        addPackageSources();
        addPackageMaking();
        addPlayCommands();
        addMakingCommands();
        addPlayChangeCommands();
        addWindowCommands();
        addLayoutCommands();
        addWorkspaceCommands();
        addCaptureCommands();
        CORE_ASSERT(mCommands.find("editor status") != nullptr);
    }

    core::Data Editor::describeStatus() const
    {
        core::Data data = core::Data::makeGroup();
        data.set("project", mpProject != nullptr ? mpProject->target : std::string());
        data.set("ready", mCode.isLoaded());
        data.set("building", mBuilder.isBuilding());
        data.set("waiting", mBuild.isWaiting);
        data.set("state", getName(mPlayer.getState()));
        if (mPlayer.canRewind())
        {
            data.set("rewind", describeRewind());
        }
        data.set("vr", mPlayer.isVrOn());
        data.set("in headset", mPlayer.isRemote() ? mPlayer.getRemote().getStatus().isInHeadset : mPlayer.getGame().isInHeadset());
        data.set("scene", mPlayer.isPlaying() ? mPlayer.getSceneName() : std::string());
        if (mPlayer.isRemote())
        {
            data.set("connected", describeConnection());
        }
        data.set("open", mScene.getPath());
        data.set("global", mGlobal.getPath());
        data.set("saved", isAllSaved());
        data.set("warnings", mLog.getCount(engine::LogLevel::WARNING));
        data.set("errors", mLog.getCount(engine::LogLevel::FAILURE));
        CORE_ASSERT(data.get("project").getText().empty() == (mpProject == nullptr));
        CORE_ASSERT(data.has("state"));
        return data;
    }

    void Editor::startPlaying(bool isWhole)
    {
        if (mStage.isOpen())
        {
            mPlayer.stop();
            finishStage();
        }
        if (mPlayer.isPlaying())
        {
            return;
        }
        prepareToPlay();
        mPlayer.start(isWhole || !mScene.isOpen() || mScene.isPrefab() ? std::string() : mScene.getPath());
        CORE_ASSERT(mPlayer.isPlaying());
    }

    void Editor::prepareToPlay()
    {
        CORE_ASSERT(!mPlayer.isPlaying());
        followPlayed(); // As it may only just have stopped
        mPlayChanges.clear();
        mScene.keepCopy(); // As the game might crash, and the editor with it
        mScene.lend(true);
        mGlobal.keepCopy();
        mGlobal.lend(true);
    }

    void Editor::addProjectCommands()
    {
        const auto open = [this](const core::Data& given) -> Outcome
        {
            const std::string name = given.get("name").getText();
            return openProject(name) ? Outcome(core::Data(name)) : Outcome::failure("there's no project called " + name + "; \"project list\" lists them");
        };
        const auto list = [this](const core::Data&) -> Outcome
        {
            core::Data projects = core::Data::makeList();
            for (const Project& project : mProjects)
            {
                core::Data data = core::Data::makeGroup();
                data.set("target", project.target);
                data.set("name", project.name);
                data.set("folder", project.folder);
                projects.add(std::move(data));
            }
            return projects;
        };
        const Argument discard = { "discard", "whether to give up changes to the scene that aren't saved", false, Argument::Kind::FLAG };
        const auto finishOpen = [this](const core::Data&) { return finishBuild(true); };
        mCommands.add({ .name = "project open", .help = "Opens a project, building it first if it never was", .run = open, .arguments = { { "name", "the project's, such as sandbox" }, discard }, .finish = finishOpen, .losesChanges = true, .losesGlobal = true });
        mCommands.add({ .name = "project list", .help = "Lists the projects that can be opened", .run = list });
        addBuildCommands();
        CORE_ASSERT(mCommands.find("project build") != nullptr);
    }

    void Editor::addPlayCommands()
    {
        const auto canPlay = [this]() { return mPlayer.isPlaying() || mCode.isLoaded(); };
        const auto isPlaying = [this]() { return mPlayer.isPlaying(); };
        const auto start = [this](const core::Data& given) -> Outcome
        {
            startPlaying(given.get("whole").getFlag());
            mPlayer.setPaused(given.get("paused").getFlag(mPlayer.isPaused()));
            return core::Data(getName(mPlayer.getState()));
        };
        const auto finishStart = [this](const core::Data&) -> std::optional<Outcome>
        {
            if (mPlayer.getState() == Player::State::STARTING)
            {
                return std::nullopt;
            }
            return mPlayer.isPlaying() ? Outcome(core::Data(getName(mPlayer.getState()))) : Outcome::failure("the game didn't start; \"console get\" may say why");
        };
        const auto stop = [this](const core::Data&) -> Outcome
        {
            mPlayer.stop();
            return core::Data(getName(mPlayer.getState()));
        };
        const auto toggle = [this](const core::Data&) -> Outcome
        {
            mPlayer.isPlaying() ? mPlayer.stop() : startPlaying();
            return core::Data(getName(mPlayer.getState()));
        };
        mCommands.add({ .name = "play start",
                        .help = "Plays the open scene, as Play does, or the whole game",
                        .run = start,
                        .arguments = { { "paused", "whether to hold it after its first frame", false, Argument::Kind::FLAG }, { "whole", "whether to start as players do, whichever scene is open", false, Argument::Kind::FLAG } },
                        .finish = finishStart,
                        .canRun = canPlay });
        mCommands.add({ .name = "play stop", .help = "Stops the game, or lets go of the one it's connected to, which carries on by itself", .run = stop, .canRun = isPlaying });
        mCommands.add({ .name = "play toggle",
                        .help = "Starts the game, or stops it",
                        .run = toggle,
                        .menu = "Play/Play",
                        .shortcut = ImGuiMod_Ctrl | ImGuiKey_P,
                        .worksInGame = true,
                        .canRun = canPlay,
                        .isOn = isPlaying });
        const auto startWhole = [this](const core::Data&) -> Outcome
        {
            startPlaying(true);
            return core::Data(getName(mPlayer.getState()));
        };
        mCommands.add({ .name = "play whole", .help = "Starts the game as players do, whichever scene is open", .run = startWhole, .menu = "Play/Play From the Start", .finish = finishStart, .canRun = [this]() { return !mPlayer.isPlaying() && mCode.isLoaded(); } });
        addPauseCommands();
        addRewindCommands();
        addConnectCommands();
        addVrCommands();
        CORE_ASSERT(mCommands.find("play start") != nullptr);
        CORE_ASSERT(mCommands.find("play step") != nullptr);
    }

    void Editor::addMakingCommands()
    {
        CORE_ASSERT(mCommands.find("effect new") == nullptr);
        addStageCommands();
        addLibraryCommands();
        addDrawingCommands();
        addEffectCommands();
        addShaderCommands();
        addSoundCommands();
        addTileCommands();
        addWorldCommands();
        CORE_ASSERT(mCommands.find("effect new") != nullptr);
        CORE_ASSERT(mCommands.find("sound new") != nullptr);
    }

    void Editor::addPauseCommands()
    {
        const auto isPlaying = [this]() { return mPlayer.isPlaying(); };
        const auto isPaused = [this]() { return mPlayer.isPaused(); };
        const auto pause = [this](const core::Data& given) -> Outcome
        {
            mPlayer.setPaused(given.get("on").getFlag(!mPlayer.isPaused()));
            return core::Data(getName(mPlayer.getState()));
        };
        const auto step = [this](const core::Data& given) -> Outcome
        {
            const std::int64_t count = given.get("count").getWhole(1);
            if (count < 1 || count > MOST_STEPS)
            {
                return Outcome::failure("it can take from 1 to " + std::to_string(MOST_STEPS) + " steps");
            }
            mPlayer.step((int)count);
            return core::Data(getName(mPlayer.getState()));
        };
        const auto finishStep = [this](const core::Data& started) -> std::optional<Outcome> { return mPlayer.isStepping() ? std::nullopt : std::optional<Outcome>(started); };
        mCommands.add({ .name = "play pause",
                        .help = "Holds the game as it is, or lets it carry on",
                        .run = pause,
                        .arguments = { { "on", "whether to hold it, or the other way round from now unless given", false, Argument::Kind::FLAG } },
                        .menu = "Play/Pause",
                        .shortcut = ImGuiMod_Ctrl | ImGuiMod_Shift | ImGuiKey_P,
                        .worksInGame = true,
                        .canRun = isPlaying,
                        .isOn = isPaused });
        mCommands.add({ .name = "play step",
                        .help = "Holds the game, and moves it on by a fixed step or more",
                        .run = step,
                        .arguments = { { "count", "how many steps, 1 unless given", false, Argument::Kind::WHOLE } },
                        .menu = "Play/Step",
                        .shortcut = ImGuiMod_Ctrl | ImGuiMod_Alt | ImGuiKey_P,
                        .worksInGame = true,
                        .finish = finishStep,
                        .canRun = isPlaying });
        CORE_ASSERT(mCommands.find("play pause") != nullptr);
        CORE_ASSERT(mCommands.find("play step") != nullptr);
    }

    core::Result<core::Data> Editor::takeOut(const core::Data& given)
    {
        Window* pWindow = find(given.get("title").getText());
        if (pWindow == nullptr)
        {
            return Outcome::failure("there's no window called " + given.get("title").getText());
        }
        std::array<float, 4> at = findRoomToFloat(*pWindow);
        const std::array<const char*, 4> names = { "left", "top", "width", "height" };
        for (std::size_t i = 0; i < at.size(); i++)
        {
            at[i] = given.has(names[i]) ? (float)given.get(names[i]).getNumber() / mHost.getScale() : at[i];
        }
        pWindow->mFloatAt = at;
        show(*pWindow);
        return core::Data(pWindow->getTitle());
    }

    void Editor::addWindowCommands()
    {
        const auto set = [this](const core::Data& given, bool isOpen) -> Outcome
        {
            Window* pWindow = find(given.get("title").getText());
            if (pWindow == nullptr)
            {
                return Outcome::failure("there's no window called " + given.get("title").getText());
            }
            if (isOpen)
            {
                show(*pWindow);
            }
            else
            {
                pWindow->mIsOpen = false;
            }
            return core::Data(pWindow->getTitle());
        };
        const auto list = [this](const core::Data&) -> Outcome
        {
            core::Data windows = core::Data::makeList();
            for (const std::unique_ptr<Window>& pWindow : mWindows)
            {
                core::Data window = core::Data::makeGroup();
                window.set("title", pWindow->getTitle());
                window.set("help", pWindow->getHelp());
                window.set("open", pWindow->isOpen());
                window.set("outside", pWindow->isOpen() && pWindow->mViewport != 0);
                windows.add(std::move(window));
            }
            return windows;
        };
        const Argument title = { "title", "the window's, such as Console" };
        mCommands.add({ .name = "window open", .help = "Opens a window, or brings it to the front", .run = [set](const core::Data& given) { return set(given, true); }, .arguments = { title } });
        mCommands.add({ .name = "window close", .help = "Closes a window", .run = [set](const core::Data& given) { return set(given, false); }, .arguments = { title } });
        mCommands.add({ .name = "window list", .help = "Lists every window there is", .run = list });
        const auto pixels = [](const char* pName, const char* pHelp) { return Argument{ pName, pHelp, false, Argument::Kind::NUMBER }; };
        mCommands.add({ .name = "window float",
                        .help = "Takes a window out from among the others, onto another monitor if there is one",
                        .run = [this](const core::Data& given) { return takeOut(given); },
                        .arguments = { title,
                                       pixels("left", "how far right of the editor's corner to put it, in pixels"),
                                       pixels("top", "how far below it"),
                                       pixels("width", "how wide it's to be"),
                                       pixels("height", "how tall") } });
        CORE_ASSERT(mCommands.find("window list") != nullptr);
    }

    void Editor::addLayoutCommands()
    {
        const auto save = [this](const core::Data& given) -> Outcome { return mLayouts.save(given.get("name").getText(), describeLayout()); };
        const auto load = [this](const core::Data& given) -> Outcome
        {
            Outcome read = mLayouts.load(given.get("name").getText());
            if (!read.isOk())
            {
                return read;
            }
            useLayout(read.getValue());
            return given.get("name");
        };
        const auto remove = [this](const core::Data& given) -> Outcome { return mLayouts.remove(given.get("name").getText()); };
        const auto reset = [this](const core::Data&) -> Outcome
        {
            useLayout({});
            return core::Data();
        };
        const auto list = [this](const core::Data&) -> Outcome
        {
            core::Data names = core::Data::makeList();
            for (const std::string& name : mLayouts.getNames())
            {
                names.add(name);
            }
            return names;
        };
        const Argument name = { "name", "what the layout is called" };
        mCommands.add({ .name = "layout save", .help = "Keeps where every window is under a name", .run = save, .arguments = { name } });
        mCommands.add({ .name = "layout load", .help = "Puts every window back where it was in a saved layout", .run = load, .arguments = { name } });
        mCommands.add({ .name = "layout delete", .help = "Deletes a saved layout", .run = remove, .arguments = { name } });
        mCommands.add({ .name = "layout reset", .help = "Puts every window where it is at first in this workspace", .run = reset });
        mCommands.add({ .name = "layout list", .help = "Lists the saved layouts", .run = list });
        CORE_ASSERT(mCommands.find("layout list") != nullptr);
    }
}
