#include <doctest/doctest.h>

#include <cmath>
#include <cstdio>
#include <fstream>
#include <string>
#include <vector>

#include <engine/FollowCamera2D.h>
#include <engine/SpriteSheet.h>
#include <engine/Storage.h>
#include <engine/TileMover.h>
#include <engine/Tilemap.h>

using engine::Vector2;

namespace
{
    void write(const std::string& path, const std::string& text)
    {
        std::ofstream file(path, std::ios::binary);
        file << text;
    }

    // 1 is a block, 2 a platform, 3 a slope up to the right, 4 one down to the right, and 5 nothing much
    engine::Tilemap makeMap(const std::vector<std::string>& rows)
    {
        engine::Tilemap map((int)rows.front().size(), (int)rows.size(), 16, 16);
        engine::TileSet set;
        set.count = 8;
        set.columns = 8;
        set.infos.resize(8);
        set.infos[0].shape.isSolid = true;
        set.infos[1].shape.isPlatform = true;
        set.infos[2].shape = { true, false, 0.0f, 1.0f };
        set.infos[3].shape = { true, false, 1.0f, 0.0f };
        map.addTileSet(set, engine::Image());
        const int layer = map.addLayer("ground");
        const std::string letters = ".#-/\\o";
        for (int y = 0; y < map.getHeight(); y++)
        {
            for (int x = 0; x < map.getWidth(); x++)
            {
                map.setTile(layer, x, y, { (std::uint32_t)letters.find(rows[(std::size_t)y][(std::size_t)x]) });
            }
        }
        return map;
    }

    void fall(engine::TileMover& mover, const engine::Tilemap& map, float speed, int steps)
    {
        for (int i = 0; i < steps; i++)
        {
            mover.velocity.x = speed;
            mover.velocity.y += 900.0f / 60.0f;
            mover.move(map, 1.0f / 60.0f);
        }
    }
}

TEST_CASE("Maps from Tiled are read with their layers, tiles and objects")
{
    write("test_tiles.tsj", R"({"name":"things","tilewidth":16,"tileheight":16,"columns":4,"tilecount":8,"image":"missing.png","tiles":[
        {"id":0,"properties":[{"name":"solid","type":"bool","value":true}]},
        {"id":1,"properties":[{"name":"slope","type":"string","value":"0 0.5"}]},
        {"id":2,"animation":[{"tileid":2,"duration":100},{"tileid":3,"duration":300}]}]})");
    write("test_map.tmj", R"({"orientation":"orthogonal","width":3,"height":2,"tilewidth":16,"tileheight":16,"backgroundcolor":"#102030",
        "properties":[{"name":"music","type":"string","value":"cave"}],
        "tilesets":[{"firstgid":1,"source":"test_tiles.tsj"}],
        "layers":[
         {"type":"group","name":"all","offsetx":4,"opacity":0.5,"layers":[
          {"type":"tilelayer","name":"back","width":3,"height":2,"parallaxx":0.5,"data":[0,0,0,3,3,3]}]},
         {"type":"tilelayer","name":"ground","width":3,"height":2,"data":[0,2147483650,0,1,1,0]},
         {"type":"objectgroup","name":"things","objects":[
          {"name":"start","class":"spawn","x":8,"y":16,"width":0,"height":0,"point":true,"properties":[{"name":"lives","type":"int","value":3}]},
          {"name":"coin","type":"coin","gid":3,"x":32,"y":32,"width":16,"height":16},
          {"name":"way","x":10,"y":10,"polyline":[{"x":0,"y":0},{"x":5,"y":7}]}]}]})");
    engine::Tilemap map;
    REQUIRE(map.read("test_map.tmj"));
    CHECK(map.getWidth() == 3);
    CHECK(map.getProperties().get("music").getText() == "cave");
    CHECK(map.getBackground().b == 0x30);
    REQUIRE(map.getLayerCount() == 2);
    CHECK(map.findLayer("ground") == 1);
    CHECK(map.getLayer(0).offset.x == 4.0f);
    CHECK(map.getLayer(0).parallax.x == 0.5f);
    CHECK(map.getLayer(0).tint.a == 127);

    CHECK(map.getShape(0, 1).isBlock());
    CHECK_FALSE(map.getShape(2, 1).isSolid);
    // A slope the other way round
    CHECK(map.getShape(1, 0).isSlope());
    CHECK(map.getShape(1, 0).left == 0.5f);
    CHECK(map.getShape(1, 0).right == 0.0f);
    CHECK_FALSE(map.getShape(-1, 5).isSolid);

    REQUIRE(map.getObjects().size() == 3);
    const engine::MapObject* pStart = map.findObject("start");
    REQUIRE(pStart != nullptr);
    CHECK(pStart->kind == "spawn");
    CHECK(pStart->properties.get("lives").getWhole() == 3);
    REQUIRE(map.findKind("coin").size() == 1);
    CHECK(map.findKind("coin")[0]->area.y == 16.0f); // Tiled places pictures by their bottom
    CHECK(map.findObject("way")->points[1].y == 17.0f);
    CHECK(map.findObject("nobody") == nullptr);
    std::remove("test_tiles.tsj");
    std::remove("test_map.tmj");
}

