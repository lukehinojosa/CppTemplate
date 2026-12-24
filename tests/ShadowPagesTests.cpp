#include <algorithm>
#include <cmath>
#include <cstddef>
#include <span>
#include <vector>

#include <doctest/doctest.h>

#include <engine/ShadowPages.h>

namespace
{
    using engine::ShadowPages;
    using engine::Vector2;
    using engine::Vector3;

    const Vector3 TO_SUN = normalize(Vector3{ 0.4f, 0.8f, 0.3f });
    constexpr float REACH = 200.0f;
    constexpr int PLENTY = 4096;

    // One frame in which nothing in particular is on the screen
    int pass(ShadowPages& pages, Vector3 eye, Vector3 toSun = TO_SUN)
    {
        pages.look(toSun, eye, REACH);
        const int drawn = (int)pages.choose(PLENTY, PLENTY).size();
        pages.finish();
        return drawn;
    }

    // The page a spot is in
    Vector2 findPage(const ShadowPages& pages, int level, Vector3 place)
    {
        const ShadowPages::Level& from = pages.getLevels()[(std::size_t)level];
        const float size = ShadowPages::getPageSize(level);
        return { std::floor(dot(place - from.anchor, from.right) / size), std::floor(dot(place - from.anchor, from.up) / size) };
    }

    void want(ShadowPages& pages, int level, Vector3 place)
    {
        const Vector2 page = findPage(pages, level, place);
        pages.want(level, (int)page.x & (ShadowPages::CELLS - 1), (int)page.y & (ShadowPages::CELLS - 1), pages.getLevels());
    }

    const ShadowPages::Cell& findCell(const ShadowPages& pages, const std::vector<ShadowPages::Cell>& cells, int level, Vector3 place)
    {
        const Vector2 page = findPage(pages, level, place);
        const int x = (int)page.x & (ShadowPages::CELLS - 1);
        const int y = (int)page.y & (ShadowPages::CELLS - 1);
        return cells[(std::size_t)((y * ShadowPages::LEVELS + level) * ShadowPages::CELLS + x)];
    }

    engine::Box around(Vector3 place, float half)
    {
        return { place - Vector3{ half, half, half }, place + Vector3{ half, half, half } };
    }
}

TEST_CASE("Pages are drawn once and kept while nothing changes")
{
    ShadowPages pages;
    pages.reset(1024);
    CHECK(pass(pages, {}) > 0);
    CHECK(pass(pages, {}) == 0);
    CHECK(pages.countMissing() == 0);
    CHECK(pages.getLast() > 7);
    CHECK(pages.countUsed() == pages.countWanted());
}

TEST_CASE("A page that's asked for shows up in the table, and coarser ones stand in until then")
{
    ShadowPages pages;
    pages.reset(1024);
    const Vector3 spot = { 1.0f, 0.2f, -2.0f };
    pass(pages, {});
    std::vector<ShadowPages::Cell> cells;
    CHECK(pages.fillTable(cells).isSun);
    CHECK(findCell(pages, cells, 3, spot).levelsUp == 4); // The nearest kind there's always one of
    CHECK_FALSE(pages.fillTable(cells).isSun);

    pages.look(TO_SUN, {}, REACH);
    want(pages, 3, spot);
    want(pages, 3, spot);
    const std::span<const int> drawn = pages.choose(PLENTY, PLENTY);
    REQUIRE(drawn.size() == 1);
    const ShadowPages::Page page = pages.getPage(drawn[0]);
    CHECK(page.level == 3);
    const Vector3 apart = pages.getMiddle(page) - spot;
    const ShadowPages::Level& level = pages.getLevels()[3];
    CHECK(std::abs(dot(apart, level.right)) <= ShadowPages::getPageSize(3) * 0.51f);
    CHECK(std::abs(dot(apart, level.up)) <= ShadowPages::getPageSize(3) * 0.51f);
    const int which = drawn[0];
    pages.finish();
    CHECK(pages.fillTable(cells).isSun);
    const ShadowPages::Cell& cell = findCell(pages, cells, 3, spot);
    CHECK(cell.levelsUp == 0);
    CHECK(cell.row * ShadowPages::CELLS + cell.column == which);
    CHECK(findCell(pages, cells, 2, spot).levelsUp == 1);
}

