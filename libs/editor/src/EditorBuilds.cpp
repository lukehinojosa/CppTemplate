#include <algorithm>
#include <filesystem>
#include <utility>

#include <IconsFontAwesome6.h>
#include <imgui.h>

#include <core/Assert.h>
#include <engine/ChildProgram.h>
#include <engine/HostWindow.h>
#include <engine/Storage.h>
#include <engine/Tools.h>

#include "Files.h"
#include "Look.h"
#include "editor/CodePlace.h"
#include "editor/Editor.h"
#include "editor/Launch.h"
#include "editor/NewComponent.h"

// Building the open project, swapping its code for the new one, and the code itself
namespace editor
{
    namespace
    {
        using Outcome = core::Result<core::Data>;
    }

    bool Editor::buildProject(bool isAskedFor)
    {
        if (mpProject == nullptr || mBuilder.isBuilding())
        {
            return false;
        }
        mBuild.isAskedFor = isAskedFor;
        mBuild.codeTime = std::max(mBuild.codeTime, mFiles.getCodeTime());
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

    void Editor::updateBuild()
    {
        const Builder::State build = mBuilder.update(mLog);
        const bool isIdle = !ImGui::IsAnyItemActive(); // Nothing is being dragged or typed that the new code would interrupt
        if (build == Builder::State::BUILT)
        {
            mBuild.hasBuilt = true;
            mBuild.hasFailed = false;
            mBuild.isWaiting = !mCode.isLoaded() || !mCode.isNewest(editor::getLibrary(mWorkplace, *mpProject));
            if (!mBuild.isWaiting)
            {
                engine::logInfo("EDITOR: %s was up to date already", mpProject->name.c_str());
            }
            else if (mPlayer.isPlaying() && !mBuild.isAskedFor)
            {
                engine::logInfo("EDITOR: the new code is ready for when the game stops. Building again (Ctrl+B) starts the game again with it now.");
            }
        }
        else if (build == Builder::State::FAILED)
        {
            onBuildFailed();
        }
        CORE_ASSERT(!mBuild.isWaiting || mpProject != nullptr);
        if (mBuild.isWaiting && !mBuilder.isBuilding() && (mBuild.isAskedFor || !mPlayer.isPlaying()) && isIdle)
        {
            mBuild.isWaiting = false;
            takeBuild();
            addWaitingComponent();
        }
        buildWhenSaved();
    }

    void Editor::onBuildFailed()
    {
        CORE_ASSERT(!mBuilder.getMistakes().empty());
        mBuild.hasBuilt = true;
        mBuild.hasFailed = true;
        mBuild.component.clear();
        engine::logWarning("EDITOR: the build failed; the lines above say why");
        if (mBuild.isAskedFor)
        {
            show(*find("Console"));
        }
        if (mBuilder.isEngineInTheWay())
        {
            askFirst("The engine has changed", "The editor is using the engine that has to be built again.\nIt can close, build both, and open again.", "Rebuild and restart",
                     { { "editor rebuild", core::Data::makeGroup() } });
        }
        CORE_ASSERT(!mBuilder.isBuilding());
    }

    void Editor::buildWhenSaved()
    {
        const std::int64_t code = mFiles.getCodeTime();
        if (!mBuild.isAutomatic || mpProject == nullptr || mBuilder.isBuilding() || !mNextProject.empty() || code <= mBuild.codeTime)
        {
            return;
        }
        mBuild.codeTime = code;
        const std::int64_t built = getFileTime(editor::getLibrary(mWorkplace, *mpProject));
        const bool isNewer = mBuild.hasBuilt || built == 0 || code > built; // Nought when it was never built
        if (isNewer && !buildProject(false))
        {
            mBuild.hasFailed = true;
        }
        CORE_ASSERT(mBuild.codeTime == code);
    }

    void Editor::takeBuild()
    {
        if (!CORE_ASSERT(mpProject != nullptr))
        {
            return;
        }
        const bool wasPlaying = mPlayer.isPlaying() && !mPlayer.isRemote(); // One that runs by itself still has the old code
        mPlayer.stop();
        followPlayed();
        const PlayChanges changes = mPlayChanges;
        mPlayer.setPreview(nullptr);
        mShownVersion = -1;
        removeGameWindows();
        mScene.putAway();
        mGlobal.putAway();
        const bool isLoaded = loadGame();
        mGlobal.bringBack();
        mScene.bringBack();
        if (isLoaded && wasPlaying)
        {
            if (mStage.isOpen())
            {
                const core::Result<bool> opened = mStage.openAgain();
                CORE_ASSERT(opened.isOk());
            }
            else
            {
                startPlaying();
            }
            mPlayChanges = changes; // It goes on as far as anyone's concerned
        }
        CORE_ASSERT(mCode.isLoaded() || !mPlayer.isPlaying());
    }

    std::optional<Outcome> Editor::finishBuild(bool isOnlyOpening) const
    {
        const bool isTaking = mBuild.isWaiting && mBuild.isAskedFor;
        if (!mNextProject.empty() || mBuilder.isBuilding() || isTaking)
        {
            return std::nullopt;
        }
        CORE_ASSERT(mpProject != nullptr);
        if (mCode.isLoaded() && (isOnlyOpening || mBuilder.getMistakes().empty()))
        {
            return describeStatus();
        }
        std::string text = "it couldn't be built";
        for (const std::string& mistake : mBuilder.getMistakes())
        {
            text += "\n" + mistake;
        }
        CORE_ASSERT(!text.empty());
        return Outcome::failure(text);
    }

    void Editor::addBuildCommands()
    {
        const auto canBuild = [this]() { return mpProject != nullptr && !mBuilder.isBuilding(); };
        const auto build = [this](const core::Data&) -> Outcome { return buildProject(true) ? Outcome(core::Data()) : Outcome::failure("CMake couldn't be started"); };
        const auto change = [this](const core::Data& given) -> Outcome
        {
            mBuild.isAutomatic = given.get("on").getFlag(!mBuild.isAutomatic);
            return core::Data(mBuild.isAutomatic);
        };
        mCommands.add({ .name = "project build",
                        .help = "Builds the open project and swaps in the new code, starting the game again if it was playing",
                        .run = build,
                        .menu = "File/Build",
                        .shortcut = ImGuiMod_Ctrl | ImGuiKey_B,
                        .worksInGame = true,
                        .finish = [this](const core::Data&) { return finishBuild(false); },
                        .canRun = canBuild });
        mCommands.add({ .name = "project autobuild",
                        .help = "Whether the open project is built whenever its code is saved. While the game plays, the new code waits for it to stop.",
                        .run = change,
                        .arguments = { { "on", "whether to, or the other way round from now unless given", false, Argument::Kind::FLAG } },
                        .menu = "File/Build When Code Is Saved",
                        .isOn = [this]() { return mBuild.isAutomatic; } });
        const Argument discard = { "discard", "whether to give up changes to the scene that aren't saved", false, Argument::Kind::FLAG };
        mCommands.add({ .name = "editor rebuild",
                        .help = "Closes the editor, builds it along with the open project, and opens it again. For when the engine or the editor has changed.",
                        .run = [this](const core::Data&) { return rebuildEditor(); },
                        .arguments = { discard },
                        .menu = "File/Rebuild and Restart Editor",
                        .canRun = [this]() { return !mBuilder.isBuilding(); },
                        .losesChanges = true,
                        .losesGlobal = true });
        addCodeCommands();
        CORE_ASSERT(mCommands.find("project build") != nullptr);
        CORE_ASSERT(mCommands.find("editor rebuild") != nullptr);
    }

    void Editor::addCodeCommands()
    {
        const auto open = [this](const core::Data& given) -> Outcome
        {
            const CodePlace place = findCodePlace(given.get("place").getText());
            const std::string path = place.path.empty() ? given.get("place").getText() : place.path;
            std::error_code error;
            if (!std::filesystem::is_regular_file(std::filesystem::path(mWorkplace.folder) / path, error))
            {
                return Outcome::failure("there's no file at " + path);
            }
            openCode(path, place.line);
            return core::Data(path);
        };
        const auto add = [this](const core::Data& given) -> Outcome
        {
            const core::Result<std::string> added = addNewComponent(given.get("name").getText());
            return added.isOk() ? Outcome(core::Data(added.getValue())) : Outcome::failure(added.getError());
        };
        mCommands.add({ .name = "code open",
                        .help = "Opens a file of code with CLion, Visual Studio Code or whatever the computer has for it",
                        .run = open,
                        .arguments = { { "place", "the file, and a line if there's one, such as libs/core/src/Data.cpp:12" } } });
        mCommands.add({ .name = "component new",
                        .help = "Writes the code of a new component, builds it, and adds it to what's chosen",
                        .run = add,
                        .arguments = { { "name", "what it's called, such as DoorBell" } },
                        .canRun = [this]() { return mpProject != nullptr; } });
        CORE_ASSERT(mCommands.find("code open") != nullptr);
        CORE_ASSERT(mCommands.find("component new") != nullptr);
    }

    void Editor::openCode(const std::string& path, int line)
    {
        const std::string whole = (std::filesystem::path(mWorkplace.folder) / path).lexically_normal().make_preferred().string();
        CORE_ASSERT(!path.empty());
        CORE_ASSERT(line >= 0);
        const bool isOpen = !mWorkplace.code.empty() && launch(makeCodeArguments(mWorkplace.code, whole, line));
        if (!isOpen && !engine::HostWindow::openOutside(whole))
        {
            engine::logWarning("EDITOR: nothing here can open %s", whole.c_str());
        }
    }

    void Editor::openText(const std::string& path)
    {
        CORE_ASSERT(!path.empty());
        CORE_ASSERT(mpProject != nullptr);
        openCode(std::filesystem::path(mpProject->folder).lexically_relative(mWorkplace.folder).generic_string() + "/" + path, 0);
    }

    core::Result<std::string> Editor::addNewComponent(const std::string& name)
    {
        using Added = core::Result<std::string>;
        if (mpProject == nullptr)
        {
            return Added::failure("no project is open");
        }
        const std::vector<objects::ComponentType>& types = objects::getComponentTypes();
        if (std::any_of(types.begin(), types.end(), [&name](const objects::ComponentType& type) { return type.name == name; }))
        {
            return Added::failure("there's already a component called " + name);
        }
        const core::Result<std::string> written = writeComponent(*mpProject, name);
        if (!written.isOk())
        {
            return written;
        }
        mBuild.component = name;
        mBuild.receivers = mPlayer.isPlaying() ? Edits::Ids() : getChosenEdits().getChosen();
        (void)mFiles.lookAgain();
        mBuild.codeTime = std::max({ mBuild.codeTime, getFileTime(mpProject->folder + "/" + written.getValue()), getFileTime(mpProject->folder + "/CMakeLists.txt") });
        engine::logInfo("EDITOR: wrote %s", written.getValue().c_str());
        if (!mBuilder.isBuilding() && !buildProject(false))
        {
            engine::logWarning("EDITOR: it has to be built before it can be used");
        }
        CORE_ASSERT(!mBuild.component.empty());
        return written;
    }

    void Editor::addWaitingComponent()
    {
        const std::string name = std::exchange(mBuild.component, std::string());
        const Edits::Ids receivers = std::exchange(mBuild.receivers, Edits::Ids());
        if (name.empty() || receivers.empty() || mPlayer.isPlaying())
        {
            return;
        }
        const Edits::Outcome added = getEditsWith(receivers.front()).addComponent(receivers, name);
        CORE_ASSERT(added.isOk() || !added.getError().empty());
        if (!added.isOk())
        {
            engine::logWarning("EDITOR: %s", added.getError().c_str());
        }
    }

    Outcome Editor::rebuildEditor()
    {
        std::vector<std::string> arguments = { mWorkplace.command, "rebuild" };
        if (mpProject != nullptr)
        {
            arguments.push_back(mpProject->target);
        }
        if (mWorkplace.command.empty() || !launch(arguments, true))
        {
            return Outcome::failure("the engine command couldn't be started, which does the building");
        }
        CORE_ASSERT(arguments.size() >= 2);
        close();
        return core::Data("It's closing, and opens again once it's built");
    }

    void Editor::showRebuildMistakes()
    {
        const std::string path = mFolder + "/rebuild.txt"; // Which the engine command leaves when it fails
        const std::string text = readWhole(path);
        std::error_code error;
        std::filesystem::remove(path, error);
        if (text.empty())
        {
            return;
        }
        std::size_t start = 0;
        // Bounded: by the length of the text
        while (start < text.size())
        {
            const std::size_t end = std::min(text.find('\n', start), text.size());
            const std::string line = Builder::shorten(text.substr(start, end - start), mWorkplace.folder);
            mLog.onLine(Builder::read(line).level, ("BUILD: " + line).c_str());
            start = end + 1;
        }
        CORE_ASSERT(start >= text.size());
        engine::logWarning("EDITOR: it couldn't be built again, so this is still the old one; the lines above say why");
        show(*find("Console"));
    }

    void Editor::drawBuildButton()
    {
        const bool isBuilding = mBuilder.isBuilding();
        const std::string progress = mBuilder.getProgress();
        const std::string label = std::string(isBuilding ? ICON_FA_SPINNER : ICON_FA_HAMMER) + (isBuilding && !progress.empty() ? "  " + progress : "") + "###build";
        const ImVec4 color = mBuild.hasFailed ? FAILURE_COLOR : mBuild.isWaiting ? PLAYING_COLOR : ImGui::GetStyleColorVec4(ImGuiCol_Text);
        const char* pTip = isBuilding ? "Building" : mBuild.hasFailed ? "The last build failed. Build again (Ctrl+B)" : mBuild.isWaiting ? "New code is ready. Start the game again with it (Ctrl+B)" : "Build (Ctrl+B)";
        CORE_ASSERT(!label.empty());
        ImGui::BeginDisabled(mpProject == nullptr || isBuilding);
        ImGui::PushStyleColor(ImGuiCol_Text, color);
        const bool isClicked = ImGui::Button(label.c_str());
        ImGui::PopStyleColor();
        ImGui::EndDisabled();
        if (ImGui::IsItemHovered(ImGuiHoveredFlags_ForTooltip | ImGuiHoveredFlags_AllowWhenDisabled))
        {
            ImGui::SetTooltip("%s", pTip);
        }
        if (isClicked)
        {
            use("project build");
        }
        CORE_ASSERT(pTip != nullptr);
    }
}
