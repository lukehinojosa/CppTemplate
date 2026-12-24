#include <cmath>
#include <cstddef>
#include <vector>

#include <doctest/doctest.h>

#include <engine/ShadowLamp.h>
#include <engine/ShadowPages.h>

namespace
{
    using engine::ShadowLamp;
    using engine::ShadowPages;
    using engine::Vector3;

    constexpr int PLENTY = 4096;

    engine::Light makeLight(engine::LightKind kind, Vector3 position)
    {
        engine::Light light;
        light.kind = kind;
        light.position = position;
        light.direction = { 0.0f, -1.0f, 0.0f };
        light.range = 10.0f;
        light.castsShadows = true;
        return light;
    }

    engine::Box around(Vector3 place, float half)
    {
        return { place - Vector3{ half, half, half }, place + Vector3{ half, half, half } };
    }

    // One frame with one lamp and no sun, in which one of its pages shows
    int pass(ShadowPages& pages, const ShadowLamp& lamp, bool isInSight = true)
    {
        pages.lookWithoutSun();
        pages.setLamp(0, lamp, isInSight);
        if (isInSight)
        {
            pages.wantOfLamp({ 0, 0, 1 }, 7, 8);
        }
        const int drawn = (int)pages.choose(PLENTY, PLENTY).size();
        pages.finish();
        return drawn;
    }
}

TEST_CASE("A bulb sees each way with exactly one of its faces, and a spot only ahead")
{
    const ShadowLamp bulb = ShadowLamp::make(makeLight(engine::LightKind::POINT, { 1.0f, 2.0f, 3.0f }));
    const ShadowLamp spot = ShadowLamp::make(makeLight(engine::LightKind::SPOT, { 1.0f, 2.0f, 3.0f }));
    REQUIRE(bulb.faces == ShadowLamp::FACES);
    REQUIRE(spot.faces == 1);
    for (const Vector3 way : { Vector3{ 3.0f, 0.5f, 1.0f }, Vector3{ -3.0f, 1.0f, 0.4f }, Vector3{ 0.3f, 4.0f, 1.0f }, Vector3{ 0.3f, -4.0f, 1.0f },
                               Vector3{ 1.0f, 1.5f, 5.0f }, Vector3{ 1.0f, 1.5f, -5.0f } })
    {
        int seen = 0;
        for (int face = 0; face < bulb.faces; face++)
        {
            seen += bulb.findPart(face, around(bulb.place + way, 0.01f)).isAny ? 1 : 0;
        }
        CHECK(seen == 1);
        CHECK(spot.findPart(0, around(spot.place + way, 0.01f)).isAny == (way.y < -3.0f));
    }
    CHECK(bulb.isInRange(around({ 1.0f, 2.0f, 12.5f }, 0.1f)));
    CHECK_FALSE(bulb.isInRange(around({ 1.0f, 2.0f, 14.0f }, 0.1f)));
}

TEST_CASE("What a lamp's page shows is right ahead of its middle")
{
    const ShadowLamp bulb = ShadowLamp::make(makeLight(engine::LightKind::POINT, {}));
    for (int face = 0; face < bulb.faces; face++)
    {
        const ShadowLamp::Part part = bulb.findPart(face, around(bulb.getFace(face).ahead * 4.0f, 0.1f));
        REQUIRE(part.isAny);
        CHECK(std::abs(part.lowest.x + part.highest.x - 1.0f) < 0.001f);
        CHECK(std::abs(part.lowest.y + part.highest.y - 1.0f) < 0.001f);
    }
    CHECK(bulb.getTexel(1, 4.0f) == doctest::Approx(bulb.getTexel(0, 4.0f) * 2.0f));
}

TEST_CASE("A lamp's pages are kept while it's the same, and drawn again once it moves")
{
    ShadowPages pages;
    pages.reset(256);
    const ShadowLamp lamp = ShadowLamp::make(makeLight(engine::LightKind::POINT, {}));
    const int all = pass(pages, lamp);
    CHECK(all == ShadowLamp::FACES * 4 + 1);
    CHECK(pass(pages, lamp) == 0);
    CHECK(pass(pages, ShadowLamp::make(makeLight(engine::LightKind::POINT, { 0.1f, 0.0f, 0.0f }))) == all);
    CHECK(pages.countUsed() == all);
    CHECK(pass(pages, {}, false) == 0);
    CHECK(pages.countUsed() == 0);
}

TEST_CASE("Only the faces that something passes are drawn again and sent")
{
    ShadowPages pages;
    pages.reset(256);
    const ShadowLamp lamp = ShadowLamp::make(makeLight(engine::LightKind::POINT, {}));
    pass(pages, lamp);
    std::vector<ShadowPages::Cell> cells;
    (void)pages.fillTable(cells);
    CHECK(pages.fillTable(cells).faces.empty());
    CHECK(cells.size() == ShadowPages::ALL_CELLS);
    pages.lookWithoutSun();
    pages.setLamp(0, lamp, true);
    pages.wantOfLamp({ 0, 3, 0 }, 20, 20);
    CHECK(pages.choose(PLENTY, PLENTY).size() == 1);
    pages.finish();
    const ShadowPages::Changes changes = pages.fillTable(cells);
    REQUIRE(changes.faces.size() == 1);
    CHECK(changes.faces[0] == 3);

    pages.lookWithoutSun();
    pages.setLamp(0, lamp, true);
    pages.invalidateLamps(around(lamp.getFace(2).ahead * 3.0f + lamp.getFace(2).right + lamp.getFace(2).up, 0.05f), ShadowPages::Change::MOVED);
    for (const int which : pages.choose(PLENTY, PLENTY))
    {
        CHECK(ShadowPages::getLampLevel(pages.getPage(which).level).face == 2);
    }
    pages.finish();
    pages.lookWithoutSun();
    pages.setLamp(0, lamp, true);
    pages.invalidateLamps(around({ 0.0f, 0.0f, 30.0f }, 1.0f), ShadowPages::Change::MOVED);
    CHECK(pages.choose(PLENTY, PLENTY).empty());
}
