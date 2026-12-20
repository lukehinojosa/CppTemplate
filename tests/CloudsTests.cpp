#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <span>
#include <vector>

#include <doctest/doctest.h>

#include <engine/Clouds.h>
#include <engine/Quality.h>
#include <engine/View.h>
#include <engine/Wind.h>

#include "../libs/engine/src/CloudDome.h"
#include "../libs/engine/src/CloudFronts.h"
#include "../libs/engine/src/CloudGrid.h"
#include "../libs/engine/src/CloudNoise.h"
#include "../libs/engine/src/CloudPuffs.h"
#include "../libs/engine/src/CloudShapes.h"

using engine::Clouds;
using engine::Vector3;

namespace
{
    constexpr float FULL_SQUARE = 2600.0f * 21.0f; // How far apart the same cloud would come again without larger weather, in metres
    constexpr float FAR_AWAY = FULL_SQUARE * 83.0f; // Far enough for every sort of weather

    engine::Wind makeWind(float speed)
    {
        engine::Wind wind;
        wind.direction = { 1.0f, 0.0f, 0.0f };
        wind.speed = speed;
        return wind;
    }

    Clouds makeClouds(float cover)
    {
        Clouds clouds;
        clouds.layers = { engine::makeHeapClouds(cover) };
        return clouds;
    }

    // How much of the sky has more cloud than not
    float measure(const Clouds& clouds, float across = FAR_AWAY)
    {
        constexpr int ACROSS = 72;
        int covered = 0;
        for (int i = 0; i < ACROSS * ACROSS; i++)
        {
            const Vector3 place = { (float)(i % ACROSS) / ACROSS * across, 0.0f, (float)(i / ACROSS) / ACROSS * across };
            covered += clouds.getAmount(0, place) > 0.5f ? 1 : 0;
        }
        return (float)covered / (float)(ACROSS * ACROSS);
    }

    // How unlike two skies are, from 0 to 1
    float compare(const Clouds& one, const Clouds& other, Vector3 moved = {})
    {
        constexpr int PLACES = 500;
        float total = 0.0f;
        for (int i = 0; i < PLACES; i++)
        {
            const Vector3 place = { (float)i * 731.0f, 0.0f, (float)i * 417.0f };
            total += std::abs(one.getAmount(0, place) - other.getAmount(0, place + moved));
        }
        return total / (float)PLACES;
    }
}

TEST_CASE("Clouds cover as much of the sky as they're asked to, however long they go on")
{
    const engine::Wind wind = makeWind(0.0f);
    for (const float cover : { 0.15f, 0.4f, 0.7f, 0.9f })
    {
        Clouds clouds = makeClouds(cover);
        clouds.update(0.0f, wind);
        CHECK(measure(clouds) == doctest::Approx(cover).epsilon(0.12));
        for (int i = 0; i < 200; i++)
        {
            clouds.update(30.0f, wind);
        }
        CHECK(measure(clouds) == doctest::Approx(cover).epsilon(0.12));
        // It takes effect at once
        clouds.layers[0].cover = 0.5f;
        clouds.update(0.0f, wind);
        CHECK(measure(clouds) == doctest::Approx(0.5f).epsilon(0.12));
        CHECK(measure(clouds, FULL_SQUARE) == doctest::Approx(0.5f).epsilon(0.3)); // Nothing unusual where a game starts
    }
    Clouds clear = makeClouds(0.0f);
    clear.update(0.0f, wind);
    CHECK(measure(clear) == 0.0f);
    CHECK(clear.getCover() == 0.0f);
    Clouds full = makeClouds(1.0f);
    full.update(0.0f, wind);
    CHECK(measure(full) == 1.0f);
}

TEST_CASE("Some places are cloudier than others, and no two are the same")
{
    const engine::Wind wind = makeWind(0.0f);
    Clouds clouds = makeClouds(0.4f);
    clouds.update(0.0f, wind);
    float least = 1.0f;
    float most = 0.0f;
    for (int i = 0; i < 40; i++)
    {
        float total = 0.0f;
        for (int j = 0; j < 400; j++)
        {
            total += clouds.getAmount(0, { ((float)i * 2.0f + (float)(j % 20) / 40.0f) * FULL_SQUARE, 0.0f, (float)(j / 20) / 40.0f * FULL_SQUARE });
        }
        least = std::min(least, total / 400.0f);
        most = std::max(most, total / 400.0f);
    }
    CHECK(least < 0.1f);
    CHECK(most > 0.75f);
    CHECK(compare(clouds, clouds, { FULL_SQUARE * 3.0f, 0.0f, 0.0f }) > 0.1f);

    Clouds even = makeClouds(0.4f);
    even.layers[0].patches = 0.0f;
    even.update(0.0f, wind);
    CHECK(compare(even, even, { FULL_SQUARE, 0.0f, 0.0f }) < 0.02f);
    CHECK(measure(even, FULL_SQUARE) == doctest::Approx(0.4f).epsilon(0.12));
}

