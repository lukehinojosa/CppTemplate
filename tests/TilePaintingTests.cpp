#include <doctest/doctest.h>

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <optional>
#include <string>
#include <vector>

#include <core/Assert.h>
#include <core/Snapshot.h>
#include <engine/Conversions.h>
#include <engine/FileChoices.h>
#include <engine/PaintedTiles.h>
#include <engine/Storage.h>
#include <engine/TileLayer.h>
#include <engine/TileSheet.h>
#include <objects/Body.h>
#include <objects/Character.h>
#include <objects/SceneMerge.h>
#include <objects/Tiles.h>
#include <objects/Walker.h>
#include <objects/World.h>

// Levels that are painted with tiles: what's kept of them, what they look like, and standing on them
using engine::Color;
using engine::Image;
using engine::PaintedTiles;
using engine::Pole;
using engine::TileCell;
using engine::TileChoices;
using engine::TileName;
using engine::TilePlace;
using engine::TileShape;
using engine::TileSheet;
using engine::Vector3;
using objects::Body;
using objects::Character;
using objects::GameObject;
using objects::SeenFrom;
using objects::Tiles;
using objects::World;

namespace
{
    constexpr float STEP = 0.02f;
    constexpr const char* PICTURE = "test_tiles.png";
    constexpr const char* CHOICES = "test_tiles.png.import";
    constexpr int SIZE = 8;
    constexpr Color RED = { 200, 40, 40, 255 };
    constexpr Color GREEN = { 40, 200, 40, 255 };
    constexpr Color BLUE = { 40, 40, 200, 255 };

    // What a tile of a block is drawn in, so that it can be told from the others
    Color getShade(int column, int row)
    {
        return { (unsigned char)(20 + column * 40), (unsigned char)(20 + row * 40), 100, 255 };
    }

    // A block of 3 by 3 tiles and its inner corners, then a platform, two slopes, a flower and nothing
    Image drawTiles()
    {
        Image picture(SIZE * 8, SIZE * 3, engine::BLANK);
        for (int row = 0; row < 3; row++)
        {
            for (int column = 0; column < 5; column++)
            {
                if (column < 3 || row < 2)
                {
                    picture.paste(Image(SIZE, SIZE, getShade(column, row)), column * SIZE, row * SIZE);
                }
            }
        }
        picture.paste(Image(SIZE, 3, RED), SIZE * 5, 0);
        for (int x = 0; x < SIZE; x++)
        {
            picture.paste(Image(1, x + 1, GREEN), SIZE * 6 + x, SIZE - 1 - x); // Up to the right
            picture.paste(Image(1, SIZE - x, GREEN), SIZE * 7 + x, x);
        }
        picture.paste(Image(2, 5, BLUE), SIZE * 5 + 3, SIZE + 3);
        return picture;
    }

    TileChoices makeChoices()
    {
        TileChoices choices = { .width = SIZE, .height = SIZE };
        choices.joins.push_back({ .name = "ground", .first = { 0, 0 }, .corners = TilePlace{ 3, 0 } });
        return choices;
    }

    struct Drawn
    {
        Drawn()
        {
            REQUIRE(drawTiles().save(PICTURE));
            engine::FileChoices choices;
            choices.tiles = makeChoices();
            choices.pixelsPerMetre = (float)SIZE; // So that each is a metre
            REQUIRE(engine::writeText(CHOICES, choices.write().write(false)));
            core::resetFailedAsserts();
        }
        ~Drawn()
        {
            CHECK(core::getNumFailedAsserts() == 0);
            std::remove(PICTURE);
            std::remove(CHOICES);
        }
        Drawn(const Drawn&) = delete;
        Drawn& operator=(const Drawn&) = delete;
    };

    TileName read(const std::string& text)
    {
        const std::optional<TileName> name = TileName::read(text);
        INFO(text);
        REQUIRE(name.has_value());
        CHECK(name->write() == text);
        return *name;
    }

    void fill(PaintedTiles& tiles, TileCell from, TileCell to, const std::string& tile)
    {
        for (int y = from.y; y <= to.y; y++)
        {
            for (int x = from.x; x <= to.x; x++)
            {
                tiles.set({ x, y }, tile);
            }
        }
    }

