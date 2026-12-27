#include "EditorTester.h"

#include <doctest/doctest.h>

#include <filesystem>
#include <string>
#include <vector>

#include <core/Assert.h>
#include <editor/Stages.h>
#include <editor/TilePainter.h>
#include <engine/FileChoices.h>
#include <objects/Tiles.h>

#include "../libs/editor/src/StarterTiles.h"
#include "../libs/editor/src/TileWindow.h"

using core::Data;
using editor::EditorTester;
using editor::TilePainter;
using editor::TileStamp;
using editor::TileWindow;
using engine::TileCell;
using objects::Tiles;
using Tool = editor::TilePainter::Tool;

namespace editor
{
    // The Tile Painter and the Scene window, with a mouse that goes by cells
    struct TileTester
    {
        explicit TileTester(EditorTester& owner) : tester(owner), window(static_cast<TileWindow&>(*owner.editor.find(TileWindow::TITLE))) {}

        Tiles& getLayer()
        {
            Tiles* pLayer = tester.editor.getPainter().findLayer(tester.editor.listEdits());
            REQUIRE(pLayer != nullptr);
            return *pLayer;
        }
        ImVec2 find(TileCell cell) { return tester.findSpot(getLayer().findMiddle(cell)); }
        void draw(TileCell from, TileCell to) { tester.drag(find(from), find(to)); }
        // One of the tiles in the window
        ImVec2 findTile(engine::TilePlace place) const
        {
            return { window.mSheetCorner.x + window.mTileSide * ((float)place.column + 0.5f), window.mSheetCorner.y + window.mTileSide * ((float)place.row + 0.5f) };
        }
        void show()
        {
            tester.editor.show(window);
            tester.frame(4);
            REQUIRE(window.mTileSide > 0.0f);
        }
        TilePainter& getPainter() { return tester.editor.getPainter(); }

        EditorTester& tester;
        TileWindow& window;
    };
}

using editor::TileTester;

namespace
{
    constexpr const char* TILES = "assets/editor_tests/hill.aseprite";

    // An empty level seen from the side, with simple tiles to paint it with
    void begin(EditorTester& tester)
    {
        tester.ask("scene new", { { "name", "assets/editor_tests/level.scene" }, { "flat", true } });
        tester.ask("view 2d", {});
        tester.ask("tiles new", { { "name", TILES } });
        tester.frame(40);
    }
}

