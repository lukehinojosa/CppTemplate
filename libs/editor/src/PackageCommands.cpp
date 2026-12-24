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

    Outcome Editor::startPackage(const std::string& name)
    {
        const Packager::Platform* pPlatform = Packager::find(name);
        if (pPlatform == nullptr || mpProject == nullptr)
        {
            return Outcome::failure(mpProject == nullptr ? "no project is open" : "there's no platform called " + name + "; package list says which there are");
        }
        if (mScene.isOpen() && !mScene.isSaved())
        {
            engine::logWarning("EDITOR: the scene has changes that aren't saved, so the package won't have them");
        }
        if (!mPackager.start(mWorkplace, *mpProject, *pPlatform))
        {
            return Outcome::failure("CMake couldn't be started");
        }
        engine::logInfo("EDITOR: packaging %s for %s", mpProject->name.c_str(), std::string(pPlatform->label).c_str());
        CORE_ASSERT(mPackager.isBusy());
        return core::Data(std::string(pPlatform->label));
    }

    void Editor::updatePackage()
    {
        const Builder::State state = mPackager.update(mLog);
        if (state == Builder::State::FAILED)
        {
            engine::logWarning("EDITOR: the package couldn't be made; the lines above say why");
        }
        else if (state == Builder::State::BUILT)
        {
            CORE_ASSERT(!mPackager.getMade().empty());
            engine::logInfo("EDITOR: made %s", mPackager.getMade().c_str());
        }
        CORE_ASSERT(state != Builder::State::BUILDING || mPackager.isBusy());
    }

    std::optional<Outcome> Editor::finishPackage() const
    {
        if (mPackager.isBusy())
        {
            return std::nullopt;
        }
        if (!mPackager.getMade().empty())
        {
            return core::Data(mPackager.getMade());
        }
        std::string text = mPackager.getMistakes().empty() ? "it was stopped" : "it couldn't be made";
        for (const std::string& mistake : mPackager.getMistakes())
        {
            text += "\n" + mistake;
        }
        CORE_ASSERT(!text.empty());
        return Outcome::failure(text);
    }

    void Editor::addPackageCommands()
    {
        const auto list = [this](const core::Data&) -> Outcome
        {
            core::Data all = core::Data::makeGroup();
            for (const Packager::Platform& platform : Packager::getPlatforms())
            {
                all.set(platform.name, std::string(platform.label) + (Packager::isReady(mWorkplace, platform) ? "" : " (the first takes several minutes)"));
            }
            return all;
        };
        const auto showIt = [this](const core::Data&) -> Outcome
        {
            const std::string folder = std::filesystem::path(mPackager.getMade()).parent_path().make_preferred().string();
            return engine::HostWindow::openOutside(folder) ? Outcome(core::Data(mPackager.getMade())) : Outcome::failure("couldn't open " + folder);
        };
        const auto stop = [this](const core::Data&) -> Outcome
        {
            mPackager.stop();
            return core::Data();
        };
        const auto open = [this](const core::Data&) -> Outcome
        {
            show(*find("Package"));
            return core::Data();
        };
        const std::string usual(Packager::getPlatforms().front().name);
        mCommands.add({ .name = "package open", .help = "Shows the window that packages are made with", .run = open, .menu = "File/Package..." });
        mCommands.add({ .name = "package list", .help = "What packages can be made for", .run = list });
        mCommands.add({ .name = "package make",
                        .help = "Makes the open project into one file to give to players, and says where it is",
                        .run = [this, usual](const core::Data& given) { return startPackage(given.get("platform").getText(usual)); },
                        .arguments = { { "platform", "computer, web, quest or quest-vulkan; this kind of computer unless given", false } },
                        .finish = [this](const core::Data&) { return finishPackage(); },
                        .canRun = [this]() { return mpProject != nullptr && !mPackager.isBusy(); } });
        mCommands.add({ .name = "package stop", .help = "Gives up on the one being made", .run = stop, .canRun = [this]() { return mPackager.isBusy(); } });
        mCommands.add({ .name = "package show", .help = "Opens the folder the last one is in", .run = showIt, .canRun = [this]() { return !mPackager.getMade().empty(); } });
        CORE_ASSERT(mCommands.find("package make") != nullptr);
        CORE_ASSERT(mCommands.find("package stop") != nullptr);
    }
}