TEST_CASE("Clouds grow and fade slowly, and a seed always gives the same ones")
{
    const engine::Wind wind = makeWind(0.0f);
    Clouds clouds = makeClouds(0.4f);
    Clouds same = makeClouds(0.4f);
    Clouds other = makeClouds(0.4f);
    other.setSeed(5);
    for (Clouds* pClouds : { &clouds, &same, &other })
    {
        pClouds->update(0.0f, wind);
    }
    CHECK(compare(clouds, same) == 0.0f);
    CHECK(compare(clouds, other) > 0.2f);

    float most = 0.0f;
    Clouds last = makeClouds(0.4f);
    last.update(0.0f, wind);
    for (int i = 0; i < 300; i++)
    {
        clouds.update(1.0f, wind);
        most = std::max(most, compare(clouds, last));
        last.update(1.0f, wind);
    }
    CHECK(most < 0.02f); // So nothing pops
    CHECK(compare(clouds, same) > 0.1f); // After five minutes
    same.layers[0].change = 0.0f;
    other = makeClouds(0.4f);
    other.update(0.0f, wind);
    same.update(600.0f, wind);
    CHECK(compare(same, other) == 0.0f);
}

TEST_CASE("Clouds drift with the wind at their own height")
{
    engine::Wind wind = makeWind(3.0f);
    wind.layers = { { .height = 1000.0f, .direction = { 0.0f, 0.0f, 1.0f }, .speed = 20.0f } };
    Clouds still = makeClouds(0.4f);
    Clouds moved = makeClouds(0.4f);
    for (Clouds* pClouds : { &still, &moved })
    {
        pClouds->layers[0].change = 0.0f;
        pClouds->update(0.0f, wind);
    }
    for (int i = 0; i < 100; i++)
    {
        moved.update(1.0f, wind);
    }
    CHECK(compare(still, moved) > 0.1f);
    CHECK(compare(still, moved, { 0.0f, 0.0f, 2000.0f }) < 0.01f);
}

TEST_CASE("Clouds shade what's under them, and nothing over them")
{
    const engine::Wind wind = makeWind(0.0f);
    const Vector3 noon = { 0.0f, 1.0f, 0.0f };
    Clouds clouds = makeClouds(0.4f);
    clouds.layers[0].patches = 0.0f;
    clouds.update(0.0f, wind);
    int shaded = 0;
    for (int i = 0; i < 400; i++)
    {
        const Vector3 place = { (float)i * 731.0f, 0.0f, (float)i * 417.0f };
        const float through = clouds.getSunlight(place, noon);
        CHECK(through >= 0.0f);
        CHECK(through <= 1.0f);
        shaded += through < 0.5f ? 1 : 0;
        CHECK(clouds.getSunlight(place + Vector3{ 0.0f, 5000.0f, 0.0f }, noon) == 1.0f);
    }
    CHECK(shaded > 80);
    CHECK(shaded < 240);
    CHECK(clouds.getSunlight({}, { 1.0f, 0.0f, 0.0f }) == 1.0f);
}

TEST_CASE("Phones get flat clouds, and computers better ones with each level")
{
    const engine::Quality low = engine::makeQuality(engine::QualityLevel::LOW);
    const engine::Quality high = engine::makeQuality(engine::QualityLevel::HIGH);
    CHECK(low.clouds == engine::CloudDetail::FLAT);
    CHECK(engine::CloudDetail::FLAT < engine::CloudDetail::LIGHT);
    CHECK(engine::CloudDetail::LIGHT < engine::CloudDetail::KEPT);
    CHECK((high.clouds == engine::CloudDetail::FULL || high.hasPlainLight));
}

TEST_CASE("Larger weather stays in range, changes slowly, and starts as usual")
{
    for (std::uint32_t seed = 1; seed <= 5; seed++)
    {
        engine::CloudFronts fronts;
        fronts.start(seed);
        CHECK(std::abs(fronts.getAt(0.0, 0.0)) < 0.5f);
        float least = 0.0f;
        float most = 0.0f;
        for (int i = 0; i < 2000; i++)
        {
            const double x = i * 5000.0;
            const float found = fronts.getAt(x, x * 0.37);
            least = std::min(least, found);
            most = std::max(most, found);
            CHECK(std::abs(fronts.getAt(x + 500.0, x * 0.37) - found) < 0.25f);
        }
        CHECK(least >= -engine::CloudFronts::MOST);
        CHECK(most <= engine::CloudFronts::MOST);
        CHECK(least < -0.7f);
        CHECK(most > 0.7f);
    }
}

