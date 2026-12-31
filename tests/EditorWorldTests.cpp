#include "EditorTester.h"

#include <doctest/doctest.h>

#include <cmath>
#include <string>
#include <vector>

#include <core/Assert.h>
#include <editor/WorldPainter.h>
#include <objects/Body.h>
#include <objects/Clouds.h>
#include <objects/Ground.h>
#include <objects/Path.h>
#include <objects/Plants.h>
#include <objects/Shape.h>
#include <objects/Walker.h>
#include <objects/Wind.h>

#include "../libs/editor/src/GroundBrushes.h"
#include "../libs/editor/src/WorldWindow.h"

using core::Data;
using editor::BlockPlan;
using editor::EditorTester;
using editor::GroundAct;
using editor::GroundBrush;
using editor::GroundStart;
using editor::GroundStroke;
using editor::WorldPainter;
using engine::GroundSurface;
using engine::PaintedGround;
using engine::Vector3;
using objects::Ground;
using objects::Plants;
using Page = editor::WorldPainter::Page;

namespace
{
    // A new level with ground in it, seen from a little above
    void begin(EditorTester& tester, const std::string& start = "flat")
    {
        tester.ask("scene new", { { "name", "assets/editor_tests/land.scene" } });
        tester.ask("ground new", { { "start", start }, { "size", 40.0 }, { "detail", 1.0 } });
        tester.ask("view look", { { "from", "0,14,16" }, { "at", "0,0,0" } });
        tester.frame(40);
    }

    Ground& getGround(EditorTester& tester)
    {
        Ground* pGround = WorldPainter::findGround(tester.editor.getEdits());
        REQUIRE(pGround != nullptr);
        return *pGround;
    }

    std::size_t count(EditorTester& tester, const std::string& name)
    {
        return tester.editor.getEdits().getWorld()->findAll(name).size();
    }
}

