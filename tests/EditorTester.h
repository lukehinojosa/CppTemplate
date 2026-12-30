#pragma once

#include <doctest/doctest.h>

#include <algorithm>
#include <filesystem>
#include <string>
#include <utility>
#include <vector>

#include <imgui.h>
#include <imgui_internal.h>

#include <core/Assert.h>
#include <editor/Edits.h>
#include <editor/Editor.h>
#include <editor/OpenScene.h>
#include <editor/SceneSight.h>
#include <engine/Storage.h>
#include <objects/World.h>

#include "../libs/editor/src/EventsWindow.h"
#include "../libs/editor/src/HierarchyWindow.h"
#include "../libs/editor/src/LibraryWindow.h"
#include "../libs/editor/src/ProjectWindow.h"
#include "../libs/editor/src/SceneWindow.h"

// Where the tests of the editor keep a project of their own, both counted from the folder with the built games
constexpr const char* FOLDER = "editor_scene_tests";
constexpr const char* TEST_ASSETS = "assets/editor_tests"; // In the project, and copied beside the games
constexpr const char* GLOBAL_SCENE = "assets/test_global.scene"; // As the editor calls that of a project called test

// Takes away what a test leaves
struct SceneCleaner
{
    SceneCleaner() { clean(); }
    ~SceneCleaner() { clean(); }
    SceneCleaner(const SceneCleaner&) = delete;
    SceneCleaner& operator=(const SceneCleaner&) = delete;
    static void clean()
    {
        std::error_code error;
        std::filesystem::remove_all(FOLDER, error);
        std::filesystem::remove_all(TEST_ASSETS, error);
        std::filesystem::remove("assets/editor_test_yard.scene", error);
        std::filesystem::remove(GLOBAL_SCENE, error);
        std::filesystem::remove("config/test.yaml", error);
    }
};

inline std::string listNames(const objects::World& world)
{
    std::string names;
    for (const objects::GameObject* pObject : world.list())
    {
        names += (names.empty() ? "" : " ") + pObject->getPath();
    }
    return names;
}

namespace editor
{
    // The editor's windows, drawn to nowhere, with a mouse and keys that a test moves
    struct EditorTester
    {
        // Somebody new hasn't said yet what they do, so Start is in front to ask. Everyone else has the Scene window there.
        explicit EditorTester(bool isNew = false) : editor(makeWorkplace())
        {
            ImGui::CreateContext();
            ImGuiIO& io = ImGui::GetIO();
            io.IniFilename = nullptr;
            io.DisplaySize = { 1600.0f, 900.0f };
            io.DeltaTime = 1.0f / 60.0f;
            io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;
            io.BackendFlags |= ImGuiBackendFlags_RendererHasTextures;
            editor.addCommands();
            editor.makeWindows();
            editor.useLayout({});
            if (!isNew)
            {
                editor.openWorkspace(Role::CODE);
            }
            editor.mProjects = { { "Test", "test", FOLDER } };
            editor.mpProject = &editor.mProjects.front();
            editor.mScene.setProject(FOLDER, "test");
            editor.mGlobal.setProject(FOLDER, "test.global");
            std::error_code error;
            std::filesystem::create_directories(std::string(FOLDER) + "/" + TEST_ASSETS, error);
            editor.mFiles.setProject(FOLDER);
            editor.mLog.update();
        }

        ~EditorTester()
        {
            editor.mWindows.clear();
            editor.mScene.unload();
            editor.mGlobal.unload();
            for (ImTextureData* pTexture : ImGui::GetPlatformIO().Textures)
            {
                pTexture->SetStatus(ImTextureStatus_Destroyed);
            }
            ImGui::DestroyContext();
        }

        static Workplace makeWorkplace()
        {
            Workplace workplace;
            workplace.folder = FOLDER;
            workplace.gamesFolder = std::string(FOLDER) + "/games";
            workplace.personalFolder = std::string(FOLDER) + "/personal/";
            return workplace;
        }

