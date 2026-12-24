#include "ProjectWindow.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <filesystem>
#include <utility>

#include <IconsFontAwesome6.h>
#include <imgui.h>
#include <imgui_internal.h>
#include <misc/cpp/imgui_stdlib.h>

#include <core/Assert.h>
#include <engine/Tools.h>

#include "Files.h"
#include "Look.h"
#include "Text.h"
#include "editor/Editor.h"

namespace editor
{
    namespace
    {
        constexpr float SMALLEST = 40.0f; // Pictures, where anything less is a list
        constexpr float LARGEST = 180.0f;
        constexpr float USUAL = 76.0f;
        constexpr float WIDE = 520.0f; // When there's room for the folders beside them
        constexpr float GAP = 8.0f;

        struct Sort
        {
            const char* pEndings;
            const char* pIcon;
            ImU32 color;
        };

        constexpr std::array<Sort, 9> SORTS = { {
            { ".prefab", ICON_FA_CUBE, IM_COL32(120, 175, 245, 255) },
            { ".scene", ICON_FA_MOUNTAIN_SUN, IM_COL32(230, 230, 235, 255) },
            { ".glb .obj .gltf .fbx", ICON_FA_CUBES, IM_COL32(200, 205, 212, 255) },
            { ".png .jpg .bmp .gif .qoi .dds .hdr .aseprite", ICON_FA_IMAGE, IM_COL32(150, 205, 150, 255) },
            { ".wav .ogg .mp3 .qoa .mid .midi", ICON_FA_MUSIC, IM_COL32(240, 185, 95, 255) },
            { ".ttf .otf", ICON_FA_FONT, IM_COL32(210, 170, 225, 255) },
            { ".cpp .h .hlsl .hlsli .glsl .cmake .py", ICON_FA_FILE_CODE, IM_COL32(140, 200, 215, 255) },
            { ".txt .md .json .yaml .yml .csv .project", ICON_FA_FILE_LINES, IM_COL32(190, 192, 196, 255) },
            { "", ICON_FA_FILE, IM_COL32(150, 152, 158, 255) },
        } };
        constexpr ImU32 FOLDER_COLOR = IM_COL32(205, 180, 120, 255);

        Sort findSort(const ProjectFiles::Entry& entry)
        {
            CORE_ASSERT(!entry.path.empty());
            const auto it = std::find_if(SORTS.begin(), SORTS.end() - 1, [&entry](const Sort& sort) { return hasEnding(entry.path, sort.pEndings); });
            return entry.isFolder ? Sort{ "", ICON_FA_FOLDER, FOLDER_COLOR } : *it;
        }

        std::string getName(const std::string& path)
        {
            return std::filesystem::path(path).filename().string();
        }

        std::string describeSize(std::uint64_t bytes)
        {
            constexpr double STEP = 1024.0;
            const double kilobytes = (double)bytes / STEP;
            return bytes < 1024 ? std::to_string(bytes) + " bytes" : kilobytes < STEP ? engine::format("%.1f KB", kilobytes) : engine::format("%.1f MB", kilobytes / STEP);
        }

        void drawShort(ImVec2 from, float width, const std::string& name)
        {
            const ImVec2 size = ImGui::CalcTextSize(name.c_str());
            const float start = from.x + std::max(0.0f, (width - size.x) * 0.5f);
            CORE_ASSERT(width > 0.0f);
            ImGui::RenderTextEllipsis(ImGui::GetWindowDrawList(), { start, from.y }, { from.x + width, from.y + size.y }, from.x + width, name.c_str(), nullptr, &size);
        }
    }

    ProjectWindow::ProjectWindow() : Window("Project", "Project"), mSize(USUAL)
    {
    }

    bool ProjectWindow::isList() const
    {
        return mSize < SMALLEST;
    }

    void ProjectWindow::onSave(core::Data& data) const
    {
        data.set("folder", mFolder);
        data.set("size", (double)mSize);
        CORE_ASSERT(data.has("size"));
    }

    void ProjectWindow::onLoad(const core::Data& data)
    {
        mFolder = data.get("folder").getText(ProjectFiles::ASSETS);
        mSize = std::clamp((float)data.get("size").getNumber((double)USUAL), SMALLEST - 1.0f, LARGEST);
        CORE_ASSERT(mSize > 0.0f);
    }

