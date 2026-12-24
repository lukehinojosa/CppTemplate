#include <doctest/doctest.h>

#include <algorithm>
#include <filesystem>
#include <string>
#include <vector>

#include <imgui.h>
#include <imgui_internal.h>

#include <core/Assert.h>
#include <editor/Address.h>
#include <editor/Edits.h>
#include <editor/Editor.h>
#include <editor/OpenScene.h>
#include <engine/Storage.h>
#include <objects/Light.h>
#include <objects/Shape.h>

using core::Data;
using editor::Edits;
using objects::GameObject;
using objects::World;

namespace
{
    constexpr const char* FOLDER = "editor_scene_tests";

    struct SceneCleaner
    {
        SceneCleaner() { clean(); }
        ~SceneCleaner() { clean(); }
        static void clean()
        {
            std::error_code error;
            std::filesystem::remove_all(FOLDER, error);
            std::filesystem::remove("assets/editor_test_yard.scene", error);
        }
    };

    std::string listNames(const World& world)
    {
        std::string names;
        for (const GameObject* pObject : world.list())
        {
            names += (names.empty() ? "" : " ") + pObject->getPath();
        }
        return names;
    }
}

namespace editor
{
    // The editor's windows, drawn to nowhere, with a mouse and keys that a test moves
    struct EditorTester
    {
        EditorTester() : editor(makeWorkplace())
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
            editor.mScene.setProject(FOLDER, "test");
            editor.mLog.update();
        }

        ~EditorTester()
        {
            editor.mWindows.clear();
            editor.mScene.unload();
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
            return workplace;
        }