        void frame(int count = 1)
        {
            for (int i = 0; i < count; i++)
            {
                if (isSceneMoving)
                {
                    editor.find("Scene")->onUpdate(1.0f / 60.0f);
                }
                editor.settleLayout();
                (void)editor.bringForward();
                ImGui::NewFrame();
                editor.drawFrame();
                ImGui::Render();
                for (ImTextureData* pTexture : ImGui::GetPlatformIO().Textures)
                {
                    if (pTexture->Status != ImTextureStatus_OK && pTexture->Status != ImTextureStatus_Destroyed)
                    {
                        pTexture->SetTexID(1);
                        pTexture->SetStatus(ImTextureStatus_OK);
                    }
                }
            }
        }

        // Where the picture in the Scene window is
        engine::Rectangle findPicture()
        {
            isSceneMoving = true;
            frame(2);
            const ImGuiWindow* pWindow = ImGui::FindWindowByName("Scene");
            REQUIRE(pWindow != nullptr);
            const float top = pWindow->DC.CursorStartPos.y + ImGui::GetFrameHeight() + 3.0f + ImGui::GetStyle().ItemSpacing.y;
            return { pWindow->InnerRect.Min.x, top, pWindow->InnerRect.GetWidth(), pWindow->InnerRect.Max.y - top };
        }

        // Runs a command as the command line does, with values by name
        core::Data ask(const std::string& name, const std::vector<std::pair<std::string, core::Data>>& values = {})
        {
            const core::Result<core::Data> told = tryTo(name, values);
            INFO(told.getError());
            REQUIRE(told.isOk());
            return told.getValue();
        }

        core::Result<core::Data> tryTo(const std::string& name, const std::vector<std::pair<std::string, core::Data>>& values = {})
        {
            core::Data given = core::Data::makeGroup();
            for (const std::pair<std::string, core::Data>& value : values)
            {
                given.set(value.first, value.second);
            }
            return editor.getCommands().run(name, given);
        }

        // Goes on with what buttons started, as once a frame
        void finish()
        {
            const auto isDone = [this](const auto& unfinished)
            {
                const std::optional<core::Result<core::Data>> done = editor.getCommands().find(unfinished.command)->finish(unfinished.started);
                INFO((done.has_value() ? done->getError() : std::string()));
                CHECK((!done.has_value() || done->isOk()));
                return done.has_value();
            };
            std::erase_if(editor.mUnfinished, isDone);
        }

        // How the camera in the Scene window stands, by the command that tells
        engine::Camera3D getCamera()
        {
            const core::Data told = ask("view get");
            engine::Camera3D camera{};
            camera.up = { 0.0f, 1.0f, 0.0f };
            camera.fovy = 60.0f;
            objects::readValue(told.get("from"), camera.position);
            objects::readValue(told.get("at"), camera.target);
            return camera;
        }

        // The spot in the Scene window where a place in the world is seen
        ImVec2 findSpot(engine::Vector3 place)
        {
            const engine::Rectangle picture = findPicture();
            const std::optional<engine::Vector2> spot = SceneSight(getCamera(), picture).find(place);
            REQUIRE(spot.has_value());
            return { spot->x, spot->y };
        }

        // Where something in a window is, by the names it's made with, found by moving the mouse down the window
        ImVec2 find(const std::string& title, const std::vector<std::string>& names)
        {
            const ImGuiWindow* pWindow = ImGui::FindWindowByName(title.c_str());
            REQUIRE(pWindow != nullptr);
            ImGuiID id = pWindow->ID;
            for (const std::string& name : names)
            {
                id = ImHashStr(name.c_str(), 0, id);
            }
            for (const float part : { 0.5f, 0.4f, 0.415f, 0.03f, 0.05f, 0.08f, 0.11f, 0.95f, 0.2f, 0.3f, 0.6f, 0.7f, 0.8f })
            {
                for (int down = 30; down < (int)pWindow->Size.y; down += 6)
                {
                    const ImVec2 place = { pWindow->Pos.x + pWindow->Size.x * part, pWindow->Pos.y + (float)down };
                    moveMouse(place);
                    if (ImGui::GetCurrentContext()->HoveredId == id)
                    {
                        return { place.x, place.y + 5.0f };
                    }
                }
            }
            FAIL("it isn't in the window");
            return {};
        }

