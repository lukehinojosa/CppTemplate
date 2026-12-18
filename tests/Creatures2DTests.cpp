#include <cmath>
#include <string>
#include <vector>

#include <doctest/doctest.h>

#include <creatures/Animals.h>
#include <creatures2d/Creature.h>
#include <creatures2d/Points.h>
#include <creatures2d/Soft.h>
#include <creatures2d/Tiles.h>
#include <creatures2d/Ways.h>
#include <engine/Tilemap.h>

using engine::Vector2;

namespace
{
    constexpr float STEP = 1.0f / 60.0f;
    constexpr int TILE = 16;
    constexpr float GRAVITY = 628.0f;

    // '#' a block, '-' a platform, '/' a slope up to the right and '\' one down, '|' a pole and '=' a bar
    engine::Tilemap makeMap(const std::vector<std::string>& rows)
    {
        engine::Tilemap map((int)rows.front().size(), (int)rows.size(), TILE, TILE);
        engine::TileSet set;
        set.count = 6;
        set.columns = 6;
        set.infos.resize(6);
        set.infos[0].shape.isSolid = true;
        set.infos[1].shape.isPlatform = true;
        set.infos[2].shape = { true, false, 0.0f, 1.0f };
        set.infos[3].shape = { true, false, 1.0f, 0.0f };
        set.infos[4].shape.pole = engine::Pole::UP;
        set.infos[5].shape.pole = engine::Pole::ACROSS;
        (void)map.addTileSet(set, engine::Image());
        const int layer = map.addLayer("rock");
        const std::string letters = ".#-/\\|=";
        for (int y = 0; y < map.getHeight(); y++)
        {
            for (int x = 0; x < map.getWidth(); x++)
            {
                const std::size_t letter = letters.find(rows[(std::size_t)y][(std::size_t)x]);
                map.setTile(layer, x, y, { (std::uint32_t)(letter == std::string::npos ? 0 : letter) });
            }
        }
        return map;
    }

    // Walled round, with its floor's top at row 14
    std::vector<std::string> makeRoom(int width = 60)
    {
        std::vector<std::string> rows(16, std::string((std::size_t)width, '.'));
        for (std::size_t y = 0; y < rows.size(); y++)
        {
            rows[y].front() = '#';
            rows[y].back() = '#';
            rows[y] = y == 0 || y >= 14 ? std::string((std::size_t)width, '#') : rows[y];
        }
        return rows;
    }

    constexpr float FLOOR = 14.0f * TILE;

    // With its hips this many tiles up, as in the example
    creatures2d::Creature makeAnimal(const std::string& name, Vector2 feet, float hips)
    {
        const creatures::Design design = creatures::makeAnimal(name);
        return creatures2d::Creature(design, hips * (float)TILE / design.getHipHeight(), feet, GRAVITY);
    }

    void run(creatures2d::Creature& creature, const engine::Tilemap& map, float seconds)
    {
        const creatures2d::PhysicsSettings settings;
        for (int i = 0; i < (int)(seconds / STEP); i++)
        {
            creature.update(map, settings, STEP);
        }
    }

    bool isAllFree(const creatures2d::Creature& creature, const engine::Tilemap& map)
    {
        for (const creatures2d::Point& point : creature.getPoints().points)
        {
            if (creatures2d::isSolidAt(map, point.at))
            {
                return false;
            }
        }
        return true;
    }

    float findHips(const std::string& name)
    {
        return name == "person" || name == "horse" || name == "centaur" ? 2.3f : name == "ant" || name == "centipede" || name == "lizard" ? 0.45f : 1.2f;
    }
}

