#include "editor/Editor.h"

#include <algorithm>
#include <array>
#include <deque>
#include <utility>

#include <IconsFontAwesome6.h>
#include <imgui.h>
#include <imgui_internal.h>

#include <core/Assert.h>
#include <core/Threads.h>
#include <engine/Input.h>
#include <engine/Storage.h>
#include <engine/Tools.h>

#include "AroundShots.h"
#include "CardWindow.h"
#include "ConflictsWindow.h"
#include "ConsoleWindow.h"
#include "CostsWindow.h"
#include "EffectWindow.h"
#include "MusicWindow.h"
#include "SoundWindow.h"
#include "EventsWindow.h"
#include "DefaultLayout.h"
#include "GameWindow.h"
#include "HierarchyWindow.h"
#include "ImportWindow.h"
#include "InspectorWindow.h"
#include "Look.h"
#include "Menu.h"
#include "PackagesWindow.h"
#include "ReleaseWindow.h"
#include "PhoneWindow.h"
#include "PixelWindow.h"
#include "TileWindow.h"
#include "WorldWindow.h"
#include "PlayChangesWindow.h"
#include "LibraryWindow.h"
#include "ProjectWindow.h"
#include "SceneWindow.h"
#include "SettingsWindow.h"
#include "StageWindow.h"
#include "StartWindow.h"
#include "ValuesWindow.h"

namespace editor
{
    namespace
    {
        constexpr const char* GAME_TITLE = "Game";
        constexpr const char* DOCKS = "Docks";
        constexpr float BUTTON_WIDTH = 34.0f;

        bool drawIcon(const char* pIcon, const char* pTip, bool isOn, bool isEnabled)
        {
            CORE_ASSERT(pIcon != nullptr);
            CORE_ASSERT(pTip != nullptr);
            ImGui::BeginDisabled(!isEnabled);
            ImGui::PushStyleColor(ImGuiCol_Button, ImGui::GetStyleColorVec4(isOn ? ImGuiCol_ButtonActive : ImGuiCol_Button));
            const bool isClicked = ImGui::Button(pIcon, { BUTTON_WIDTH, 0.0f });
            ImGui::PopStyleColor();
            ImGui::EndDisabled();
            if (ImGui::IsItemHovered(ImGuiHoveredFlags_ForTooltip | ImGuiHoveredFlags_AllowWhenDisabled))
            {
                ImGui::SetTooltip("%s", pTip);
            }
            return isClicked;
        }
    }

    Editor::Editor(Workplace workplace) : mWorkplace(std::move(workplace)), mFolder(mWorkplace.folder + "/.editor"), mGlobal(mFolder + "/unsaved"), mScene(mFolder + "/unsaved"), mFiles(mFolder + "/trash"), mImporter(mFiles, mWorkplace, mFolder + "/originals"), mLayouts(mFolder + "/layouts"), mKept(core::Data::makeGroup()), mLastScenes(core::Data::makeGroup())
    {
        CORE_ASSERT(!mWorkplace.folder.empty());
        CORE_ASSERT(!mWorkplace.gamesFolder.empty());
        mScene.setGlobal(&mGlobal.getWorld());
        mScene.getWorld().setServices({ .pBindings = &mSettings.getControls() }); // So that links can say which there are
        mGlobal.getWorld().setServices({ .pBindings = &mSettings.getControls() });
        mScene.getEdits().setBeside(&mGlobal.getEdits());
        mGlobal.getEdits().setBeside(&mScene.getEdits());
        mPlayEdits.setBeside(&mPlayGlobalEdits);
        mPlayGlobalEdits.setBeside(&mPlayEdits);
        mPlayEdits.setForPlay();
        mPlayGlobalEdits.setForPlay();
        const auto findConfig = [this]()
        {
            const engine::GameMaker makeGame = mCode.isLoaded() ? mCode.findGame() : nullptr;
            const std::unique_ptr<engine::Game> pGame = makeGame != nullptr ? makeGame() : nullptr; // Only for its settings
            return pGame != nullptr ? pGame->getConfig() : engine::GameConfig();
        };
        mStage.setUp(mWorkplace.folder + "/libs/editor/stages", findConfig);
        mPlayEdits.setOnChange([this](const std::vector<PlayChange>& changes) { mPlayer.tellChanges(false, changes); });
        mPlayGlobalEdits.setOnChange([this](const std::vector<PlayChange>& changes) { mPlayer.tellChanges(true, changes); });
    }

    Editor::~Editor()
    {
        CORE_ASSERT(!mPlayer.isPlaying());
    }