        void frame(int count = 1)
        {
            for (int i = 0; i < count; i++)
            {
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
            for (const float part : { 0.5f, 0.4f, 0.03f, 0.05f, 0.08f, 0.11f, 0.95f })
            {
                for (float y = pWindow->Pos.y + 30.0f; y < pWindow->Pos.y + pWindow->Size.y; y += 6.0f)
                {
                    const ImVec2 place = { pWindow->Pos.x + pWindow->Size.x * part, y };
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

        // The middle of a row of the Hierarchy, counted from the first
        ImVec2 findRow(int row) const
        {
            const ImGuiWindow* pRows = nullptr;
            for (const ImGuiWindow* pEach : ImGui::GetCurrentContext()->Windows)
            {
                pRows = std::string(pEach->Name).find("Hierarchy/##rows") != std::string::npos ? pEach : pRows;
            }
            REQUIRE(pRows != nullptr);
            const float height = ImGui::GetFrameHeight();
            return { pRows->Pos.x + 110.0f, pRows->Pos.y + pRows->WindowPadding.y + height * ((float)row + 0.5f) };
        }

        Editor editor;
    };
}

TEST_CASE("one of an object's values is found by its address")
{
    World world;
    GameObject& lamp = world.add("Lamp");
    lamp.add<objects::Light>();
    lamp.add<objects::Light>().intensity = 7.0f;
    const auto read = [&lamp](const char* pText)
    {
        const core::Result<editor::Address> address = editor::readAddress(lamp, pText);
        const core::Result<editor::Place> place = address.isOk() ? editor::findPlace(lamp, address.getValue()) : core::Result<editor::Place>::failure(address.getError());
        return place.isOk() ? place.getValue().property.read().write(false) : "none";
    };
    CHECK(read("name") == "\"Lamp\"");
    CHECK(read("Light.intensity") == "1.0");
    CHECK(read("Light:2.intensity") == "7.0");
    CHECK(read("Light.on") == "true");
    CHECK(read("Light:3.intensity") == "none");
    CHECK(read("Shape.color") == "none");
    CHECK(read("Light.angle.x") == "none");
    CHECK(read("height") == "none");
    CHECK(editor::readAddress(lamp, "position.y").getValue().axis == 1);
    CHECK(editor::writeAddress({ "Light:2", "area", 0 }) == "Light:2.area.x");
    CHECK(editor::nameComponent(*lamp.getComponents()[1]) == "Light:2");
}

TEST_CASE("every change to a scene can be undone and done again")
{
    core::resetFailedAsserts();
    World world;
    Edits edits;
    edits.setWorld(&world);
    const objects::Id post = edits.add({ .name = "Post" })->getId();
    const objects::Id lamp = edits.add({ .name = "Lamp", .parent = post, .components = { "Light" }, .values = [] { Data values = Data::makeGroup(); values.set("kind", "spot"); return values; }() })->getId();
    const objects::Id road = edits.add({ .name = "Road" })->getId();
    CHECK(edits.find(lamp)->get<objects::Light>()->kind == objects::Light::Kind::SPOT);
    std::vector<std::string> states = { world.save().write() };
    const auto keep = [&states, &world](const Edits::Outcome& outcome)
    {
        CHECK(outcome.isOk());
        states.push_back(world.save().write());
    };
    keep(edits.set({ lamp }, "Light.intensity", Data(4.0)));
    keep(edits.set({ lamp, road, post }, "position.y", Data(2.0)));
    keep(edits.addComponent({ road, lamp }, "Shape"));
    keep(edits.shiftComponent(lamp, "Shape", -1));
    keep(edits.move({ road }, post, 0));
    keep(edits.copy({ post }));
    keep(edits.move({ lamp, road }, {}, 0));
    keep(edits.removeComponent({ lamp }, "Light"));
    keep(edits.remove({ post, lamp }));
    for (std::size_t i = states.size() - 1; i > 0; i--)
    {
        CHECK(world.save().write() == states[i]);
        CHECK_FALSE(edits.undo().empty());
    }
    for (const std::string& state : states)
    {
        CHECK(world.save().write() == state);
        (void)edits.redo();
    }
    CHECK(edits.redo().empty());
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("several objects moved among each other go back where they were")
{
    World world;
    Edits edits;
    edits.setWorld(&world);
    Edits::Ids ids;
    for (const char* pName : { "A", "B", "C", "D", "E" })
    {
        ids.push_back(edits.add({ .name = pName })->getId());
    }
    REQUIRE(edits.move({ ids[1], ids[3] }, {}, 0).isOk());
    CHECK(listNames(world) == "B D A C E");
    REQUIRE(edits.move({ ids[0], ids[1] }, {}, 4).isOk());
    CHECK(listNames(world) == "D C A B E");
    REQUIRE(edits.move({ ids[2], ids[4] }, ids[3]).isOk());
    CHECK(listNames(world) == "D D/C D/E A B");
    edits.undo();
    CHECK(listNames(world) == "D C A B E");
    edits.undo();
    CHECK(listNames(world) == "B D A C E");
    edits.undo();
    CHECK(listNames(world) == "A B C D E");
    edits.redo();
    CHECK(listNames(world) == "B D A C E");
    CHECK_FALSE(edits.move({ ids[0] }, ids[0]).isOk());
    CHECK(listNames(world) == "B D A C E");
}

TEST_CASE("dragging a value is one change, and a wrong one changes nothing")
{
    World world;
    Edits edits;
    edits.setWorld(&world);
    const objects::Id one = edits.add({ .name = "One", .components = { "Light" } })->getId();
    const objects::Id two = edits.add({ .name = "Two" })->getId();
    edits.getHistory().setSaved();
    for (int i = 1; i <= 10; i++)
    {
        REQUIRE(edits.set({ one }, "Light.intensity", Data((double)i), true).isOk());
    }
    CHECK_FALSE(edits.getHistory().isSaved());
    edits.letGo();
    REQUIRE(edits.set({ one }, "Light.intensity", Data(20.0), true).isOk());
    edits.undo();
    CHECK(edits.find(one)->get<objects::Light>()->intensity == 10.0f);
    edits.undo();
    CHECK(edits.find(one)->get<objects::Light>()->intensity == 1.0f);
    CHECK(edits.getHistory().isSaved());

    CHECK_FALSE(edits.set({ one }, "Light.kind", Data("moon")).isOk());
    CHECK_FALSE(edits.set({ two }, "Light.intensity", Data(3.0)).isOk());
    CHECK_FALSE(edits.set({ one, two }, "position", Data("up")).isOk());
    CHECK_FALSE(edits.addComponent({ one }, "Nothing").isOk());
    CHECK(edits.getHistory().isSaved());
    CHECK(edits.set({ one, two }, "Light.intensity", Data(3.0)).isOk()); // The one that has it
    edits.undo();
    REQUIRE(edits.set({ two }, "name", Data("Three")).isOk());
    CHECK_FALSE(edits.getHistory().isSaved());
    edits.undo();
    CHECK(edits.getHistory().isSaved());
}

TEST_CASE("a scene is made, saved, opened again, and got back after a crash")
{
    const SceneCleaner cleaner;
    const std::string recovery = std::string(FOLDER) + "/unsaved";
    {
        editor::OpenScene scene(recovery);
        CHECK_FALSE(scene.make(editor::OpenScene::findPath("editor_test_yard")).isOk()); // There's no project
        CHECK(scene.getEdits().add({ .name = "Bench" }) == nullptr); // Nor anything to put it in
        scene.setProject(FOLDER, "test");
        REQUIRE(scene.make(editor::OpenScene::findPath("editor_test_yard")).isOk());
        CHECK_FALSE(scene.make(editor::OpenScene::findPath("editor_test_yard")).isOk()); // It's there already
        CHECK(scene.isSaved());
        CHECK(scene.getWorld().find("Camera") != nullptr);
        CHECK(editor::OpenScene::findScenes(FOLDER) == std::vector<std::string>{ "assets/editor_test_yard.scene" });
        scene.getEdits().add({ .name = "Bench" });
        CHECK_FALSE(scene.isSaved());
        scene.keepCopy();
        // A crash would leave the copy, which letting go of the scene doesn't
        std::filesystem::copy(recovery, std::string(FOLDER) + "/kept", std::filesystem::copy_options::recursive);
        scene.unload();
        CHECK_FALSE(std::filesystem::exists(recovery + "/test.json"));
    }
    std::filesystem::copy(std::string(FOLDER) + "/kept", recovery, std::filesystem::copy_options::recursive | std::filesystem::copy_options::overwrite_existing);
    editor::OpenScene scene(recovery);
    scene.setProject(FOLDER, "test");
    REQUIRE(scene.recover());
    CHECK(scene.getWorld().find("Bench") != nullptr);
    CHECK_FALSE(scene.isSaved());
    CHECK(scene.save().isOk());
    CHECK_FALSE(scene.recover());
    REQUIRE(scene.open("assets/editor_test_yard.scene").isOk());
    CHECK(scene.getWorld().find("Bench") != nullptr);
    CHECK_FALSE(scene.open("assets/nothing.scene").isOk());
    CHECK(scene.getWorld().find("Bench") != nullptr);
    scene.unload();
}

TEST_CASE("a scene can't be called something that leads elsewhere")
{
    CHECK(editor::OpenScene::findPath("yard") == "assets/yard.scene");
    CHECK(editor::OpenScene::findPath("assets/yard.scene") == "assets/yard.scene");
    CHECK(editor::OpenScene::findPath("levels/one") == "assets/levels/one.scene");
    CHECK(editor::OpenScene::findPath("../yard").empty());
    CHECK(editor::OpenScene::findPath("").empty());
    CHECK(editor::OpenScene::findPath("a:b").empty());
}

TEST_CASE("the game's code can be swapped under a scene without losing anything")
{
    const SceneCleaner cleaner;
    editor::OpenScene scene(std::string(FOLDER) + "/unsaved");
    scene.setProject(FOLDER, "test");
    REQUIRE(scene.make("assets/editor_test_yard.scene").isOk());
    GameObject* pLamp = scene.getEdits().add({ .name = "Lamp", .components = { "Light" } });
    const objects::Id lamp = pLamp->getId();
    const std::string before = scene.getWorld().save().write();
    scene.putAway();
    CHECK(scene.getWorld().getCount() == 0);
    scene.bringBack();
    CHECK(scene.getWorld().save().write() == before);
    CHECK(scene.getEdits().isChosen(lamp));
    CHECK_FALSE(scene.getEdits().undo().empty());
    CHECK(scene.getEdits().find(lamp) == nullptr);
    CHECK(scene.isSaved());
    scene.unload();
}

TEST_CASE("the Hierarchy and the Inspector change a scene with the mouse and keys")
{
    const SceneCleaner cleaner;
    core::resetFailedAsserts();
    {
        editor::EditorTester tester;
        editor::OpenScene& scene = tester.editor.getScene();
        Edits& edits = tester.editor.getEdits();
        REQUIRE(scene.make("assets/editor_test_yard.scene").isOk());
        World& world = scene.getWorld();
        REQUIRE(listNames(world) == "Camera Sun Sky Ground");
        tester.frame(6);

        tester.click(tester.findRow(1));
        REQUIRE(edits.getChosen().size() == 1);
        CHECK(edits.find(edits.getChosen()[0])->getName() == "Sun");
        ImGui::GetIO().AddKeyEvent(ImGuiMod_Ctrl, true);
        tester.click(tester.findRow(3));
        ImGui::GetIO().AddKeyEvent(ImGuiMod_Ctrl, false);
        tester.frame();
        CHECK(edits.getChosen().size() == 2);
        ImGui::GetIO().AddKeyEvent(ImGuiMod_Shift, true);
        tester.click(tester.findRow(0));
        ImGui::GetIO().AddKeyEvent(ImGuiMod_Shift, false);
        tester.frame();
        CHECK(edits.getChosen().size() == 4);

        // Onto another goes inside it, and near its edge goes beside it
        const float height = ImGui::GetFrameHeight();
        tester.click(tester.findRow(0));
        tester.drag(tester.findRow(0), tester.findRow(3));
        CHECK(listNames(world) == "Sun Sky Ground Ground/Camera");
        tester.key(ImGuiKey_Z, ImGuiMod_Ctrl);
        CHECK(listNames(world) == "Camera Sun Sky Ground");
        const ImVec2 row = tester.findRow(1);
        tester.drag(tester.findRow(3), { row.x, row.y - height * 0.4f });
        CHECK(listNames(world) == "Camera Ground Sun Sky");
        tester.key(ImGuiKey_Z, ImGuiMod_Ctrl);
        tester.key(ImGuiKey_Y, ImGuiMod_Ctrl);
        CHECK(listNames(world) == "Camera Ground Sun Sky");

        tester.click(tester.findRow(2));
        tester.key(ImGuiKey_F2);
        tester.key(ImGuiKey_A, ImGuiMod_Ctrl);
        tester.type("Evening sun");
        tester.key(ImGuiKey_Enter);
        CHECK(world.find("Evening sun") != nullptr);
        tester.key(ImGuiKey_D, ImGuiMod_Ctrl);
        CHECK(listNames(world) == "Camera Ground Evening sun Evening sun Sky");
        tester.key(ImGuiKey_Delete);
        CHECK(listNames(world) == "Camera Ground Evening sun Sky");
        CHECK_FALSE(scene.isSaved());
        tester.key(ImGuiKey_S, ImGuiMod_Ctrl);
        CHECK(scene.isSaved());
    }
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("the Inspector changes values, and adds and takes away components")
{
    const SceneCleaner cleaner;
    core::resetFailedAsserts();
    {
        editor::EditorTester tester;
        editor::OpenScene& scene = tester.editor.getScene();
        Edits& edits = tester.editor.getEdits();
        REQUIRE(scene.make("assets/editor_test_yard.scene").isOk());
        GameObject& ground = *scene.getWorld().find("Ground");
        const std::string id = objects::writeId(ground.getId());
        const std::string shape = objects::writeId(ground.get<objects::Shape>()->getId());
        edits.choose({ ground.getId() });
        tester.frame(6);

        const ImVec2 roughness = tester.find("Inspector", { id, shape, "roughness", "##value" });
        tester.drag(roughness, { roughness.x + 90.0f, roughness.y });
        const float rougher = ground.get<objects::Shape>()->roughness;
        CHECK(rougher != 0.6f);
        CHECK(edits.undo() == "Set Shape.roughness of Ground"); // All of the drag at once
        CHECK(ground.get<objects::Shape>()->roughness == 0.6f);
        CHECK(edits.getHistory().isSaved());
        edits.redo();
        CHECK(ground.get<objects::Shape>()->roughness == rougher);

        tester.click(tester.find("Inspector", { id, shape, "castsShadow", "##value" }));
        CHECK_FALSE(ground.get<objects::Shape>()->castsShadow);
        tester.click(tester.find("Inspector", { id, shape, "##on" }));
        CHECK_FALSE(ground.get<objects::Shape>()->isOn());

        tester.click(tester.find("Inspector", { id, "name", "##value" }));
        tester.key(ImGuiKey_A, ImGuiMod_Ctrl);
        tester.type("Lawn");
        CHECK(ground.getName() == "Ground"); // Not until it's done
        tester.key(ImGuiKey_Enter);
        CHECK(ground.getName() == "Lawn");

        tester.click(tester.find("Inspector", { id, "Add Component" }));
        tester.frame(3);
        tester.type("bod");
        tester.key(ImGuiKey_Enter);
        CHECK(ground.find("Body") != nullptr);
        tester.key(ImGuiKey_Z, ImGuiMod_Ctrl);
        CHECK(ground.find("Body") == nullptr);
    }
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("the editor asks before changes to a scene are lost")
{
    const SceneCleaner cleaner;
    editor::EditorTester tester;
    editor::OpenScene& scene = tester.editor.getScene();
    REQUIRE(scene.make("assets/editor_test_yard.scene").isOk());
    scene.getEdits().add({ .name = "Bench" });
    tester.frame(3);
    Data given = Data::makeGroup();
    given.set("name", "nowhere");
    tester.editor.use("scene open", given);
    tester.frame(3);
    CHECK(scene.getWorld().find("Bench") != nullptr);
    CHECK(ImGui::IsPopupOpen("Unsaved changes", ImGuiPopupFlags_AnyPopupId | ImGuiPopupFlags_AnyPopupLevel));
    tester.key(ImGuiKey_Escape);
    CHECK_FALSE(ImGui::IsPopupOpen("Unsaved changes", ImGuiPopupFlags_AnyPopupId | ImGuiPopupFlags_AnyPopupLevel));
    CHECK_FALSE(scene.isSaved());
    CHECK(scene.getWorld().find("Bench") != nullptr);
}