    void ProjectWindow::onCodeGoes()
    {
        mThumbnails.stop();
    }

    void ProjectWindow::onCommands(Commands& commands)
    {
        const auto showPath = [this](const core::Data& given) -> core::Result<core::Data>
        {
            const std::string path = ProjectFiles::tidy(given.get("path").getText());
            if (getEditor().getFiles().find(path) == nullptr)
            {
                return core::Result<core::Data>::failure("there's no file at " + given.get("path").getText() + "; \"asset list\" lists them");
            }
            show(path);
            getEditor().show(*this);
            return core::Data(path);
        };
        commands.add({ .name = "asset show", .help = "Shows a file in the Project window, and chooses it", .run = showPath, .arguments = { { "path", "counted from the project's folder, such as assets/post.prefab" } }, .canRun = [this]() { return getEditor().getProject() != nullptr; } });
        CORE_ASSERT(commands.find("asset show") != nullptr);
    }

    void ProjectWindow::onUpdate(float)
    {
        const Project* pProject = getEditor().getProject();
        const ProjectFiles& files = getEditor().getFiles();
        const std::string project = pProject != nullptr ? pProject->target : std::string();
        if (project != mProject)
        {
            mFolder = mProject.empty() ? mFolder : ProjectFiles::ASSETS; // The first one is where it was left
            mProject = project;
            mChosen.clear();
            mThumbnails.setFolder(project.empty() ? std::string() : getEditor().getFolder() + "/thumbnails/" + project);
        }
        // Bounded: by how deep the folder is
        while (!mFolder.empty() && files.find(mFolder) == nullptr)
        {
            mFolder = ProjectFiles::findFolder(mFolder);
        }
        std::erase_if(mChosen, [&files](const std::string& path) { return files.find(path) == nullptr; });
        if (isSeen() && !getEditor().getPlayer().isPlaying())
        {
            mThumbnails.update(files, getEditor().hasCode());
        }
        CORE_ASSERT(mFolder.empty() || files.find(mFolder) != nullptr);
    }

    void ProjectWindow::goTo(const std::string& folder)
    {
        CORE_ASSERT(!folder.ends_with('/'));
        mFolder = folder;
        mSearch.clear();
        mChosen.clear();
        mFrom.clear();
        mRenamed.clear();
    }

    void ProjectWindow::show(const std::string& path)
    {
        CORE_ASSERT(getEditor().getFiles().find(path) != nullptr);
        goTo(ProjectFiles::findFolder(path));
        mChosen = { path };
        mFrom = path;
        mSought = path;
        CORE_ASSERT(isChosen(path));
    }

    void ProjectWindow::findEntries()
    {
        const ProjectFiles& files = getEditor().getFiles();
        const std::string wanted = std::to_string(files.getVersion()) + "|" + mFolder + "|" + mSearch;
        if (wanted == mListed)
        {
            return;
        }
        mListed = wanted;
        mEntries = files.list(mFolder);
        if (!mSearch.empty()) // In every folder inside it
        {
            const std::string start = mFolder.empty() ? std::string() : mFolder + "/";
            mEntries.clear();
            const auto isFound = [this, &start](const Entry& entry) { return entry.path.starts_with(start) && hasText(getName(entry.path), mSearch); };
            std::copy_if(files.getAll().begin(), files.getAll().end(), std::back_inserter(mEntries), isFound);
        }
        CORE_ASSERT(mEntries.size() <= files.getAll().size());
    }

    void ProjectWindow::onDraw()
    {
        if (getEditor().getProject() == nullptr)
        {
            ImGui::TextDisabled("There's no project open");
            return;
        }
        findEntries();
        drawBar();
        drawCrumbs();
        const float details = ImGui::GetTextLineHeightWithSpacing() + ImGui::GetStyle().ItemSpacing.y;
        if (ImGui::GetContentRegionAvail().x >= WIDE)
        {
            if (ImGui::BeginChild("##folders", { WIDE * 0.32f, -details }, ImGuiChildFlags_ResizeX))
            {
                drawFolders();
            }
            ImGui::EndChild();
            ImGui::SameLine();
        }
        if (ImGui::BeginChild("##files", { 0.0f, -details }))
        {
            drawFiles();
        }
        ImGui::EndChild();
        drawDetails();
        useKeys();
        for (const std::function<void()>& act : std::exchange(mLater, {}))
        {
            CORE_ASSERT(act != nullptr);
            act();
        }
        CORE_ASSERT(mLater.empty());
    }