    bool Editor::run(const std::string& project)
    {
        if (!open())
        {
            engine::logWarning("EDITOR: couldn't open a window");
            return false;
        }
        mListener.start(mFolder);
        mPlayer.open([this]() { return mCode.findGame(); });
        if (!project.empty())
        {
            mNextProject.clear(); // Rather than the last one
            if (!openProject(project))
            {
                engine::logWarning("EDITOR: there's no project called %s", project.c_str());
            }
        }
        offerGit();
        // Bounded: ends when the editor is told to close
        while (!mIsClosing)
        {
            if (mHost.isClosing())
            {
                mHost.stayOpen(); // Until any changes are dealt with
                use("editor quit");
            }
            updateFrame();
            drawShots();
            const bool isPictureWanted = updateCaptures();
            engine::Image picture;
            mHost.beginFrame();
            drawFrame();
            mHost.endFrame(isPictureWanted ? &picture : nullptr);
            if (isPictureWanted)
            {
                takeCapture(picture);
            }
        }
        mSaver.finishAll();
        finishRequests();
        saveState();
        mPlayer.close();
        mLink.stop();
        mAround.clear();
        mImporter.stop();
        mPackages.stop();
        mMadePackage.packer.stop();
        mpShotRenderer.reset();
        mScene.unload();
        mGlobal.unload();
        CORE_ASSERT(!mPlayer.isPlaying());
        engine::setLogListener(nullptr);
        mWindows.clear();
        mPainter.unload();
        mHost.close();
        stopListening();
        return true;
    }

    bool Editor::open()
    {
        CORE_ASSERT(mWindows.empty());
        engine::setLogListener(&mLog);
        engine::HostWindow::Settings window;
        window.title = "Editor";
        window.makesVideo = true; // For phones
        if (!mHost.open(window))
        {
            engine::setLogListener(nullptr);
            return false;
        }
        styleEditor();
        mProjects = findProjects(mWorkplace.folder);
        mCode.open(mWorkplace.gamesFolder + "/loaded", mWorkplace.engine);
        addCommands();
        makeWindows();
        loadState();
        showRebuildMistakes();
        CORE_ASSERT(find(GAME_TITLE) != nullptr);
        return true;
    }

    void Editor::makeWindows()
    {
        addWindow(std::make_unique<SceneWindow>());
        addWindow(std::make_unique<GameWindow>());
        addWindow(std::make_unique<PhoneWindow>());
        addWindow(std::make_unique<HierarchyWindow>());
        addWindow(std::make_unique<InspectorWindow>("Inspector", InspectorWindow::Detail::USUAL));
        addWindow(std::make_unique<InspectorWindow>("Inspector (Debug)", InspectorWindow::Detail::ALL));
        addWindow(std::make_unique<ProjectWindow>());
        addWindow(std::make_unique<ConsoleWindow>());
        addWindow(std::make_unique<SettingsWindow>());
        addWindow(std::make_unique<ReleaseWindow>());
        addWindow(std::make_unique<PackagesWindow>());
        addWindow(std::make_unique<ValuesWindow>());
        addWindow(std::make_unique<ConflictsWindow>());
        addWindow(std::make_unique<PlayChangesWindow>());
        addWindow(std::make_unique<CostsWindow>());
        addWindow(std::make_unique<EventsWindow>());
        addWindow(std::make_unique<ImportWindow>());
        addWindow(std::make_unique<StageWindow>());
        addWindow(std::make_unique<LibraryWindow>());
        addWindow(std::make_unique<CardWindow>());
        addWindow(std::make_unique<PixelWindow>());
        addWindow(std::make_unique<EffectWindow>());
        addWindow(std::make_unique<SoundWindow>());
        addWindow(std::make_unique<MusicWindow>());
        addWindow(std::make_unique<TileWindow>());
        addWindow(std::make_unique<WorldWindow>());
        addWindow(std::make_unique<StartWindow>());
        for (const WindowMaker& makeWindow : getWindowMakers()) // Those of libraries, rather than of a game
        {
            addWindow(makeWindow());
        }
        mOwnWindows = mWindows.size();
        mOwnCommands = mCommands.getAll().size();
        CORE_ASSERT(mOwnWindows > 0);
    }

    void Editor::addWindow(std::unique_ptr<Window> pWindow)
    {
        if (!CORE_ASSERT(pWindow != nullptr) || !CORE_ASSERT(find(pWindow->getTitle()) == nullptr))
        {
            return;
        }
        pWindow->mpEditor = this;
        mWindows.push_back(std::move(pWindow));
        mWindows.back()->onCommands(mCommands);
    }

    Window* Editor::find(std::string_view title) const
    {
        const auto it = std::find_if(mWindows.begin(), mWindows.end(), [title](const std::unique_ptr<Window>& pWindow) { return pWindow->getTitle() == title; });
        return it != mWindows.end() ? it->get() : nullptr;
    }