TEST_CASE("Maps without edges, and files that make no sense")
{
    write("test_map.tmj", R"({"orientation":"orthogonal","infinite":true,"width":30,"height":20,"tilewidth":8,"tileheight":8,"layers":[
        {"type":"tilelayer","name":"ground","chunks":[
         {"x":-2,"y":0,"width":2,"height":1,"data":[7,8]},{"x":0,"y":1,"width":2,"height":1,"data":[9,0]}]},
        {"type":"objectgroup","objects":[{"name":"start","x":0,"y":0,"width":0,"height":0}]}]})");
    engine::Tilemap map;
    REQUIRE(map.read("test_map.tmj"));
    CHECK(map.getWidth() == 4);
    CHECK(map.getHeight() == 2);
    CHECK(map.getTile(0, 0, 0).getNumber() == 7);
    CHECK(map.getTile(0, 2, 1).getNumber() == 9);
    CHECK(map.findObject("start")->area.x == 16.0f);
    write("test_map.tmj", "{ \"width\": ");
    CHECK_FALSE(map.read("test_map.tmj"));
    CHECK(map.getWidth() == 0);
    CHECK_FALSE(map.read("not_there.tmj"));
    std::remove("test_map.tmj");
}

TEST_CASE("Solid tiles join into few rectangles, and into a grid for paths")
{
    const engine::Tilemap map = makeMap({ "#..#", "####", "####", "...#" });
    const std::vector<engine::Rectangle> areas = map.findSolidAreas();
    CHECK(areas.size() <= 4);
    float size = 0.0f;
    for (const engine::Rectangle& area : areas)
    {
        size += area.width * area.height;
    }
    CHECK(size == 11.0f * 256.0f);
    const ai::GridMap grid = map.makeGridMap();
    CHECK(grid.isWalkable({ 1, 0 }));
    CHECK_FALSE(grid.isWalkable({ 1, 1 }));
}

TEST_CASE("Tiles change to match their neighbours")
{
    engine::Tilemap map = makeMap({ ".....", ".###.", "..#..", "....." });
    for (int y = 0; y < 4; y++)
    {
        for (int x = 0; x < 5; x++)
        {
            map.setTile(0, x, y, { map.getTile(0, x, y).isEmpty() ? 0u : 100u });
        }
    }
    map.matchEdges(0, 100);
    CHECK(map.getTile(0, 1, 1).getNumber() == 102); // Only one to its right
    CHECK(map.getTile(0, 2, 1).getNumber() == 114);
    CHECK(map.getTile(0, 3, 1).getNumber() == 108);
    CHECK(map.getTile(0, 2, 2).getNumber() == 101);
    CHECK(map.getTile(0, 0, 0).isEmpty());
}

TEST_CASE("Walking stops at walls and falls land on the ground")
{
    const engine::Tilemap map = makeMap({ "#......#", "#......#", "#......#", "#......#", "########" });
    engine::TileMover mover;
    mover.position = { 64.0f, 30.0f };
    fall(mover, map, 0.0f, 60);
    CHECK(mover.isOnGround());
    CHECK(mover.position.y == 64.0f);
    CHECK(mover.velocity.y == 0.0f);
    fall(mover, map, 100.0f, 120);
    CHECK(mover.position.x == doctest::Approx(7 * 16 - 5));
    CHECK(mover.getWall() == 1);
    CHECK(mover.isOnGround());
    fall(mover, map, -4000.0f, 10); // Too fast to see the wall without being careful
    CHECK(mover.position.x == doctest::Approx(16 + 5));
    mover.velocity.y = -2000.0f;
    mover.move(map, 1.0f / 60.0f);
    mover.velocity.y = -2000.0f;
    mover.move(map, 1.0f / 60.0f);
    CHECK_FALSE(mover.isOnGround());
}

TEST_CASE("Platforms are landed on from above, and jumped or dropped through")
{
    const engine::Tilemap map = makeMap({ "......", "......", "......", ".----.", "......", "......", "######" });
    engine::TileMover mover;
    mover.position = { 48.0f, 96.0f };
    fall(mover, map, 0.0f, 2);
    REQUIRE(mover.isOnGround());
    mover.velocity.y = -420.0f;
    float highest = mover.position.y;
    for (int i = 0; i < 90; i++)
    {
        fall(mover, map, 0.0f, 1);
        highest = std::min(highest, mover.position.y);
    }
    CHECK(highest < 10.0f);
    CHECK(mover.position.y == 48.0f);
    mover.isDroppingThrough = true;
    fall(mover, map, 0.0f, 3);
    mover.isDroppingThrough = false;
    fall(mover, map, 0.0f, 60);
    CHECK(mover.position.y == 96.0f);
}