TEST_CASE("Cards to fly through are only where there are clouds, the furthest first")
{
    engine::CloudPuffs puffs;
    puffs.setNoise(engine::cloudNoise::make());
    const engine::View view = engine::makeEyeView({}, {}, {}, {}, { 0.0f, 0.0f, 100.0f, 100.0f });
    const engine::Matrix toClip = view.view * view.projection;
    const Vector3 eye = { 0.0f, 1800.0f, 0.0f };
    const Vector3 sun = { 0.0f, 1.0f, 0.0f };

    Clouds clear = makeClouds(0.0f);
    clear.update(0.1f, makeWind(5.0f));
    CHECK(puffs.find(clear, 0, toClip, eye, sun).empty());

    Clouds cloudy = makeClouds(0.9f);
    cloudy.update(0.1f, makeWind(5.0f));
    const std::span<const engine::CloudPuffs::Puff> found = puffs.find(cloudy, 0, toClip, eye, sun);
    CHECK(found.size() > 20);
    CHECK(puffs.getLayers() > 1.0f);
    CHECK(std::is_sorted(found.begin(), found.end(), [](const engine::CloudPuffs::Puff& a, const engine::CloudPuffs::Puff& b) { return a.away > b.away; }));
    CHECK(std::all_of(found.begin(), found.end(), [&puffs](const engine::CloudPuffs::Puff& puff) { return puff.away < puffs.getReach() * 1.2f; }));
}

TEST_CASE("Clouds don't line up with their own copies")
{
    const std::vector<std::uint8_t> noise = engine::cloudNoise::make();
    // How unlike a place's large lumps are to those this many copies along and across, from 0 to 1
    const auto compare = [&noise](double along, double across)
    {
        const auto read = [&noise](double x, double y)
        {
            constexpr int SIZE = engine::cloudNoise::SIZE;
            const std::array<double, 3> place = engine::cloudNoise::tilt(x, y, 0.1);
            const auto find = [](double at) { return (int)((at - std::floor(at)) * SIZE) % SIZE; };
            const int slice = find(place[2]);
            const int column = slice % engine::cloudNoise::ACROSS * engine::cloudNoise::ROOM + 1 + find(place[0]);
            const int row = slice / engine::cloudNoise::ACROSS * engine::cloudNoise::ROOM + 1 + find(place[1]);
            return (double)noise[(std::size_t)(row * engine::cloudNoise::PICTURE + column) * 4] / 255.0;
        };
        constexpr int PLACES = 24;
        double total = 0.0;
        for (int i = 0; i < PLACES * PLACES; i++)
        {
            const double x = (double)(i % PLACES) / PLACES;
            const double y = (double)(i / PLACES) / PLACES;
            total += std::abs(read(x, y) - read(x + along, y + across));
        }
        return total / (PLACES * PLACES);
    };
    CHECK(compare(0.0, 0.0) == doctest::Approx(0.0));
    for (int i = 1; i <= 5; i++)
    {
        CHECK(compare((double)i, 0.0) > 0.1);
        CHECK(compare(0.0, (double)i) > 0.1);
    }

    // Only turned, so that clouds keep their shapes
    const std::array<double, 3> turned = engine::cloudNoise::tilt(1.0, 2.0, 3.0);
    CHECK(turned[0] * turned[0] + turned[1] * turned[1] + turned[2] * turned[2] == doctest::Approx(14.0).epsilon(0.0001));
}

namespace
{
    // Stands in for the picture of the grid, and remembers which place each part was last drawn for
    class DrawnGrid
    {
    public:
        // The first few pixels that are for the wrong place, after going here
        int follow(engine::CloudGrid& grid, long long x, long long z, float dt)
        {
            for (const Rectangle& part : grid.follow((double)x + 0.5, (double)z + 0.5, dt))
            {
                REQUIRE(part.x >= 0.0f);
                REQUIRE(part.x + part.width <= (float)ACROSS);
                REQUIRE(part.y + part.height <= (float)engine::CloudGrid::ROWS);
                for (int row = (int)part.y; row < (int)(part.y + part.height); row++)
                {
                    for (int column = (int)part.x; column < (int)(part.x + part.width); column++)
                    {
                        mPlaces[(std::size_t)(row * ACROSS + column)] = find(column, row, x, z);
                    }
                }
            }
            int wrong = 0;
            for (int i = 0; i < ACROSS * engine::CloudGrid::ROWS; i++)
            {
                wrong += mPlaces[(std::size_t)i] != find(i % ACROSS, i / ACROSS, x, z) ? 1 : 0;
            }
            return wrong;
        }

