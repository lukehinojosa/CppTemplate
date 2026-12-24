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
#include <editor/Handles.h>
#include <editor/OpenScene.h>
#include <editor/SceneCamera.h>
#include <editor/SceneSight.h>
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
                if (isSceneMoving)
                {
                    editor.find("Scene")->onUpdate(1.0f / 60.0f);
                }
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
        Data ask(const std::string& name, const std::vector<std::pair<std::string, Data>>& values = {})
        {
            Data given = Data::makeGroup();
            for (const std::pair<std::string, Data>& value : values)
            {
                given.set(value.first, value.second);
            }
            const Command* pCommand = editor.getCommands().find(name);
            REQUIRE(pCommand != nullptr);
            const core::Result<Data> told = pCommand->run(given);
            INFO(told.getError());
            REQUIRE(told.isOk());
            return told.getValue();
        }

        // How the camera in the Scene window stands, by the command that tells
        engine::Camera3D getCamera()
        {
            const Data told = ask("view get");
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
        bool isSceneMoving = false; // Once a test has to do with it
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

namespace
{
    constexpr engine::Rectangle PICTURE = { 100.0f, 50.0f, 800.0f, 600.0f };

    engine::Camera3D makeCamera(engine::Vector3 from, engine::Vector3 at, bool isFlat)
    {
        return { .position = from, .target = at, .up = { 0.0f, 1.0f, 0.0f }, .fovy = isFlat ? 10.0f : 60.0f, .projection = isFlat ? engine::Projection::ORTHOGRAPHIC : engine::Projection::PERSPECTIVE };
    }

    // How far a ray passes from a place
    float findMiss(const engine::Ray& ray, engine::Vector3 place)
    {
        const engine::Vector3 away = place - ray.origin;
        return length(away - ray.direction * dot(away, ray.direction));
    }

    [[nodiscard]] bool isNear(engine::Vector3 a, engine::Vector3 b, float most = 0.01f)
    {
        return distance(a, b) < most;
    }
}

TEST_CASE("places in the world and spots in the Scene window's picture lead to each other")
{
    core::resetFailedAsserts();
    for (const bool isFlat : { false, true })
    {
        for (const engine::Vector3 from : { engine::Vector3{ 4.0f, 3.0f, 6.0f }, engine::Vector3{ -5.0f, -2.0f, 1.0f }, engine::Vector3{ 0.0f, 1.0f, -9.0f } })
        {
            const editor::SceneSight sight(makeCamera(from, { 0.0f, 0.5f, 0.0f }, isFlat), PICTURE);
            const std::optional<engine::Vector2> middle = sight.find({ 0.0f, 0.5f, 0.0f });
            REQUIRE(middle.has_value());
            CHECK(middle->x == doctest::Approx(500.0f));
            CHECK(middle->y == doctest::Approx(350.0f));
            for (const engine::Vector3 place : { engine::Vector3{ 1.0f, 0.0f, 0.5f }, engine::Vector3{ -1.0f, 2.0f, -0.7f } })
            {
                const std::optional<engine::Vector2> spot = sight.find(place);
                REQUIRE(spot.has_value());
                CHECK(findMiss(sight.makeRay(*spot), place) < 0.002f);
                // One unit of the picture is as far as it says
                const std::optional<engine::Vector2> beside = sight.find(place + sight.getRight() * (sight.findUnit(place) * 20.0f));
                REQUIRE(beside.has_value());
                CHECK(distance(*spot, *beside) == doctest::Approx(20.0f).epsilon(0.01));
            }
            // What's behind the eye is only seen by a flat view
            CHECK(sight.find(from - sight.getForward()).has_value() == isFlat);
        }
    }
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("the Scene window's camera looks, goes around, slides, flies and glides")
{
    core::resetFailedAsserts();
    editor::SceneCamera camera;
    camera.place({ 0.0f, 2.0f, 10.0f }, { 0.0f, 2.0f, 0.0f });
    CHECK(isNear(camera.getForward(), { 0.0f, 0.0f, -1.0f }));

    camera.look(90.0f, 0.0f);
    CHECK(isNear(camera.getPosition(), { 0.0f, 2.0f, 10.0f }));
    CHECK(isNear(camera.getForward(), { 1.0f, 0.0f, 0.0f }));
    camera.look(-90.0f, 0.0f);
    camera.orbit(90.0f, 0.0f);
    CHECK(isNear(camera.getSpot(), { 0.0f, 2.0f, 0.0f }));
    CHECK(isNear(camera.getPosition(), { -10.0f, 2.0f, 0.0f }));
    camera.orbit(0.0f, -500.0f); // No further than straight down
    CHECK(isNear(camera.getForward(), { 0.0f, -1.0f, 0.0f }));
    CHECK(length(camera.get().up) == doctest::Approx(1.0f));

    // What was under the mouse goes with it
    camera.place({ 3.0f, 4.0f, 5.0f }, { 0.0f, 0.0f, 0.0f });
    camera.slide({ 40.0f, -25.0f }, PICTURE.height);
    const std::optional<engine::Vector2> spot = editor::SceneSight(camera.get(), PICTURE).find({});
    REQUIRE(spot.has_value());
    CHECK(spot->x == doctest::Approx(540.0f).epsilon(0.001));
    CHECK(spot->y == doctest::Approx(325.0f).epsilon(0.001));

    // It gets up to speed and stops by itself
    camera.place({ 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, -1.0f });
    camera.setSpeed(5.0f);
    for (int i = 0; i < 60; i++)
    {
        camera.fly({ 0.0f, 0.0f, 1.0f }, false);
        CHECK(camera.update(1.0f / 60.0f));
    }
    CHECK(camera.getPosition().z < -4.0f);
    CHECK(camera.getPosition().z > -5.0f);
    int frames = 0;
    while (camera.update(1.0f / 60.0f) && frames < 100) // Bounded: by the count
    {
        frames++;
    }
    CHECK(frames < 60);

    // Going from one side to another takes the short way, and ends exactly there
    camera.place({ 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, -10.0f });
    camera.look(170.0f, 0.0f);
    camera.face({ -170.0f, 0.0f });
    (void)camera.update(0.14f);
    CHECK(std::abs(camera.getFacing().turn) > 169.0f);
    (void)camera.update(1.0f);
    CHECK(camera.getFacing().turn == doctest::Approx(-170.0f));
    camera.frame({ 5.0f, 1.0f, 2.0f }, 2.0f);
    (void)camera.update(1.0f);
    CHECK(isNear(camera.getSpot(), { 5.0f, 1.0f, 2.0f }));
    const editor::SceneSight sight(camera.get(), PICTURE);
    const std::optional<engine::Vector2> top = sight.find(engine::Vector3{ 5.0f, 1.0f, 2.0f } + sight.getUp() * 2.0f);
    REQUIRE(top.has_value());
    CHECK(top->y > PICTURE.y);
    CHECK(top->y < PICTURE.y + 120.0f);

    camera.setFlat(true);
    editor::SceneCamera other;
    other.load(camera.save());
    CHECK(isNear(other.getPosition(), camera.getPosition()));
    CHECK(other.isFlat());
    other.load(Data()); // As it is at first
    CHECK_FALSE(other.isFlat());
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("handles follow the mouse along what's held, from every side")
{
    using editor::Handles;
    core::resetFailedAsserts();
    const editor::Snap loose;
    editor::Snap steps;
    steps.isOn = true;
    const Handles::Place place = { .middle = { 1.0f, 0.5f, -2.0f }, .turn = engine::fromAxisAngle({ 0.0f, 1.0f, 0.0f }, 0.4f) };
    for (const bool isFlat : { false, true })
    {
        for (const engine::Vector3 from : { engine::Vector3{ 6.0f, 4.0f, 5.0f }, engine::Vector3{ -4.0f, 3.0f, -8.0f }, engine::Vector3{ 5.0f, -3.0f, -5.0f } })
        {
            const editor::SceneSight sight(makeCamera(from, place.middle, isFlat), PICTURE);
            Handles handles;
            handles.put(editor::Tool::MOVE, place, sight);
            for (int axis = 0; axis < 3; axis++)
            {
                const engine::Vector3 way = handles.getAxis(axis);
                const std::optional<engine::Vector2> tip = sight.find(place.middle + way * (handles.getSize() * 0.8f));
                const std::optional<engine::Vector2> on = sight.find(place.middle + way * (handles.getSize() * 0.8f + 1.3f));
                REQUIRE((tip.has_value() && on.has_value()));
                REQUIRE((int)handles.find(*tip, sight) == (int)Handles::Grip::X + axis);
                handles.grab((Handles::Grip)((int)Handles::Grip::X + axis), *tip, sight);
                CHECK(isNear(handles.drag(*on, sight, loose).moved, way * 1.3f, 0.02f));
                CHECK(isNear(handles.drag(*on, sight, steps).moved, way * 1.5f, 0.02f));
                CHECK(isNear(handles.drag(*tip, sight, loose).moved, {}, 0.02f));
                handles.letGo();
            }
            // The one in the middle goes across the picture, and stays under the mouse
            const std::optional<engine::Vector2> middle = sight.find(place.middle);
            REQUIRE(middle.has_value());
            CHECK(handles.find(*middle, sight) == Handles::Grip::ALL);
            handles.grab(Handles::Grip::ALL, *middle, sight);
            const engine::Vector2 aside = *middle + engine::Vector2{ 70.0f, -40.0f };
            const std::optional<engine::Vector2> now = sight.find(place.middle + handles.drag(aside, sight, loose).moved);
            REQUIRE(now.has_value());
            CHECK(distance(*now, aside) < 0.5f);
            handles.letGo();

            handles.put(editor::Tool::SCALE, place, sight);
            const std::optional<engine::Vector2> end = sight.find(place.middle + handles.getAxis(1) * handles.getSize());
            const std::optional<engine::Vector2> further = sight.find(place.middle + handles.getAxis(1) * (handles.getSize() * 2.0f));
            REQUIRE((end.has_value() && further.has_value()));
            REQUIRE(handles.find(*end, sight) == Handles::Grip::Y);
            handles.grab(Handles::Grip::Y, *end, sight);
            CHECK(isNear(handles.drag(*further, sight, loose).scaled, { 1.0f, 2.0f, 1.0f }, 0.02f));
            handles.letGo();
            CHECK(handles.find({ PICTURE.x + 5.0f, PICTURE.y + 5.0f }, sight) == Handles::Grip::NONE);
        }
    }
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("a ring turns by as much as the mouse goes around, in steps when that's on")
{
    using editor::Handles;
    core::resetFailedAsserts();
    editor::Snap snap;
    // From above, where the ring around y is a circle
    engine::Camera3D camera = makeCamera({ 0.0f, 10.0f, 0.0f }, {}, false);
    camera.up = { 0.0f, 0.0f, -1.0f };
    const editor::SceneSight sight(camera, PICTURE);
    Handles handles;
    handles.put(editor::Tool::TURN, {}, sight);
    const auto findAround = [&sight, &handles](float degrees)
    {
        const engine::Quaternion turn = engine::fromAxisAngle({ 0.0f, 1.0f, 0.0f }, engine::toRadians(degrees));
        return sight.find(rotate(engine::Vector3{ handles.getSize(), 0.0f, 0.0f }, turn)).value_or(engine::Vector2{});
    };
    REQUIRE(handles.find(findAround(20.0f), sight) == Handles::Grip::Y);
    handles.grab(Handles::Grip::Y, findAround(20.0f), sight);
    float angle = 0.0f;
    for (int degrees = 20; degrees <= 430; degrees += 10) // More than once around
    {
        angle = handles.drag(findAround((float)degrees), sight, snap).angle;
    }
    CHECK(angle == doctest::Approx(410.0f).epsilon(0.01));
    snap.isOn = true;
    CHECK(handles.drag(findAround(433.0f), sight, snap).angle == doctest::Approx(420.0f));
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("a ray meets the objects in its way, the nearest first")
{
    core::resetFailedAsserts();
    World world;
    Edits edits;
    edits.setWorld(&world);
    const auto add = [&edits](const char* pName, const char* pForm, engine::Vector3 position)
    {
        Data values = Data::makeGroup();
        values.set("form", pForm);
        GameObject* pObject = edits.add({ .name = pName, .components = { "Shape" }, .values = values });
        REQUIRE(pObject != nullptr);
        pObject->setPosition(position);
        return pObject;
    };
    (void)add("Far", "box", { 0.0f, 0.0f, -6.0f });
    GameObject* pBall = add("Ball", "ball", {});
    pBall->setAngles({ 0.0f, 0.0f, 45.0f });
    GameObject* pTall = add("Tall", "box", { 0.0f, 0.0f, 4.0f });
    pTall->setScale({ 1.0f, 6.0f, 0.5f });
    (void)edits.add({ .name = "Nothing to see" });

    const auto list = [&world](engine::Vector3 from, engine::Vector3 way)
    {
        std::string names;
        for (const World::Met& met : world.castRay({ from, way }))
        {
            names += (names.empty() ? "" : " ") + met.pObject->getName();
        }
        return names;
    };
    CHECK(list({ 0.0f, 0.0f, 10.0f }, { 0.0f, 0.0f, -1.0f }) == "Tall Ball Far");
    CHECK(list({ 0.0f, 0.0f, -10.0f }, { 0.0f, 0.0f, 1.0f }) == "Far Ball Tall");
    CHECK(list({ 0.0f, 2.5f, 10.0f }, { 0.0f, 0.0f, -1.0f }) == "Tall");
    CHECK(list({ 0.45f, 0.45f, 10.0f }, { 0.0f, 0.0f, -1.0f }) == "Tall Far"); // Past the ball, through the corner of its box
    CHECK(list({ 0.0f, 0.0f, 10.0f }, { 0.0f, 0.0f, 1.0f }).empty());
    pTall->setActive(false);
    CHECK(list({ 0.0f, 0.0f, 10.0f }, { 0.0f, 0.0f, -1.0f }) == "Ball Far");
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("objects dragged with the mouse are put back by one undo")
{
    core::resetFailedAsserts();
    World world;
    Edits edits;
    edits.setWorld(&world);
    GameObject* pParent = edits.add({ .name = "Parent" });
    pParent->setPosition({ 1.0f, 2.0f, 3.0f });
    pParent->setAngles({ 0.0f, 90.0f, 0.0f });
    const objects::Id child = edits.add({ .name = "Child", .parent = pParent->getId() })->getId();
    const std::string before = world.save().write();
    for (int i = 1; i <= 5; i++)
    {
        const Edits::Placing placing = { .id = child, .position = engine::Vector3{ (float)i, 0.0f, 0.0f }, .scale = engine::Vector3{ 2.0f, 1.0f, 1.0f } };
        REQUIRE(edits.place({ placing }, "Move", true).isOk());
    }
    edits.letGo();
    CHECK(isNear(edits.find(child)->getWorldPosition(), { 5.0f, 0.0f, 0.0f }));
    CHECK(isNear(edits.find(child)->getScale(), { 2.0f, 1.0f, 1.0f }));
    CHECK_FALSE(edits.undo().empty());
    CHECK(world.save().write() == before);
    CHECK_FALSE(edits.redo().empty());
    CHECK(isNear(edits.find(child)->getWorldPosition(), { 5.0f, 0.0f, 0.0f }));

    // Something new stands on the ground it's given
    const GameObject* pBox = edits.add({ .name = "Box", .components = { "Shape" }, .ground = engine::Vector3{ 3.0f, 1.0f, 2.0f } });
    REQUIRE(pBox != nullptr);
    CHECK(isNear(pBox->getWorldPosition(), { 3.0f, 1.5f, 2.0f }));
    CHECK_FALSE(edits.place({ { .id = objects::Id{} } }, "Move").isOk());
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("the Scene window chooses and drags things with the mouse")
{
    const SceneCleaner cleaner;
    core::resetFailedAsserts();
    {
        editor::EditorTester tester;
        Edits& edits = tester.editor.getEdits();
        REQUIRE(tester.editor.getScene().make("assets/editor_test_yard.scene").isOk());
        const auto addBox = [&edits](const char* pName, float x)
        {
            GameObject* pObject = edits.add({ .name = pName, .components = { "Shape" } });
            pObject->setPosition({ x, 0.5f, 0.0f });
            return pObject->getId();
        };
        const objects::Id left = addBox("Left", -2.0f);
        const objects::Id right = addBox("Right", 2.0f);
        tester.frame(6);
        (void)tester.ask("view look", { { "from", "0,3,9" }, { "at", "0,0.5,0" } });
        (void)tester.ask("tool move");
        (void)tester.ask("view signs", { { "on", false } });

        tester.click(tester.findSpot({ -2.0f, 0.5f, 0.0f }));
        CHECK(edits.getChosen() == Edits::Ids{ left });
        ImGui::GetIO().AddKeyEvent(ImGuiMod_Ctrl, true);
        tester.click(tester.findSpot({ 2.0f, 0.5f, 0.0f }));
        ImGui::GetIO().AddKeyEvent(ImGuiMod_Ctrl, false);
        tester.frame();
        CHECK(edits.getChosen() == Edits::Ids{ left, right });

        // Clicking again goes to what's behind, and past everything chooses nothing
        tester.click(tester.findSpot({ -2.0f, 0.5f, 0.5f }));
        CHECK(edits.getChosen() == Edits::Ids{ left });
        tester.click(tester.findSpot({ -2.0f, 0.5f, 0.5f }));
        REQUIRE(edits.getChosen().size() == 1);
        CHECK(edits.find(edits.getChosen()[0])->getName() == "Ground");
        const engine::Rectangle picture = tester.findPicture();
        tester.click({ picture.x + 20.0f, picture.y + 6.0f });
        CHECK(edits.getChosen().empty());

        // A box around both of them, which the ground surrounds
        tester.drag(tester.findSpot({ -3.2f, 2.0f, 0.0f }), tester.findSpot({ 3.2f, -0.2f, 0.5f }));
        CHECK(edits.getChosen().size() == 2);

        // The arrow along x of the last of them moves both
        const editor::SceneSight sight(tester.getCamera(), picture);
        const float reach = sight.findUnit({ 2.0f, 0.5f, 0.0f }) * editor::Handles::LENGTH * 0.7f;
        const engine::Vector3 last = edits.find(edits.getChosen().back())->getWorldPosition();
        const std::string before = tester.editor.getScene().getWorld().save().write();
        const ImVec2 from = tester.findSpot(last + engine::Vector3{ reach, 0.0f, 0.0f });
        const ImVec2 to = tester.findSpot(last + engine::Vector3{ reach + 1.0f, 0.0f, 0.0f });
        tester.drag(from, to);
        CHECK(isNear(edits.find(left)->getWorldPosition(), { -1.0f, 0.5f, 0.0f }, 0.03f));
        CHECK(isNear(edits.find(right)->getWorldPosition(), { 3.0f, 0.5f, 0.0f }, 0.03f));
        tester.key(ImGuiKey_Z, ImGuiMod_Ctrl);
        CHECK(tester.editor.getScene().getWorld().save().write() == before);

        // Escape in the middle of it puts them back
        tester.moveMouse(from);
        tester.press(true);
        tester.moveMouse({ from.x + 30.0f, from.y });
        tester.moveMouse({ from.x + 60.0f, from.y });
        CHECK_FALSE(tester.editor.getScene().getWorld().save().write() == before);
        tester.key(ImGuiKey_Escape);
        CHECK(tester.editor.getScene().getWorld().save().write() == before);
        tester.press(false);
        CHECK(edits.getChosen().size() == 2);
    }
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("the Scene window's camera moves with the mouse, the keys and commands")
{
    const SceneCleaner cleaner;
    core::resetFailedAsserts();
    {
        editor::EditorTester tester;
        Edits& edits = tester.editor.getEdits();
        REQUIRE(tester.editor.getScene().make("assets/editor_test_yard.scene").isOk());
        const objects::Id box = edits.add({ .name = "Box", .components = { "Shape" }, .ground = engine::Vector3{ 4.0f, 0.0f, -3.0f } })->getId();
        tester.frame(6);
        const ImVec2 middle = tester.findSpot(tester.getCamera().target);

        tester.key(ImGuiKey_F);
        tester.frame(40);
        CHECK(isNear(tester.getCamera().target, edits.find(box)->getWorldPosition()));
        CHECK(tester.ask("view get").get("tool").getText() == "move");
        tester.key(ImGuiKey_E);
        CHECK(tester.ask("view get").get("tool").getText() == "turn");

        // Flying uses those keys instead
        const engine::Vector3 start = tester.getCamera().position;
        tester.moveMouse(middle);
        tester.press(true, 1);
        ImGui::GetIO().AddKeyEvent(ImGuiKey_W, true);
        tester.frame(30);
        ImGui::GetIO().AddKeyEvent(ImGuiKey_W, false);
        tester.moveMouse({ middle.x + 50.0f, middle.y });
        tester.press(false, 1);
        tester.frame(30);
        const engine::Camera3D flown = tester.getCamera();
        CHECK(distance(flown.position, start) > 1.0f);
        CHECK(tester.ask("view get").get("tool").getText() == "turn");

        // The wheel goes nearer, and the middle button slides
        const float away = distance(flown.position, flown.target);
        tester.moveMouse(middle);
        ImGui::GetIO().AddMouseWheelEvent(0.0f, 2.0f);
        tester.frame(60);
        const engine::Camera3D nearer = tester.getCamera();
        CHECK(distance(nearer.position, nearer.target) < away * 0.8f);
        tester.press(true, 2);
        tester.moveMouse({ middle.x + 40.0f, middle.y });
        tester.press(false, 2);
        CHECK(distance(nearer.target, tester.getCamera().target) > 0.01f);

        (void)tester.ask("view top");
        tester.frame(40);
        CHECK(tester.getCamera().position.y > tester.getCamera().target.y + 0.2f);
        (void)tester.ask("tool snap", { { "turn", 30.0 }, { "on", true } });
        CHECK(tester.ask("view get").get("snap").getFlag());
        const Data told = tester.ask("view look", { { "from", "0,2,8" }, { "at", "Box" } });
        engine::Vector3 at{};
        objects::readValue(told.get("at"), at);
        CHECK(isNear(at, edits.find(box)->getWorldPosition()));
        Data wrong = Data::makeGroup();
        wrong.set("from", "here");
        CHECK_FALSE(tester.editor.getCommands().find("view look")->run(wrong).isOk());
    }
    CHECK(core::getNumFailedAsserts() == 0);
}