    void ProjectWindow::drawBar()
    {
        if (ImGui::Button(ICON_FA_PLUS))
        {
            ImGui::OpenPopup("##new");
        }
        ImGui::SetItemTooltip("Add something here. Files can also be dropped on this window from other programs.");
        if (ImGui::BeginPopup("##new"))
        {
            drawNewMenu();
            ImGui::EndPopup();
        }
        const float slider = std::min(90.0f, ImGui::GetContentRegionAvail().x * 0.3f);
        ImGui::SameLine();
        ImGui::SetNextItemWidth(std::max(20.0f, ImGui::GetContentRegionAvail().x - slider - ImGui::GetStyle().ItemSpacing.x));
        ImGui::InputTextWithHint("##search", ICON_FA_MAGNIFYING_GLASS "  Search by name", &mSearch);
        ImGui::SameLine();
        ImGui::SetNextItemWidth(slider);
        ImGui::SliderFloat("##size", &mSize, SMALLEST - 1.0f, LARGEST, "", ImGuiSliderFlags_AlwaysClamp);
        ImGui::SetItemTooltip("How large the pictures are, or a list at the start");
        CORE_ASSERT(mSize > 0.0f);
    }

    void ProjectWindow::drawCrumbs()
    {
        std::vector<std::string> folders = { std::string() };
        for (std::size_t at = mFolder.find('/'); at != std::string::npos; at = mFolder.find('/', at + 1))
        {
            folders.push_back(mFolder.substr(0, at));
        }
        if (!mFolder.empty())
        {
            folders.push_back(mFolder);
        }
        ImGui::PushStyleColor(ImGuiCol_Button, IM_COL32_BLACK_TRANS);
        for (std::size_t i = 0; i < folders.size(); i++)
        {
            const std::string name = folders[i].empty() ? getEditor().getProject()->name : getName(folders[i]);
            const float width = ImGui::CalcTextSize(name.c_str()).x + ImGui::GetStyle().FramePadding.x * 2.0f;
            if (i > 0)
            {
                ImGui::SameLine(0.0f, 0.0f);
                const float right = ImGui::GetWindowPos().x + ImGui::GetWindowContentRegionMax().x;
                if (ImGui::GetCursorScreenPos().x + width + 8.0f > right)
                {
                    ImGui::NewLine();
                }
                ImGui::AlignTextToFramePadding();
                ImGui::TextDisabled("/");
                ImGui::SameLine(0.0f, 0.0f);
            }
            ImGui::PushID((int)i);
            if (ImGui::Button((name + "###crumb").c_str()))
            {
                mLater.emplace_back([this, folder = folders[i]]() { goTo(folder); });
            }
            dropOn(folders[i]);
            ImGui::PopID();
        }
        ImGui::PopStyleColor();
        CORE_ASSERT(!folders.empty());
    }

    void ProjectWindow::drawFolders()
    {
        for (const Entry& entry : getEditor().getFiles().getAll())
        {
            if (!entry.isFolder)
            {
                break; // Those come first
            }
            const int depth = (int)std::count(entry.path.begin(), entry.path.end(), '/');
            CORE_ASSERT(depth >= 0);
            ImGui::PushID(entry.path.c_str());
            ImGui::SetCursorPosX(ImGui::GetCursorPosX() + (float)depth * 12.0f);
            if (ImGui::Selectable((std::string(ICON_FA_FOLDER "  ") + getName(entry.path)).c_str(), entry.path == mFolder))
            {
                mLater.emplace_back([this, folder = entry.path]() { goTo(folder); });
            }
            dropOn(entry.path);
            ImGui::PopID();
        }
        CORE_ASSERT(ImGui::GetCurrentContext() != nullptr);
    }

