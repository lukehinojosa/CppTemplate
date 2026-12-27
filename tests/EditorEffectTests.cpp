#include "EditorTester.h"

#include <doctest/doctest.h>

#include <algorithm>
#include <filesystem>
#include <string>
#include <vector>

#include <core/Assert.h>
#include <editor/EffectFiles.h>
#include <engine/EffectDesign.h>
#include <engine/Storage.h>
#include <objects/Effect.h>

#include "../libs/editor/src/EffectWindow.h"
#include "../libs/editor/src/SceneEffects.h"
#include "../libs/editor/src/StarterEffects.h"

using core::Data;
using editor::EditorTester;
using editor::EffectDraft;
using editor::EffectFiles;
using editor::EffectReach;
using engine::EffectDesign;

namespace editor
{
    // The Effect Editor, with a mouse that finds what's in the parts of its window
    struct EffectTester
    {
        explicit EffectTester(EditorTester& owner) : tester(owner), window(static_cast<EffectWindow&>(*owner.editor.find(EffectWindow::TITLE))) {}

        EffectFiles::Open& getOpen()
        {
            EffectFiles::Open* pOpen = tester.editor.getEffects().getShown();
            REQUIRE(pOpen != nullptr);
            return *pOpen;
        }
        const engine::ParticleSettings& getLayer()
        {
            const EffectDraft& draft = getOpen().draft;
            REQUIRE(draft.getChosen() >= 0);
            return draft.getDesign().layers[(std::size_t)draft.getChosen()];
        }

        static const ImGuiWindow& findPart(const std::string& part)
        {
            const ImGuiWindow* pFound = nullptr;
            for (const ImGuiWindow* pEach : ImGui::GetCurrentContext()->Windows)
            {
                const std::string name = pEach->Name;
                pFound = pEach->WasActive && name.starts_with("Effect Editor/") && name.find("/" + part + "_") != std::string::npos ? pEach : pFound;
            }
            INFO(part);
            REQUIRE(pFound != nullptr);
            return *pFound;
        }

        // The middle of something in a part of the window. The first of what it's in can be a number.
        ImRect find(const std::string& part, const std::vector<std::string>& names, int number = -10)
        {
            constexpr int STEP = 5;
            const ImGuiWindow& in = findPart(part);
            ImGuiID id = in.ID;
            id = number != -10 ? ImHashData(&number, sizeof(number), id) : id;
            for (const std::string& name : names)
            {
                id = ImHashStr(name.c_str(), 0, id);
            }
            ImRect found = { 1e9f, 1e9f, -1e9f, -1e9f };
            const ImRect room = in.InnerRect;
            for (int down = 2; down < (int)room.GetHeight() && found.Min.y > 1e8f; down += STEP)
            {
                for (int across = 2; across < (int)room.GetWidth(); across += STEP * 2)
                {
                    const float x = room.Min.x + (float)across;
                    const float y = room.Min.y + (float)down;
                    tester.moveMouse({ x, y });
                    ImGui::GetCurrentContext()->HoveredId == id ? found.Add(ImVec2{ x, y + (float)STEP }) : void();
                }
            }
            INFO(part << " " << names.back());
            REQUIRE(found.Min.x < 1e8f);
            return found;
        }

        EditorTester& tester;
        EffectWindow& window;
    };
}

using editor::EffectTester;

namespace
{
    constexpr const char* FIRE = "assets/editor_tests/Fire.effect";

    struct EffectCleaner
    {
        EffectCleaner() { clean(); }
        ~EffectCleaner() { clean(); }
        EffectCleaner(const EffectCleaner&) = delete;
        EffectCleaner& operator=(const EffectCleaner&) = delete;
        static void clean()
        {
            std::error_code error;
            for (const char* pName : { "effects/Dragon Fire.effect", "effects/Glint.effect", "prefabs/Lamp.prefab" })
            {
                std::filesystem::remove(std::string("assets/") + pName, error);
            }
            std::filesystem::remove("assets/effects", error); // Only when there's nothing in them
            std::filesystem::remove("assets/prefabs", error);
        }
        SceneCleaner scenes{};
    };