TEST_CASE("A point thrown hard at a thin wall never comes out the far side")
{
    std::vector<std::string> rows = makeRoom();
    for (std::size_t y = 1; y < 14; y++)
    {
        rows[y][30] = '#';
    }
    const engine::Tilemap map = makeMap(rows);
    creatures2d::Points points;
    points.reserve(1, 0);
    creatures2d::Point point;
    point.at = { 20.0f * TILE, 8.0f * TILE };
    point.before = point.at;
    point.radius = 2.0f;
    (void)points.add(point);
    points.setSpeed(0, { 6000.0f, 0.0f }, STEP);
    const creatures2d::PhysicsSettings settings;
    for (int i = 0; i < 60; i++)
    {
        points.step(&map, settings, STEP);
    }
    CHECK(points.points[0].at.x < 30.0f * TILE);
}

TEST_CASE("A hanging chain settles straight down under where it's pinned")
{
    const engine::Tilemap map = makeMap(makeRoom());
    creatures2d::Points points;
    points.reserve(8, 8);
    for (int i = 0; i < 8; i++)
    {
        creatures2d::Point point;
        point.at = { 20.0f * TILE + (float)i * 6.0f, 3.0f * TILE };
        point.before = point.at;
        point.radius = 1.0f;
        (void)points.add(point);
        if (i > 0)
        {
            points.link(i - 1, i, 1.0f);
        }
    }
    points.pins.push_back({ 0, points.points[0].at, 1.0f });
    const creatures2d::PhysicsSettings settings;
    for (int i = 0; i < 600; i++)
    {
        points.step(&map, settings, STEP);
    }
    const Vector2 end = points.points.back().at;
    CHECK(std::abs(end.x - 20.0f * TILE) < 3.0f);
    CHECK(end.y == doctest::Approx(3.0f * TILE + 42.0f).epsilon(0.05));
}

TEST_CASE("Every animal stands up on its own feet, the right way up and nowhere inside the rock")
{
    const engine::Tilemap map = makeMap(makeRoom());
    for (const std::string& name : creatures::getAnimalNames())
    {
        CAPTURE(name);
        creatures2d::Creature creature = makeAnimal(name, { 20.0f * TILE, FLOOR }, findHips(name));
        const float start = creature.getMiddle().x;
        run(creature, map, 3.0f);
        CHECK(creature.getGrip() >= 0.75f);
        CHECK(!creature.isInAir());
        CHECK(creature.getUp().y < -0.95f);
        const float height = FLOOR - creature.getMiddle().y;
        CHECK(height > creature.getHipHeight() * 0.4f);
        CHECK(height < creature.getHipHeight() * 2.5f);
        CHECK(std::abs(creature.getMiddle().x - start) < creature.getHipHeight());
        CHECK(isAllFree(creature, map));
    }
}

TEST_CASE("Every animal walks both ways along the floor without falling over")
{
    const engine::Tilemap map = makeMap(makeRoom());
    for (const std::string& name : creatures::getAnimalNames())
    {
        for (const float way : { 1.0f, -1.0f })
        {
            CAPTURE(name);
            CAPTURE(way);
            creatures2d::Creature creature = makeAnimal(name, { 30.0f * TILE, FLOOR }, findHips(name));
            run(creature, map, 0.5f);
            const float start = creature.getMiddle().x;
            creature.setGoal({ way, 0.0f }, 0.45f);
            run(creature, map, 3.0f);
            const float gone = (creature.getMiddle().x - start) * way;
            CHECK(gone > creature.getHipHeight());
            CHECK((creature.getFacing() == (int)way || creature.isSideways()));
            CHECK(creature.getUp().y < -0.95f);
            CHECK(!creature.isInAir());
            CHECK(isAllFree(creature, map));
        }
    }
}

TEST_CASE("Climbers go up the wall of a pit and over its edge")
{
    std::vector<std::string> rows = makeRoom();
    for (std::size_t y = 12; y < 14; y++)
    {
        rows[y] = "#" + std::string(15, '#') + std::string(4, '.') + std::string(40, '#');
    }
    const engine::Tilemap map = makeMap(rows);
    for (const std::string name : { "lizard", "spider", "ant" })
    {
        CAPTURE(name);
        creatures2d::Creature creature = makeAnimal(name, { 17.0f * TILE, FLOOR }, 0.45f);
        creature.setGoal({ 1.0f, 0.0f }, 0.45f);
        run(creature, map, 8.0f);
        CHECK(creature.getMiddle().x > 21.0f * TILE);
        CHECK(creature.getMiddle().y < 12.0f * TILE);
        CHECK(isAllFree(creature, map));
    }
}