TEST_CASE("brushes fade out, and strokes add up to the same however they go")
{
    core::resetFailedAsserts();
    const GroundBrush brush = { { 0.0f, 0.0f }, 5.0f, 0.5f };
    CHECK(brush.getShare({ 0, 0 }) == doctest::Approx(1.0f));
    CHECK(brush.getShare({ 5, 0 }) == doctest::Approx(0.0f));
    CHECK(brush.getShare({ 4, 0 }) < brush.getShare({ 3, 0 }));
    const GroundBrush line = { { 0.0f, 0.0f }, 5.0f, 0.5f, engine::Vector2{ 10.0f, 0.0f } };
    CHECK(line.getShare({ 7, 0 }) == doctest::Approx(1.0f));
    CHECK(line.getArea().highest.x == 15);

    const GroundAct raise = { .kind = GroundAct::Kind::RAISE };
    PaintedGround slow(32);
    GroundStroke many(slow);
    for (int i = 0; i < 500; i++)
    {
        many.add(slow, brush, raise, 0.004f); // Less than is kept each time
    }
    CHECK(slow.getHeight({ 0, 0 }) == doctest::Approx(2.0f).epsilon(0.01));
    many.putBack(slow);
    CHECK(slow == PaintedGround(32));

    PaintedGround painted(32);
    GroundStroke paint(painted);
    paint.add(painted, brush, { .kind = GroundAct::Kind::PAINT, .surface = GroundSurface::ROCK }, 1.0f);
    const PaintedGround once = painted;
    paint.add(painted, brush, { .kind = GroundAct::Kind::PAINT, .surface = GroundSurface::ROCK }, 1.0f);
    CHECK(painted == once); // However often it goes over it
    CHECK(painted.getShares({ 0, 0 })[(std::size_t)GroundSurface::ROCK] == doctest::Approx(1.0f));
    CHECK(painted.getShares({ 6, 0 })[(std::size_t)GroundSurface::ROCK] == doctest::Approx(0.0f));
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("smoothing takes bumps away, and ramps go evenly")
{
    core::resetFailedAsserts();
    PaintedGround ground(32);
    ground.setHeight({ 0, 0 }, 4.0f);
    for (int i = 0; i < 20; i++)
    {
        editor::smoothGround(ground, { { 0.0f, 0.0f }, 6.0f, 0.5f }, 1.0f);
    }
    CHECK(ground.getHeight({ 0, 0 }) < 0.5f);
    PaintedGround steps(32);
    steps.setHeight({ 10, 0 }, 5.0f);
    (void)editor::rampGround(steps, { { 0.0f, 0.0f }, 3.0f, 0.3f }, { 10.0f, 0.0f });
    CHECK(steps.getHeight({ 5, 0 }) == doctest::Approx(2.5f).epsilon(0.01));
    CHECK(steps.getHeight({ 5, 5 }) == doctest::Approx(0.0f));
    editor::paintSteep(steps, 1.0f, 30.0f, GroundSurface::ROCK);
    CHECK(steps.getShares({ -10, -10 })[(std::size_t)GroundSurface::ROCK] == doctest::Approx(0.0f));
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("all that new ground can be has somewhere to stand in the middle")
{
    core::resetFailedAsserts();
    for (std::size_t i = 0; i < editor::GROUND_STARTS.size(); i++)
    {
        const PaintedGround ground = editor::makeGround((GroundStart)i, 64, 2.0f);
        CAPTURE(i);
        CHECK(ground.getHeight({ 0, 0 }) == doctest::Approx(0.0f));
        CHECK(std::abs(ground.getHeight({ 1, 1 })) < 1.0f);
        CHECK(ground.getGrass({ 25, 25 }) >= 0);
        CHECK((i == 0) == ground.findChanged(editor::makeGround(GroundStart::FLAT, 64, 2.0f)).isEmpty());
    }
    CHECK(editor::makeGround(GroundStart::HILLS, 64, 2.0f, 1) == editor::makeGround(GroundStart::HILLS, 64, 2.0f, 1));
    CHECK_FALSE(editor::makeGround(GroundStart::HILLS, 64, 2.0f, 1) == editor::makeGround(GroundStart::HILLS, 64, 2.0f, 2));
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("blocks are as they're drawn, and go up the way they're dragged")
{
    core::resetFailedAsserts();
    const BlockPlan box = editor::planBlock(BlockPlan::Kind::BOX, { 1.0f, 0.0f, 1.0f }, { 4.0f, 0.0f, -1.0f }, 3.0f);
    CHECK(box.size.x == doctest::Approx(3.0f));
    CHECK(box.size.z == doctest::Approx(2.0f));
    CHECK(box.middle.x == doctest::Approx(2.5f));
    CHECK(box.middle.y == doctest::Approx(1.5f));
    for (const Vector3 to : { Vector3{ 5.0f, 0.0f, 1.0f }, Vector3{ -5.0f, 0.0f, 1.0f }, Vector3{ 1.0f, 0.0f, 5.0f }, Vector3{ 1.0f, 0.0f, -5.0f } })
    {
        const BlockPlan ramp = editor::planBlock(BlockPlan::Kind::RAMP, {}, to, 2.0f);
        const Vector3 up = rotate(Vector3{ 0.0f, 0.0f, -1.0f }, engine::fromEuler(0.0f, engine::toRadians(ramp.turn), 0.0f));
        CHECK(dot(up, to) > 4.9f);
        CHECK(ramp.size.z == doctest::Approx(5.0f));
        CHECK(ramp.size.x == doctest::Approx(1.0f));
    }
    const BlockPlan wall = editor::planBlock(BlockPlan::Kind::WALL, {}, { 3.0f, 0.0f, 4.0f }, 2.5f);
    CHECK(wall.size.x == doctest::Approx(5.0f));
    const Vector3 along = rotate(Vector3{ 1.0f, 0.0f, 0.0f }, engine::fromEuler(0.0f, engine::toRadians(wall.turn), 0.0f));
    CHECK(dot(along, normalize(Vector3{ 3.0f, 0.0f, 4.0f })) == doctest::Approx(1.0f));
    const BlockPlan straight = editor::planBlock(BlockPlan::Kind::STAIRS, {}, { 0.0f, 0.0f, -4.0f }, 2.0f);
    CHECK(straight.size.x > 1.0f); // Though it was drawn without any width
    CHECK(editor::planBlock(BlockPlan::Kind::PILLAR, {}, {}, 2.0f).size.x > 0.5f);
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("ground takes the place of a new scene's floor, and everything is one step to undo")
{
    core::resetFailedAsserts();
    const SceneCleaner cleaner;
    EditorTester tester;
    begin(tester, "hills");
    editor::Edits& edits = tester.editor.getEdits();
    CHECK(count(tester, "Ground") == 1);
    CHECK(edits.getWorld()->findComponent<objects::Wind>() != nullptr);
    CHECK_FALSE(tester.tryTo("ground new", {}).isOk());
    CHECK_FALSE(tester.tryTo("ground new", { { "start", "sea" } }).isOk());
    const PaintedGround hills = getGround(tester).getPainted();
    CHECK_FALSE(edits.undo().empty());
    CHECK(edits.getWorld()->findComponent<Ground>() == nullptr);
    CHECK(edits.getWorld()->find("Ground")->get<objects::Shape>() != nullptr); // The floor is back
    CHECK_FALSE(edits.redo().empty());
    CHECK(getGround(tester).getPainted() == hills);
    tester.ask("ground new", { { "start", "island" }, { "size", 40.0 }, { "replace", true } });
    CHECK(count(tester, "Ground") == 1);
    CHECK(count(tester, "Wind") == 1);
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("a beach begins with sand that can be dug, down to the sea and up to dunes")
{
    core::resetFailedAsserts();
    const SceneCleaner cleaner;
    EditorTester tester;
    begin(tester, "beach");
    CHECK(getGround(tester).looseSand);
    CHECK(tester.ask("ground read", {}).get("looseSand").getFlag());
    CHECK(tester.ask("ground read", { { "at", "0,0" } }).get("at").get("surface").getText() == "sand");
    CHECK(getGround(tester).getHeight({ 0.0f, 0.0f, 0.0f }) == doctest::Approx(0.0f).epsilon(0.01));
    CHECK(getGround(tester).getHeight({ 0.0f, 0.0f, -15.0f }) < -0.5f);
    CHECK(getGround(tester).getHeight({ 0.0f, 0.0f, 15.0f }) > 1.0f);
    CHECK_FALSE(tester.tryTo("water read").isOk());
    tester.ask("object add", { { "name", "Sea" }, { "components", "Water" } });
    CHECK_FALSE(tester.ask("water read", { { "at", "0,-10" } }).get("flowing").getFlag()); // Only while playing
    CHECK(tester.ask("water read", { { "at", "0,-10" } }).get("at").get("depth").getNumber() > 0.5); // It lies flat over the sand
    tester.ask("ground loose", { { "on", false } });
    CHECK_FALSE(getGround(tester).looseSand);
    CHECK_FALSE(tester.editor.getEdits().undo().empty());
    CHECK(getGround(tester).looseSand);
    tester.ask("ground new", { { "start", "hills" }, { "replace", true } });
    CHECK_FALSE(getGround(tester).looseSand);
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("the ground is shaped, painted and planted by commands")
{
    core::resetFailedAsserts();
    const SceneCleaner cleaner;
    EditorTester tester;
    begin(tester);
    tester.ask("ground raise", { { "at", "5,5" }, { "by", 3.0 }, { "size", 8.0 } });
    CHECK(getGround(tester).getHeight({ 5.0f, 0.0f, 5.0f }) == doctest::Approx(3.0f).epsilon(0.01));
    tester.ask("ground dig", { { "at", "5,5" }, { "by", 1.0 } });
    CHECK(getGround(tester).getHeight({ 5.0f, 0.0f, 5.0f }) == doctest::Approx(2.0f).epsilon(0.01));
    tester.ask("ground ramp", { { "at", "-8,5" }, { "to", "5,5" }, { "size", 4.0 } });
    CHECK(getGround(tester).getHeight({ -1.5f, 0.0f, 5.0f }) == doctest::Approx(1.0f).epsilon(0.05));
    tester.ask("ground flatten", { { "at", "5,5" }, { "height", 1.0 }, { "size", 6.0 } });
    CHECK(getGround(tester).getHeight({ 5.0f, 0.0f, 5.0f }) == doctest::Approx(1.0f).epsilon(0.05));
    tester.ask("ground paint", { { "surface", "sand" }, { "at", "0,-5" }, { "to", "8,-5" } });
    CHECK(tester.ask("ground read", { { "at", "4,-5" } }).get("at").get("surface").getText() == "sand");
    tester.ask("ground grass", { { "at", "-5,-5" }, { "length", std::int64_t{ 60 } } });
    CHECK(tester.ask("ground read", { { "at", "-5,-5" } }).get("at").get("grass").getWhole() == 60);
    CHECK(tester.ask("ground read", { { "at", "4,-5" } }).get("at").get("soaks").getNumber() == doctest::Approx(24.0));
    tester.ask("ground soak", { { "at", "4,-5" }, { "size", 4.0 }, { "speed", 0.0 }, { "less", 1.0 } });
    CHECK(tester.ask("ground read", { { "at", "4,-5" } }).get("at").get("soaks").getNumber() == 0.0);
    tester.ask("ground soak", { { "at", "4,-5" }, { "size", 4.0 } });
    CHECK(tester.ask("ground read", { { "at", "4,-5" } }).get("at").get("soaks").getNumber() == doctest::Approx(24.0));
    CHECK_FALSE(tester.tryTo("ground soak", { { "at", "4,-5" }, { "speed", -3.0 } }).isOk());
    tester.ask("ground smooth", { { "at", "5,5" } });
    tester.ask("ground roughen", { { "at", "0,0" } });
    CHECK_FALSE(tester.tryTo("ground raise", { { "at", "nowhere" } }).isOk());
    CHECK_FALSE(tester.tryTo("ground ramp", { { "at", "1,1" } }).isOk());
    CHECK_FALSE(tester.tryTo("ground grass", { { "at", "1,1" }, { "length", std::int64_t{ 900 } } }).isOk());

    const Data pines = tester.ask("plants add", { { "what", "pines" }, { "at", "-10,-10" }, { "size", 14.0 } });
    CHECK(pines.get("count").getWhole() > 1);
    const Plants* pPines = WorldPainter::findPlants(tester.editor.getEdits(), engine::PlantKind::PINE);
    REQUIRE(pPines != nullptr);
    CHECK(pPines->getObject().getParent() == &getGround(tester).getObject());
    CHECK(tester.ask("plants remove", { { "what", "pines" }, { "at", "-10,-10" }, { "size", 40.0 } }).get("count").getWhole() == 0);
    CHECK_FALSE(tester.editor.getEdits().undo().empty());
    CHECK(WorldPainter::findPlants(tester.editor.getEdits(), engine::PlantKind::PINE)->getSpots().getCount() == (std::size_t)pines.get("count").getWhole());
    CHECK_FALSE(tester.tryTo("plants add", { { "what", "cactus" }, { "at", "0,0" } }).isOk());
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("the sky is painted and blocks go up by commands")
{
    core::resetFailedAsserts();
    const SceneCleaner cleaner;
    EditorTester tester;
    begin(tester);
    editor::Edits& edits = tester.editor.getEdits();
    tester.ask("sky weather", { { "what", "stormy" }, { "high", "none" } });
    const objects::Clouds* pClouds = edits.getWorld()->findComponent<objects::Clouds>();
    REQUIRE(pClouds != nullptr);
    CHECK(pClouds->weather == objects::Clouds::Weather::STORMY);
    CHECK_FALSE(edits.undo().empty());
    CHECK(edits.getWorld()->findComponent<objects::Clouds>() == nullptr);
    tester.ask("sky paint", { { "at", "0,-6000" }, { "to", "6000,-6000" }, { "amount", -1.0 } });
    pClouds = edits.getWorld()->findComponent<objects::Clouds>();
    REQUIRE(pClouds != nullptr);
    CHECK(pClouds->getPainted().size() > 1);
    tester.ask("sky reset");
    CHECK(pClouds->getPainted().empty());

    tester.ask("ground raise", { { "at", "10,10" }, { "by", -4.0 }, { "size", 6.0 } });
    tester.ask("block add", { { "kind", "box" }, { "at", "8,8" }, { "to", "12,12" }, { "height", 2.0 } });
    const objects::GameObject* pBox = edits.getWorld()->find("Box");
    REQUIRE(pBox != nullptr);
    CHECK(pBox->getScale().y > 3.0f); // Down to the ground wherever that's lower
    CHECK(pBox->get<objects::Body>()->kind == objects::Body::Kind::STILL);
    tester.ask("ground raise", { { "at", "-10,-10" }, { "by", -3.0 }, { "size", 6.0 } });
    tester.ask("block add", { { "kind", "wall" }, { "at", "-14,-6" }, { "to", "-10,-10" }, { "height", 2.0 } });
    CHECK(edits.getWorld()->find("Wall")->getScale().y == doctest::Approx(5.0f).epsilon(0.05));
    tester.ask("block add", { { "kind", "stairs" }, { "at", "0,4" }, { "to", "2,-4" } });
    CHECK(edits.getWorld()->find("Stairs")->get<objects::Shape>()->form == objects::Shape::Form::STAIRS);
    CHECK_FALSE(edits.undo().empty());
    CHECK(edits.getWorld()->find("Stairs") == nullptr);
    CHECK_FALSE(tester.tryTo("block add", { { "kind", "box" }, { "at", "0" } }).isOk());
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("the mouse shapes the ground while it's held, and Escape takes that back")
{
    core::resetFailedAsserts();
    const SceneCleaner cleaner;
    EditorTester tester;
    begin(tester);
    WorldPainter& painter = tester.editor.getWorldPainter();
    tester.ask("tool world", { { "page", "shape" } });
    CHECK(painter.isOn());
    tester.frame(4);
    const PaintedGround before = getGround(tester).getPainted();
    const auto findLast = [&tester]() { const editor::History::Step* pStep = tester.editor.getEdits().getHistory().getUndo(); return pStep != nullptr ? pStep->name : std::string(); };
    const std::string last = findLast();
    tester.moveMouse(tester.findSpot({ 0.0f, 0.0f, 0.0f }));
    tester.press(true);
    CHECK(painter.isPainting());
    tester.frame(30);
    const float some = getGround(tester).getHeight({});
    CHECK(some > 0.2f);
    tester.frame(30);
    CHECK(getGround(tester).getHeight({}) > some);
    tester.press(false);
    CHECK_FALSE(painter.isPainting());
    CHECK(findLast() != last);
    CHECK_FALSE(tester.editor.getEdits().undo().empty());
    CHECK(getGround(tester).getPainted() == before);
    CHECK(findLast() == last); // It was all one step

    tester.press(true);
    tester.frame(10);
    painter.giveUp();
    tester.frame(2);
    tester.press(false);
    CHECK(getGround(tester).getPainted() == before);
    CHECK(findLast() == last);
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("the mouse paints, plants and blocks things out")
{
    core::resetFailedAsserts();
    const SceneCleaner cleaner;
    EditorTester tester;
    begin(tester);
    WorldPainter& painter = tester.editor.getWorldPainter();
    const auto drag = [&tester](Vector3 from, Vector3 to) { tester.drag(tester.findSpot(from), tester.findSpot(to)); };
    tester.ask("tool world", { { "page", "surfaces" } });
    painter.brush.surface = GroundSurface::SAND;
    painter.brush.paintStrength = 1.0f;
    drag({ -4.0f, 0.0f, 0.0f }, { 4.0f, 0.0f, 0.0f });
    CHECK(getGround(tester).getSurface({ 0.0f, 0.0f, 0.0f }) == GroundSurface::SAND);
    CHECK(getGround(tester).getSurface({ 0.0f, 0.0f, 6.0f }) == GroundSurface::GRASS);
    painter.brush.paintsSoaking = true;
    painter.brush.soakSpeed = 0.0f;
    drag({ -4.0f, 0.0f, 0.0f }, { 4.0f, 0.0f, 0.0f });
    CHECK(getGround(tester).findSoaking({ 0.0f, 0.0f, 0.0f }, 0.5f).speed == 0.0f);
    CHECK(getGround(tester).getSurface({ 0.0f, 0.0f, 0.0f }) == GroundSurface::SAND);
    CHECK_FALSE(tester.editor.getEdits().undo().empty());
    CHECK(getGround(tester).findSoaking({ 0.0f, 0.0f, 0.0f }, 0.5f).speed > 1.0f);
    painter.brush.paintsSoaking = false;

    tester.ask("tool world", { { "page", "plants" } });
    painter.brush.planting = WorldPainter::Planting::BUSHES;
    drag({ -6.0f, 0.0f, 4.0f }, { 6.0f, 0.0f, 4.0f });
    const Plants* pBushes = WorldPainter::findPlants(tester.editor.getEdits(), engine::PlantKind::BUSH);
    REQUIRE(pBushes != nullptr);
    CHECK(pBushes->getSpots().getCount() > 2);
    CHECK_FALSE(tester.editor.getEdits().undo().empty());
    CHECK(WorldPainter::findPlants(tester.editor.getEdits(), engine::PlantKind::BUSH) == nullptr);

    tester.ask("tool world", { { "page", "blocks" } });
    painter.brush.height = 2.0f;
    drag({ -3.0f, 0.0f, -3.0f }, { 3.0f, 0.0f, 1.0f });
    const objects::GameObject* pBox = tester.editor.getEdits().getWorld()->find("Box");
    REQUIRE(pBox != nullptr);
    CHECK(pBox->getScale().x == doctest::Approx(6.0f));
    CHECK(pBox->getScale().z == doctest::Approx(4.0f));
    CHECK(pBox->getScale().y == doctest::Approx(2.0f));
    tester.ask("tool move");
    CHECK_FALSE(painter.isOn());
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("something of the project's own can be planted, and taken away again")
{
    core::resetFailedAsserts();
    const SceneCleaner cleaner;
    EditorTester tester;
    begin(tester);
    editor::Edits& edits = tester.editor.getEdits();
    tester.ask("block add", { { "kind", "pillar" }, { "at", "0,0" }, { "height", 1.0 } });
    tester.ask("prefab make", { { "path", "assets/editor_tests/lamp.prefab" } });
    REQUIRE(edits.remove(edits.getChosen()).isOk());
    tester.ask("plants add", { { "what", "assets/editor_tests/lamp.prefab" }, { "at", "-8,0" }, { "to", "8,0" }, { "size", 4.0 } });
    const objects::GameObject* pFolder = edits.getWorld()->find("Planted");
    REQUIRE(pFolder != nullptr);
    const std::size_t planted = pFolder->getChildren().size();
    CHECK(planted > 3);
    CHECK_FALSE(edits.undo().empty());
    CHECK(edits.getWorld()->find("Planted") == nullptr);
    CHECK_FALSE(edits.redo().empty());
    REQUIRE(edits.getWorld()->find("Planted") != nullptr);
    CHECK(edits.getWorld()->find("Planted")->getChildren().size() == planted);
    tester.ask("plants remove", { { "what", "assets/editor_tests/lamp.prefab" }, { "at", "0,0" }, { "size", 100.0 } });
    CHECK(edits.getWorld()->find("Planted")->getChildren().empty());
    CHECK_FALSE(edits.undo().empty());
    CHECK(edits.getWorld()->find("Planted")->getChildren().size() == planted);
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("someone to walk around as stands on whatever is there")
{
    core::resetFailedAsserts();
    const SceneCleaner cleaner;
    EditorTester tester;
    begin(tester);
    editor::Edits& edits = tester.editor.getEdits();
    tester.ask("block add", { { "kind", "box" }, { "at", "4,4" }, { "to", "8,8" }, { "height", 2.0 } });
    tester.ask("player add", { { "at", "6,6" } });
    const objects::GameObject* pPlayer = edits.getWorld()->find("Player");
    REQUIRE(pPlayer != nullptr);
    CHECK(pPlayer->getPosition().y == doctest::Approx(2.0f).epsilon(0.01));
    CHECK(pPlayer->get<objects::Walker>() != nullptr);
    CHECK_FALSE(tester.tryTo("player add", {}).isOk()); // One is enough
    CHECK_FALSE(edits.undo().empty());
    CHECK(edits.getWorld()->find("Player") == nullptr);
    CHECK(edits.getWorld()->find("Nose") == nullptr);
    tester.ask("player add", {});
    CHECK(edits.getWorld()->find("Player")->getPosition().y == doctest::Approx(0.0f));
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("every page of the World Painter draws, and its squares choose brushes")
{
    core::resetFailedAsserts();
    const SceneCleaner cleaner;
    EditorTester tester;
    tester.ask("scene new", { { "name", "assets/editor_tests/land.scene" } });
    editor::Window* pWindow = tester.editor.find(editor::WorldWindow::TITLE);
    REQUIRE(pWindow != nullptr);
    tester.editor.show(*pWindow);
    tester.frame(4);
    WorldPainter& painter = tester.editor.getWorldPainter();
    tester.ask("ground new", {});
    for (const Page page : { Page::SHAPE, Page::SURFACES, Page::PLANTS, Page::SKY, Page::BLOCKS, Page::PATHS })
    {
        painter.brush.page = page;
        tester.frame(3);
        painter.setOn(true);
        tester.frame(2);
    }
    painter.brush.planting = WorldPainter::Planting::YOURS;
    painter.brush.page = Page::PLANTS;
    tester.frame(3);
    painter.brush.page = Page::SHAPE;
    const float before = painter.brush.shapeSize;
    painter.brush.grow(2.0f);
    CHECK(painter.brush.shapeSize > before);
    painter.brush.page = Page::BLOCKS;
    painter.brush.grow(2.0f);
    CHECK(painter.brush.height == doctest::Approx(4.0f));
    tester.editor.getPainter().setOn(true);
    tester.frame(3);
    CHECK_FALSE((painter.isOn() && tester.editor.getPainter().isOn()));
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("paths are drawn point by point, moved, widened and taken back")
{
    core::resetFailedAsserts();
    const SceneCleaner cleaner;
    EditorTester tester;
    begin(tester);
    editor::Edits& edits = tester.editor.getEdits();
    const auto find = [&edits]() { return editor::PathPainter::findPath(edits); };
    const auto click = [&tester](Vector3 at) { tester.click(tester.findSpot(at)); };
    tester.ask("tool world", { { "page", "paths" } });
    edits.choose({});
    tester.frame(3);
    click({ -8.0f, 0.0f, 0.0f });
    REQUIRE(find() != nullptr);
    CHECK(find()->points.size() == 1);
    click({ 0.0f, 0.0f, 3.0f });
    click({ 8.0f, 0.0f, 0.0f });
    REQUIRE(find()->points.size() == 3);
    CHECK(distance(find()->findPlace(1), Vector3{ 0.0f, 0.0f, 3.0f }) < 0.4f);
    CHECK(getGround(tester).getSurface({ 0.0f, 0.0f, 3.0f }) == GroundSurface::SOIL);

    tester.drag(tester.findSpot(find()->findPlace(1)), tester.findSpot({ 0.0f, 0.0f, -4.0f }));
    tester.frame(3);
    REQUIRE(find()->points.size() == 3);
    CHECK(std::abs(find()->findPlace(1).z + 4.0f) < 0.5f);
    CHECK(getGround(tester).getSurface({ 0.0f, 0.0f, 3.0f }) == GroundSurface::GRASS);
    CHECK_FALSE(edits.undo().empty()); // The whole drag at once
    tester.frame(3);
    REQUIRE(find() != nullptr);
    CHECK(std::abs(find()->findPlace(1).z - 3.0f) < 0.5f);

    const float width = find()->width;
    tester.editor.getWorldPainter().grow(edits, 2.0f);
    CHECK(find()->width > width);
    editor::PathPainter& paths = tester.editor.getWorldPainter().getPaths();
    tester.moveMouse(tester.findSpot(find()->findPlace(2)));
    REQUIRE(paths.getSpot().has_value());
    CHECK(paths.getSpot()->point == 2);
    paths.press(edits, true);
    CHECK(find()->points.size() == 2);
    tester.moveMouse(tester.findSpot(find()->walk()[find()->walk().size() / 2]));
    REQUIRE(paths.getSpot().has_value());
    CHECK_FALSE(paths.getSpot()->isThere);
    CHECK(paths.getSpot()->point == 1); // Goes in between the two
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("commands lay paths, move their points and change what they're like")
{
    core::resetFailedAsserts();
    const SceneCleaner cleaner;
    EditorTester tester;
    begin(tester);
    const auto fails = [&tester](const std::string& name, const std::vector<std::pair<std::string, Data>>& values) { return !tester.tryTo(name, values).isOk(); };
    const Data made = tester.ask("path add", { { "through", "-10,0 0,4 10,0" }, { "kind", "road" }, { "name", "Way" } });
    CHECK(made.get("points").getCount() == 3);
    CHECK(made.get("kind").getText() == "road");
    CHECK(made.get("length").getNumber() > 20.0);
    tester.frame(3);
    CHECK(tester.ask("ground read", { { "at", "0,4" } }).get("at").get("surface").getText() == "soil");
    CHECK(tester.ask("path move", { { "point", 2 }, { "to", "0,-5" }, { "above", 0.5 }, { "path", "Way" } }).get("points").at(1).get("above").getNumber() == doctest::Approx(0.5));
    CHECK(tester.ask("path insert", { { "at", "12,3 14,6" } }).get("points").getCount() == 5);
    CHECK(tester.ask("path insert", { { "at", "-12,3" }, { "before", 1 } }).get("points").at(0).get("x").getNumber() == doctest::Approx(-12.0));
    CHECK(tester.ask("path cut", { { "point", 1 } }).get("points").getCount() == 5);
    CHECK(tester.ask("path kind", { { "kind", "stone" } }).get("width").getNumber() == doctest::Approx(2.5));
    CHECK(tester.ask("path kind", { { "kind", "river" } }).get("flow").getNumber() == doctest::Approx(4.0));
    CHECK(tester.ask("path read", {}).get("kind").getText() == "river");
    CHECK(tester.ask("path kind", { { "kind", "stream" } }).get("kind").getText() == "stream"); // Dry again
    CHECK_FALSE(tester.ask("path read", {}).has("flow"));
    CHECK(fails("path move", { { "point", 9 }, { "to", "0,0" } }));
    CHECK(fails("path add", { { "through", "0,0 x" } }));
    CHECK(fails("path add", { { "through", "0,0" }, { "width", -3.0 } }));
    CHECK(count(tester, "Way") == 1);
    CHECK(core::getNumFailedAsserts() == 0);
}