    std::string findFile(const std::string& path)
    {
        return std::string(FOLDER) + "/" + path;
    }

    EffectDesign readFile(const std::string& path)
    {
        const core::Result<EffectDesign> read = EffectDesign::load(findFile(path));
        INFO(read.getError());
        REQUIRE(read.isOk());
        return read.getValue();
    }

    void makeFire(EditorTester& tester, const char* pFrom = "campfire")
    {
        tester.ask("effect new", { { "name", FIRE }, { "from", pFrom } });
        tester.frame(6);
    }

    // As once a frame, until what was started is done
    void settle(EditorTester& tester)
    {
        for (int i = 0; i < 2000 && (i < 10 || tester.isBusy()); i++)
        {
            tester.finish();
            tester.editor.getLibrary().update();
        }
        tester.editor.getLibrary().readAll();
        CHECK_FALSE(tester.isBusy());
    }

    [[nodiscard]] bool hasFailed(EditorTester& tester, const std::string& command, const std::vector<std::pair<std::string, Data>>& values, const std::string& about)
    {
        const core::Result<Data> told = tester.tryTo(command, values);
        INFO(told.getError());
        CHECK(told.getError().find(about) != std::string::npos);
        return !told.isOk();
    }

    ImVec2 findMiddle(const ImRect& place)
    {
        return place.GetCenter();
    }
}

