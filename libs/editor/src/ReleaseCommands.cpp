#include <filesystem>
#include <string>

#include <core/Assert.h>
#include <engine/HostWindow.h>
#include <engine/Tools.h>

#include "editor/Editor.h"

// Commands for giving the open project to players
namespace editor
{
    namespace
    {
        using Outcome = core::Result<core::Data>;
    }

    Outcome Editor::startRelease(const std::string& name)
    {
        const ReleaseMaker::Platform* pPlatform = ReleaseMaker::find(name);
        if (pPlatform == nullptr || mpProject == nullptr)
        {
            return Outcome::failure(mpProject == nullptr ? "no project is open" : "there's no platform called " + name + "; release list says which there are");
        }
        if (!isAllSaved())
        {
            engine::logWarning("EDITOR: the scene has changes that aren't saved, so what's built won't have them");
        }
        if (!mReleaseMaker.start(mWorkplace, *mpProject, *pPlatform))
        {
            return Outcome::failure("CMake couldn't be started");
        }
        engine::logInfo("EDITOR: building %s for players, for %s", mpProject->name.c_str(), std::string(pPlatform->label).c_str());
        CORE_ASSERT(mReleaseMaker.isBusy());
        return core::Data(std::string(pPlatform->label));
    }

    void Editor::updateRelease()
    {
        const Builder::State state = mReleaseMaker.update(mLog);
        if (state == Builder::State::FAILED)
        {
            engine::logWarning("EDITOR: the build for players couldn't be made; the lines above say why");
        }
        else if (state == Builder::State::BUILT)
        {
            CORE_ASSERT(!mReleaseMaker.getMade().empty());
            engine::logInfo("EDITOR: made %s", mReleaseMaker.getMade().c_str());
        }
        CORE_ASSERT(state != Builder::State::BUILDING || mReleaseMaker.isBusy());
    }

    std::optional<Outcome> Editor::finishRelease() const
    {
        if (mReleaseMaker.isBusy())
        {
            return std::nullopt;
        }
        if (!mReleaseMaker.getMade().empty())
        {
            return core::Data(mReleaseMaker.getMade());
        }
        std::string text = mReleaseMaker.getMistakes().empty() ? "it was stopped" : "it couldn't be made";
        for (const std::string& mistake : mReleaseMaker.getMistakes())
        {
            text += "\n" + mistake;
        }
        CORE_ASSERT(!text.empty());
        return Outcome::failure(text);
    }

    void Editor::addReleaseCommands()
    {
        const auto list = [this](const core::Data&) -> Outcome
        {
            core::Data all = core::Data::makeGroup();
            for (const ReleaseMaker::Platform& platform : ReleaseMaker::getPlatforms())
            {
                all.set(platform.name, std::string(platform.label) + (ReleaseMaker::isReady(mWorkplace, platform) ? "" : " (the first takes several minutes)"));
            }
            return all;
        };
        const auto showIt = [this](const core::Data&) -> Outcome
        {
            const std::string folder = std::filesystem::path(mReleaseMaker.getMade()).parent_path().make_preferred().string();
            return engine::HostWindow::openOutside(folder) ? Outcome(core::Data(mReleaseMaker.getMade())) : Outcome::failure("couldn't open " + folder);
        };
        const auto stop = [this](const core::Data&) -> Outcome
        {
            mReleaseMaker.stop();
            return core::Data();
        };
        const auto open = [this](const core::Data&) -> Outcome
        {
            show(*find("Build for Players"));
            return core::Data();
        };
        const std::string usual(ReleaseMaker::getPlatforms().front().name);
        mCommands.add({ .name = "release open", .help = "Shows the window for giving the game to players", .run = open, .menu = "File/Build for Players..." });
        mCommands.add({ .name = "release list", .help = "What the game can be built for", .run = list });
        mCommands.add({ .name = "release make",
                        .help = "Makes the open project into one file to give to players, and says where it is",
                        .run = [this, usual](const core::Data& given) { return startRelease(given.get("platform").getText(usual)); },
                        .arguments = { { "platform", "computer, web, quest or quest-vulkan; this kind of computer unless given", false } },
                        .finish = [this](const core::Data&) { return finishRelease(); },
                        .canRun = [this]() { return mpProject != nullptr && !mReleaseMaker.isBusy(); } });
        mCommands.add({ .name = "release stop", .help = "Gives up on the one being made", .run = stop, .canRun = [this]() { return mReleaseMaker.isBusy(); } });
        mCommands.add({ .name = "release show", .help = "Opens the folder the last one is in", .run = showIt, .canRun = [this]() { return !mReleaseMaker.getMade().empty(); } });
        CORE_ASSERT(mCommands.find("release make") != nullptr);
        CORE_ASSERT(mCommands.find("release stop") != nullptr);
    }
}