TEST_CASE("A person climbs a pole hand over hand, and steps up onto a ledge at their waist")
{
    std::vector<std::string> rows = makeRoom();
    for (std::size_t y = 2; y < 14; y++)
    {
        rows[y][20] = '|';
    }
    const engine::Tilemap poleMap = makeMap(rows);
    creatures2d::Creature climber = makeAnimal("person", { 20.0f * TILE, FLOOR }, 2.3f);
    climber.setGoal({ 0.0f, -1.0f }, 0.45f);
    run(climber, poleMap, 3.0f);
    CHECK(climber.getMiddle().y < FLOOR - 6.0f * TILE);

    rows = makeRoom();
    for (std::size_t y = 12; y < 14; y++)
    {
        rows[y].replace(22, 37, std::string(37, '#'));
    }
    const engine::Tilemap ledgeMap = makeMap(rows);
    creatures2d::Creature walker = makeAnimal("person", { 20.0f * TILE, FLOOR }, 2.3f);
    walker.setGoal({ 1.0f, 0.0f }, 0.45f);
    run(walker, ledgeMap, 4.0f);
    CHECK(walker.getMiddle().x > 26.0f * TILE);
    CHECK(FLOOR - 2.0f * TILE - walker.getMiddle().y > walker.getHipHeight() * 0.5f);
}

TEST_CASE("Gone limp it slumps to the floor, then gets up again by itself")
{
    const engine::Tilemap map = makeMap(makeRoom());
    for (const std::string name : { "dog", "person", "spider" })
    {
        CAPTURE(name);
        creatures2d::Creature creature = makeAnimal(name, { 20.0f * TILE, FLOOR }, findHips(name));
        run(creature, map, 1.0f);
        const float standing = FLOOR - creature.getMiddle().y;
        creature.setLimp(true);
        run(creature, map, 2.0f);
        CHECK(creature.isLimp());
        CHECK(FLOOR - creature.getMiddle().y < standing * 0.8f);
        creature.setLimp(false);
        run(creature, map, 3.0f);
        CHECK(FLOOR - creature.getMiddle().y > standing * 0.8f);
        CHECK(creature.getGrip() >= 0.75f);
        CHECK(isAllFree(creature, map));
    }
}

TEST_CASE("A jump leaves the floor and lands back on its feet")
{
    const engine::Tilemap map = makeMap(makeRoom());
    creatures2d::Creature dog = makeAnimal("dog", { 20.0f * TILE, FLOOR }, 1.2f);
    run(dog, map, 1.0f);
    const float standing = dog.getMiddle().y;
    dog.jump({ 0.0f, -1.0f });
    float highest = standing;
    bool wasInAir = false;
    const creatures2d::PhysicsSettings settings;
    for (int i = 0; i < 90; i++)
    {
        dog.update(map, settings, STEP);
        highest = std::min(highest, dog.getMiddle().y);
        wasInAir = wasInAir || dog.isInAir();
    }
    CHECK(wasInAir);
    CHECK(standing - highest > dog.getHipHeight());
    run(dog, map, 2.0f);
    CHECK(!dog.isInAir());
    CHECK(dog.getGrip() >= 0.75f);
    CHECK(dog.getUp().y < -0.95f);
}