    void Editor::show(Window& window)
    {
        CORE_ASSERT(window.mpEditor == this);
        if (!window.mBeside.empty())
        {
            placeBeside(window.getTitle(), window.mBeside);
        }
        window.mIsOpen = true;
        window.mIsWanted = true;
    }

    void Editor::placeBeside(const std::string& title, const std::string& other)
    {
        const ImGuiWindow* pBeside = ImGui::FindWindowByName(other.c_str());
        const bool isPlaced = ImGui::FindWindowByName(title.c_str()) != nullptr || ImGui::FindWindowSettingsByID(ImHashStr(title.c_str())) != nullptr;
        CORE_ASSERT(title != other);
        if (!isPlaced && pBeside != nullptr && pBeside->DockId != 0)
        {
            ImGui::DockBuilderDockWindow(title.c_str(), pBeside->DockId);
        }
    }

    void Editor::showBeside(const std::string& title, const std::string& other)
    {
        Window* pWindow = find(title);
        if (!CORE_ASSERT(pWindow != nullptr) || !CORE_ASSERT(find(other) != nullptr))
        {
            return;
        }
        placeBeside(title, other);
        show(*pWindow);
    }

    void Editor::use(std::string_view command, const core::Data& given)
    {
        CORE_ASSERT(!command.empty());
        const Command* pWanted = mCommands.find(command);
        if (pWanted != nullptr && !findLosses(*pWanted, given).empty())
        {
            mUnsaved = { .title = "Unsaved changes", .command = pWanted->name, .given = given, .name = {}, .isNew = true };
            return;
        }
        const core::Result<core::Data> result = mCommands.run(command, given);
        CORE_ASSERT(result.isOk() || !result.getError().empty());
        if (!result.isOk())
        {
            engine::logWarning("EDITOR: %s", result.getError().c_str());
            return;
        }
        const Command* pCommand = mCommands.find(command);
        if (pCommand != nullptr && pCommand->finish != nullptr)
        {
            mUnfinished.push_back({ 0, pCommand->name, result.getValue() });
        }
    }

    core::Data Editor::describeLayout() const
    {
        CORE_ASSERT(ImGui::GetCurrentContext() != nullptr);
        core::Data layout = core::Data::makeGroup();
        core::Data open = core::Data::makeList();
        for (const std::unique_ptr<Window>& pWindow : mWindows)
        {
            if (pWindow->isOpen())
            {
                open.add(pWindow->getTitle());
            }
        }
        layout.set("open", std::move(open));
        layout.set("places", ImGui::SaveIniSettingsToMemory());
        const engine::Vector2 corner = mHost.getCorner();
        core::Data from = core::Data::makeList();
        from.add((double)corner.x);
        from.add((double)corner.y);
        layout.set("corner", std::move(from));
        CORE_ASSERT(layout.has("places"));
        return layout;
    }

    void Editor::useLayout(const core::Data& layout)
    {
        const core::Data& open = layout.get("open");
        const core::Data& corner = layout.get("corner");
        const engine::Vector2 now = mHost.getCorner();
        const int right = corner.getCount() == 2 ? (int)(corner.at(0).getNumber() - (double)now.x) : 0;
        const int down = corner.getCount() == 2 ? (int)(corner.at(1).getNumber() - (double)now.y) : 0;
        const std::string places = moveOutside(layout.get("places").getText(), right, down); // So they stay where they were on the desk
        mNeedsFirstLayout = places.empty() || open.getCount() == 0;
        mNextPlaces = mNeedsFirstLayout ? std::string() : places;
        mShownNext.clear(); // Those were for the one before
        const std::span<const std::string_view> usual = listFirstWindows(mWorkspace.value_or(Role::CODE));
        for (const std::unique_ptr<Window>& pWindow : mWindows)
        {
            const bool isUsual = std::find(usual.begin(), usual.end(), pWindow->getTitle()) != usual.end();
            pWindow->mIsOpen = mNeedsFirstLayout && isUsual;
        }
        for (std::size_t i = 0; i < open.getCount(); i++)
        {
            if (Window* pWindow = find(open.at(i).getText()))
            {
                pWindow->mIsOpen = true;
            }
        }
        CORE_ASSERT(mNeedsFirstLayout == mNextPlaces.empty());
    }