TEST_CASE("Only what's over something that moved is drawn again")
{
    ShadowPages pages;
    pages.reset(1024);
    const Vector3 near = { 1.0f, 0.0f, 0.0f };
    const Vector3 other = { -3.0f, 0.0f, 2.0f };
    for (int i = 0; i < 2; i++)
    {
        pages.look(TO_SUN, {}, REACH);
        want(pages, 2, near);
        want(pages, 2, other);
        pages.choose(PLENTY, PLENTY);
        pages.finish();
    }
    pages.look(TO_SUN, {}, REACH);
    want(pages, 2, near);
    want(pages, 2, other);
    pages.invalidate(around(near, 0.01f), ShadowPages::Change::MOVED, 0, 4);
    CHECK(pages.choose(PLENTY, PLENTY).size() == 1);
    pages.finish();

    // Towards the sun counts too, as that's what casts the shadow
    pages.look(TO_SUN, {}, REACH);
    want(pages, 2, near);
    pages.invalidate(around(near + TO_SUN * 30.0f, 0.01f), ShadowPages::Change::MOVED, 0, 4);
    CHECK(pages.choose(PLENTY, PLENTY).size() == 1);
}

TEST_CASE("What the wind moves takes turns")
{
    ShadowPages pages;
    pages.reset(1024);
    pass(pages, {});
    const int all = pages.countUsed();
    REQUIRE(all > 40);
    int drawn = 0;
    for (int i = 0; i < 4; i++)
    {
        pages.look(TO_SUN, {}, REACH);
        if (i == 0)
        {
            pages.invalidate(around({}, 1000.0f), ShadowPages::Change::SWAYED);
        }
        const std::size_t now = pages.choose(PLENTY, 10).size();
        CHECK(now == 10);
        drawn += (int)now;
        pages.finish();
    }
    CHECK(drawn == 40);
    CHECK(pages.countMissing() == 0);
    pages.look(TO_SUN, {}, REACH);
    pages.invalidate(around({}, 1000.0f), ShadowPages::Change::MOVED);
    CHECK((int)pages.choose(PLENTY, 10).size() == all);
}

TEST_CASE("With too little room the finest pages go without, and nothing is given to two")
{
    ShadowPages pages;
    pages.reset(192);
    for (int frame = 0; frame < 30; frame++)
    {
        const Vector3 eye = { (float)frame * 0.7f, 0.0f, 0.0f };
        pages.look(TO_SUN, eye, REACH);
        for (int i = 0; i < 400; i++)
        {
            want(pages, 1, eye + Vector3{ (float)(i % 20) * 0.1f, 0.0f, (float)(i / 20) * 0.1f });
        }
        pages.choose(PLENTY, PLENTY);
        pages.finish();
        CHECK(pages.countUsed() <= 192);
        std::vector<ShadowPages::Cell> cells;
        (void)pages.fillTable(cells);
        std::vector<int> times(192, 0);
        for (const ShadowPages::Cell& cell : cells)
        {
            if (cell.levelsUp == 0)
            {
                times[(std::size_t)(cell.row * ShadowPages::CELLS + cell.column)]++;
            }
        }
        CHECK(*std::max_element(times.begin(), times.end()) == 1);
        CHECK(findCell(pages, cells, pages.getLast(), eye).levelsUp == 0);
    }
    CHECK(pages.countMissing() > 0);
}

TEST_CASE("Walking keeps most pages, and coming back far away none that are wrong")
{
    ShadowPages pages;
    pages.reset(2048);
    pass(pages, {});
    pass(pages, { 1.0f, 0.0f, 0.7f });
    CHECK(pass(pages, { 1.05f, 0.0f, 0.7f }) == 0);
    CHECK(pass(pages, { 2.0f, 0.0f, 0.7f }) < pages.countUsed() / 4);
    pass(pages, { 5000.0f, 0.0f, 0.0f });
    for (int i = 0; i < pages.getRoom(); i++)
    {
        const ShadowPages::Page& page = pages.getPage(i);
        if (page.isUsed)
        {
            const ShadowPages::Level& level = pages.getLevels()[(std::size_t)page.level];
            CHECK(std::abs(page.x - level.eyeX) <= ShadowPages::REACH);
            CHECK(std::abs(page.y - level.eyeY) <= ShadowPages::REACH);
        }
    }
}

