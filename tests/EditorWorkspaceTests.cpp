#include "EditorTester.h"

#include <doctest/doctest.h>

#include <algorithm>
#include <set>
#include <string>
#include <vector>

#include <core/Assert.h>
#include <editor/Editor.h>
#include <editor/Library.h>
#include <editor/PlainText.h>
#include <editor/Tasks.h>
#include <editor/Things.h>
#include <engine/Storage.h>
#include <objects/Body.h>
#include <objects/GameObject.h>
#include <objects/World.h>

#include "../libs/editor/src/DefaultLayout.h"
#include "../libs/editor/src/LibraryWindow.h"
#include "../libs/editor/src/StartWindow.h"

using core::Data;
using editor::EditorTester;
using editor::Role;

namespace
{
    std::vector<std::string> listOpen(const editor::Editor& editor)
    {
        std::vector<std::string> open;
        for (const std::unique_ptr<editor::Window>& pWindow : editor.getWindows())
        {
            pWindow->isOpen() ? open.push_back(pWindow->getTitle()) : void();
        }
        std::sort(open.begin(), open.end());
        return open;
    }

    std::vector<std::string> listFirst(Role role)
    {
        const std::span<const std::string_view> first = editor::listFirstWindows(role);
        std::vector<std::string> titles(first.begin(), first.end());
        std::sort(titles.begin(), titles.end());
        return titles;
    }

    void makeThing(EditorTester& tester, const std::string& name)
    {
        tester.ask("thing new", { { "name", name }, { "as", "character" }, { "view", "side" } });
        tester.editor.getLibrary().update();
        tester.editor.getLibrary().readAll();
    }
}