    void ProjectWindow::drawFiles()
    {
        if (mEntries.empty())
        {
            ImGui::TextDisabled("%s", mSearch.empty() ? "This folder is empty" : "Nothing here is called that");
        }
        if (isList())
        {
            mColumns = 1;
            const auto sought = std::find_if(mEntries.begin(), mEntries.end(), [this](const Entry& entry) { return entry.path == mSought; });
            ImGuiListClipper clipper;
            clipper.Begin((int)mEntries.size(), ImGui::GetFrameHeight() + ImGui::GetStyle().ItemSpacing.y);
            if (sought != mEntries.end())
            {
                clipper.IncludeItemByIndex((int)(sought - mEntries.begin()));
            }
            // Bounded: by how many rows there are
            while (clipper.Step())
            {
                for (int i = clipper.DisplayStart; i < clipper.DisplayEnd; i++)
                {
                    drawRow(mEntries[(std::size_t)i]);
                }
            }
        }
        else
        {
            drawTiles();
        }
        const ImVec2 room = ImGui::GetContentRegionAvail();
        ImGui::InvisibleButton("##rest", { std::max(1.0f, room.x), std::max(ImGui::GetFrameHeight(), room.y) });
        if (ImGui::IsItemClicked())
        {
            mChosen.clear();
        }
        dropOn(mFolder);
        if (ImGui::BeginPopupContextItem("##menu"))
        {
            drawMenu(nullptr);
            ImGui::EndPopup();
        }
        CORE_ASSERT(mColumns > 0);
    }