    void Editor::loadState()
    {
        const core::Result<core::Data> read = engine::readData(mFolder + "/state.json");
        const core::Data state = read.isOk() ? read.getValue() : core::Data::makeGroup();
        // Whoever used it before there were any has their windows set out as for code
        mWorkspace = state.has("layout") && !state.has("workspace") ? std::optional(Role::CODE) : findRole(state.get("workspace").getText());
        mWorkspaces = state.get("workspaces").isGroup() ? state.get("workspaces") : core::Data::makeGroup();
        mAskedBy = mWorkspace;
        useLayout(state.get("layout"));
        mWorkspace.has_value() ? void() : show(*find("Start"));
        for (const std::unique_ptr<Window>& pWindow : mWindows)
        {
            pWindow->onLoad(state.get("windows").get(pWindow->getTitle()));
        }
        if (state.get("projects").isGroup())
        {
            mKept = state.get("projects");
        }
        if (state.get("scenes").isGroup())
        {
            mLastScenes = state.get("scenes");
        }
        mBuild.isAutomatic = state.get("builds_when_saved").getFlag(true);
        mHasOfferedGit = state.get("offered_git").getFlag();
        loadStops(state.get("event_pauses"));
        const core::Data& used = state.get("searched");
        for (std::size_t i = 0; i < used.getCount() && used.isList(); i++)
        {
            mUsed.push_back(used.at(i).getText());
        }
        mNextProject = state.get("project").getText();
        CORE_ASSERT(!mWindows.empty());
    }

    void Editor::saveState()
    {
        keepGameWindows();
        core::Data windows = core::Data::makeGroup();
        for (std::size_t i = 0; i < mOwnWindows; i++)
        {
            const std::unique_ptr<Window>& pWindow = mWindows[i];
            core::Data data = core::Data::makeGroup();
            pWindow->onSave(data);
            if (data.getCount() > 0)
            {
                windows.set(pWindow->getTitle(), std::move(data));
            }
        }
        core::Data state = core::Data::makeGroup();
        state.set("layout", mNextLayout.has_value() ? *mNextLayout : describeLayout());
        state.set("workspace", mWorkspace.has_value() ? std::string(getLabel(*mWorkspace).name) : std::string());
        state.set("workspaces", mWorkspaces);
        state.set("windows", std::move(windows));
        state.set("project", mpProject != nullptr ? mpProject->target : std::string());
        state.set("projects", mKept);
        if (mpProject != nullptr)
        {
            mLastScenes.set(mpProject->target, mScene.getLastScene());
        }
        state.set("scenes", mLastScenes);
        state.set("builds_when_saved", mBuild.isAutomatic);
        state.set("offered_git", mHasOfferedGit);
        core::Data used = core::Data::makeList();
        for (const std::string& key : mUsed)
        {
            used.add(key);
        }
        state.set("searched", std::move(used));
        state.set("event_pauses", saveStops());
        CORE_ASSERT(state.getCount() == 11);
        if (!engine::writeText(mFolder + "/state.json", state.write()))
        {
            engine::logWarning("EDITOR: couldn't write to %s, so the windows won't be where they are now next time", mFolder.c_str());
        }
    }

    void Editor::noteWritten(const std::vector<std::string>& paths)
    {
        CORE_ASSERT(core::isMainThread());
        mChangedFiles.insert(mChangedFiles.end(), paths.begin(), paths.end());
        mImporter.noteChanged(paths);
    }

    void Editor::updateFiles()
    {
        const std::vector<std::string> changed = mFiles.update(ImGui::GetIO().DeltaTime);
        mChangedFiles.insert(mChangedFiles.end(), changed.begin(), changed.end());
        mImporter.noteChanged(changed);
        mImporter.update(ImGui::GetIO().DeltaTime);
        mStage.noteChanged(changed);
        mDrawings.noteChanged(changed);
        mEffects.noteChanged(changed);
        mSounds.noteChanged(changed);
        mSongs.noteChanged(changed);
        mPainter.noteChanged(changed);
        mLibrary.setReady(hasCode() || (!mBuilder.isBuilding() && !mBuild.isWaiting));
        mLibrary.update();
        if (!mPlayer.isPlaying()) // The game has the scene until then
        {
            const std::vector<std::string> files = std::exchange(mChangedFiles, {});
            mScene.noteChanged(files);
            mGlobal.noteChanged(files);
        }
        followPackages();
        takeFiles(mHost.takeDropped(), true);
        takeFiles(mHost.takeChosen(), false);
        CORE_ASSERT(mpProject != nullptr || mFiles.getFolder().empty());
    }

    void Editor::takeFiles(const std::vector<std::string>& files, bool isDropped)
    {
        if (files.empty() || mpProject == nullptr)
        {
            return;
        }
        if (files.front().ends_with(".zip") || files.front().ends_with(".ZIP")) // Which can only be a package
        {
            core::Data given = core::Data::makeGroup();
            given.set("what", files.front());
            given.set("ask", true);
            show(*find("Packages"));
            use("package add", given);
            return;
        }
        Window& window = *find("Project");
        CardWindow& card = static_cast<CardWindow&>(*find("Card"));
        const ImVec2 mouse = ImGui::GetMousePos();
        const std::array<float, 4>& place = card.mWhole;
        const bool isOnCard = isDropped && card.mIsSeen && mouse.x >= place[0] && mouse.y >= place[1] && mouse.x < place[0] + place[2] && mouse.y < place[1] + place[3];
        CORE_ASSERT(window.mpEditor == this);
        CORE_ASSERT(card.mpEditor == this);
        if (!isOnCard || !card.take(files))
        {
            find("Start")->mIsSeen ? void() : show(window); // Whoever follows its steps would lose them
            static_cast<ProjectWindow&>(window).take(files);
        }
    }

