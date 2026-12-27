#include <algorithm>
#include <memory>
#include <utility>

#include <imgui.h>

#include <core/Assert.h>
#include <engine/Game.h>
#include <engine/Storage.h>
#include <engine/Tools.h>
#include <engine/WatchedFiles.h>
#include <objects/Camera.h>
#include <objects/Canvas.h>
#include <objects/Theme.h>

#include "Files.h"
#include "ScenePreview.h"
#include "editor/Editor.h"

// Opening a project, and what goes with it
namespace editor
{
    namespace
    {
        // Has a hidden canvas be seen while something on it is chosen. Whether that changed any.
        [[nodiscard]] bool lookInto(const objects::World& world, const Edits& edits)
        {
            bool isChanged = false;
            for (objects::Canvas* pCanvas : world.listCanvases())
            {
                const auto isOnIt = [&edits, pCanvas](objects::Id id)
                {
                    const objects::GameObject* pObject = edits.find(id);
                    return pObject != nullptr && pCanvas->getObject().holds(*pObject);
                };
                const bool isLookedAt = std::any_of(edits.getChosen().begin(), edits.getChosen().end(), isOnIt);
                isChanged = isChanged || (isLookedAt != pCanvas->isLookedAt() && !pCanvas->isShown);
                pCanvas->setLookedAt(isLookedAt);
            }
            CORE_ASSERT(!world.isPlaying());
            return isChanged;
        }

        int findStyleVersion(const objects::World& world)
        {
            objects::Theme* pTheme = world.findComponent<objects::Theme>();
            return pTheme != nullptr ? pTheme->getKit().getVersion() : 0;
        }
    }

    bool Editor::openProject(const std::string& name)
    {
        const Project* pProject = findProject(mProjects, name);
        if (pProject == nullptr)
        {
            return false;
        }
        CORE_ASSERT(!pProject->target.empty());
        if (pProject == mpProject && mCode.isLoaded() && mCode.isNewest(editor::getLibrary(mWorkplace, *pProject)))
        {
            mNextProject.clear();
            return true;
        }
        mNextProject = pProject->target; // Not right away, as this may be running one of the commands that would go with it
        return true;
    }

    void Editor::updateProject()
    {
        updateBuild();
        updateRelease();
        readDetails(ImGui::GetIO().DeltaTime);
        mSettings.update(ImGui::GetIO().DeltaTime);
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
        finishStage();
        followPlayed();
        mPlayChanges.clear();
        if (mpProject != nullptr)
        {
            mLastScenes.set(mpProject->target, mScene.getLastScene());
        }
        removeGameWindows();
        mPlayer.setPreview(nullptr);
        mDrawings.closeAll(); // Whoever asked for this was asked about them
        mEffects.closeAll();
        mSounds.closeAll();
        mSongs.closeAll();
        mScene.setProject(project.folder, project.target);
        mGlobal.setProject(project.folder, project.target + ".global");
        mGlobalPath.clear();
        mFiles.setProject(project.folder);
        mImporter.setProject(project.target);
        mSettings.setProject(project.folder, project.target);
        mCode.clear();
        mpProject = &project;
        mBuild = { .isAutomatic = mBuild.isAutomatic };
        showTitle();
        const bool isLoaded = !mCode.isOld(editor::getLibrary(mWorkplace, project)) && loadGame();
        CORE_ASSERT(isLoaded == mCode.isLoaded());
        if (!isLoaded && !buildProject(true))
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
        const core::Result<bool> result = mCode.load(editor::getLibrary(mWorkplace, *mpProject));
        if (!result.isOk())
        {
            engine::logInfo("EDITOR: %s", result.getError().c_str());
            return false;
        }
        addGameWindows();
        engine::logInfo("EDITOR: opened %s", mpProject->name.c_str());
        followGlobal(); // First, as the scene can point at what's in it
        if (!mScene.isOpen())
        {
            openLastScene();
        }
        return true;
    }

    void Editor::openLastScene()
    {
        CORE_ASSERT(mpProject != nullptr);
        CORE_ASSERT(!mScene.isOpen());
        if (mScene.recover())
        {
            return;
        }
        const std::vector<std::string> scenes = listScenes();
        const std::string last = mLastScenes.get(mpProject->target).getText();
        const bool isThere = std::find(scenes.begin(), scenes.end(), last) != scenes.end();
        const std::string path = isThere ? last : !scenes.empty() ? scenes.front() : std::string();
        const Edits::Outcome opened = path.empty() ? Edits::Outcome(true) : mScene.open(path);
        if (!opened.isOk())
        {
            engine::logWarning("EDITOR: %s", opened.getError().c_str());
        }
    }

    bool Editor::lookIntoCanvases()
    {
        bool isOther = false;
        for (const objects::World* pWorld : { &mScene.getWorld(), &mGlobal.getWorld() })
        {
            CORE_ASSERT(!pWorld->isPlaying());
            isOther = lookInto(*pWorld, getChosenEdits()) || isOther;
        }
        return isOther;
    }