TEST_CASE("Slopes are walked up, over and down again without leaving the ground")
{
    const engine::Tilemap map = makeMap({ "............", "............", "..../##\\....", ".../####\\...", "############" });
    for (const float speed : { 60.0f, 180.0f })
    {
        engine::TileMover mover;
        mover.position = { 20.0f, 64.0f };
        fall(mover, map, 0.0f, 2);
        float highest = mover.position.y;
        for (int i = 0; i < 400 && mover.position.x < 170.0f; i++)
        {
            fall(mover, map, speed, 1);
            CAPTURE(mover.position.x);
            CHECK(mover.isOnGround());
            CHECK(mover.getWall() == 0);
            highest = std::min(highest, mover.position.y);
        }
        CHECK(mover.position.x >= 170.0f);
        CHECK(highest == 32.0f);
        CHECK(mover.position.y == 64.0f);
    }
}

TEST_CASE("The 2D camera follows, stays inside the map and keeps to whole pixels")
{
    engine::FollowCamera2D camera;
    camera.size = { 100.0f, 60.0f };
    camera.bounds = { 0.0f, 0.0f, 400.0f, 50.0f };
    camera.update({ 10.0f, 10.0f }, 0.016f);
    CHECK(camera.getSeen().x == 0.0f);
    CHECK(camera.getSeen().y == -5.0f); // Too low to fill the view, so it's in the middle
    // Small moves change nothing
    camera.update({ 200.0f, 10.0f }, 0.016f);
    camera.reset();
    camera.update({ 200.0f, 10.0f }, 0.016f);
    CHECK(camera.getSeen().x == 150.0f);
    camera.update({ 205.0f, 10.0f }, 1000.0f);
    CHECK(camera.getSeen().x == 150.0f);
    for (int i = 0; i < 300; i++)
    {
        camera.update({ 300.3f, 10.0f }, 0.016f);
        CHECK(camera.getSeen().x == std::round(camera.getSeen().x));
    }
    CHECK(camera.getSeen().x == doctest::Approx(238.0f).epsilon(0.01));
    const Vector2 back = camera.toWorld(camera.toScreen({ 260.0f, 20.0f }));
    CHECK(back.x == doctest::Approx(260.0f));
    for (int i = 0; i < 300; i++)
    {
        camera.shake.add(0.5f);
        camera.update({ 399.0f, 10.0f }, 0.016f);
        CHECK(camera.getSeen().x <= 300.0f);
    }
}

TEST_CASE("Sprite sheets from Aseprite play their tags")
{
    engine::Image picture(20, 10, engine::WHITE);
    REQUIRE(picture.save("test_sprites.png"));
    write("test_sprites.json", R"({"frames":{
        "a 0":{"frame":{"x":0,"y":0,"w":8,"h":10},"spriteSourceSize":{"x":1,"y":0,"w":8,"h":10},"sourceSize":{"w":10,"h":10},"duration":100},
        "a 1":{"frame":{"x":8,"y":0,"w":10,"h":10},"spriteSourceSize":{"x":0,"y":0,"w":10,"h":10},"sourceSize":{"w":10,"h":10},"duration":200},
        "a 2":{"frame":{"x":8,"y":0,"w":10,"h":10},"spriteSourceSize":{"x":0,"y":0,"w":10,"h":10},"sourceSize":{"w":10,"h":10},"duration":100}},
        "meta":{"image":"test_sprites.png","frameTags":[{"name":"walk","from":0,"to":2,"direction":"pingpong"},{"name":"die","from":1,"to":2,"direction":"forward"}]}})");
    engine::SpriteSheet sheet;
    REQUIRE(sheet.read("test_sprites.json"));
    CHECK(sheet.getFrameCount() == 3);
    CHECK(sheet.getSize().x == 10.0f);
    CHECK(sheet.getMotion(0).frames == std::vector<int>{ 0, 1, 2, 1 });

    engine::SpritePlayer player(sheet);
    player.play("walk");
    player.update(0.15);
    CHECK(player.getStep() == 1);
    CHECK(player.hasReached(1));
    player.update(0.1);
    CHECK(player.getStep() == 1);
    CHECK_FALSE(player.hasReached(1));
    player.update(0.2);
    CHECK(player.getStep() == 3);
    player.play("die", engine::Playback::ONCE);
    player.update(0.5);
    CHECK(player.isFinished());
    CHECK(player.getStep() == 1);
    std::remove("test_sprites.png");
    std::remove("test_sprites.json");
}

TEST_CASE("Files beside others are found")
{
    CHECK(engine::findBeside("assets/maps/cave.tmj", "../tiles/rock.png") == "assets/tiles/rock.png");
    CHECK(engine::findBeside("cave.tmj", "rock.png") == "rock.png");
}