    void Editor::updateFrame()
    {
        GameWindow* pGame = static_cast<GameWindow*>(find(GAME_TITLE));
        if (!CORE_ASSERT(pGame != nullptr))
        {
            return;
        }
        updateProject();
        answerRequests();
        const bool wasPlaying = mPlayer.getState() == Player::State::PLAYING;
        const bool isLeaving = mStage.isOpen() && mPlayer.isPlaying() && pGame->mHasFocus && !engine::isMouseLocked() && engine::isKeyPressed(engine::Key::ESCAPE);
        const bool isLetGo = wasPlaying && pGame->getArea().hasKeys && engine::isMouseLocked() && engine::isKeyPressed(engine::Key::ESCAPE);
        updateScene();
        updateFiles();
        const bool wasRemote = mPlayer.isRemote();
        isLeaving ? mPlayer.stop() : mStage.update(ImGui::GetIO().DeltaTime);
        engine::GameArea area = pGame->getArea();
        mHandedInput.update(area, mPlayer.getState() == Player::State::PLAYING, ImGui::GetIO().DeltaTime);
        mPlayer.update(area);
        mHost.setWaiting(!mPlayer.getGame().isPacedByHeadset());
        updateConnection(wasRemote);
        if (!mPlayer.isPlaying())
        {
            finishStage(); // If there was one, however it stopped
        }
        if (isLetGo && mPlayer.isPlaying() && engine::isMouseLocked()) // The game would have let go itself if it does so with Escape
        {
            pGame->releaseInput();
        }
        if (!wasPlaying && mPlayer.getState() == Player::State::PLAYING && !mPlayer.isRemote() && !mHandedInput.isInCharge())
        {
            pGame->takeInput();
        }
        mLog.update();
        for (const std::unique_ptr<Window>& pWindow : mWindows)
        {
            pWindow->onUpdate(ImGui::GetIO().DeltaTime);
        }
        settleLayout();
        // The editor would show the cursor again while the game has the mouse locked
        ImGuiIO& io = ImGui::GetIO();
        const bool isLocked = mPlayer.getState() == Player::State::PLAYING && pGame->getArea().hasKeys && engine::isMouseLocked();
        const ImGuiConfigFlags noCursor = ImGuiConfigFlags_NoMouseCursorChange;
        io.ConfigFlags = isLocked ? io.ConfigFlags | noCursor : io.ConfigFlags & ~noCursor;
        CORE_ASSERT(mNextPlaces.empty());
    }

    void Editor::drawFrame()
    {
        CORE_ASSERT(!mWindows.empty());
        CORE_ASSERT(find(GAME_TITLE) != nullptr);
        runShortcuts();
        drawMenus();
        drawToolbar();
        drawStatus();
        drawDocks();
        static_cast<GameWindow*>(find(GAME_TITLE))->forgetInput(); // Until it's drawn, if it is
        for (const std::unique_ptr<Window>& pWindow : mWindows)
        {
            drawWindow(*pWindow);
        }
        drawPointed();
        mSearch.draw(*this);
        drawQuestions();
    }

    void Editor::drawDocks()
    {
        const ImGuiID docks = ImGui::GetID(DOCKS);
        const ImVec2 size = ImGui::GetMainViewport()->WorkSize;
        CORE_ASSERT(docks != 0);
        CORE_ASSERT(mNextPlaces.empty());
        if (mNeedsFirstLayout && size.x > 0.0f && size.y > 0.0f)
        {
            arrangeWindows(mWorkspace.value_or(Role::CODE), docks, size);
            mNeedsFirstLayout = false;
            chooseFront();
        }
        ImGui::DockSpaceOverViewport(docks);
    }

    void Editor::chooseFront()
    {
        const std::span<const std::string_view> front = listFrontWindows(mWorkspace.value_or(Role::CODE));
        CORE_ASSERT(!front.empty());
        mShownNext.assign(front.begin(), front.end());
        if (!mWorkspace.has_value())
        {
            mShownNext.emplace_back("Start"); // Which asks whose it is
        }
        for (const std::unique_ptr<Window>& pWindow : mWindows)
        {
            if (pWindow->mIsOpen && pWindow->mIsWanted)
            {
                mShownNext.push_back(pWindow->getTitle());
            }
        }
        CORE_ASSERT(mShownNext.size() >= front.size());
    }