TEST_CASE("every ready-made effect can be read, seen and saved")
{
    core::resetFailedAsserts();
    REQUIRE(editor::listStarterEffects().size() > 20);
    for (const editor::StarterEffect& starter : editor::listStarterEffects())
    {
        INFO(starter.name);
        const EffectDesign design = editor::readStarter(starter);
        REQUIRE(!design.layers.empty());
        CHECK(design.isForLasting() != starter.isOnce);
        CHECK(design.layers.size() <= engine::Effects::MOST_LAYERS);
        const EffectReach reach = editor::measureEffect(design, starter.isOnce);
        CHECK(reach.radius > 0.03f);
        CHECK(reach.radius < 20.0f);
        CHECK(EffectDesign::readFrom(design.write()).isOk());
        CHECK(editor::findStarterEffect(starter.pLabel) == &starter);
    }
    for (const editor::StarterLayer& layer : editor::listStarterLayers())
    {
        CHECK(editor::readStarter(layer).isShown);
    }
    CHECK(editor::measureEffect(editor::readStarter(*editor::findStarterEffect("rain")), false).isAround);
    CHECK(editor::measureEffect(editor::readStarter(*editor::findStarterEffect("candle")), false).isInAir);
    CHECK_FALSE(editor::measureEffect(editor::readStarter(*editor::findStarterEffect("campfire")), false).isInAir);
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("changes to an effect are undone one at a time, and a drag all at once")
{
    core::resetFailedAsserts();
    EffectDraft draft(editor::readStarter(*editor::findStarterEffect("campfire")));
    const std::size_t count = draft.getDesign().layers.size();
    const std::string whole = draft.getDesign().write().write();
    REQUIRE(draft.set(0, "life", 2.0).isOk());
    REQUIRE(draft.set(0, "rate", 10.0, 7).isOk());
    REQUIRE(draft.set(0, "rate", 20.0, 7).isOk());
    CHECK_FALSE(draft.isSaved());
    CHECK(draft.undo());
    CHECK(draft.getDesign().layers[0].life.high == doctest::Approx(2.0f));
    CHECK(draft.undo());
    CHECK(draft.isSaved());
    CHECK(draft.getDesign().write().write() == whole);
    CHECK_FALSE(draft.undo());
    CHECK(draft.redo());
    CHECK(draft.redo());
    CHECK(draft.getDesign().layers[0].rate == doctest::Approx(20.0f));
    CHECK_FALSE(draft.redo());

    REQUIRE(draft.copyLayer(0).isOk());
    CHECK(draft.getDesign().layers.size() == count + 1);
    CHECK(draft.getName(draft.getChosen()) != draft.getName(0));
    CHECK_FALSE(draft.set(0, "life", "long").isOk());
    CHECK_FALSE(draft.find("nobody").isOk());
    CHECK(draft.find("LIGHT").isOk());
    while (!draft.getDesign().layers.empty()) // Bounded: one is taken out each time
    {
        draft.removeLayer(0);
    }
    CHECK(draft.getChosen() == EffectDraft::LIGHT);
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("all of an effect is made larger, quicker, fuller and another colour together")
{
    const EffectDesign fire = editor::readStarter(*editor::findStarterEffect("campfire"));
    const EffectDesign large = EffectDraft::resize(fire, { .size = 2.0f });
    CHECK(large.layers[0].size.high == doctest::Approx(fire.layers[0].size.high * 2.0f));
    CHECK(editor::measureEffect(large, false).radius == doctest::Approx(editor::measureEffect(fire, false).radius * 2.0f).epsilon(0.15));
    const EffectDesign quick = EffectDraft::resize(fire, { .speed = 2.0f });
    CHECK(quick.layers[0].life.high == doctest::Approx(fire.layers[0].life.high * 0.5f));
    CHECK(EffectDraft::resize(fire, { .many = 3.0f }).layers[0].rate == doctest::Approx(fire.layers[0].rate * 3.0f));
    EffectDesign red;
    red.layers = { engine::ParticleSettings{ .colors = { { 0.0f, { 255, 0, 0, 255 } } } } };
    const engine::Color green = EffectDraft::resize(red, { .hue = 120.0f }).layers[0].colors[0].color;
    CHECK((int)green.g > 250);
    CHECK((int)green.r < 5);
}

TEST_CASE("an artist makes an effect with the mouse, for something in the Library, and saves it")
{
    core::resetFailedAsserts();
    const EffectCleaner cleaner;
    EditorTester tester;
    EffectTester effects(tester);
    const std::string lamp = tester.ask("thing new", { { "name", "Lamp" }, { "as", "environment" } }).getText();
    tester.ask("effect start", { { "name", "Dragon Fire" }, { "for", lamp } });
    tester.frame(4);
    effects.window.onUpdate(0.016f);
    tester.frame(4);
    tester.click(findMiddle(effects.find("##start", { "Torch" }, 1)));
    tester.frame(3);
    REQUIRE(ImGui::GetCurrentContext()->OpenPopupStack.Size == 1);
    tester.key(ImGuiKey_Enter);
    tester.frame(4);
    CHECK(effects.getOpen().path == "assets/effects/Dragon Fire.effect");
    settle(tester);
    CHECK(engine::readText(findFile(lamp)).find("Dragon Fire.effect") != std::string::npos);

    const std::size_t count = effects.getOpen().draft.getDesign().layers.size();
    tester.click(findMiddle(effects.find("##layers", { "+  Add..." })));
    tester.frame(2);
    tester.choose("Stars");
    CHECK(effects.getOpen().draft.getDesign().layers.size() == count + 1);
    CHECK(effects.getLayer().picture == "star");
    const int chosen = effects.getOpen().draft.getChosen();
    const ImVec2 row = findMiddle(effects.find("##layers", { "##layer" }, chosen));
    tester.click(row);
    tester.click(row);
    tester.frame(3);
    tester.type("Twinkle");
    tester.key(ImGuiKey_Enter);
    CHECK(effects.getLayer().name == "Twinkle");

    tester.key(ImGuiKey_S, ImGuiMod_Ctrl);
    tester.frame(2);
    CHECK(effects.getOpen().draft.isSaved());
    CHECK(readFile("assets/effects/Dragon Fire.effect").layers.size() == count + 1);
    tester.key(ImGuiKey_Delete);
    CHECK(effects.getOpen().draft.getDesign().layers.size() == count);
    tester.key(ImGuiKey_Z, ImGuiMod_Ctrl);
    CHECK(effects.getOpen().draft.isSaved());
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("colours, sizes and when a layer is there are changed by dragging")
{
    core::resetFailedAsserts();
    const EffectCleaner cleaner;
    EditorTester tester;
    EffectTester effects(tester);
    makeFire(tester, "level-up");
    REQUIRE(effects.getOpen().draft.choose(0));
    tester.frame(3);
    const std::size_t colors = effects.getLayer().colors.size();
    const std::size_t sizes = effects.getLayer().sizes.size();
    const ImRect strip = effects.find("##panel", { "##colors" }, 0);
    tester.click({ strip.Min.x + 60.0f, strip.Min.y + 3.0f });
    CHECK(effects.getLayer().colors.size() == colors + 1);
    const ImRect graph = effects.find("##panel", { "##sizes" }, 0);
    tester.click({ graph.Min.x + 75.0f, graph.Min.y + 12.0f });
    CHECK(effects.getLayer().sizes.size() == sizes + 1);
    tester.key(ImGuiKey_Z, ImGuiMod_Ctrl);
    tester.key(ImGuiKey_Z, ImGuiMod_Ctrl);
    CHECK(effects.getOpen().draft.isSaved());

    const float delay = effects.getLayer().delay;
    const ImVec2 bar = effects.find("##times", { "##bar" }, 0).Min;
    tester.drag({ bar.x + 4.0f, bar.y }, { bar.x + 64.0f, bar.y });
    CHECK(effects.getLayer().delay > delay);
    tester.key(ImGuiKey_Z, ImGuiMod_Ctrl); // The whole drag
    CHECK(effects.getLayer().delay == doctest::Approx(delay));

    const float size = effects.getLayer().size.high;
    const ImVec2 slider = findMiddle(effects.find("##layers", { "Size", "##value" }));
    tester.drag(slider, { slider.x + 20.0f, slider.y });
    CHECK(effects.getLayer().size.high > size);
    CHECK(effects.getOpen().draft.getUndoName() == "All of It");
    tester.key(ImGuiKey_Z, ImGuiMod_Ctrl);
    CHECK(effects.getOpen().draft.isSaved());
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("effects are made and changed with commands")
{
    core::resetFailedAsserts();
    const EffectCleaner cleaner;
    EditorTester tester;
    CHECK(hasFailed(tester, "effect new", { { "name", FIRE }, { "from", "nothing" } }, "ready-made"));
    makeFire(tester);
    CHECK(hasFailed(tester, "effect new", { { "name", FIRE } }, "already"));
    CHECK(tester.ask("effect starters").getCount() == editor::listStarterEffects().size());
    CHECK(tester.ask("effect values").get("layer").getCount() == engine::listParticleValues().size());
    const std::string first = tester.ask("effect show").get("layers").at(0).getText();
    tester.ask("effect set", { { "what", "life" }, { "value", "1 3" }, { "layer", first } });
    CHECK(tester.ask("effect show", { { "layer", "1" } }).get("life").at(1).getNumber() == doctest::Approx(3.0));
    tester.ask("effect set", { { "what", "strength" }, { "value", "9" }, { "layer", "light" } });
    tester.ask("effect add", { { "kind", "hearts" } });
    tester.ask("effect fill", { { "on", true } });
    tester.ask("effect save");
    const EffectDesign saved = readFile(FIRE);
    CHECK(saved.light.strength == doctest::Approx(9.0f));
    CHECK(saved.startsFull);
    CHECK(saved.layers.front().life.high == doctest::Approx(3.0f));
    tester.ask("effect remove");
    tester.ask("effect resize", { { "size", 2.0 } });
    tester.ask("effect undo");
    tester.ask("effect undo");
    CHECK(tester.ask("effect show").get("saved").getFlag());
    CHECK(hasFailed(tester, "effect set", { { "what", "wings" }, { "value", "2" } }, "wings"));
    CHECK(hasFailed(tester, "effect add", { { "kind", "frogs" } }, "one of"));
    CHECK(hasFailed(tester, "effect resize", { { "size", 0.0 } }, "more than 0"));
    CHECK(hasFailed(tester, "effect choose", { { "layer", "99" } }, "layer"));

    tester.ask("effect new", { { "name", "assets/editor_tests/Copy" }, { "from", FIRE } });
    CHECK(readFile("assets/editor_tests/Copy.effect").layers.size() == saved.layers.size());
    CHECK(tester.ask("effect list").getCount() == 2);
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("effects go along with their files, and unsaved ones are asked about")
{
    core::resetFailedAsserts();
    const EffectCleaner cleaner;
    EditorTester tester;
    EffectTester effects(tester);
    makeFire(tester);
    tester.ask("effect set", { { "what", "rate" }, { "value", "11" } });
    CHECK(hasFailed(tester, "asset delete", { { "path", FIRE } }, "aren't saved"));
    CHECK(hasFailed(tester, "effect close", {}, "saved"));
    const editor::Command* pQuit = tester.editor.getCommands().find("editor quit");
    REQUIRE(pQuit != nullptr);
    CHECK(tester.findLosses(*pQuit, Data::makeGroup()).find("Fire has") != std::string::npos);

    EffectDesign other = readFile(FIRE);
    other.layers.resize(1);
    REQUIRE(engine::writeText(findFile(FIRE), other.write().write()));
    tester.editor.getEffects().noteChanged({ FIRE });
    tester.frame(3);
    CHECK(effects.getOpen().isChangedElsewhere);
    CHECK(effects.getOpen().draft.getDesign().layers.size() > 1);
    CHECK(tester.editor.getEffects().takeOther(effects.getOpen()).isOk());
    CHECK(effects.getOpen().draft.getDesign().layers.size() == 1);

    const std::string moved = "assets/editor_tests/Blaze.effect";
    tester.ask("effect save", { { "all", true } });
    tester.ask("asset move", { { "path", FIRE }, { "to", moved } });
    CHECK(tester.editor.getEffects().find(moved) != nullptr);
    CHECK(tester.findLosses(*pQuit, Data::makeGroup()).empty());
    tester.ask("asset delete", { { "path", moved } });
    CHECK(tester.editor.getEffects().getAll().empty());
    tester.frame(3);
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("effects of what's chosen play in the Scene window, where and how large they are")
{
    core::resetFailedAsserts();
    const EffectCleaner cleaner;
    EditorTester tester;
    tester.ask("scene new", { { "name", "editor_test_yard" } });
    objects::World& world = tester.editor.getScene().getWorld();
    const editor::Edits& edits = tester.editor.getScene().getEdits();
    objects::GameObject& holder = world.add("Holder");
    objects::GameObject& fire = world.add("Fire", &holder);
    fire.setPosition({ 5.0f, 0.0f, 0.0f });
    fire.add<objects::Effect>().effect = "smoke";
    editor::SceneEffects effects;
    CHECK_FALSE(effects.update(world, edits, {}, 0.1f));
    for (int i = 0; i < 30; i++)
    {
        CHECK(effects.update(world, edits, { holder.getId() }, 1.0f / 30.0f));
    }
    REQUIRE(effects.get().countParticles() > 0);
    CHECK(engine::length(effects.get().getParticle(0) - engine::Vector3{ 5.0f, 0.0f, 0.0f }) < 3.0f);
    holder.setActive(false);
    for (int i = 0; i < 300; i++)
    {
        (void)effects.update(world, edits, { holder.getId() }, 1.0f / 30.0f);
    }
    CHECK(effects.get().countParticles() == 0);
    CHECK(core::getNumFailedAsserts() == 0);
}