TEST_CASE("A sun that creeps along is followed a few levels at a time")
{
    ShadowPages pages;
    pages.reset(2048);
    pass(pages, {});
    CHECK(pass(pages, {}, normalize(TO_SUN + Vector3{ 1e-6f, 0.0f, 0.0f })) == 0);
    const Vector3 later = normalize(TO_SUN + Vector3{ 0.02f, 0.0f, 0.0f });
    const int drawn = pass(pages, {}, later);
    CHECK(drawn > 0);
    CHECK(drawn < pages.countUsed());
    for (int i = 0; i < 10; i++)
    {
        pass(pages, {}, later);
    }
    CHECK(pass(pages, {}, later) == 0);
}

TEST_CASE("Moving the world's middle changes no page")
{
    ShadowPages pages;
    pages.reset(1024);
    const Vector3 eye = { 100.0f, 2.0f, 50.0f };
    pass(pages, eye);
    const Vector3 by = { 96.0f, 0.0f, 48.0f };
    pages.moveOrigin(by);
    CHECK(pass(pages, eye - by) == 0);
}

TEST_CASE("No level is used further away than its part of the table goes, however sharp the screen")
{
    for (const float pixels : { 200.0f, 627.0f, 1250.0f, 1875.0f, 6000.0f })
    {
        const float fineness = ShadowPages::getFineness(pixels);
        CHECK(fineness > 0.0f);
        for (int level = 0; level < 8; level++)
        {
            const float furthest = ShadowPages::getTexel(level) * std::sqrt(2.0f) / fineness;
            CHECK(furthest < ShadowPages::getPageSize(level) * (float)ShadowPages::REACH);
        }
    }
    CHECK(ShadowPages::getFineness(627.0f) < 0.5f / 627.0f);
}

TEST_CASE("Texels widen until everything wanted fits, then stay, and go back once there's room")
{
    float coarser = 1.0f;
    const auto wantedAt = [](float scale, float needed) { return (int)(needed / (scale * scale)); };
    for (int i = 0; i < 100; i++)
    {
        coarser = ShadowPages::easeCoarser(coarser, wantedAt(coarser, 5000.0f), 2048);
    }
    CHECK(wantedAt(coarser, 5000.0f) <= 2048);
    CHECK(wantedAt(coarser, 5000.0f) > 1200);
    const float settled = coarser;
    CHECK(ShadowPages::easeCoarser(coarser, wantedAt(coarser, 5000.0f), 2048) == settled);
    for (int i = 0; i < 400; i++)
    {
        coarser = ShadowPages::easeCoarser(coarser, wantedAt(coarser, 700.0f), 2048);
    }
    CHECK(coarser == 1.0f);
}

TEST_CASE("A page that's drawn again gets a copy of what never moves, which lasts until something settles there")
{
    ShadowPages pages;
    pages.reset(1024, 256);
    const Vector3 spot = { 1.0f, 0.0f, 0.0f };
    const auto draw = [&pages, spot](bool hasMoved, bool hasSettled)
    {
        pages.look(TO_SUN, {}, REACH);
        want(pages, 2, spot);
        if (hasMoved)
        {
            pages.invalidate(around(spot, 0.01f), ShadowPages::Change::MOVED, 2, 2);
        }
        if (hasSettled)
        {
            pages.invalidate(around(spot, 0.01f), ShadowPages::Change::SETTLED, 2, 2);
        }
        const std::span<const int> drawn = pages.choose(PLENTY, PLENTY);
        const ShadowPages::Page page = drawn.empty() ? ShadowPages::Page{} : pages.getPage(drawn.back());
        pages.finish();
        return page;
    };
    draw(false, false);
    CHECK(pages.countResting() == 0);
    const ShadowPages::Page first = draw(true, false);
    CHECK(first.resting >= 0);
    CHECK_FALSE(first.isResting);
    const ShadowPages::Page second = draw(true, false);
    CHECK(second.resting == first.resting);
    CHECK(second.isResting);
    CHECK_FALSE(draw(true, true).isResting);
    CHECK(draw(true, false).isResting);
    CHECK(pages.countResting() == 1);
}
