#include <cmath>
#include <cstddef>

#include <doctest/doctest.h>

#include <engine/Cascades.h>
#include <engine/Fog.h>

using engine::Cascades;
using engine::Vector3;

namespace
{
    constexpr int SIZE = 1024;
    const Vector3 SUN = normalize(Vector3{ 0.5f, 0.6f, -0.3f });

    struct Place
    {
        float x = 0.0f; // From -1 to 1 across the cascade
        float y = 0.0f;
        float depth = 0.0f; // Metres from where its shadows are cast from
    };

    Place findIn(const Cascades& cascades, int which, Vector3 point)
    {
        const Cascades::Area& area = cascades.getArea(which);
        const Vector3 back = normalize(area.camera.position - area.camera.target);
        const Vector3 right = normalize(cross(area.camera.up, back));
        const Vector3 from = point - area.camera.position;
        return { dot(from, right) / area.extent, dot(from, cross(back, right)) / area.extent, -dot(from, back) };
    }
}

TEST_CASE("Shadows' cascades widen evenly from the narrowest to the widest")
{
    Cascades cascades;
    cascades.aim(SUN, { 30.0f, 2.0f, -80.0f }, 10.0f, 270.0f, 4, SIZE);
    REQUIRE(cascades.getCount() == 4);
    for (int i = 0; i < 4; i++)
    {
        CHECK(cascades.getArea(i).extent == doctest::Approx(10.0f * std::pow(3.0f, (float)i)));
        CHECK(cascades.getArea(i).camera.fovy == doctest::Approx(cascades.getArea(i).extent * 2.0f));
    }
    // Without anywhere further to reach, there's one as wide as was asked for
    cascades.aim(SUN, {}, 40.0f, 0.0f, 4, SIZE);
    REQUIRE(cascades.getCount() == 1);
    CHECK(cascades.getArea(0).extent == doctest::Approx(40.0f));
    cascades.aim(SUN, {}, 40.0f, 400.0f, 1, SIZE);
    REQUIRE(cascades.getCount() == 1);
    CHECK(cascades.getArea(0).extent == doctest::Approx(40.0f));
}

TEST_CASE("Every cascade has the focus near its middle, and reaches as far towards the sun as the widest")
{
    for (const Vector3 sun : { SUN, Vector3{ 0.0f, 1.0f, 0.0f }, normalize(Vector3{ -1.0f, 0.03f, 0.2f }) })
    {
        const Vector3 focus = { 310.0f, 14.0f, -205.0f };
        Cascades cascades;
        cascades.aim(sun, focus, 12.0f, 400.0f, 3, SIZE);
        REQUIRE(cascades.getCount() == 3);
        for (int i = 0; i < cascades.getCount(); i++)
        {
            const Place middle = findIn(cascades, i, focus);
            CHECK(std::abs(middle.x) < 0.01f);
            CHECK(std::abs(middle.y) < 0.01f);
            CHECK(middle.depth == doctest::Approx(800.0f).epsilon(0.001));
            CHECK(findIn(cascades, i, focus + sun * 700.0f).depth > 0.0f);
            CHECK(findIn(cascades, i, focus - sun * 700.0f).depth < cascades.getDepth());
        }
    }
}

TEST_CASE("A place in the first cascade says where it is in the others")
{
    Cascades cascades;
    cascades.aim(SUN, { -52.3f, 7.7f, 119.1f }, 9.0f, 300.0f, 4, SIZE);
    for (int i = 0; i < 60; i++)
    {
        const Vector3 point = { (float)(i % 5) * 40.0f - 130.0f, (float)(i % 3) * 9.0f, (float)(i % 7) * 35.0f + 10.0f };
        const Place first = findIn(cascades, 0, point);
        for (int which = 0; which < cascades.getCount(); which++)
        {
            // As shaders do it, where places go from 0 to 1
            const engine::Vector4& area = cascades.getArea(which).fromFirst;
            const Place wanted = findIn(cascades, which, point);
            CHECK(first.x * 0.5f * area.x + area.y == doctest::Approx(wanted.x * 0.5f).epsilon(0.001));
            CHECK(first.y * 0.5f * area.x + area.z == doctest::Approx(wanted.y * 0.5f).epsilon(0.001));
            CHECK(first.depth == doctest::Approx(wanted.depth).epsilon(0.001));
        }
    }
}

TEST_CASE("Cascades move in whole texels, so shadows' edges don't crawl")
{
    const Vector3 still = { 3.0f, 1.0f, 2.0f };
    Cascades before;
    before.aim(SUN, {}, 15.0f, 200.0f, 3, SIZE);
    for (int step = 1; step < 40; step++)
    {
        Cascades after;
        after.aim(SUN, { (float)step * 0.037f, 0.0f, (float)step * -0.021f }, 15.0f, 200.0f, 3, SIZE);
        for (int i = 0; i < 3; i++)
        {
            const float moved = (findIn(after, i, still).x - findIn(before, i, still).x) * (float)SIZE * 0.5f;
            CHECK(std::abs(moved - std::round(moved)) < 0.02f);
        }
    }
}

TEST_CASE("Fog hides only what nothing can be seen of")
{
    engine::Fog fog;
    CHECK_FALSE(fog.hides({}, { 0.0f, 0.0f, 1.0e6f }, 1.0f)); // There's none yet
    fog.visibility = 100.0f;
    fog.height = 12.0f;
    int hidden = 0;
    for (int i = 0; i < 6000; i++)
    {
        const Vector3 eye = { 0.0f, (float)(i % 6) * 8.0f, 0.0f };
        const Vector3 center = { (float)(i % 20) * 30.0f, (float)(i / 20 % 10) * 6.0f - 10.0f, (float)(i / 200) * 20.0f };
        const float radius = 1.0f + (float)(i % 4) * 7.0f;
        if (!fog.hides(eye, center, radius))
        {
            continue;
        }
        hidden++;
        for (const Vector3 way : { Vector3{ 0.0f, 1.0f, 0.0f }, Vector3{ 0.0f, -1.0f, 0.0f }, normalize(eye - center), normalize(eye - center + Vector3{ 0.0f, 80.0f, 0.0f }) })
        {
            CHECK(fog.getClearness(eye, center + way * radius) < 0.00101f);
        }
    }
    CHECK(hidden > 500);
    // What pokes out of the top stays, as does what's close
    CHECK(fog.hides({ 0.0f, 2.0f, 0.0f }, { 600.0f, 2.0f, 0.0f }, 2.0f));
    CHECK_FALSE(fog.hides({ 0.0f, 2.0f, 0.0f }, { 600.0f, 2.0f, 0.0f }, 120.0f));
    CHECK_FALSE(fog.hides({ 0.0f, 2.0f, 0.0f }, { 30.0f, 2.0f, 0.0f }, 2.0f));
    CHECK_FALSE(fog.hides({}, { 1.0f, 0.0f, 0.0f }, 5.0f));
}