TEST_CASE("what a stamp has can be written, flipped and turned")
{
    core::resetFailedAsserts();
    const core::Result<TileStamp> read = TileStamp::read("A1 A2 . / ground B2x C3");
    REQUIRE(read.isOk());
    const TileStamp& stamp = read.getValue();
    CHECK(stamp.width == 3);
    CHECK(stamp.height == 2);
    CHECK(stamp.get(2, 0).empty());
    CHECK(stamp.write() == "A1 A2 . / ground B2x C3");
    CHECK(stamp.turned(TileStamp::Turn::FLIP_X).write() == ". A2x A1x / C3x B2 ground");
    CHECK(stamp.turned(TileStamp::Turn::FLIP_Y).write() == "ground B2xy C3y / A1y A2y .");
    const TileStamp right = stamp.turned(TileStamp::Turn::RIGHT);
    CHECK(right.width == 2);
    CHECK(right.height == 3);
    CHECK(right.get(0, 0) == "ground");
    CHECK(right.get(0, 2) == "C3tx");
    TileStamp round = stamp;
    for (int i = 0; i < 4; i++)
    {
        round = round.turned(TileStamp::Turn::RIGHT);
    }
    CHECK(round == stamp);
    CHECK_FALSE(TileStamp::read(". .").isOk());
    CHECK_FALSE(TileStamp::read("A1 Nope!").isOk());
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("brushes, boxes and fills go where they should")
{
    core::resetFailedAsserts();
    CHECK(editor::lineTiles({ 0, 0 }, { 4, 2 }).size() == 5);
    CHECK(editor::lineTiles({ 3, 3 }, { -2, 3 }).back() == TileCell{ -2, 3 });
    CHECK(editor::lineTiles({ 1, 1 }, { 1, 1 }).size() == 1);
    const TileStamp pair = TileStamp::read("A1 B1").getValue();
    const editor::TileChanges brushed = editor::brushTiles(editor::lineTiles({ 0, 0 }, { 3, 0 }), pair);
    CHECK(brushed.size() == 5);
    CHECK(brushed.at({ 0, 0 }) == "A1");
    CHECK(brushed.at({ 1, 0 }) == "B1");
    CHECK(brushed.at({ 2, 0 }) == "A1");
    const editor::TileChanges boxed = editor::boxTiles({ 3, 2 }, { 0, 0 }, pair);
    CHECK(boxed.size() == 12);
    CHECK(boxed.at({ 3, 1 }) == "B1");

    engine::PaintedTiles tiles;
    for (int i = 0; i < 5; i++) // A ring, with room inside
    {
        for (const TileCell cell : { TileCell{ i, 0 }, TileCell{ i, 4 }, TileCell{ 0, i }, TileCell{ 4, i } })
        {
            tiles.set(cell, "ground");
        }
    }
    const TileStamp water = TileStamp::make("water");
    CHECK(editor::fillTiles(tiles, { 2, 2 }, water).size() == 9);
    CHECK(editor::fillTiles(tiles, { 0, 0 }, water).size() == 16);
    CHECK(editor::fillTiles(tiles, { 9, 2 }, water).empty()); // Outside there's no end to it
    CHECK(editor::takeTiles(tiles, { { 0, 0 }, { 1, 1 } }).write() == "ground . / ground ground");
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("the simple tiles have all that a level needs")
{
    core::resetFailedAsserts();
    for (const bool isFromAbove : { false, true })
    {
        const editor::StarterTiles made = editor::makeStarterTiles(isFromAbove);
        engine::TileSheet sheet;
        REQUIRE(sheet.read({ made.picture }, made.choices.tiles));
        for (const engine::TileJoin& join : made.choices.tiles.joins)
        {
            INFO(join.name);
            CHECK(engine::TileName::tidy(join.name) == join.name);
            CHECK(sheet.isDrawn(join.first));
            CHECK(sheet.isShapeChosen({ .join = join.name }));
        }
        for (const std::pair<const std::string, engine::TileShape>& shape : made.choices.tiles.shapes)
        {
            const std::optional<engine::TileName> name = engine::TileName::read(shape.first);
            INFO(shape.first);
            REQUIRE(name.has_value());
            CHECK(sheet.has(*name));
        }
        CHECK(sheet.getShape({ .place = { 3, 6 } }).isBlock());
    }
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("a designer paints a level with the mouse")
{
    core::resetFailedAsserts();
    const SceneCleaner cleaner;
    EditorTester tester;
    begin(tester);
    TileTester tiles(tester);
    CHECK(tiles.getPainter().isOn());
    CHECK(tiles.getPainter().getStamp().write() == "ground");
    CHECK(tiles.getLayer().getObject().getName() == "Ground");

    tiles.draw({ -3, 0 }, { 3, 0 });
    CHECK(tiles.getLayer().getCells().getCount() == 7);
    CHECK(tiles.getLayer().getTile({ 1, 0 }) == "ground");
    tiles.getPainter().setTool(Tool::BOX);
    tiles.draw({ -3, -1 }, { 0, -3 });
    CHECK(tiles.getLayer().getCells().getCount() == 19);
    tester.key(ImGuiKey_Z, ImGuiMod_Ctrl); // The whole box at once
    CHECK(tiles.getLayer().getCells().getCount() == 7);
    tester.key(ImGuiKey_Y, ImGuiMod_Ctrl);
    CHECK(tiles.getLayer().getCells().getCount() == 19);

    tester.key(ImGuiKey_E);
    CHECK(tiles.getPainter().getTool() == Tool::ERASER);
    tester.click(tiles.find({ 3, 0 }));
    CHECK(tiles.getLayer().getTile({ 3, 0 }).empty());

    tiles.getPainter().setStamp(TileStamp::make("brick"));
    CHECK(tiles.getPainter().getTool() == Tool::BRUSH);
    tester.click(tiles.find({ 2, 2 }));
    CHECK(tiles.getLayer().getTile({ 2, 2 }) == "brick");
    tester.click(tiles.find({ 1, 0 }), 1); // Takes what's there
    CHECK(tiles.getPainter().getStamp().write() == "ground");
    CHECK(tiles.getLayer().getTile({ 1, 0 }) == "ground");
    tester.key(ImGuiKey_G);
    tester.click(tiles.find({ -2, -2 }));
    CHECK(tiles.getPainter().getTool() == Tool::FILL);

    tester.key(ImGuiKey_Escape);
    CHECK_FALSE(tiles.getPainter().isOn());
    const std::size_t count = tiles.getLayer().getCells().getCount();
    tiles.draw({ 0, 3 }, { 2, 3 }); // Which chooses things again
    CHECK(tiles.getLayer().getCells().getCount() == count);
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("a stroke can be given up halfway, and a tile that was drawn can be flipped")
{
    core::resetFailedAsserts();
    const SceneCleaner cleaner;
    EditorTester tester;
    begin(tester);
    TileTester tiles(tester);
    tiles.getPainter().setStamp(TileStamp::make("D3"));
    tester.moveMouse(tiles.find({ 0, 0 }));
    tester.press(true);
    tester.moveMouse(tiles.find({ 2, 0 }));
    tester.frame(2);
    CHECK(tiles.getLayer().getCells().getCount() == 3);
    tester.key(ImGuiKey_Escape);
    tester.press(false);
    CHECK(tiles.getLayer().getCells().isEmpty());
    CHECK(tiles.getPainter().isOn());
    tester.key(ImGuiKey_X);
    CHECK(tiles.getPainter().getStamp().write() == "D3x");
    tester.key(ImGuiKey_Z);
    tester.key(ImGuiKey_Z);
    CHECK(tiles.getPainter().getStamp().write() == "D3y");
    tester.key(ImGuiKey_W); // A handle's key goes back to those
    CHECK_FALSE(tiles.getPainter().isOn());
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("tiles are picked in the Tile Painter, and joined there")
{
    core::resetFailedAsserts();
    const SceneCleaner cleaner;
    EditorTester tester;
    begin(tester);
    TileTester tiles(tester);
    tiles.show();
    tester.click(tiles.findTile({ 3, 6 }));
    CHECK(tiles.getPainter().getStamp().write() == "D7");
    tester.drag(tiles.findTile({ 0, 3 }), tiles.findTile({ 2, 5 }));
    CHECK(tiles.getPainter().getStamp().write() == "A4 B4 C4 / A5 B5 C5 / A6 B6 C6");
    tester.ask("tiles join", { { "name", "brick" }, { "remove", true } });
    tester.ask("tiles join", { { "name", "Old Wall" }, { "first", "A4" } });
    const Data shown = tester.ask("tiles show", {});
    CHECK(shown.get("joins").has("old-wall"));
    CHECK_FALSE(shown.get("joins").has("brick"));
    CHECK(shown.get("tiles").get("D3").getText() == "0 1");
    tester.ask("tiles shape", { { "tiles", "D7 E7" }, { "shape", "platform" } });
    CHECK(tester.ask("tiles show", {}).get("tiles").get("E7").getText() == "platform");
    CHECK(engine::FileChoices::read(std::string(FOLDER) + "/" + TILES).tiles.shapes.at("D7").isPlatform);
    tester.frame(3);
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("levels are painted by commands as well, in layers")
{
    core::resetFailedAsserts();
    const SceneCleaner cleaner;
    EditorTester tester;
    begin(tester);
    tester.ask("tiles paint", { { "tiles", "ground" }, { "at", "0,0" }, { "to", "9,1" } });
    tester.ask("tiles paint", { { "tiles", "A7 . / D7 D7" }, { "at", "4,2" } });
    Data read = tester.ask("tiles read", { { "from", "3,1" }, { "to", "6,3" } });
    CHECK(read.get("rows").at(0).getText() == ". A7 . .");
    CHECK(read.get("rows").at(1).getText() == ". D7 D7 .");
    CHECK(read.get("rows").at(2).getText() == "ground ground ground ground");
    tester.ask("tiles paint", { { "tiles", "planks" }, { "at", "0,5" }, { "to", "3,8" }, { "line", true } });
    CHECK(tester.ask("tiles read", {}).get("painted").getWhole() == 27);
    tester.ask("tiles paint", { { "tiles", "brick" }, { "at", "9,1" }, { "fill", true } });
    tester.ask("tiles erase", { { "at", "0,0" }, { "to", "8,0" } });
    CHECK(tester.ask("tiles read", {}).get("painted").getWhole() == 18);
    CHECK_FALSE(tester.tryTo("tiles paint", { { "tiles", "Z9" }, { "at", "0,0" } }).isOk());
    CHECK_FALSE(tester.tryTo("tiles paint", { { "tiles", "nothing" }, { "at", "0,0" } }).isOk());
    CHECK_FALSE(tester.tryTo("tiles paint", { { "tiles", "brick" }, { "at", "90,1" }, { "fill", true } }).isOk());

    tester.ask("tiles use", { { "as", "behind" } });
    const Data behind = tester.ask("tiles read", {});
    CHECK(behind.get("layer").getWhole() == -1);
    CHECK_FALSE(behind.get("stands").getFlag(true));
    tester.ask("tiles use", { { "as", "front" } });
    const Data layers = tester.ask("tiles list", {});
    REQUIRE(layers.getCount() == 3);
    CHECK(layers.at(0).get("layer").getWhole() == 1);
    CHECK(layers.at(2).get("layer").getWhole() == -1);
    tester.ask("tiles paint", { { "tiles", "fence" }, { "at", "0,2" }, { "layer", "Behind" } });
    CHECK(tester.ask("tiles read", { { "layer", "Behind" } }).get("painted").getWhole() == 1);
    tester.frame(3);
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("a drawing is cut into tiles, and dropped in a scene as a layer of them")
{
    core::resetFailedAsserts();
    const SceneCleaner cleaner;
    EditorTester tester;
    begin(tester);
    constexpr const char* OWN = "assets/editor_tests/Own.aseprite";
    tester.ask("drawing new", { { "name", OWN }, { "size", "64x32" }, { "as", "environment" } });
    CHECK_FALSE(tester.tryTo("tiles use", { { "path", OWN } }).isOk());
    CHECK_FALSE(tester.tryTo("tiles cut", { { "path", OWN }, { "size", "1x1" } }).isOk());
    const Data cut = tester.ask("tiles cut", { { "path", OWN }, { "size", "8x8" } });
    CHECK(cut.get("columns").getWhole() == 8);
    CHECK(cut.get("rows").getWhole() == 4);
    CHECK(tester.ask("tiles use", { { "path", OWN }, { "name", "Own" } }).get("file").getText() == OWN);
    tester.ask("asset place", { { "path", OWN } }); // As dropping it there does
    CHECK(tester.editor.getPainter().isOn());
    CHECK(tester.editor.getPainter().getStamp().write() == "A1");
    CHECK(tester.ask("tiles list", {}).getCount() == 3);
    tester.frame(3);
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("tiles are tried out on a stage with some of them painted")
{
    core::resetFailedAsserts();
    const SceneCleaner cleaner;
    EditorTester tester;
    begin(tester);
    const engine::FileChoices choices = engine::FileChoices::read(std::string(FOLDER) + "/" + TILES);
    const std::vector<editor::StageView> stages = editor::listStages(EDITOR_STAGES, "");
    const editor::StageView* pStage = editor::findStage(stages, "side");
    REQUIRE(pStage != nullptr);
    const core::Result<Data> read = engine::readData(pStage->file);
    REQUIRE(read.isOk());
    const std::string path = std::string(FOLDER) + "/" + TILES;
    const core::Result<Data> set = editor::setStage(read.getValue(), path, choices);
    REQUIRE(set.isOk());
    objects::World world;
    REQUIRE(world.load(set.getValue()).isOk());
    const Tiles* pTiles = world.findComponent<Tiles>();
    REQUIRE(pTiles != nullptr);
    CHECK(pTiles->getCells().getCount() == 14);
    CHECK(pTiles->getTile({ 0, 0 }) == "ground");
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("a new level can have ground that's painted already")
{
    core::resetFailedAsserts();
    const SceneCleaner cleaner;
    EditorTester tester;
    tester.ask("scene new", { { "name", "assets/editor_tests/painted.scene" }, { "tiles", true } });
    tester.frame(4);
    TileTester tiles(tester);
    CHECK(tiles.getPainter().isOn());
    CHECK(tiles.getLayer().getCells().getCount() == 60);
    CHECK(tiles.getLayer().canStand);
    CHECK(tester.editor.getEdits().getWorld()->getCount() == 3);
    tester.ask("scene open", { { "name", "assets/editor_tests/painted.scene" } }); // It's saved like that
    CHECK(tiles.getLayer().getCells().getCount() == 60);
    CHECK(core::getNumFailedAsserts() == 0);
}