    Tiles& addTiles(World& world, const PaintedTiles& cells, SeenFrom seenFrom = SeenFrom::SIDE)
    {
        Tiles& tiles = world.add("Ground").add<Tiles>();
        tiles.file = PICTURE;
        tiles.seenFrom = seenFrom;
        tiles.setCells(cells);
        return tiles;
    }

    Character& addPerson(World& world, Vector3 place, SeenFrom seenFrom = SeenFrom::SIDE)
    {
        GameObject& person = world.add("Person");
        person.setPosition(place);
        Character& character = person.add<Character>();
        character.seenFrom = seenFrom;
        character.height = 0.9f;
        character.radius = 0.3f;
        character.stepHeight = 0.2f;
        return character;
    }

    void run(World& world, float seconds)
    {
        const int steps = (int)std::lround(seconds / STEP);
        for (int i = 0; i < steps; i++)
        {
            world.fixedUpdate(STEP);
            world.update(STEP, 1.0f);
        }
    }
}

TEST_CASE("a tile has a name that stays the same when its picture grows, and what joins has one of its own")
{
    CHECK(read("A1").place == TilePlace{ 0, 0 });
    CHECK(read("C2").place == TilePlace{ 2, 1 });
    CHECK(read("Z9").place == TilePlace{ 25, 8 });
    CHECK(read("AA10").place == TilePlace{ 26, 9 });
    CHECK(read("BC120").place == TilePlace{ 54, 119 });
    CHECK(read("C2x").isFlippedX);
    CHECK(read("C2txy").isTurned);
    CHECK(read("ground").isJoin());
    CHECK(read("ground-2").join == "ground-2");
    for (const char* pWrong : { "", "C", "2", "C0", "c2!", "Ground", "C2z", "C2xxxx", "-a", "C 2" })
    {
        CHECK_FALSE(TileName::read(pWrong).has_value());
    }
    CHECK(TileName::tidy("Mossy Brick!") == "mossy-brick");
    CHECK(TileName::tidy("2nd ground") == "nd-ground");
    CHECK(TileName::tidy("!!").empty());
}