    void Editor::updateScene()
    {
        mScene.update(ImGui::GetIO().DeltaTime);
        mGlobal.update(ImGui::GetIO().DeltaTime);
        followGlobal();
        constexpr int FRAMES_TO_PLACE = 3; // Until every window is where the layout has it
        const bool isAsking = ImGui::IsPopupOpen("", ImGuiPopupFlags_AnyPopupId | ImGuiPopupFlags_AnyPopupLevel); // Which another window would close
        if (ImGui::GetFrameCount() > FRAMES_TO_PLACE && !isAsking && (mScene.getSettling().takeNew() || mGlobal.getSettling().takeNew()))
        {
            showBeside("Conflicts", "Inspector");
        }
        if (!mPlayer.isPlaying())
        {
            mScene.lend(false);
            mGlobal.lend(false);
        }
        showTitle();
        const bool isOther = lookIntoCanvases();
        const objects::Camera* pCamera = mScene.getWorld().findComponent<objects::Camera>();
        const bool canShow = mScene.isOpen() && mCode.isLoaded() && pCamera != nullptr;
        if (mPlayer.isPlaying() || !canShow)
        {
            mPlayer.setPreview(nullptr);
            mShownVersion = -1;
            return;
        }
        const int style = findStyleVersion(mScene.getWorld()) + findStyleVersion(mGlobal.getWorld()); // As a theme's file can be edited meanwhile
        const int version = mScene.getWorld().getVersion() + mGlobal.getWorld().getVersion() + style + engine::WatchedFiles::countEdits(); // Each only goes up
        if (mShownVersion < 0)
        {
            const auto makePreview = [this]() -> std::unique_ptr<engine::Game>
            {
                const engine::GameMaker makeGame = mCode.findGame();
                const std::unique_ptr<engine::Game> pGame = makeGame != nullptr ? makeGame() : nullptr; // Only for its settings
                return std::make_unique<ScenePreview>(pGame != nullptr ? pGame->getConfig() : engine::GameConfig(), mScene.getWorld());
            };
            mPlayer.setPreview(makePreview);
        }
        if (isOther || version != mShownVersion || pCamera->isMoving())
        {
            mPlayer.refreshPreview();
        }
        mShownVersion = version;
        CORE_ASSERT(mShownVersion >= 0);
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
        for (const std::unique_ptr<Window>& pWindow : mWindows)
        {
            pWindow->onCodeGoes();
        }
        mCommands.shorten(mOwnCommands);
        mWindows.erase(mWindows.begin() + (std::ptrdiff_t)mOwnWindows, mWindows.end());
        CORE_ASSERT(mWindows.size() == mOwnWindows);
        CORE_ASSERT(mCommands.getAll().size() == mOwnCommands);
    }

    void Editor::showTitle()
    {
        const std::string scene = mScene.isOpen() ? mScene.getName() + (isAllSaved() ? " - " : "* - ") : std::string();
        const std::string title = scene + (mpProject != nullptr ? mpProject->name + " - Editor" : std::string("Editor"));
        if (title != mShownTitle)
        {
            mHost.setTitle(title);
            mShownTitle = title;
        }
        CORE_ASSERT(!mShownTitle.empty());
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
        drawSceneMenu();
        ImGui::EndMenu();
    }

    void Editor::drawSceneMenu()
    {
        CORE_ASSERT(ImGui::GetCurrentContext() != nullptr);
        ImGui::Separator();
        if (ImGui::MenuItem("New Scene...", nullptr, false, mpProject != nullptr))
        {
            askName("New scene", "scene new");
        }
        if (!ImGui::BeginMenu("Open Scene", mpProject != nullptr))
        {
            return;
        }
        if (!CORE_ASSERT(mpProject != nullptr))
        {
            ImGui::EndMenu();
            return;
        }
        const std::vector<std::string> scenes = listScenes();
        for (const std::string& path : scenes)
        {
            if (ImGui::MenuItem(path.c_str(), nullptr, path == mScene.getPath()))
            {
                core::Data given = core::Data::makeGroup();
                given.set("name", path);
                use("scene open", given);
            }
        }
        if (scenes.empty())
        {
            ImGui::TextDisabled("There are none yet");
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

    std::vector<std::string> Editor::findFilesFor(std::string_view endings) const
    {
        constexpr const char* ASSETS = "assets/";
        const Project* pProject = getProject();
        std::vector<std::string> paths;
        for (const std::string& folder : { pProject != nullptr ? pProject->folder + "/" + ASSETS : std::string(ASSETS), std::string(ASSETS) })
        {
            for (const std::string& file : editor::findFiles(folder, endings))
            {
                const std::string path = ASSETS + file;
                if (std::find(paths.begin(), paths.end(), path) == paths.end())
                {
                    paths.push_back(path);
                }
            }
        }
        CORE_ASSERT(!endings.empty());
        return paths;
    }
}