        // What was changed by hand in a world that a test plays, as if the game had stopped
        void notePlayChanges(const Edits& edits) { editor.notePlayChanges(edits); }

        // The Event System window, in front
        EventsWindow& openChart()
        {
            EventsWindow& window = static_cast<EventsWindow&>(*editor.find("Event System"));
            editor.show(window);
            frame(4);
            return window;
        }

        // Where a port in it is, or the middle of a box when the port has no name
        ImVec2 findPort(const std::string& box, const std::string& port, bool isOut = true)
        {
            const EventsWindow& window = openChart();
            const std::vector<EventChart::Box>& boxes = window.mChart.getBoxes();
            const auto it = std::find_if(boxes.begin(), boxes.end(), [&box](const EventChart::Box& each) { return each.title == box; });
            INFO(box << " " << port);
            REQUIRE(it != boxes.end());
            const std::size_t which = (std::size_t)(it - boxes.begin());
            const engine::Vector2 size = ChartShape::findSize(*it, EventsWindow::measure);
            const engine::Vector2 place = window.getPlace(which);
            if (port.empty())
            {
                return window.mSight.show({ place.x + size.x * 0.5f, place.y + 12.0f });
            }
            const std::vector<EventChart::Port>& ports = isOut ? it->outs : it->ins;
            const auto found = std::find_if(ports.begin(), ports.end(), [&port](const EventChart::Port& each) { return each.name == port; });
            REQUIRE(found != ports.end());
            return window.findPort(which, (std::size_t)(found - ports.begin()), isOut);
        }

        // Whether every box there is can be seen whole
        [[nodiscard]] bool isChartInSight()
        {
            const EventsWindow& window = openChart();
            for (std::size_t i = 0; i < window.mChart.getBoxes().size(); i++)
            {
                const engine::Vector2 size = ChartShape::findSize(window.mChart.getBoxes()[i], EventsWindow::measure);
                const engine::Vector2 place = window.getPlace(i);
                const ImVec2 low = window.mSight.show(place);
                const ImVec2 high = window.mSight.show({ place.x + size.x, place.y + size.y });
                const EventsWindow::Sight& sight = window.mSight;
                if (low.x < sight.corner.x || low.y < sight.corner.y || high.x > sight.corner.x + sight.size.x || high.y > sight.corner.y + sight.size.y)
                {
                    return false;
                }
            }
            return !window.mChart.getBoxes().empty();
        }

        // The middle of a line in the chart, counted from the first
        ImVec2 findLine(std::size_t which)
        {
            const EventsWindow& window = openChart();
            REQUIRE(which < window.mChart.getLines().size());
            return window.makePath(window.mChart.getLines()[which]).middle;
        }

        // As once a frame, and what it then shows of what happened
        void updateChart()
        {
            openChart().onUpdate(1.0f / 60.0f);
            frame(8);
        }

        const std::vector<HistoryRow>& getHistoryRows() { return openChart().mRows; }
        const ChartCounts& getCounts() { return openChart().mCounts; }

        // The middle of a row of what happened, counted from the first
        ImVec2 findHistoryRow(std::size_t which)
        {
            const ImGuiWindow* pRows = nullptr;
            openChart();
            for (const ImGuiWindow* pEach : ImGui::GetCurrentContext()->Windows)
            {
                pRows = std::string(pEach->Name).find("##rows_") != std::string::npos && std::string(pEach->Name).find("Event System") != std::string::npos ? pEach : pRows;
            }
            REQUIRE(pRows != nullptr);
            const float height = ImGui::GetTextLineHeight() + ImGui::GetStyle().CellPadding.y * 2.0f;
            return { pRows->Pos.x + 20.0f, pRows->Pos.y + height * ((float)which + 1.5f) - pRows->Scroll.y };
        }