TEST_CASE("everyone has their windows set out for what they do")
{
    core::resetFailedAsserts();
    const SceneCleaner cleaner;
    EditorTester tester(true);
    for (const editor::RoleLabel& role : editor::getRoles())
    {
        tester.ask("workspace open", { { "name", std::string(role.name) } });
        tester.frame(3);
        CHECK(tester.editor.getWorkspace() == role.role);
        CHECK(listOpen(tester.editor) == listFirst(role.role));
        for (const std::string& title : listOpen(tester.editor))
        {
            INFO(role.pLabel << " " << title);
            const ImGuiWindow* pWindow = ImGui::FindWindowByName(title.c_str());
            REQUIRE(pWindow != nullptr);
            CHECK(pWindow->DockId != 0);
        }
    }
    CHECK_FALSE(tester.tryTo("workspace open", { { "name", "cooking" } }).isOk());
    for (const editor::RoleLabel& role : editor::getRoles())
    {
        const std::vector<std::string> first = listFirst(role.role);
        const std::span<const std::string_view> front = editor::listFrontWindows(role.role);
        CHECK(std::all_of(front.begin(), front.end(), [&first](std::string_view title) { return std::find(first.begin(), first.end(), title) != first.end(); }));
    }
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("a workspace stays as it was left")
{
    core::resetFailedAsserts();
    const SceneCleaner cleaner;
    EditorTester tester(true);
    tester.ask("workspace open", { { "name", "art" } });
    tester.frame(2);
    tester.ask("window close", { { "title", "Game" } });
    tester.ask("window open", { { "title", "Console" } });
    tester.frame(2);
    const std::vector<std::string> left = listOpen(tester.editor);
    CHECK(left != listFirst(Role::ART));

    tester.ask("workspace open", { { "name", "sound" } });
    tester.ask("workspace open", { { "name", "design" } }); // Before there has been a frame of the other
    tester.frame(2);
    CHECK(listOpen(tester.editor) == listFirst(Role::DESIGN));
    tester.ask("workspace open", { { "name", "art" } });
    tester.frame(2);
    CHECK(listOpen(tester.editor) == left);
    tester.ask("workspace open", { { "name", "sound" } });
    tester.frame(2);
    CHECK(listOpen(tester.editor) == listFirst(Role::SOUND));

    // Only the one that's open goes back to how it was at first
    tester.ask("workspace open", { { "name", "art" } });
    tester.frame(2);
    tester.ask("layout reset");
    tester.frame(2);
    CHECK(listOpen(tester.editor) == listFirst(Role::ART));
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("the first time, the editor asks what you do there")
{
    core::resetFailedAsserts();
    const SceneCleaner cleaner;
    {
        EditorTester tester(true);
        tester.reopen();
        tester.frame(3);
        CHECK_FALSE(tester.editor.getWorkspace().has_value());
        CHECK(tester.editor.find("Start")->isOpen());
        tester.click(tester.find("Start", { "Sound" }));
        tester.frame(2);
        CHECK(tester.editor.getWorkspace() == Role::SOUND);
        CHECK(listOpen(tester.editor) == listFirst(Role::SOUND));
        tester.ask("workspace open", { { "name", "design" } });
        tester.frame(2);
        tester.ask("window close", { { "title", "Library" } });
        tester.ask("workspace open", { { "name", "sound" } });
        tester.keep(); // Closed right then, with the change still to come
    }
    EditorTester again(true);
    again.reopen();
    again.frame(3);
    CHECK(again.editor.getWorkspace() == Role::SOUND);
    CHECK(listOpen(again.editor) == listFirst(Role::SOUND));
    again.ask("workspace open", { { "name", "design" } });
    again.frame(2);
    CHECK_FALSE(again.editor.find("Library")->isOpen());
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("whoever had their windows as they like before there were workspaces keeps them")
{
    core::resetFailedAsserts();
    const SceneCleaner cleaner;
    EditorTester tester(true);
    tester.frame(2);
    tester.ask("window close", { { "title", "Project" } });
    tester.ask("window close", { { "title", "Start" } });
    Data state = Data::makeGroup();
    state.set("layout", tester.editor.describeLayout());
    REQUIRE(engine::writeText(tester.editor.getFolder() + "/state.json", state.write()));
    tester.reopen();
    tester.frame(3);
    CHECK(tester.editor.getWorkspace() == Role::CODE);
    CHECK_FALSE(tester.editor.find("Project")->isOpen());
    CHECK_FALSE(tester.editor.find("Start")->isOpen());
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("everything that Start tells of can be done")
{
    core::resetFailedAsserts();
    const SceneCleaner cleaner;
    EditorTester tester(true);
    std::set<std::string> names;
    std::size_t count = 0;
    for (const editor::RoleLabel& role : editor::getRoles())
    {
        const Data tasks = tester.ask("workspace tasks", { { "for", std::string(role.name) } });
        CHECK(tasks.getCount() > 4);
        for (std::size_t i = 0; i < tasks.getCount(); i++)
        {
            const Data& task = tasks.at(i);
            const std::string command = task.get("command").getText();
            const core::Result<editor::Order> order = tester.editor.getCommands().read(editor::splitWords(command), ".");
            INFO(task.get("name").getText() << ": " << command << " " << order.getError());
            CHECK(order.isOk());
            CHECK(task.get("steps").getCount() > 0);
            count += names.insert(task.get("name").getText()).second ? 1 : 0;
        }
    }
    CHECK(count == editor::getTasks().size());
    for (const editor::Task& task : editor::getTasks())
    {
        INFO(task.pTitle);
        CHECK((task.pWindow == nullptr || tester.editor.find(task.pWindow) != nullptr));
        CHECK(std::string(task.pTitle).find('.') == std::string::npos);
        tester.ask("workspace show", { { "task", std::string(task.name) } }); // Each can be drawn
        tester.frame();
    }
    CHECK_FALSE(tester.tryTo("workspace show", { { "task", "nothing" } }).isOk());
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("every window says what it's for")
{
    core::resetFailedAsserts();
    const SceneCleaner cleaner;
    EditorTester tester(true);
    const Data windows = tester.ask("window list");
    CHECK(windows.getCount() > 10);
    for (std::size_t i = 0; i < windows.getCount(); i++)
    {
        INFO(windows.at(i).get("title").getText());
        CHECK(windows.at(i).get("help").getText().ends_with("."));
    }
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("Start has what waits for whoever it is")
{
    core::resetFailedAsserts();
    const SceneCleaner cleaner;
    EditorTester tester(true);
    makeThing(tester, "shopkeeper");
    tester.ask("request add", { { "text", "footsteps, twice in each walk" }, { "name", "shopkeeper" }, { "part", "sounds" }, { "by", "art" } });
    tester.ask("request add", { { "text", "a bell somewhere" }, { "by", "sound" } });
    tester.editor.getLibrary().update();
    tester.editor.getLibrary().readAll();

    const Data sound = tester.ask("workspace waiting", { { "for", "sound" } });
    REQUIRE(sound.getCount() == 1); // Not twice, for being asked for and for having none
    CHECK(sound.at(0).get("what").getText() == "footsteps, twice in each walk");
    CHECK(sound.at(0).get("name").getText() == "Shopkeeper");
    const Data art = tester.ask("workspace waiting", { { "for", "art" } });
    REQUIRE(art.getCount() == 2); // What's for nobody in particular is for all but whoever asked
    CHECK(art.at(0).get("name").getText() == "The game");
    CHECK(art.at(1).get("what").getText().starts_with("needs "));

    tester.ask("workspace open", { { "name", "art" } });
    tester.frame(3);
    tester.ask("library show", { { "needs", "art" } });
    tester.frame(2);
    CHECK(tester.isLibraryFor(Role::ART));
    tester.ask("library show");
    tester.frame(2);
    CHECK_FALSE(tester.isLibraryFor(Role::ART));
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("a task opens to its steps, and its button starts it")
{
    core::resetFailedAsserts();
    const SceneCleaner cleaner;
    EditorTester tester(true);
    tester.ask("workspace open", { { "name", "design" } });
    tester.frame(3);
    tester.click(tester.find("Start", { "play-level", "##task" }));
    tester.frame(2);
    const ImVec2 play = tester.find("Start", { "play-level", "##task", "Play" });
    CHECK(play.y > 0.0f);
    tester.click(tester.find("Start", { "make-thing", "##task" }));
    tester.frame(2);
    tester.click(tester.find("Start", { "make-thing", "##task", "New..." }));
    tester.frame(3);
    CHECK(ImGui::GetCurrentContext()->OpenPopupStack.Size == 1);
    CHECK_FALSE(tester.tryTo("library new", { { "from", "nonsense" } }).isOk());
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("the search knows what other programs call it")
{
    core::resetFailedAsserts();
    const SceneCleaner cleaner;
    EditorTester tester(true);
    const std::vector<std::pair<std::string, std::string>> asked = {
        { "sfx", "bring-sound" },
        { "texture", "bring-art" },
        { "material", "surfaces" },
        { "particles", "effects" },
        { "volume", "loudness" },
        { "blueprint", "link-events" },
        { "profiler", "costs" },
        { "ambience", "music" },
        { "spikes", "make-thing" },
    };
    for (const std::pair<std::string, std::string>& each : asked)
    {
        const std::vector<editor::Found> found = tester.editor.search(each.first);
        const auto it = std::find_if(found.begin(), found.end(), [&each](const editor::Found& one) { return one.target == "workspace show" && one.given.get("task").getText() == each.second; });
        INFO(each.first);
        REQUIRE(it != found.end());
        CHECK(it - found.begin() < 4);
    }
    const std::vector<editor::Found> found = tester.editor.search("sfx");
    REQUIRE(tester.editor.useFound(found.front(), false).isOk());
    tester.frame(3);
    CHECK(tester.editor.find("Start")->isOpen());
    CHECK(tester.editor.getWorkspace() == Role::SOUND); // As nobody had said yet
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("what was being read closes with the workspace it belongs to")
{
    core::resetFailedAsserts();
    const SceneCleaner cleaner;
    EditorTester tester(true);
    const auto read = [&tester]() -> std::string
    {
        Data kept = Data::makeGroup();
        tester.editor.find("Start")->onSave(kept);
        return kept.get("task").getText();
    };
    tester.ask("workspace open", { { "name", "sound" } });
    tester.frame(3);
    tester.ask("workspace show", { { "task", "music" } });
    tester.frame(3);
    CHECK(read() == "music");
    tester.ask("workspace open", { { "name", "art" } });
    tester.frame(3);
    CHECK(read().empty());
    tester.ask("workspace show", { { "task", "music" } }); // Whoever looks for it can still read it
    tester.frame(3);
    CHECK(read() == "music");
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("a new level has a floor to stand on")
{
    core::resetFailedAsserts();
    const SceneCleaner cleaner;
    EditorTester tester(true);
    for (const bool isFlat : { false, true })
    {
        INFO(isFlat);
        tester.ask("scene new", { { "name", isFlat ? "Flat level" : "Deep level" }, { "flat", isFlat } });
        tester.frame(2);
        objects::GameObject* pGround = tester.editor.getScene().getWorld().find("Ground");
        REQUIRE(pGround != nullptr);
        const objects::Body* pBody = pGround->get<objects::Body>();
        REQUIRE(pBody != nullptr);
        CHECK(pBody->kind == objects::Body::Kind::STILL);
    }
    CHECK(core::getNumFailedAsserts() == 0);
}