TEST_CASE("Asked to go back the other way, it turns round and goes")
{
    const engine::Tilemap map = makeMap(makeRoom());
    creatures2d::Creature cat = makeAnimal("cat", { 30.0f * TILE, FLOOR }, 1.2f);
    cat.setGoal({ 1.0f, 0.0f }, 0.45f);
    run(cat, map, 2.0f);
    CHECK(cat.getFacing() == 1);
    const float turnedAt = cat.getMiddle().x;
    cat.setGoal({ -1.0f, 0.0f }, 0.45f);
    run(cat, map, 3.0f);
    CHECK(cat.getFacing() == -1);
    CHECK(cat.getMiddle().x < turnedAt - cat.getHipHeight());
    CHECK(cat.getUp().y < -0.95f);
}

TEST_CASE("Ways squeeze small bodies through a low tunnel that a big one has to go without")
{
    std::vector<std::string> rows = makeRoom();
    for (std::size_t y = 1; y < 13; y++)
    {
        rows[y].replace(25, 10, std::string(10, '#'));
    }
    const engine::Tilemap map = makeMap(rows);
    const Vector2 from = { 10.0f * TILE, FLOOR - 1.0f };
    const Vector2 to = { 50.0f * TILE, FLOOR - 1.0f };
    std::vector<creatures2d::WayPoint> path;
    path.reserve(256);

    creatures2d::Creature ant = makeAnimal("ant", { 10.0f * TILE, FLOOR }, 0.45f);
    creatures2d::Ways small;
    small.build(map, ant.getAbilities());
    REQUIRE(small.find(from, to, path));
    CHECK(path.size() > 1);
    CHECK(path.back().at.x == doctest::Approx(to.x).epsilon(0.05));

    creatures2d::Creature horse = makeAnimal("horse", { 10.0f * TILE, FLOOR }, 2.3f);
    creatures2d::Ways big;
    big.build(map, horse.getAbilities());
    CHECK(!big.find(from, to, path));
}

TEST_CASE("A blob keeps its size as it lands, and splits into two halves")
{
    const engine::Tilemap map = makeMap(makeRoom());
    creatures2d::Blob blob({ 20.0f * TILE, 6.0f * TILE }, 10.0f);
    const creatures2d::PhysicsSettings settings;
    for (int i = 0; i < 180; i++)
    {
        blob.update(map, settings, STEP);
    }
    CHECK(blob.getMiddle().y > FLOOR - 14.0f);
    CHECK(blob.getMiddle().y < FLOOR);
    creatures2d::Blob other = blob.split({ 1.0f, 0.0f });
    CHECK(blob.getRadius() == doctest::Approx(10.0f / std::sqrt(2.0f)));
    CHECK(other.getRadius() == doctest::Approx(blob.getRadius()));
    for (int i = 0; i < 120; i++)
    {
        blob.update(map, settings, STEP);
        other.update(map, settings, STEP);
    }
    CHECK(other.getMiddle().x > blob.getMiddle().x);
}

TEST_CASE("A person hangs from a bar and goes along it hand over hand")
{
    std::vector<std::string> rows = makeRoom();
    rows[9].replace(15, 12, std::string(12, '='));
    const engine::Tilemap map = makeMap(rows);
    creatures2d::Creature person = makeAnimal("person", { 20.0f * TILE, FLOOR }, 2.3f);
    person.setGoal({ 0.0f, -1.0f }, 0.45f);
    run(person, map, 2.0f);
    const auto countHands = [&person]() {
        int hands = 0;
        for (const creatures2d::Limb& limb : person.getLimbs())
        {
            hands += limb.kind == creatures::LimbKind::ARM && limb.isHolding && limb.hold.pole == engine::Pole::ACROSS ? 1 : 0;
        }
        return hands;
    };
    CHECK(countHands() >= 1);
    const Vector2 hanging = person.getMiddle();
    person.setGoal({ 1.0f, -1.0f }, 0.45f);
    run(person, map, 1.5f);
    CHECK(countHands() >= 1);
    CHECK(person.getMiddle().x > hanging.x + 2.0f * TILE);
    CHECK(std::abs(person.getMiddle().y - hanging.y) < 6.0f);
}