TEST_CASE("what a tile is to stand on can be written, and how a picture is cut into them")
{
    CHECK(TileShape::read("wall")->isBlock());
    CHECK(TileShape::read("platform")->isPlatform);
    CHECK_FALSE(TileShape::read("none")->isSolid);
    CHECK(TileShape::read("0.5 1")->left == 0.5f);
    CHECK(TileShape{ .isSolid = true, .left = 0.0f, .right = 0.25f }.write() == "0 0.25");
    for (const char* pWrong : { "", "0 0", "1", "0 2", "0 1 2", "high" })
    {
        CHECK_FALSE(TileShape::read(pWrong).has_value());
    }
    engine::FileChoices choices;
    choices.tiles = makeChoices();
    choices.tiles.spacing = 1;
    choices.tiles.shapes["G1"] = *TileShape::read("0 0.5");
    choices.tiles.shapes["ground"] = *TileShape::read("platform");
    choices.tiles.joins.push_back({ .name = "pole", .first = { 7, 2 }, .wide = 1 });
    CHECK(engine::FileChoices::readFrom(choices.write()).tiles == choices.tiles);
    CHECK_FALSE(engine::FileChoices::readFrom(engine::FileChoices().write()).tiles.isAny());
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("what a tile is to stand on is guessed from how it looks")
{
    TileSheet sheet;
    REQUIRE(sheet.read({ drawTiles() }, makeChoices()));
    CHECK(sheet.getColumns() == 8);
    CHECK(sheet.getRows() == 3);
    CHECK(sheet.getShape(read("B2")).write() == "wall");
    CHECK(sheet.getShape(read("F1")).write() == "platform");
    CHECK(sheet.getShape(read("G1")).write() == "0 1");
    CHECK(sheet.getShape(read("H1")).write() == "1 0");
    CHECK(sheet.getShape(read("F2")).write() == "none");
    CHECK(sheet.getShape(read("H3")).write() == "none");
    CHECK(sheet.getShape(read("ground")).write() == "wall");
    CHECK(sheet.getShape(read("G1x")).write() == "1 0"); // The other way round
    CHECK(sheet.getShape(read("G1y")).write() == "wall"); // Upside down there's no walking on it
    CHECK(sheet.getShape(read("G1t")).write() == "0 1"); // From corner to corner, that's the same
    CHECK_FALSE(sheet.has(read("I1")));
    CHECK_FALSE(sheet.has(read("brick")));
    CHECK(sheet.isDrawn({ 0, 0 }));
    CHECK_FALSE(sheet.isDrawn({ 7, 2 }));

    TileChoices chosen = makeChoices();
    chosen.shapes["F2"] = *TileShape::read("wall");
    chosen.shapes["ground"] = *TileShape::read("none");
    chosen.shapes["C3"] = *TileShape::read("wall");
    REQUIRE(sheet.read({ drawTiles() }, chosen));
    CHECK(sheet.getShape(read("F2x")).isBlock());
    CHECK(sheet.isShapeChosen(read("F2x")));
    CHECK_FALSE(sheet.isShapeChosen(read("F1")));
    CHECK(sheet.getShape(read("B2")).write() == "none"); // As the ground it's a part of
    CHECK(sheet.getShape(read("C3")).write() == "wall");

    Image low(16, 16, engine::BLANK);
    low.paste(Image(16, 8, RED), 0, 8);
    CHECK(TileSheet::guessShape(low).write() == "0.5 0.5");
    for (int x = 0; x < 16; x++)
    {
        low.paste(Image(1, x / 2 + 1, RED), x, 15 - x / 2);
    }
    CHECK(TileSheet::guessShape(Image(16, 16, engine::BLANK)).write() == "none");
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("something that joins has the right piece in each corner of each tile")
{
    TileSheet sheet;
    REQUIRE(sheet.read({ drawTiles() }, makeChoices()));
    PaintedTiles tiles;
    fill(tiles, { 0, 0 }, { 2, 2 }, "ground");
    const Image whole = engine::makeTilePicture(tiles, sheet, { { 0, 0 }, { 2, 2 } });
    REQUIRE(whole.getWidth() == SIZE * 3);
    const auto check = [](const Image& picture, int x, int y, Color color)
    {
        CAPTURE(x);
        CAPTURE(y);
        const Color found = picture.getPixel(x, y);
        CHECK((int)found.r == (int)color.r);
        CHECK((int)found.g == (int)color.g);
    };
    check(whole, 0, 0, getShade(0, 0));
    check(whole, SIZE + 1, 0, getShade(1, 0));
    check(whole, SIZE * 3 - 1, SIZE * 3 - 1, getShade(2, 2));
    check(whole, SIZE + 4, SIZE + 4, getShade(1, 1));
    // Without its top right tile, the middle one has a corner that goes inwards
    tiles.set({ 2, 2 }, "");
    const Image bitten = engine::makeTilePicture(tiles, sheet, { { 0, 0 }, { 2, 2 } });
    check(bitten, SIZE * 2 - 1, SIZE, getShade(3, 1)); // The one to the bottom left of the hole
    check(bitten, SIZE, SIZE, getShade(1, 1));
    CHECK((int)bitten.getPixel(SIZE * 3 - 1, 0).a == 0);
    // One by itself has all four outer corners
    PaintedTiles one;
    one.set({ 0, 0 }, "ground");
    const Image alone = engine::makeTilePicture(one, sheet, { { 0, 0 }, { 0, 0 } });
    check(alone, 0, 0, getShade(0, 0));
    check(alone, SIZE - 1, 0, getShade(2, 0));
    check(alone, 0, SIZE - 1, getShade(0, 2));
    check(alone, SIZE - 1, SIZE - 1, getShade(2, 2));
    CHECK(engine::findAround(tiles, sheet, { 0, 0 }) == (TileSheet::UP | TileSheet::RIGHT | TileSheet::UP_RIGHT));
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("ground joins to a slope where the two touch, and to nothing else")
{
    TileSheet sheet;
    REQUIRE(sheet.read({ drawTiles() }, makeChoices()));
    PaintedTiles tiles;
    fill(tiles, { 0, 0 }, { 2, 0 }, "ground");
    tiles.set({ 0, 1 }, "G1"); // Up to the right
    tiles.set({ 1, 1 }, "ground");
    CHECK(engine::findAround(tiles, sheet, { 0, 0 }) == (TileSheet::UP | TileSheet::RIGHT | TileSheet::UP_RIGHT));
    CHECK(engine::findAround(tiles, sheet, { 1, 1 }) == (TileSheet::DOWN | TileSheet::LEFT | TileSheet::DOWN_LEFT | TileSheet::DOWN_RIGHT));
    CHECK(engine::findAround(tiles, sheet, { 1, 0 }) == (TileSheet::UP | TileSheet::RIGHT | TileSheet::LEFT | TileSheet::UP_LEFT));
    CHECK(engine::findAround(tiles, sheet, { 0, 1 }) == 0);
    tiles.set({ 0, 1 }, "H1"); // Now its low side is beside the ground
    CHECK(engine::findAround(tiles, sheet, { 1, 1 }) == (TileSheet::DOWN | TileSheet::DOWN_LEFT | TileSheet::DOWN_RIGHT));
    tiles.set({ 0, 1 }, "B2"); // A wall of another kind
    CHECK(engine::findAround(tiles, sheet, { 0, 0 }) == (TileSheet::RIGHT | TileSheet::UP_RIGHT));
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("tiles are drawn flipped and turned, with their mesh the same way as their picture")
{
    TileSheet sheet;
    REQUIRE(sheet.read({ drawTiles() }, makeChoices()));
    PaintedTiles tiles;
    tiles.set({ 0, 0 }, "G1");
    tiles.set({ 1, 0 }, "G1x");
    tiles.set({ 2, 0 }, "G1y");
    tiles.set({ 3, 0 }, "F1t");
    const Image picture = engine::makeTilePicture(tiles, sheet, { { 0, 0 }, { 3, 0 } });
    CHECK((int)picture.getPixel(0, 0).a == 0);
    CHECK((int)picture.getPixel(SIZE - 1, 0).a == 255);
    CHECK((int)picture.getPixel(SIZE, 0).a == 255);
    CHECK((int)picture.getPixel(SIZE * 2 - 1, 0).a == 0);
    CHECK((int)picture.getPixel(SIZE * 2, SIZE - 1).a == 0);
    CHECK((int)picture.getPixel(SIZE * 3 - 1, SIZE - 1).a == 255);
    CHECK((int)picture.getPixel(SIZE * 3, SIZE - 1).a == 255); // A platform on its side
    CHECK((int)picture.getPixel(SIZE * 4 - 1, 0).a == 0);

    const engine::MeshData mesh = engine::makeTileMesh(tiles, sheet, { { 0, 0 }, { 3, 0 } });
    REQUIRE(mesh.positions.size() == 16);
    CHECK(mesh.indices.size() == 24);
    const engine::Rectangle part = sheet.findPart(read("G1"), 0);
    const engine::Vector2 size = sheet.getPictureSize();
    CHECK(mesh.texturePlaces[0].x * size.x == doctest::Approx(part.x));
    CHECK(mesh.texturePlaces[0].y * size.y == doctest::Approx(part.y + part.height));
    CHECK(mesh.texturePlaces[4].x * size.x == doctest::Approx(part.x + part.width)); // The flipped one's left
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("painted tiles are written in short rows, and read again as they were")
{
    PaintedTiles tiles;
    fill(tiles, { -3, 0 }, { 20, 0 }, "ground");
    tiles.set({ 4, 5 }, "C2x");
    tiles.set({ 6, 5 }, "C2x");
    tiles.set({ 0, 0 }, "");
    const core::Data data = tiles.write();
    CHECK(data.write(false) == R"({"0,5": ".*4 C2x . C2x", "-16,0": ".*13 ground*3", "0,0": ". ground*15", "16,0": "ground*5"})");
    CHECK(PaintedTiles::findProblem(data).empty());
    CHECK(PaintedTiles::read(data) == tiles);
    CHECK(tiles.getCount() == 25);
    CHECK(tiles.findArea()->lowest == TileCell{ -3, 0 });
    CHECK(tiles.findArea()->highest == TileCell{ 20, 5 });
    tiles.set({ 4, 5 }, "");
    tiles.set({ 6, 5 }, "");
    CHECK(tiles.findArea()->highest == TileCell{ 20, 0 });
    for (const char* pWrong : { R"(["a"])", R"({"3,0":"C2"})", R"({"0,0":"C2*17"})", R"({"0,0":"what?"})", R"({"0":"C2"})", R"({"0,0":4})" })
    {
        CAPTURE(pWrong);
        const core::Data wrong = core::Data::read(pWrong).getValue();
        CHECK_FALSE(PaintedTiles::findProblem(wrong).empty());
        CHECK(PaintedTiles::read(wrong).isEmpty());
    }
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("two people can paint different places of one level")
{
    const auto makeScene = [](const std::string& cells)
    {
        const std::string text = R"({"format":1,"objects":[{"id":"aaaaaaaaaaa1","name":"Ground","active":true,"position":[0.0,0.0,0.0],"turn":[0.0,0.0,0.0],"scale":[1.0,1.0,1.0],"components":[{"type":"Tiles","id":"aaaaaaaaaaa2","on":true,"values":{"file":"a.png","cells":{)" + cells + "}}}]}]}";
        const core::Result<core::Data> read = core::Data::read(text);
        REQUIRE(read.isOk());
        return read.getValue();
    };
    const auto merge = [&makeScene](const std::string& base, const std::string& here, const std::string& there) { return objects::mergeScenes({ makeScene(base), makeScene(here), makeScene(there), "main", "other" }, [](const std::string&) { return core::Data(); }); };
    const std::string base = R"("0,0":"ground*16","16,0":"ground*2")";
    const core::Data merged = merge(base, R"("0,1":"C2","0,0":"ground*16","16,0":"ground*2")", R"("0,0":"ground*16","16,0":"ground*9")");
    const core::Data& cells = merged.get("objects").at(0).get("components").at(0).get("values").get("cells");
    CHECK_FALSE(merged.has("conflicts"));
    CHECK(cells.get("0,1").getText() == "C2");
    CHECK(cells.get("16,0").getText() == "ground*9");
    CHECK(merge(base, R"("0,0":"C2","16,0":"ground*2")", R"("0,0":"C3","16,0":"ground*2")").get("conflicts").get("list").getCount() == 1);
    // One erased a row that the other left alone
    const core::Data erased = merge(base, base, R"("0,0":"ground*16")");
    CHECK_FALSE(erased.get("objects").at(0).get("components").at(0).get("values").get("cells").has("16,0"));
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("ground is as few pieces as will do")
{
    TileSheet sheet;
    REQUIRE(sheet.read({ drawTiles() }, makeChoices()));
    PaintedTiles tiles;
    fill(tiles, { 0, 0 }, { 9, 2 }, "ground");
    CHECK(engine::findTileGround(tiles, sheet, false).size() == 1);
    fill(tiles, { 2, 5 }, { 5, 5 }, "F1");
    tiles.set({ 10, 0 }, "H1");
    tiles.set({ 4, 3 }, "F2");
    const std::vector<engine::TileGround> ground = engine::findTileGround(tiles, sheet, false);
    REQUIRE(ground.size() == 3);
    CHECK(ground[0].isSlope());
    CHECK(ground[1].highest.y == 3.0f);
    CHECK(ground[1].highest.x == 10.0f);
    CHECK(ground[2].isPlatform);
    CHECK(ground[2].highest.y == 6.0f);
    CHECK(ground[2].lowest.y == 5.75f);
    for (const engine::TileGround& each : engine::findTileGround(tiles, sheet, true))
    {
        CHECK_FALSE(each.isSlope());
        CHECK_FALSE(each.isPlatform);
    }
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("someone walks along painted ground, up a slope, and against a wall")
{
    const Drawn drawn;
    World world;
    PaintedTiles cells;
    fill(cells, { -5, -2 }, { 12, -1 }, "ground");
    cells.set({ 3, 0 }, "G1");
    fill(cells, { 4, 0 }, { 8, 0 }, "ground");
    fill(cells, { 7, 1 }, { 8, 4 }, "ground");
    addTiles(world, cells);
    Character& person = addPerson(world, { 0.5f, 0.5f, 0.0f });
    world.start();
    run(world, 0.6f);
    CHECK(person.isOnGround());
    CHECK(person.getObject().getPosition().y == doctest::Approx(0.0f).epsilon(0.01).scale(1.0));
    person.walk({ 3.0f, 0.0f, 0.0f });
    run(world, 1.5f);
    CHECK(person.getObject().getPosition().y == doctest::Approx(1.0f).epsilon(0.02)); // On top of the slope
    run(world, 2.0f);
    CHECK(person.isOnGround());
    CHECK(person.getObject().getPosition().x == doctest::Approx(6.7f).epsilon(0.01));
    person.walk({ -3.0f, 0.0f, 0.0f });
    run(world, 2.0f);
    CHECK(person.getObject().getPosition().y == doctest::Approx(0.0f).epsilon(0.02).scale(1.0));
    CHECK(person.isOnGround());
    world.stop();
}

TEST_CASE("a platform is jumped up through, stood on, and dropped down from")
{
    const Drawn drawn;
    World world;
    PaintedTiles cells;
    fill(cells, { -5, -1 }, { 5, -1 }, "ground");
    fill(cells, { -2, 1 }, { 2, 1 }, "F1");
    addTiles(world, cells);
    Character& person = addPerson(world, { 0.5f, 0.1f, 0.0f });
    person.jumpHeight = 2.5f;
    world.start();
    run(world, 0.4f);
    CHECK(person.getObject().getPosition().y < 0.05f);
    CHECK_FALSE(person.dropDown()); // Ground isn't one
    person.jump();
    run(world, 1.5f);
    CHECK(person.isOnGround());
    CHECK(person.getObject().getPosition().y == doctest::Approx(2.0f).epsilon(0.01));
    person.walk({ 1.0f, 0.0f, 0.0f });
    run(world, 0.5f);
    CHECK(person.getObject().getPosition().y == doctest::Approx(2.0f).epsilon(0.01));
    person.walk({});
    CHECK(person.dropDown());
    run(world, 1.0f);
    CHECK(person.isOnGround());
    CHECK(person.getObject().getPosition().y == doctest::Approx(0.0f).epsilon(0.02).scale(1.0));
    // And up again, as it's only for that once
    person.jump();
    run(world, 1.5f);
    CHECK(person.getObject().getPosition().y == doctest::Approx(2.0f).epsilon(0.01));
    world.stop();
}

TEST_CASE("loose things come to rest on a platform from above, and go through it from below")
{
    const Drawn drawn;
    World world;
    PaintedTiles cells;
    fill(cells, { -2, 1 }, { 2, 1 }, "F1");
    addTiles(world, cells);
    const auto addBox = [&world](Vector3 place)
    {
        GameObject& box = world.add("Box");
        box.setPosition(place);
        Body& body = box.add<Body>();
        body.seenFrom = SeenFrom::SIDE;
        body.fits = false;
        body.size = { 0.5f, 0.5f, 0.5f };
        return &body;
    };
    const Body* pAbove = addBox({ -1.0f, 5.0f, 0.0f });
    Body* pBelow = addBox({ 1.0f, 0.0f, 0.0f });
    world.start();
    pBelow->setVelocity({ 0.0f, 9.0f, 0.0f });
    run(world, 0.5f);
    CHECK(pBelow->getObject().getPosition().y > 2.3f);
    run(world, 3.0f);
    CHECK(pAbove->getObject().getPosition().y == doctest::Approx(2.25f).epsilon(0.02));
    CHECK(pBelow->getObject().getPosition().y == doctest::Approx(2.25f).epsilon(0.02));
    world.stop();
}

TEST_CASE("from above, painted walls stop someone whichever way they go")
{
    const Drawn drawn;
    World world;
    PaintedTiles cells;
    fill(cells, { 2, -3 }, { 2, 3 }, "ground");
    fill(cells, { -3, 3 }, { 2, 3 }, "F1");
    addTiles(world, cells, SeenFrom::ABOVE);
    Character& person = addPerson(world, { 0.0f, 0.0f, 0.0f }, SeenFrom::ABOVE);
    world.start();
    person.walk({ 3.0f, 3.0f, 0.0f });
    run(world, 2.0f);
    CHECK(person.getObject().getPosition().x == doctest::Approx(1.7f).epsilon(0.02));
    CHECK(person.getObject().getPosition().y == doctest::Approx(2.4f).epsilon(0.02));
    world.stop();
}

TEST_CASE("painted ground can be changed while it's stood on, and moved with what's on it")
{
    const Drawn drawn;
    World world;
    PaintedTiles cells;
    fill(cells, { -3, -1 }, { 3, -1 }, "ground");
    Tiles& tiles = addTiles(world, cells);
    const Character& person = addPerson(world, { 0.5f, 0.0f, 0.0f });
    world.start();
    run(world, 0.3f);
    for (int i = 0; i < 50; i++)
    {
        tiles.getObject().setPosition({ 0.02f * (float)(i + 1), 0.01f * (float)(i + 1), 0.0f });
        run(world, STEP);
    }
    CHECK(person.isOnGround());
    CHECK(person.getObject().getPosition().x == doctest::Approx(1.5f).epsilon(0.05));
    CHECK(person.getObject().getPosition().y == doctest::Approx(0.5f).epsilon(0.05));
    const TileCell under = tiles.findCell(person.getObject().getPosition() - Vector3{ 0.0f, 0.3f, 0.0f });
    CHECK(under == TileCell{ 0, -1 });
    CHECK(engine::distance(tiles.findMiddle(under), { 1.5f, 0.0f, 0.0f }) < 0.01f);
    for (int x = -1; x <= 1; x++)
    {
        tiles.setTile({ x, -1 }, "");
    }
    run(world, 1.0f);
    CHECK_FALSE(person.isOnGround());
    CHECK(person.getObject().getPosition().y < -2.0f);
    world.stop();
    CHECK(world.getPhysics().colliders.empty());
}

TEST_CASE("a level that was painted on is as it was once it's rewound")
{
    const Drawn drawn;
    World world;
    PaintedTiles cells;
    fill(cells, { -3, -1 }, { 3, -1 }, "ground");
    Tiles& tiles = addTiles(world, cells);
    const Character& person = addPerson(world, { 0.5f, 0.0f, 0.0f });
    world.start();
    run(world, 0.3f);
    const objects::Moment before = world.keepMoment();
    for (int x = -3; x <= 3; x++)
    {
        tiles.setTile({ x, -1 }, "");
    }
    run(world, 0.5f);
    CHECK(person.getObject().getPosition().y < -0.5f);
    world.goTo(before);
    CHECK(tiles.getCells() == cells);
    run(world, 0.5f);
    CHECK(person.isOnGround());
    CHECK(person.getObject().getPosition().y == doctest::Approx(0.0f).epsilon(0.02).scale(1.0));
    world.stop();
}

TEST_CASE("a layer of tiles is found where it's painted, and is behind sprites of the same layer")
{
    const Drawn drawn;
    World world;
    PaintedTiles cells;
    fill(cells, { 1, 1 }, { 2, 1 }, "ground");
    Tiles& tiles = addTiles(world, cells);
    engine::Box box;
    REQUIRE(tiles.findBox(box));
    CHECK(box.lowest.x == 1.0f);
    CHECK(box.highest.x == 3.0f);
    CHECK(box.highest.y == 2.0f);
    const engine::Ray ray = { { 1.5f, 1.5f, 5.0f }, { 0.0f, 0.0f, -1.0f } };
    CHECK(tiles.castRay(ray).isHit);
    CHECK(tiles.castRay(ray).distance == doctest::Approx(5.0f));
    CHECK_FALSE(tiles.castRay({ { 0.5f, 1.5f, 5.0f }, { 0.0f, 0.0f, -1.0f } }).isHit);
    CHECK_FALSE(tiles.castRay({ { 1.5f, 1.5f, 5.0f }, { 0.0f, 0.0f, 1.0f } }).isHit);
    CHECK(*tiles.findCell(engine::Ray{ { -0.5f, 0.5f, 5.0f }, { 0.0f, 0.0f, -1.0f } }) == TileCell{ -1, 0 });

    const core::Data saved = world.save();
    World other;
    REQUIRE(other.load(saved).isOk());
    CHECK(other.findComponent<Tiles>()->getCells() == cells);
    // A sprite of the same layer is over it whichever was made first
    const objects::FlatOrder order = tiles.findOrder({ 0.0f, 0.0f, -1.0f });
    CHECK(order.isBefore({ .layer = 0, .foot = 1.0e9f }));
    CHECK_FALSE(order.isBefore({ .layer = -1, .foot = 1.0e9f }));
}
