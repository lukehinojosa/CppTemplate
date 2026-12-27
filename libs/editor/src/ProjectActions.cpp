#include <algorithm>
#include <array>
#include <cstdint>
#include <filesystem>
#include <utility>

#include <imgui.h>
#include <misc/cpp/imgui_stdlib.h>

#include <core/Assert.h>
#include <engine/ScreenShader.h>
#include <engine/Tools.h>

#include "AssetDrag.h"
#include "ProjectWindow.h"
#include "ValueEditor.h"
#include "editor/Editor.h"

// What can be done with the files in the Project window
namespace editor
{
    bool ProjectWindow::isChosen(const std::string& path) const
    {
        return std::find(mChosen.begin(), mChosen.end(), path) != mChosen.end();
    }

    std::string ProjectWindow::findTarget() const
    {
        CORE_ASSERT(!mFolder.ends_with('/'));
        return ProjectFiles::isAsset(mFolder) ? mFolder : ProjectFiles::ASSETS;
    }

    std::string ProjectWindow::runFor(const std::string& command, const std::vector<std::pair<std::string, std::string>>& values)
    {
        core::Data given = core::Data::makeGroup();
        for (const std::pair<std::string, std::string>& value : values)
        {
            given.set(value.first, value.second);
        }
        CORE_ASSERT(getEditor().getCommands().find(command) != nullptr);
        const core::Result<core::Data> result = getEditor().getCommands().run(command, given);
        if (!result.isOk())
        {
            engine::logWarning("EDITOR: %s", result.getError().c_str());
            return {};
        }
        CORE_ASSERT(!result.getValue().isNothing());
        return result.getValue().isGroup() ? result.getValue().get("path").getText() : result.getValue().getText();
    }

