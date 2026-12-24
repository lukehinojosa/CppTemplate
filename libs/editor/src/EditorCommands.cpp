#include <imgui.h>

#include <core/Assert.h>

#include "editor/Editor.h"

// What the editor itself can be told to do. Windows add their own in onCommands().
namespace editor
{
    namespace
    {
        using Outcome = core::Result<core::Data>;
    }

    void Editor::addCommands()
    {
        const auto status = [this](const core::Data&) -> Outcome
        {
            core::Data data = core::Data::makeGroup();
            data.set("game", mSettings.game);
            data.set("state", getName(mPlayer.getState()));
            data.set("scene", mPlayer.getGame().getSceneName());
            return data;
        };
        const auto quit = [this](const core::Data&) -> Outcome
        {
            close();
            return core::Data();
        };
        mCommands.add({ .name = "editor status", .help = "Says which game this is and whether it's running", .run = status });
        mCommands.add({ .name = "editor quit", .help = "Closes the editor", .run = quit, .menu = "File/Quit" });
        addPlayCommands();
        addWindowCommands();
        addLayoutCommands();
        CORE_ASSERT(mCommands.find("editor status") != nullptr);
    }

    void Editor::addPlayCommands()
    {
        const auto isPlaying = [this]() { return mPlayer.isPlaying(); };
        const auto start = [this](const core::Data&) -> Outcome
        {
            mPlayer.start();
            return core::Data(getName(mPlayer.getState()));
        };
        const auto stop = [this](const core::Data&) -> Outcome
        {
            mPlayer.stop();
            return core::Data(getName(mPlayer.getState()));
        };
        const auto toggle = [this](const core::Data&) -> Outcome
        {
            mPlayer.isPlaying() ? mPlayer.stop() : mPlayer.start();
            return core::Data(getName(mPlayer.getState()));
        };
        const auto pause = [this](const core::Data&) -> Outcome
        {
            mPlayer.setPaused(!mPlayer.isPaused());
            return core::Data(getName(mPlayer.getState()));
        };
        const auto step = [this](const core::Data&) -> Outcome
        {
            mPlayer.step();
            return core::Data(getName(mPlayer.getState()));
        };
        const auto isPaused = [this]() { return mPlayer.isPaused(); };
        mCommands.add({ .name = "play start", .help = "Starts the game", .run = start });
        mCommands.add({ .name = "play stop", .help = "Stops the game", .run = stop, .canRun = isPlaying });
        mCommands.add({ .name = "play toggle",
                        .help = "Starts the game, or stops it",
                        .run = toggle,
                        .menu = "Play/Play",
                        .shortcut = ImGuiMod_Ctrl | ImGuiKey_P,
                        .worksInGame = true,
                        .isOn = isPlaying });
        mCommands.add({ .name = "play pause",
                        .help = "Holds the game as it is, or lets it carry on",
                        .run = pause,
                        .menu = "Play/Pause",
                        .shortcut = ImGuiMod_Ctrl | ImGuiMod_Shift | ImGuiKey_P,
                        .worksInGame = true,
                        .canRun = isPlaying,
                        .isOn = isPaused });
        mCommands.add({ .name = "play step",
                        .help = "Moves a paused game on by one fixed step",
                        .run = step,
                        .menu = "Play/Step",
                        .shortcut = ImGuiMod_Ctrl | ImGuiMod_Alt | ImGuiKey_P,
                        .worksInGame = true,
                        .canRun = isPlaying });
        CORE_ASSERT(mCommands.find("play step") != nullptr);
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
                window.set("open", pWindow->isOpen());
                windows.add(std::move(window));
            }
            return windows;
        };
        const Argument title = { "title", "the window's, such as Console" };
        mCommands.add({ .name = "window open", .help = "Opens a window, or brings it to the front", .run = [set](const core::Data& given) { return set(given, true); }, .arguments = { title } });
        mCommands.add({ .name = "window close", .help = "Closes a window", .run = [set](const core::Data& given) { return set(given, false); }, .arguments = { title } });
        mCommands.add({ .name = "window list", .help = "Lists every window there is", .run = list });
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
        mCommands.add({ .name = "layout reset", .help = "Puts every window where it is at first", .run = reset });
        mCommands.add({ .name = "layout list", .help = "Lists the saved layouts", .run = list });
        CORE_ASSERT(mCommands.find("layout list") != nullptr);
    }
}