    private:
        static constexpr int ACROSS = engine::CloudGrid::ACROSS;
        using Place = std::array<long long, 2>;

        // The nearest place to the eye that it can be for
        static long long findNearest(long long at, long long eye)
        {
            const long long first = eye - ACROSS / 2;
            return first + (((at - first) % ACROSS) + ACROSS) % ACROSS;
        }
        static Place find(int column, int row, long long x, long long z)
        {
            return { findNearest(column, x), findNearest(row % engine::CloudGrid::ROOM - 1, z) };
        }

        std::vector<Place> mPlaces = std::vector<Place>((std::size_t)ACROSS * engine::CloudGrid::ROWS, Place{ 1 << 30, 1 << 30 });
    };
}

TEST_CASE("The grid of sunlight always has the right places in it, however the eye moves")
{
    constexpr std::array<std::array<long long, 2>, 9> MOVES = { { { 0, 0 }, { 1, 0 }, { 0, -1 }, { -3, 2 }, { 255, -255 }, { -200, 130 }, { 4000, 12 }, { 0, 1 }, { -255, -255 } } };
    engine::CloudGrid grid;
    DrawnGrid drawn;
    long long x = -700;
    long long z = 300;
    for (const std::array<long long, 2>& move : MOVES)
    {
        x += move[0];
        z += move[1];
        CHECK(drawn.follow(grid, x, z, 0.0f) == 0);
    }
}

TEST_CASE("The grid of sunlight is drawn over again bit by bit, and sooner when the light changes")
{
    constexpr float FRAME = 1.0f / 60.0f;
    engine::CloudGrid grid;
    const auto count = [&grid](int frames)
    {
        float rows = 0.0f;
        for (int i = 0; i < frames; i++)
        {
            for (const Rectangle& part : grid.follow(0.5, 0.5, FRAME))
            {
                rows += part.height;
            }
        }
        return rows / (float)engine::CloudGrid::ROWS;
    };
    CHECK(count(1) == doctest::Approx(1.0f));
    CHECK(count(60) < 0.5f);
    grid.hurry();
    CHECK(count(30) > 1.0f);
    CHECK(grid.follow(0.5, 0.5, 0.0f).empty());
}

TEST_CASE("Rolls leave gaps between them, and lie along the wind")
{
    constexpr float STEP = 120.0f; // Metres, which is a lot less than a roll is wide
    const engine::Wind wind = makeWind(0.0f);
    Clouds even = makeClouds(0.8f);
    Clouds rolled = makeClouds(0.8f);
    rolled.layers[0].rolls = 1.0f;
    even.update(0.0f, wind);
    rolled.update(0.0f, wind);
    float along = 0.0f;
    float across = 0.0f;
    float gone = 0.0f;
    for (int i = 0; i < 2000; i++)
    {
        const Vector3 place = { (float)i * 731.0f, 0.0f, (float)i * 417.0f };
        const float here = rolled.getAmount(0, place);
        CHECK(here <= even.getAmount(0, place) + 0.001f);
        gone += even.getAmount(0, place) - here;
        along += std::abs(rolled.getAmount(0, place + Vector3{ STEP, 0.0f, 0.0f }) - here);
        across += std::abs(rolled.getAmount(0, place + Vector3{ 0.0f, 0.0f, STEP }) - here);
    }
    CHECK(gone > 100.0f);
    CHECK(across > along * 1.5f);
}

TEST_CASE("Great towers of cloud are round all over, and no two kinds are the same")
{
    constexpr int SIZE = engine::cloudShapes::SIZE;
    constexpr float NEVER = 0.35f; // However damp it gets, less than this has no cloud. The same as in clouds.hlsli.
    std::vector<float> last;
    for (int shape = 0; shape < engine::cloudShapes::SHAPES; shape++)
    {
        const std::vector<float> values = engine::cloudShapes::make(shape);
        REQUIRE(values.size() == (std::size_t)SIZE * SIZE * SIZE);
        int cut = 0;
        int filled = 0;
        for (int i = 0; i < SIZE * SIZE * SIZE; i++)
        {
            const int x = i % SIZE;
            const int y = i / SIZE % SIZE;
            const bool isEdge = x == 0 || x == SIZE - 1 || y == 0 || y == SIZE - 1 || i / SIZE / SIZE == SIZE - 1;
            const bool isCloud = values[(std::size_t)i] > NEVER;
            cut += isEdge && isCloud ? 1 : 0;
            filled += isCloud ? 1 : 0;
        }
        CHECK(cut == 0);
        CHECK(filled > SIZE * SIZE * SIZE / 50);
        CHECK(values != last);
        last = values;
    }
}