    void ProjectWindow::useEntry(const Entry& entry)
    {
        const ImGuiIO& io = ImGui::GetIO();
        const bool hasStayed = io.MouseDragMaxDistanceSqr[0] < io.MouseDragThreshold * io.MouseDragThreshold;
        CORE_ASSERT(!entry.path.empty());
        if (entry.path == mSought)
        {
            ImGui::SetScrollHereY();
            mSought.clear();
        }
        if (ImGui::IsItemHovered() && ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left))
        {
            mLater.emplace_back([this, path = entry.path]() { open(path); });
        }
        else if (ImGui::IsItemHovered() && ImGui::IsMouseReleased(ImGuiMouseButton_Left) && ImGui::GetDragDropPayload() == nullptr && hasStayed)
        {
            click(entry); // Once it's let go, so that several can be dragged at once
        }
        if (ImGui::IsItemHovered() && ImGui::IsMouseClicked(ImGuiMouseButton_Right) && !isChosen(entry.path))
        {
            mChosen = { entry.path };
            mFrom = entry.path;
        }
        dragFrom(entry);
        if (entry.isFolder)
        {
            dropOn(entry.path);
        }
        if (ImGui::BeginPopupContextItem("##menu"))
        {
            drawMenu(&entry);
            ImGui::EndPopup();
        }
        CORE_ASSERT(mSought != entry.path);
    }

    void ProjectWindow::click(const Entry& entry)
    {
        const auto find = [this](const std::string& path) { return std::find_if(mEntries.begin(), mEntries.end(), [&path](const Entry& each) { return each.path == path; }) - mEntries.begin(); };
        const std::ptrdiff_t from = find(mFrom);
        const std::ptrdiff_t to = find(entry.path);
        CORE_ASSERT(to < (std::ptrdiff_t)mEntries.size());
        if (ImGui::GetIO().KeyShift && from < (std::ptrdiff_t)mEntries.size())
        {
            mChosen.clear();
            for (std::ptrdiff_t i = std::min(from, to); i <= std::max(from, to); i++)
            {
                mChosen.push_back(mEntries[(std::size_t)i].path);
            }
            return;
        }
        if (ImGui::GetIO().KeyCtrl)
        {
            isChosen(entry.path) ? (void)std::erase(mChosen, entry.path) : mChosen.push_back(entry.path);
        }
        else
        {
            mChosen = { entry.path };
        }
        mFrom = entry.path;
        CORE_ASSERT(!mFrom.empty());
    }

    void ProjectWindow::dragFrom(const Entry& entry)
    {
        if (!ImGui::BeginDragDropSource())
        {
            return;
        }
        if (!isChosen(entry.path))
        {
            mChosen = { entry.path };
            mFrom = entry.path;
        }
        CORE_ASSERT(!mChosen.empty());
        setDraggedAssets(mChosen);
        const std::string text = mChosen.size() == 1 ? std::filesystem::path(entry.path).filename().string() : std::to_string(mChosen.size()) + " files";
        CORE_ASSERT(!text.empty());
        ImGui::TextUnformatted(text.c_str());
        ImGui::EndDragDropSource();
    }

    void ProjectWindow::dropOn(const std::string& folder)
    {
        if (!ProjectFiles::isAsset(folder) || !ImGui::BeginDragDropTarget())
        {
            return;
        }
        if (const ImGuiPayload* pPayload = ImGui::AcceptDragDropPayload(ASSET_PAYLOAD))
        {
            mLater.emplace_back([this, paths = readDraggedAssets(*pPayload), folder]() { moveAll(paths, folder); });
        }
        if (ImGui::AcceptDragDropPayload(OBJECT_PAYLOAD) != nullptr)
        {
            mLater.emplace_back([this, folder]() { makePrefabIn(folder); });
        }
        ImGui::EndDragDropTarget();
        CORE_ASSERT(!folder.empty());
    }

    void ProjectWindow::moveAll(const std::vector<std::string>& paths, const std::string& folder)
    {
        CORE_ASSERT(ProjectFiles::isAsset(folder));
        for (const std::string& path : paths)
        {
            CORE_ASSERT(!path.empty());
            if (ProjectFiles::findFolder(path) != folder && path != folder)
            {
                (void)runFor("asset move", { { "path", path }, { "to", folder } });
            }
        }
    }

    void ProjectWindow::makePrefabIn(const std::string& folder)
    {
        const std::string made = runFor("prefab make", { { "path", folder } });
        CORE_ASSERT(ProjectFiles::isAsset(folder));
        if (!made.empty())
        {
            show(made);
            CORE_ASSERT(isChosen(made));
        }
    }

    void ProjectWindow::startRenaming(const std::string& path)
    {
        CORE_ASSERT(!path.empty());
        const std::filesystem::path file(path);
        mRenamed = path;
        mSought = path;
        mNewName = file.stem().string(); // It keeps its ending
        mIsRenameNew = true;
        CORE_ASSERT(!mNewName.empty());
    }

    void ProjectWindow::drawName(const Entry& entry, float width)
    {
        CORE_ASSERT(mRenamed == entry.path);
        const bool isFirst = std::exchange(mIsRenameNew, false);
        if (isFirst)
        {
            ImGui::SetKeyboardFocusHere();
        }
        if (mSought == entry.path)
        {
            ImGui::SetScrollHereY();
            mSought.clear();
        }
        ImGui::SetNextItemWidth(width);
        const bool isEntered = ImGui::InputText("##name", &mNewName, ImGuiInputTextFlags_EnterReturnsTrue | ImGuiInputTextFlags_AutoSelectAll);
        const bool isLeft = ImGui::IsKeyPressed(ImGuiKey_Escape);
        if (!isEntered && !isLeft && (isFirst || !ImGui::IsItemDeactivated()))
        {
            return;
        }
        if (!isLeft && !mNewName.empty() && mNewName != std::filesystem::path(entry.path).stem().string())
        {
            const auto rename = [this, path = entry.path, name = mNewName + std::filesystem::path(entry.path).extension().string()]()
            {
                const std::string renamed = runFor("asset rename", { { "path", path }, { "name", name } });
                mChosen = { renamed.empty() ? path : renamed };
                mFrom = mChosen.front();
            };
            mLater.emplace_back(rename);
        }
        mRenamed.clear();
        CORE_ASSERT(mRenamed.empty());
    }

    void ProjectWindow::open(const std::string& path)
    {
        const Entry* pEntry = getEditor().getFiles().find(path);
        if (pEntry == nullptr)
        {
            return;
        }
        CORE_ASSERT(!path.empty());
        pEntry->isFolder ? goTo(path) : getEditor().openFile(path);
    }

    void ProjectWindow::removeChosen()
    {
        std::vector<std::string> paths = mChosen;
        const auto isInOther = [this](const std::string& path) { return std::any_of(mChosen.begin(), mChosen.end(), [&path](const std::string& other) { return path.starts_with(other + "/"); }); };
        std::erase_if(paths, isInOther);
        std::erase(paths, ProjectFiles::ASSETS);
        CORE_ASSERT(paths.size() <= mChosen.size());
        getEditor().askToDelete(paths);
    }

    void ProjectWindow::copyChosen()
    {
        std::vector<std::string> copies;
        for (const std::string& path : mChosen)
        {
            const std::string copied = runFor("asset copy", { { "path", path } });
            if (!copied.empty())
            {
                copies.push_back(copied);
            }
        }
        CORE_ASSERT(copies.size() <= mChosen.size());
        if (!copies.empty())
        {
            mSought = copies.back();
            mFrom = copies.back();
            mChosen = std::move(copies);
        }
    }

    void ProjectWindow::makeFolder()
    {
        constexpr int MOST_TRIED = 1000;
        const std::string start = findTarget() + "/New Folder";
        std::string path = start;
        for (int i = 2; i < MOST_TRIED && getEditor().getFiles().find(path) != nullptr; i++)
        {
            path = start + " " + std::to_string(i);
        }
        const std::string made = runFor("asset folder", { { "path", path } });
        CORE_ASSERT(made.empty() || made == path);
        if (!made.empty())
        {
            show(made);
            startRenaming(made);
        }
    }

    void ProjectWindow::take(const std::vector<std::string>& files)
    {
        const std::string folder = findTarget();
        std::vector<Editor::Planned> replacing;
        std::vector<std::string> made;
        std::string names;
        CORE_ASSERT(ProjectFiles::isAsset(folder));
        for (const std::string& file : files)
        {
            core::Data given = core::Data::makeGroup();
            given.set("file", file);
            given.set("folder", folder);
            const std::string to = ProjectFiles::findPlace(file, folder);
            if (getEditor().getFiles().find(to) == nullptr)
            {
                getEditor().use("asset import", given);
                made.push_back(to);
                mSearch.clear();
                mChosen = { to };
                mSought = to;
                continue;
            }
            given.set("replace", true);
            replacing.push_back({ "asset import", given });
            names += "\n" + to;
        }
        CORE_ASSERT(files.size() >= replacing.size());
        getEditor().reviewImports(made);
        if (!replacing.empty())
        {
            getEditor().askFirst("Replace", "These are there already:\n" + names, "Replace", std::move(replacing));
        }
    }

    void ProjectWindow::drawNewMenu()
    {
        const Edits& edits = getEditor().getChosenEdits();
        CORE_ASSERT(getEditor().getProject() != nullptr);
        if (ImGui::MenuItem("Files from This Computer..."))
        {
            getEditor().use("asset browse");
        }
        ImGui::Separator();
        if (ImGui::MenuItem("Folder"))
        {
            mLater.emplace_back([this]() { makeFolder(); });
        }
        if (ImGui::MenuItem("Scene..."))
        {
            getEditor().askName("New scene", "scene new", findTarget() + "/");
        }
        if (ImGui::MenuItem("Drawing..."))
        {
            mLater.emplace_back([this]() { getEditor().startDrawing(findTarget() + "/"); });
        }
        if (ImGui::MenuItem("Effect..."))
        {
            mLater.emplace_back([this]() { getEditor().use("effect start"); });
        }
        if (ImGui::MenuItem("Sound..."))
        {
            mLater.emplace_back([this]() { getEditor().use("sound start"); });
        }
        if (ImGui::MenuItem("Song..."))
        {
            mLater.emplace_back([this]() { getEditor().use("music start"); });
        }
        getEditor().drawNewShaders(findTarget());
        if (ImGui::MenuItem("Color Table..."))
        {
            getEditor().askName("New color table", "colors new", findTarget() + "/");
        }
        ImGui::SetItemTooltip("A picture of every colour, to change in a painting program and give to a Camera");
        const bool canMake = !edits.getChosen().empty() && !getEditor().getPlayer().isPlaying();
        if (ImGui::MenuItem("Prefab of what's chosen", nullptr, false, canMake))
        {
            mLater.emplace_back([this]() { makePrefabIn(findTarget()); });
        }
        CORE_ASSERT(ProjectFiles::isAsset(findTarget()));
    }

    void ProjectWindow::drawDrawingItems(const std::string& path)
    {
        core::Data given = core::Data::makeGroup();
        given.set("path", path);
        CORE_ASSERT(!path.empty());
        if (!ProjectFiles::isAsset(path) || !Drawings::canOpen(path))
        {
            return;
        }
        if (ImGui::MenuItem("Draw on It"))
        {
            mLater.emplace_back([this, given]() { getEditor().use("drawing open", given); });
        }
        given.set("outside", true);
        if (Drawings::isLayered(path) && ImGui::MenuItem("Open in Your Own Program"))
        {
            mLater.emplace_back([this, given]() { getEditor().use("asset open", given); });
        }
        CORE_ASSERT(getEditor().getCommands().find("drawing open") != nullptr);
    }

    void ProjectWindow::drawMenu(const Entry* pEntry)
    {
        const std::string path = pEntry != nullptr ? pEntry->path : mFolder;
        if (pEntry != nullptr && ImGui::MenuItem("Open", "Enter"))
        {
            mLater.emplace_back([this, path]() { open(path); });
        }
        pEntry != nullptr && !pEntry->isFolder ? drawDrawingItems(path) : void();
        const bool isPlaceable = pEntry != nullptr && !pEntry->isFolder && getEditor().getEdits().getWorld() != nullptr && (path.ends_with(OpenScene::PREFAB) || engine::ScreenShader::isOne(path) || makeStart(path).has_value());
        if (isPlaceable && ImGui::MenuItem("Put in the scene"))
        {
            mLater.emplace_back([this, path]() { getEditor().placeInView(path); });
        }
        const bool canTry = pEntry != nullptr && !pEntry->isFolder && ProjectFiles::isAsset(path) && (path.ends_with(OpenScene::PREFAB) || (makeStart(path).has_value() && FileFacts::findSort(path) != FileFacts::Sort::SOUND));
        if (canTry && ImGui::MenuItem("Try It"))
        {
            core::Data given = core::Data::makeGroup();
            given.set("with", path);
            mLater.emplace_back([this, given]() { getEditor().use("stage open", given); });
        }
        const bool hasChoices = pEntry != nullptr && (pEntry->isFolder || FileFacts::findSort(path) != FileFacts::Sort::OTHER);
        if (hasChoices && ProjectFiles::isAsset(path) && ImGui::MenuItem("What it is..."))
        {
            mLater.emplace_back([this, path]() { getEditor().reviewImports({ path }); });
        }
        if (pEntry != nullptr && ProjectFiles::isAsset(path) && !path.starts_with("assets/packages") && ImGui::MenuItem("Make a Package of It..."))
        {
            core::Data given = core::Data::makeGroup();
            given.set("things", path);
            mLater.emplace_back([this, given]() { getEditor().use("package choose", given); });
        }
        if (ImGui::MenuItem("Show in its folder"))
        {
            const std::string folder = pEntry != nullptr ? ProjectFiles::findFolder(path) : path;
            mLater.emplace_back([this, folder]() { getEditor().openFolder(folder); });
        }
        pEntry != nullptr ? drawChangeItems(path) : void();
        ImGui::Separator();
        drawNewMenu();
        CORE_ASSERT(pEntry == nullptr || !path.empty());
    }

    void ProjectWindow::drawChangeItems(const std::string& path)
    {
        const bool canChange = ProjectFiles::isAsset(path) && path != ProjectFiles::ASSETS;
        CORE_ASSERT(!path.empty());
        ImGui::Separator();
        if (ImGui::MenuItem("Rename", "F2", false, canChange))
        {
            mLater.emplace_back([this, path]() { startRenaming(path); });
        }
        if (ImGui::MenuItem("Duplicate", "Ctrl+D", false, canChange))
        {
            mLater.emplace_back([this]() { copyChosen(); });
        }
        if (ImGui::MenuItem("Delete", "Delete", false, canChange))
        {
            mLater.emplace_back([this]() { removeChosen(); });
        }
        ImGui::Separator();
        if (ImGui::MenuItem("Copy its path"))
        {
            ImGui::SetClipboardText(path.c_str());
        }
        if (ImGui::MenuItem("Say what uses it"))
        {
            mLater.emplace_back([this, path]() { getEditor().logUses(path); });
        }
        CORE_ASSERT(!canChange || path.size() > std::string_view(ProjectFiles::ASSETS).size());
    }

    void ProjectWindow::stepBy(int by)
    {
        if (mEntries.empty())
        {
            return;
        }
        const auto now = std::find_if(mEntries.begin(), mEntries.end(), [this](const Entry& entry) { return !mChosen.empty() && entry.path == mChosen.back(); });
        const int next = now != mEntries.end() ? (int)(now - mEntries.begin()) + by : 0;
        if (next < 0 || next >= (int)mEntries.size())
        {
            return;
        }
        mChosen = { mEntries[(std::size_t)next].path };
        mFrom = mChosen.front();
        mSought = mFrom;
        CORE_ASSERT(mChosen.size() == 1);
        CORE_ASSERT(!mFrom.empty());
    }

    bool ProjectWindow::hasKeys(int shortcut) const
    {
        CORE_ASSERT(shortcut != 0);
        return shortcut == ImGuiKey_Delete || shortcut == ImGuiKey_F2 || shortcut == (ImGuiMod_Ctrl | ImGuiKey_D);
    }

    void ProjectWindow::useKeys()
    {
        const auto isPressed = [](ImGuiKeyChord keys) { return ImGui::Shortcut(keys, ImGuiInputFlags_RouteFocused | ImGuiInputFlags_Repeat); };
        if (ImGui::GetIO().WantTextInput || !mRenamed.empty())
        {
            return;
        }
        const std::string last = !mChosen.empty() ? mChosen.back() : std::string();
        const bool canChange = ProjectFiles::isAsset(last) && last != ProjectFiles::ASSETS;
        CORE_ASSERT(mColumns > 0);
        const std::array<std::pair<ImGuiKey, int>, 4> steps = { { { ImGuiKey_LeftArrow, -1 }, { ImGuiKey_RightArrow, 1 }, { ImGuiKey_UpArrow, -mColumns }, { ImGuiKey_DownArrow, mColumns } } };
        for (const std::pair<ImGuiKey, int>& step : steps)
        {
            if (isPressed(step.first))
            {
                stepBy(step.second);
            }
        }
        if (isPressed(ImGuiKey_Delete))
        {
            removeChosen();
        }
        if (isPressed(ImGuiKey_F2) && canChange)
        {
            startRenaming(last);
        }
        if (isPressed(ImGuiMod_Ctrl | ImGuiKey_D))
        {
            copyChosen();
        }
        if (isPressed(ImGuiKey_Enter) && !last.empty())
        {
            open(last);
        }
        if (isPressed(ImGuiKey_Backspace) && !mFolder.empty())
        {
            show(mFolder);
        }
        CORE_ASSERT(!mFolder.ends_with('/'));
    }
}