    void ProjectWindow::drawTiles()
    {
        const float across = std::max(1.0f, ImGui::GetContentRegionAvail().x);
        const float high = mSize + ImGui::GetTextLineHeight() + GAP;
        mColumns = std::max(1, (int)((across + GAP) / (mSize + GAP)));
        const int rows = ((int)mEntries.size() + mColumns - 1) / mColumns;
        const auto sought = std::find_if(mEntries.begin(), mEntries.end(), [this](const Entry& entry) { return entry.path == mSought; });
        ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, { GAP, GAP });
        ImGuiListClipper clipper;
        clipper.Begin(rows, high + GAP);
        if (sought != mEntries.end())
        {
            clipper.IncludeItemByIndex((int)(sought - mEntries.begin()) / mColumns);
        }
        // Bounded: by how many rows there are
        while (clipper.Step())
        {
            for (int row = clipper.DisplayStart; row < clipper.DisplayEnd; row++)
            {
                for (int i = row * mColumns; i < std::min((row + 1) * mColumns, (int)mEntries.size()); i++)
                {
                    if (i > row * mColumns)
                    {
                        ImGui::SameLine();
                    }
                    drawTile(mEntries[(std::size_t)i]);
                }
            }
        }
        ImGui::PopStyleVar();
        CORE_ASSERT(mColumns > 0);
        CORE_ASSERT(rows >= 0);
    }

    void ProjectWindow::drawTile(const Entry& entry)
    {
        const std::string name = getName(entry.path);
        const float high = mSize + ImGui::GetTextLineHeight() + GAP;
        CORE_ASSERT(!name.empty());
        ImGui::PushID(entry.path.c_str());
        const ImVec2 from = ImGui::GetCursorScreenPos();
        const ImVec2 to = { from.x + mSize, from.y + high };
        if (mRenamed == entry.path)
        {
            ImGui::BeginGroup();
            drawPicture(entry, { from.x, from.y, mSize, mSize });
            ImGui::Dummy({ mSize, mSize });
            drawName(entry, mSize);
            ImGui::EndGroup();
            ImGui::PopID();
            return;
        }
        ImGui::InvisibleButton("##file", { mSize, high });
        ImDrawList& list = *ImGui::GetWindowDrawList();
        if (isChosen(entry.path) || ImGui::IsItemHovered())
        {
            list.AddRectFilled(from, to, ImGui::GetColorU32(isChosen(entry.path) ? ImGuiCol_Header : ImGuiCol_HeaderHovered, isChosen(entry.path) ? 1.0f : 0.45f), 4.0f);
        }
        drawPicture(entry, { from.x, from.y, mSize, mSize });
        drawShort({ from.x + 2.0f, from.y + mSize + GAP * 0.5f }, mSize - 4.0f, name);
        if (ImGui::CalcTextSize(name.c_str()).x > mSize - 4.0f)
        {
            ImGui::SetItemTooltip("%s", name.c_str());
        }
        useEntry(entry);
        ImGui::PopID();
    }

    void ProjectWindow::drawRow(const Entry& entry)
    {
        const float high = ImGui::GetFrameHeight();
        CORE_ASSERT(high > 0.0f);
        ImGui::PushID(entry.path.c_str());
        const ImVec2 from = ImGui::GetCursorScreenPos();
        const float across = std::max(1.0f, ImGui::GetContentRegionAvail().x);
        const float start = high + 6.0f;
        if (mRenamed == entry.path)
        {
            drawPicture(entry, { from.x, from.y, high, high });
            ImGui::SetCursorScreenPos({ from.x + start, from.y });
            drawName(entry, std::max(1.0f, across - start));
            ImGui::PopID();
            return;
        }
        ImGui::InvisibleButton("##file", { across, high });
        if (isChosen(entry.path) || ImGui::IsItemHovered())
        {
            ImGui::GetWindowDrawList()->AddRectFilled(from, { from.x + across, from.y + high }, ImGui::GetColorU32(isChosen(entry.path) ? ImGuiCol_Header : ImGuiCol_HeaderHovered, isChosen(entry.path) ? 1.0f : 0.45f), 3.0f);
        }
        drawPicture(entry, { from.x, from.y, high, high });
        // Those that were searched for can be from any folder
        const std::string name = mSearch.empty() ? getName(entry.path) : entry.path;
        ImGui::RenderTextEllipsis(ImGui::GetWindowDrawList(), { from.x + start, from.y + ImGui::GetStyle().FramePadding.y }, { from.x + across, from.y + high }, from.x + across, name.c_str(), nullptr, nullptr);
        useEntry(entry);
        ImGui::PopID();
    }

    void ProjectWindow::drawPicture(const Entry& entry, engine::Rectangle place)
    {
        ImDrawList& list = *ImGui::GetWindowDrawList();
        const engine::Texture* pPicture = !entry.isFolder && ImGui::IsRectVisible({ place.x, place.y }, { place.x + place.width, place.y + place.height }) ? mThumbnails.find(getEditor().getFiles(), entry.path) : nullptr;
        const float edge = std::min(4.0f, place.width * 0.06f);
        const float room = place.width - edge * 2.0f;
        CORE_ASSERT(room > 0.0f);
        const ImVec2 middle = { place.x + place.width * 0.5f, place.y + place.height * 0.5f };
        if (pPicture != nullptr)
        {
            const float scale = std::min(room / (float)pPicture->getWidth(), room / (float)pPicture->getHeight());
            const ImVec2 half = { (float)pPicture->getWidth() * scale * 0.5f, (float)pPicture->getHeight() * scale * 0.5f };
            list.AddImageRounded((ImTextureID)pPicture->getHandle().id, { middle.x - half.x, middle.y - half.y }, { middle.x + half.x, middle.y + half.y }, { 0.0f, 0.0f }, { 1.0f, 1.0f }, IM_COL32_WHITE, edge);
            return;
        }
        const Sort sort = findSort(entry);
        const float size = std::max(8.0f, place.width * (entry.isFolder ? 0.66f : 0.5f));
        const ImVec2 icon = ImGui::GetFont()->CalcTextSizeA(size, FLT_MAX, 0.0f, sort.pIcon);
        CORE_ASSERT(sort.pIcon != nullptr);
        list.AddText(ImGui::GetFont(), size, { middle.x - icon.x * 0.5f, middle.y - icon.y * 0.5f }, sort.color, sort.pIcon);
    }

    void ProjectWindow::drawDetails() const
    {
        const Entry* pEntry = mChosen.size() == 1 ? getEditor().getFiles().find(mChosen.front()) : nullptr;
        ImGui::Separator();
        std::string text = std::to_string(mEntries.size()) + (mEntries.size() == 1 ? " file" : " files");
        if (pEntry != nullptr)
        {
            text = pEntry->path + (pEntry->isFolder ? std::string() : "  (" + describeSize(pEntry->size) + ")");
        }
        else if (mChosen.size() > 1)
        {
            text = std::to_string(mChosen.size()) + " chosen";
        }
        CORE_ASSERT(!text.empty());
        ImGui::TextDisabled("%s", text.c_str());
        ImGui::SetItemTooltip("%s", text.c_str());
    }
}
