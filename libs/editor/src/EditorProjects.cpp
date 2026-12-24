#include <utility>

#include <imgui.h>

#include <core/Assert.h>
#include <engine/Storage.h>
#include <engine/Tools.h>

#include "editor/Editor.h"

// Opening a project, building it, and swapping its code for a newer build
namespace editor
{
    bool Editor::openProject(const std::string& name)
    {
        const Project* pProject = findProject(mProjects, name);
        if (pProject == nullptr)
        {
            return false;
        }
        CORE_ASSERT(!pProject->target.empty());
        if (pProject == mpProject && mCode.isLoaded() && mCode.isNewest(getLibrary(mWorkplace, *pProject)))
        {
            mNextProject.clear();
            return true;
        }
        mNextProject = pProject->target; // Not right away, as this may be running one of the commands that would go with it
        return true;
    }

    bool Editor::buildProject()
    {
        if (mpProject == nullptr || mBuilder.isBuilding())
        {
            return false;
        }
        const bool isStarted = mBuilder.start(mWorkplace, *mpProject);
        if (isStarted)
        {
            engine::logInfo("EDITOR: building %s", mpProject->name.c_str());
        }
        else
        {
            engine::logWarning("EDITOR: couldn't start CMake to build %s", mpProject->name.c_str());
        }
        CORE_ASSERT(isStarted == mBuilder.isBuilding());
        return isStarted;
    }

    void Editor::updateProject()
    {
        const Builder::State build = mBuilder.update(mLog);
        if (build == Builder::State::BUILT)
        {
            takeBuild();
        }
        else if (build == Builder::State::FAILED)
        {
            engine::logWarning("EDITOR: the build failed; the lines above say why");
            show(*find("Console"));
        }
        if (mNextProject.empty() || mBuilder.isBuilding()) // One thing at a time
        {
            return;
        }
        const std::string name = std::exchange(mNextProject, std::string());
        if (const Project* pProject = findProject(mProjects, name))
        {
            switchProject(*pProject);
        }
        CORE_ASSERT(mNextProject.empty());
    }

    void Editor::switchProject(const Project& project)
    {
        mPlayer.stop();
        removeGameWindows();
        mCode.clear();
        mpProject = &project;
        showTitle();
        const bool isLoaded = loadGame();
        CORE_ASSERT(isLoaded == mCode.isLoaded());
        if (!isLoaded && !buildProject())
        {
            engine::logWarning("EDITOR: %s has to be built before it can be played", project.name.c_str());
        }
        CORE_ASSERT(mpProject != nullptr);
    }

    bool Editor::loadGame()
    {
        if (!CORE_ASSERT(mpProject != nullptr) || !CORE_ASSERT(!mPlayer.isPlaying()))
        {
            return false;
        }
        const core::Result<bool> result = mCode.load(getLibrary(mWorkplace, *mpProject));
        if (!result.isOk())
        {
            engine::logInfo("EDITOR: %s", result.getError().c_str());
            return false;
        }
        addGameWindows();
        engine::logInfo("EDITOR: opened %s", mpProject->name.c_str());
        return true;
    }

    void Editor::takeBuild()
    {
        if (!CORE_ASSERT(mpProject != nullptr))
        {
            return;
        }
        if (mCode.isNewest(getLibrary(mWorkplace, *mpProject)))
        {
            engine::logInfo("EDITOR: %s was up to date already", mpProject->name.c_str());
            return;
        }
        const bool wasPlaying = mPlayer.isPlaying();
        mPlayer.stop();
        removeGameWindows();
        if (loadGame() && wasPlaying)
        {
            mPlayer.start();
        }
        CORE_ASSERT(mCode.isLoaded() || !mPlayer.isPlaying());
    }

    void Editor::addGameWindows()
    {
        CORE_ASSERT(mpProject != nullptr);
        CORE_ASSERT(mWindows.size() == mOwnWindows);
        const core::Data& kept = mKept.get(mpProject->target);
        for (const WindowMaker& makeWindow : mCode.getWindowMakers())
        {
            addWindow(makeWindow());
        }
        for (std::size_t i = mOwnWindows; i < mWindows.size(); i++)
        {
            Window& window = *mWindows[i];
            window.onLoad(kept.get(window.getTitle()).get("data"));
            window.mIsOpen = kept.get(window.getTitle()).get("open").getFlag();
        }
    }

    void Editor::keepGameWindows()
    {
        if (mpProject == nullptr || mWindows.size() <= mOwnWindows)
        {
            return;
        }
        core::Data windows = core::Data::makeGroup();
        for (std::size_t i = mOwnWindows; i < mWindows.size(); i++)
        {
            core::Data data = core::Data::makeGroup();
            mWindows[i]->onSave(data);
            core::Data window = core::Data::makeGroup();
            window.set("open", mWindows[i]->isOpen());
            window.set("data", std::move(data));
            windows.set(mWindows[i]->getTitle(), std::move(window));
        }
        CORE_ASSERT(windows.getCount() > 0);
        mKept.set(mpProject->target, std::move(windows));
        CORE_ASSERT(mKept.has(mpProject->target));
    }

    void Editor::removeGameWindows()
    {
        keepGameWindows();
        mCommands.shorten(mOwnCommands);
        mWindows.erase(mWindows.begin() + (std::ptrdiff_t)mOwnWindows, mWindows.end());
        CORE_ASSERT(mWindows.size() == mOwnWindows);
        CORE_ASSERT(mCommands.getAll().size() == mOwnCommands);
    }

    void Editor::showTitle()
    {
        CORE_ASSERT(mpProject != nullptr);
        mHost.setTitle(mpProject->name + " - Editor");
    }

    void Editor::drawProjectMenu()
    {
        if (!ImGui::BeginMenu("File"))
        {
            return;
        }
        if (ImGui::BeginMenu("Open Project", !mProjects.empty()))
        {
            for (const Project& project : mProjects)
            {
                const bool isOpen = mpProject != nullptr && mpProject->target == project.target;
                if (ImGui::MenuItem(project.name.c_str(), nullptr, isOpen))
                {
                    core::Data given = core::Data::makeGroup();
                    given.set("name", project.target);
                    use("project open", given);
                }
            }
            ImGui::EndMenu();
        }
        ImGui::EndMenu();
    }

    int runEditor(const std::string& project)
    {
        const core::Result<Workplace> read = readWorkplace(engine::getProgramFolder() + "editor.json");
        if (!read.isOk())
        {
            engine::logWarning("EDITOR: %s", read.getError().c_str());
            return 1;
        }
        Editor editor(read.getValue());
        return editor.run(project) ? 0 : 1;
    }
}