    void Editor::drawWindow(Window& window)
    {
        window.mIsSeen = false;
        window.mHasFocus = false;
        if (!window.mIsOpen)
        {
            return;
        }
        CORE_ASSERT(window.mpEditor == this);
        CORE_ASSERT(!window.getTitle().empty());
        if (window.mIsWanted)
        {
            ImGui::SetNextWindowFocus();
            window.mIsWanted = false;
        }
        ImGuiWindowClass kind;
        kind.DockNodeFlagsOverrideSet = ImGuiDockNodeFlags_NoCloseButton; // Each tab has its own
        ImGui::SetNextWindowClass(&kind);
        ImGui::SetNextWindowSize({ 460.0f, 340.0f }, ImGuiCond_FirstUseEver);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, window.isEdgeless() ? ImVec2(0.0f, 0.0f) : ImGui::GetStyle().WindowPadding);
        const ImGuiWindowFlags flags = window.isEdgeless() ? ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse : ImGuiWindowFlags_None;
        if (window.mFloatAt.has_value())
        {
            const std::array<float, 4>& at = *window.mFloatAt;
            ImGui::SetNextWindowDockID(0);
            ImGui::SetNextWindowPos({ at[0], at[1] });
            ImGui::SetNextWindowSize({ at[2], at[3] });
            window.mFloatAt.reset();
        }
        const bool isSeen = ImGui::Begin(window.getTitle().c_str(), &window.mIsOpen, flags);
        ImGui::PopStyleVar();
        drawTabMenu(window);
        const ImGuiViewport& viewport = *ImGui::GetWindowViewport(); // Also behind another tab
        window.mViewport = viewport.ID != ImGui::GetMainViewport()->ID ? viewport.ID : 0;
        if (isSeen)
        {
            const ImVec2 place = ImGui::GetWindowPos();
            const ImVec2 size = ImGui::GetWindowSize();
            const float scale = mHost.getScale();
            window.mIsSeen = true;
            window.mWhole = { place.x, place.y, size.x, size.y };
            window.mHasFocus = ImGui::IsWindowFocused(ImGuiFocusedFlags_RootAndChildWindows);
            window.mPlaceInWindow = { (int)((place.x - viewport.Pos.x) * scale), (int)((place.y - viewport.Pos.y) * scale), (int)(size.x * scale), (int)(size.y * scale) };
            window.onDraw();
        }
        ImGui::End();
    }

    void Editor::drawTabMenu(const Window& window)
    {
        CORE_ASSERT(window.mpEditor == this);
        window.getHelp().empty() ? void() : ImGui::SetItemTooltip("%s", window.getHelp().c_str());
        if (!ImGui::BeginPopupContextItem(("##tab" + window.getTitle()).c_str()))
        {
            return;
        }
        core::Data given = core::Data::makeGroup();
        given.set("title", window.getTitle());
        if (ImGui::MenuItem("Take Out", nullptr, false, ImGui::IsWindowDocked()))
        {
            use("window float", given);
        }
        if (ImGui::MenuItem("Close"))
        {
            use("window close", given);
        }
        ImGui::EndPopup();
        CORE_ASSERT(given.getCount() == 1);
    }

    std::array<float, 4> Editor::findRoomToFloat(const Window& window) const
    {
        const float scale = mHost.getScale();
        const std::array<int, 4>& place = window.mPlaceInWindow;
        const ImVec2 size = { std::max(320.0f, (float)place[2] / scale), std::max(240.0f, (float)place[3] / scale) };
        const ImVec2 middle = ImGui::GetMainViewport()->GetCenter();
        CORE_ASSERT(scale > 0.0f);
        for (const ImGuiPlatformMonitor& monitor : ImGui::GetPlatformIO().Monitors)
        {
            const ImVec2 end = { monitor.MainPos.x + monitor.MainSize.x, monitor.MainPos.y + monitor.MainSize.y };
            if (middle.x < monitor.MainPos.x || middle.x >= end.x || middle.y < monitor.MainPos.y || middle.y >= end.y) // Not the editor's own
            {
                const ImVec2 fitted = { std::min(size.x, monitor.WorkSize.x), std::min(size.y, monitor.WorkSize.y) };
                return { monitor.WorkPos.x + (monitor.WorkSize.x - fitted.x) / 2.0f, monitor.WorkPos.y + (monitor.WorkSize.y - fitted.y) / 2.0f, fitted.x, fitted.y };
            }
        }
        CORE_ASSERT(size.x > 0.0f && size.y > 0.0f);
        return { (float)place[0] / scale + 40.0f, (float)place[1] / scale + 40.0f, size.x, size.y };
    }

    void Editor::drawMenus()
    {
        if (!ImGui::BeginMainMenuBar())
        {
            return;
        }
        drawProjectMenu();
        std::string chosen; // Run once the menus are done with, as it may add to them
        for (const Command& command : mCommands.getAll())
        {
            if (command.menu.empty())
            {
                continue;
            }
            const char* pShortcut = command.shortcut != 0 ? ImGui::GetKeyChordName(command.shortcut) : nullptr;
            const bool isOn = command.isOn != nullptr && command.isOn();
            if (drawMenuItem({ command.menu, pShortcut, isOn, Commands::canRun(command), command.startsSection }))
            {
                chosen = command.name;
            }
        }
        for (const std::unique_ptr<Window>& pWindow : mWindows)
        {
            const std::string path = "Windows/" + pWindow->getPlace();
            if (drawMenuItem({ path, nullptr, pWindow->isOpen(), true, false }))
            {
                core::Data given = core::Data::makeGroup();
                given.set("title", pWindow->getTitle());
                use(pWindow->isOpen() ? "window close" : "window open", given);
            }
        }
        if (ImGui::BeginMenu("Layout"))
        {
            drawLayoutMenu();
            ImGui::EndMenu();
        }
        const std::string workspace = drawWorkspaces();
        ImGui::EndMainMenuBar();
        if (!chosen.empty())
        {
            use(chosen);
        }
        if (!workspace.empty())
        {
            core::Data given = core::Data::makeGroup();
            given.set("name", workspace);
            use("workspace open", given);
        }
        CORE_ASSERT(!mWindows.empty());
    }

    void Editor::drawLayoutMenu()
    {
        core::Data given = core::Data::makeGroup();
        const std::vector<std::string> names = mLayouts.getNames();
        if (ImGui::MenuItem("Default"))
        {
            use("layout reset");
        }
        for (const std::string& name : names)
        {
            if (ImGui::MenuItem(name.c_str()))
            {
                given.set("name", name);
                use("layout load", given);
            }
        }
        ImGui::Separator();
        if (ImGui::MenuItem("Save as..."))
        {
            askName("Save layout", "layout save");
        }
        if (ImGui::BeginMenu("Delete", !names.empty()))
        {
            for (const std::string& name : names)
            {
                if (ImGui::MenuItem(name.c_str()))
                {
                    given.set("name", name);
                    use("layout delete", given);
                }
            }
            ImGui::EndMenu();
        }
        CORE_ASSERT(given.isGroup());
    }

    void Editor::drawToolbar()
    {
        const float height = ImGui::GetFrameHeight() + 8.0f;
        const ImGuiWindowFlags flags = ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoDocking;
        CORE_ASSERT(height > 0.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, { 8.0f, 4.0f });
        ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
        ImGui::PushStyleColor(ImGuiCol_WindowBg, ImGui::GetStyleColorVec4(ImGuiCol_MenuBarBg));
        if (ImGui::BeginViewportSideBar("##toolbar", ImGui::GetMainViewport(), ImGuiDir_Up, height, flags))
        {
            ImGui::AlignTextToFramePadding();
            const std::string scene = mScene.isOpen() ? "  /  " + mScene.getName() + (isAllSaved() ? "" : "*") : std::string();
            ImGui::TextDisabled("%s%s", mpProject != nullptr ? mpProject->name.c_str() : "No project", scene.c_str());
            ImGui::SameLine();
            drawPlayButtons();
            const float width = 110.0f;
            ImGui::SameLine(ImGui::GetWindowWidth() - width - 100.0f - BUTTON_WIDTH - 6.0f);
            if (drawIcon(ICON_FA_MAGNIFYING_GLASS, "Find a command, an object or a file (Ctrl+K)", false, true))
            {
                use("search open");
            }
            ImGui::SameLine(ImGui::GetWindowWidth() - width - 100.0f);
            drawBuildButton();
            ImGui::SameLine(ImGui::GetWindowWidth() - width - 8.0f);
            ImGui::SetNextItemWidth(width);
            if (ImGui::BeginCombo("##layout", "Layout"))
            {
                drawLayoutMenu();
                ImGui::EndCombo();
            }
        }
        ImGui::End();
        ImGui::PopStyleColor();
        ImGui::PopStyleVar(2);
    }

    void Editor::drawPlayButtons()
    {
        const float gap = 2.0f;
        const bool isPlaying = mPlayer.isPlaying();
        CORE_ASSERT(isPlaying || !mPlayer.isPaused());
        CORE_ASSERT(ImGui::GetWindowWidth() > 0.0f);
        ImGui::SetCursorPosX((ImGui::GetWindowWidth() - BUTTON_WIDTH * 5.0f - gap * 4.0f) / 2.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, { gap, 4.0f });
        const bool isVrPossible = engine::Headset::isBuiltIn();
        if (drawIcon(ICON_FA_VR_CARDBOARD, !isVrPossible ? "There's no VR in this build" : mPlayer.isVrOn() ? "Play only in the window" : "Play in the headset", mPlayer.isVrOn(), isVrPossible && !mPlayer.isRemote()))
        {
            use("play vr");
        }
        ImGui::SameLine();
        if (drawIcon(isPlaying ? ICON_FA_STOP : ICON_FA_PLAY, mPlayer.isRemote() ? "Let go of the game (Ctrl+P)" : isPlaying ? "Stop (Ctrl+P)" : "Play (Ctrl+P)", isPlaying, isPlaying || mCode.isLoaded()))
        {
            use(isPlaying ? "play stop" : "play start");
        }
        ImGui::SameLine();
        const bool canGoBack = mPlayer.canRewind() && (mPlayer.getRewinder().getShown() > 0 || !mPlayer.isPaused());
        if (drawIcon(ICON_FA_BACKWARD_STEP, "One step back (Ctrl+Alt+O)", false, canGoBack))
        {
            use("play step_back");
        }
        ImGui::SameLine();
        if (drawIcon(ICON_FA_PAUSE, mPlayer.isPaused() ? "Carry on (Ctrl+Shift+P)" : "Pause (Ctrl+Shift+P)", mPlayer.isPaused(), isPlaying))
        {
            use("play pause");
        }
        ImGui::SameLine();
        if (drawIcon(ICON_FA_FORWARD_STEP, "One step (Ctrl+Alt+P)", false, isPlaying))
        {
            use("play step");
        }
        ImGui::PopStyleVar();
        drawChangesButton();
    }

    void Editor::drawStatus()
    {
        const float height = ImGui::GetTextLineHeight() + 8.0f;
        const ImGuiWindowFlags flags = ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoDocking;
        CORE_ASSERT(height > 0.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, { 8.0f, 4.0f });
        ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
        ImGui::PushStyleColor(ImGuiCol_WindowBg, ImGui::GetStyleColorVec4(ImGuiCol_MenuBarBg));
        if (ImGui::BeginViewportSideBar("##status", ImGui::GetMainViewport(), ImGuiDir_Down, height, flags))
        {
            const std::string state = describeState();
            const float width = ImGui::CalcTextSize(state.c_str()).x;
            const std::deque<LogKeeper::Line>& lines = mLog.getLines();
            const auto it = std::find_if(lines.rbegin(), lines.rend(), [](const LogKeeper::Line& line) { return line.level != engine::LogLevel::DETAIL; });
            if (it != lines.rend())
            {
                const LogKeeper::Line& last = *it;
                const ImVec4 plain = ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled);
                const std::string first = last.text.substr(0, last.text.find('\n'));
                ImGui::PushStyleColor(ImGuiCol_Text, last.level == engine::LogLevel::FAILURE ? FAILURE_COLOR : last.level == engine::LogLevel::WARNING ? WARNING_COLOR : plain);
                ImGui::PushClipRect(ImGui::GetWindowPos(), { ImGui::GetWindowPos().x + ImGui::GetWindowWidth() - width - 24.0f, ImGui::GetWindowPos().y + height }, true);
                ImGui::TextUnformatted(first.c_str());
                ImGui::PopClipRect();
                ImGui::PopStyleColor();
                if (ImGui::IsItemClicked())
                {
                    show(*find("Console"));
                }
            }
            ImGui::SameLine(ImGui::GetWindowWidth() - width - 8.0f);
            ImGui::TextColored(mPlayer.isPlaying() ? PLAYING_COLOR : ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled), "%s", state.c_str());
        }
        ImGui::End();
        ImGui::PopStyleColor();
        ImGui::PopStyleVar(2);
    }

    void Editor::runShortcuts()
    {
        const bool isForGame = static_cast<GameWindow*>(find(GAME_TITLE))->getArea().hasKeys;
        const auto focused = std::find_if(mWindows.begin(), mWindows.end(), [](const std::unique_ptr<Window>& pWindow) { return pWindow->mHasFocus; });
        std::string chosen;
        for (const Command& command : mCommands.getAll())
        {
            if (command.shortcut != 0 && focused != mWindows.end() && (*focused)->hasKeys(command.shortcut))
            {
                continue;
            }
            const bool isTyping = ImGui::GetIO().WantTextInput && !command.worksInGame && !command.worksWhileTyping;
            const bool canUse = command.shortcut != 0 && !isTyping && (command.worksInGame || !isForGame) && Commands::canRun(command);
            if (canUse && ImGui::Shortcut(command.shortcut, ImGuiInputFlags_RouteGlobal | ImGuiInputFlags_RouteOverActive))
            {
                chosen = command.name;
            }
        }
        if (!chosen.empty())
        {
            CORE_ASSERT(mCommands.find(chosen) != nullptr);
            use(chosen);
        }
    }
}