        // Somewhere with nothing in it
        ImVec2 findEmpty()
        {
            const EventsWindow& window = openChart();
            return { window.mSight.corner.x + window.mSight.size.x - 40.0f, window.mSight.corner.y + 40.0f };
        }

        // What it keeps when it's closed, and finds when it's opened again
        void keep() { editor.saveState(); }
        void reopen() { editor.loadState(); }

        [[nodiscard]] bool isLibraryFor(Role role) const
        {
            const LibraryWindow& window = static_cast<const LibraryWindow&>(*editor.find("Library"));
            return window.mIsOnlyNeeding && window.mRole == role;
        }

        const SearchBox& getSearch() const { return editor.mSearch; }
        std::string findLosses(const Command& command, const core::Data& given) const { return editor.findLosses(command, given); }
        // Whether something that was started goes on
        [[nodiscard]] bool isBusy() const { return !editor.mUnfinished.empty(); }

        [[nodiscard]] bool lookIntoCanvases() { return editor.lookIntoCanvases(); }

        // Clicks something in whichever menu is open
        void choose(const std::string& name)
        {
            ImGuiContext& context = *ImGui::GetCurrentContext();
            for (int i = context.OpenPopupStack.Size - 1; i >= 0; i--)
            {
                const ImGuiWindow* pMenu = context.OpenPopupStack[i].Window;
                const ImGuiID id = pMenu != nullptr ? ImHashStr(name.c_str(), 0, pMenu->ID) : 0;
                const ImVec2 corner = pMenu != nullptr ? pMenu->Pos : ImVec2();
                const float height = pMenu != nullptr ? pMenu->Size.y : 0.0f;
                for (int down = 6; down < (int)height; down += 6)
                {
                    const float y = (float)down;
                    moveMouse({ corner.x + 20.0f, corner.y + y });
                    if (context.HoveredId == id)
                    {
                        click({ corner.x + 20.0f, corner.y + y });
                        frame(2);
                        return;
                    }
                }
            }
            FAIL("there's no " << name << " in the menu");
        }

        void moveMouse(ImVec2 to)
        {
            ImGui::GetIO().AddMousePosEvent(to.x, to.y);
            frame();
        }

        void press(bool isDown, int button = 0)
        {
            ImGui::GetIO().AddMouseButtonEvent(button, isDown);
            frame();
        }

        void click(ImVec2 at, int button = 0)
        {
            moveMouse(at);
            press(true, button);
            press(false, button);
            frame();
        }

        void drag(ImVec2 from, ImVec2 to)
        {
            moveMouse(from);
            press(true);
            for (int i = 1; i <= 8; i++)
            {
                const float part = (float)i / 8.0f;
                moveMouse({ from.x + (to.x - from.x) * part, from.y + (to.y - from.y) * part });
            }
            frame(2);
            press(false);
            frame();
        }

        void type(const char* pText)
        {
            ImGui::GetIO().AddInputCharactersUTF8(pText);
            frame(2);
        }

        void key(ImGuiKey key, ImGuiKey with = ImGuiKey_None)
        {
            ImGuiIO& io = ImGui::GetIO();
            if (with != ImGuiKey_None)
            {
                io.AddKeyEvent(with, true);
            }
            io.AddKeyEvent(key, true);
            frame(2);
            io.AddKeyEvent(key, false);
            if (with != ImGuiKey_None)
            {
                io.AddKeyEvent(with, false);
            }
            frame(2);
        }

        // With a settings file, which names the project's Global scene once it has one
        void giveSettings()
        {
            REQUIRE(engine::writeText(std::string(FOLDER) + "/config/test.yaml", "window:\n  width: 640\n"));
            editor.mSettings.setProject(FOLDER, "test");
        }