TEST_CASE("The six faces cover every way, a little over at their edges")
{
    for (int i = 0; i < 2000; i++)
    {
        const float up = std::sin((float)i * 1.7f);
        const float around = (float)i * 2.4f;
        const float flat = std::sqrt(1.0f - up * up);
        const engine::Vector4 way = { flat * std::cos(around), up, flat * std::sin(around), 0.0f };
        int inside = 0;
        for (int face = 0; face < engine::CloudDome::FACES; face++)
        {
            const engine::Matrix to = engine::CloudDome::getToClip(face);
            const float x = to.m0 * way.x + to.m4 * way.y + to.m8 * way.z;
            const float y = to.m1 * way.x + to.m5 * way.y + to.m9 * way.z;
            const float ahead = to.m3 * way.x + to.m7 * way.y + to.m11 * way.z;
            inside += ahead > 0.0f && std::max(std::abs(x), std::abs(y)) <= ahead ? 1 : 0;
        }
        CHECK(inside >= 1);
        CHECK(inside <= 3);
    }
}

TEST_CASE("The whole sky is drawn a little at a time, with every card once and the furthest first")
{
    Clouds cloudy = makeClouds(0.6f);
    cloudy.update(0.1f, makeWind(5.0f));
    engine::CloudDome dome;
    dome.setNoise(engine::cloudNoise::make());
    dome.start(cloudy, 1, { 0.0f, 2.0f, 0.0f }, { 0.0f, 1.0f, 0.0f }, false);
    CHECK_FALSE(dome.open());

    std::size_t all = 0;
    std::size_t most = 0;
    bool isOver = false;
    float nearest = 0.0f;
    for (int i = 0; i < 100000 && !isOver; i++)
    {
        (void)dome.find();
        if (dome.open())
        {
            nearest = 1e9f;
        }
        if (!dome.isOpen())
        {
            continue;
        }
        if (!dome.isAllTaken())
        {
            float room = engine::CloudDome::LEAST_ROOM;
            const engine::CloudDome::Work work = dome.take(room);
            for (const engine::CloudPuffs::Puff& puff : work.puffs)
            {
                REQUIRE(puff.away <= nearest);
                nearest = puff.away;
            }
            all += work.puffs.size();
            most = std::max(most, work.puffs.size());
        }
        else
        {
            isOver = dome.close();
        }
    }
    CHECK(isOver);
    CHECK_FALSE(dome.isStarted());
    CHECK(all > 200);
    CHECK(most < all / 4);
}

TEST_CASE("From the ground the highest clouds are drawn first, and from above the lowest")
{
    for (const bool isAbove : { false, true })
    {
        Clouds cloudy = makeClouds(0.4f);
        cloudy.layers.resize(1);
        cloudy.layers.push_back(engine::makeRollClouds(0.7f));
        cloudy.update(0.1f, makeWind(5.0f));
        engine::CloudDome dome;
        dome.setNoise(engine::cloudNoise::make());
        dome.start(cloudy, 2, { 0.0f, isAbove ? 9000.0f : 2.0f, 0.0f }, { 0.0f, 1.0f, 0.0f }, isAbove);
        std::array<std::size_t, 2> counts{};
        int faces = 0;
        for (int i = 0; i < 100000 && faces < engine::CloudDome::FACES; i++)
        {
            (void)dome.find();
            if (!dome.open())
            {
                continue;
            }
            std::size_t last = isAbove ? 0 : 1;
            while (!dome.isAllTaken()) // Bounded: each time takes a card, or finishes a layer
            {
                float room = engine::CloudDome::LEAST_ROOM;
                const engine::CloudDome::Work work = dome.take(room);
                CHECK((isAbove ? work.layer >= last : work.layer <= last));
                last = work.layer;
                counts[work.layer] += work.puffs.size();
            }
            faces++;
            (void)dome.close();
        }
        CHECK(faces == engine::CloudDome::FACES);
        CHECK(counts[0] > 100);
        CHECK(counts[1] > 100);
    }
}