        std::string getSetting(const std::string& key) const { return editor.mSettings.getText(key); }

        // The middle of a row of the Hierarchy, counted from the first in the scene, or of those that are Global. -1 is the line
        // with its name.
        ImVec2 findRow(int row, bool isGlobal = false) const
        {
            row += !getHierarchy().mHasGlobal ? 0 : isGlobal ? 1 : 2 + (int)getHierarchy().mGlobalRows.size();
            const ImGuiWindow* pRows = nullptr;
            for (const ImGuiWindow* pEach : ImGui::GetCurrentContext()->Windows)
            {
                pRows = std::string(pEach->Name).find("Hierarchy/##rows") != std::string::npos ? pEach : pRows;
            }
            REQUIRE(pRows != nullptr);
            const float height = ImGui::GetFrameHeight();
            return { pRows->Pos.x + 110.0f, pRows->Pos.y + pRows->WindowPadding.y + height * ((float)row + 0.5f) };
        }

        // The middle of a file's picture in the Project window, which has to show it
        ImVec2 findFile(const std::string& path)
        {
            const auto [row, column] = findTile(path);
            const ImGuiWindow* pFiles = nullptr;
            for (const ImGuiWindow* pEach : ImGui::GetCurrentContext()->Windows)
            {
                pFiles = std::string(pEach->Name).find("Project/##files") != std::string::npos ? pEach : pFiles;
            }
            REQUIRE(pFiles != nullptr);
            constexpr float GAP = 8.0f;
            const float size = getProjectWindow().mSize;
            const float high = size + ImGui::GetTextLineHeight() + GAP * 2.0f;
            return { pFiles->DC.CursorStartPos.x + (float)column * (size + GAP) + size * 0.5f, pFiles->DC.CursorStartPos.y + (float)row * high + size * 0.5f };
        }

        std::pair<int, int> findTile(const std::string& path)
        {
            updateProjectWindow();
            const ProjectWindow& window = getProjectWindow();
            for (std::size_t i = 0; i < window.mEntries.size(); i++)
            {
                if (window.mEntries[i].path == path)
                {
                    return { (int)i / window.mColumns, (int)i % window.mColumns };
                }
            }
            FAIL("the Project window doesn't show " << path);
            return {};
        }

        const HierarchyWindow& getHierarchy() const { return static_cast<const HierarchyWindow&>(*editor.find("Hierarchy")); }
        // As a click there in the Scene window's picture does, and then a drag of a handle
        void clickScene(engine::Vector2 spot, const SceneSight& sight, engine::Rectangle picture)
        {
            SceneWindow& window = static_cast<SceneWindow&>(*editor.find("Scene"));
            window.mSpots = picture;
            window.chooseUnder(spot, sight);
        }

        void dragScene(engine::Vector3 moved, const SceneSight& sight)
        {
            SceneWindow& window = static_cast<SceneWindow&>(*editor.find("Scene"));
            window.putHandles(sight);
            window.holdChosen();
            window.placeHeld({ .moved = moved });
            editor.getChosenEdits().letGo();
        }

        [[nodiscard]] bool isGlobalClosed() const { return getHierarchy().mIsGlobalClosed; }
        ProjectWindow& getProjectWindow() { return static_cast<ProjectWindow&>(*editor.find("Project")); }
        const std::string& getShownFolder() { return getProjectWindow().mFolder; }
        const std::vector<std::string>& getChosenFiles() { return getProjectWindow().mChosen; }

        void updateProjectWindow()
        {
            getProjectWindow().onUpdate(1.0f / 60.0f);
            frame(2);
        }

        void doubleClick(ImVec2 at)
        {
            click(at);
            press(true);
            press(false);
            frame(2);
        }

        Editor editor;
        bool isSceneMoving = false; // Once a test has to do with it
    };
}
