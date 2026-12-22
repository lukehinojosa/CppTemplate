#include <algorithm>
#include <array>
#include <cmath>
#include <random>
#include <span>
#include <vector>

#include <doctest/doctest.h>

#include <engine/Blockers.h>
#include <engine/Camera.h>
#include <engine/Frustum.h>
#include <engine/View.h>

namespace
{
    using engine::Vector3;

    constexpr engine::Rectangle WINDOW = { 0.0f, 0.0f, 1920.0f, 1080.0f };
    constexpr engine::Box CUBE = { { -0.5f, -0.5f, -0.5f }, { 0.5f, 0.5f, 0.5f } };

    engine::View lookFrom(Vector3 eye, Vector3 target)
    {
        engine::Camera3D camera{};
        camera.position = eye;
        camera.target = target;
        camera.up = { 0.0f, 1.0f, 0.0f };
        camera.fovy = 60.0f;
        camera.projection = engine::Projection::PERSPECTIVE;
        return engine::makeView(camera, WINDOW);
    }

    class Random
    {
    public:
        explicit Random(unsigned int seed) : mGenerator(seed) {}
        float get(float low, float high) { return low + (high - low) * (float)(mGenerator() % 100000u) / 100000.0f; }

    private:
        std::mt19937 mGenerator;
    };

    using Triangles = std::vector<std::array<Vector3, 3>>;

    // Whether something faces the eye on the way to a place
    bool isCovered(const Triangles& triangles, Vector3 eye, Vector3 place)
    {
        const Vector3 way = place - eye;
        return std::any_of(triangles.begin(), triangles.end(), [&eye, &way](const std::array<Vector3, 3>& corners)
        {
            const Vector3 one = corners[1] - corners[0];
            const Vector3 other = corners[2] - corners[0];
            const Vector3 p = engine::cross(way, other);
            const float scale = engine::dot(one, p);
            if (scale <= 0.0f)
            {
                return false; // Seen from behind, which isn't drawn
            }
            const Vector3 offset = eye - corners[0];
            const Vector3 q = engine::cross(offset, one);
            const float u = engine::dot(offset, p) / scale;
            const float v = engine::dot(way, q) / scale;
            const float along = engine::dot(other, q) / scale;
            return u >= -1e-5f && v >= -1e-5f && u + v <= 1.00001f && along > 0.0f && along < 1.0f;
        });
    }

    struct Count
    {
        int hidden = 0;
        int inView = 0;
        int wrong = 0; // Hidden, but with a part that shows
    };

    // Balls all over, where every one that's skipped has to have nothing showing
    Count tryBalls(const engine::Blockers& blockers, const Triangles& triangles, const engine::View& view, std::span<const Vector3> eyes, float reach, Random& random)
    {
        const engine::Frustum frustum(view.view * view.projection);
        Count count;
        for (int i = 0; i < 400; i++)
        {
            const Vector3 center = { random.get(-reach, reach), random.get(-1.0f, reach * 0.12f), random.get(-reach, reach) };
            const float radius = random.get(0.02f, 1.5f);
            // Every other one is a box that just fits inside, turned any way
            const bool isBox = i % 2 == 0;
            const Vector3 half = normalize(Vector3{ random.get(0.05f, 1.0f), random.get(0.05f, 1.0f), random.get(0.05f, 1.0f) }) * radius;
            const engine::Matrix place = engine::makeRotation(engine::fromAxisAngle({ 0.0f, 1.0f, 0.0f }, random.get(0.0f, 6.0f))) * engine::makeTranslation(center);
            if (!frustum.canSee(center, radius))
            {
                continue;
            }
            count.inView++;
            if (isBox ? !blockers.hides({ half * -1.0f, half }, place) : !blockers.hides(center, radius))
            {
                continue;
            }
            count.hidden++;
            for (int j = 0; j < 40; j++)
            {
                const Vector3 any = { random.get(-1.0f, 1.0f), random.get(-1.0f, 1.0f), random.get(-1.0f, 1.0f) };
                const Vector3 spot = isBox ? transform(Vector3{ any.x * half.x, any.y * half.y, any.z * half.z }, place) : center + normalize(any) * radius;
                const bool isShown = frustum.canSee(spot, 0.0f) &&
                                     std::any_of(eyes.begin(), eyes.end(), [&triangles, &spot](Vector3 eye) { return !isCovered(triangles, eye, spot); });
                count.wrong += isShown ? 1 : 0;
            }
        }
        return count;
    }

    void addBox(engine::Blockers& blockers, Triangles& triangles, const engine::Matrix& place)
    {
        blockers.addBox(CUBE, place);
        // The same sides, for checking against
        constexpr std::array<std::array<int, 4>, 6> SIDES = { { { 0, 4, 6, 2 }, { 1, 3, 7, 5 }, { 0, 1, 5, 4 }, { 2, 6, 7, 3 }, { 0, 2, 3, 1 }, { 4, 5, 7, 6 } } };
        for (const std::array<int, 4>& side : SIDES)
        {
            std::array<Vector3, 4> corners{};
            for (std::size_t i = 0; i < 4; i++)
            {
                const int corner = side[i];
                corners[i] = transform(Vector3{ (corner & 1) != 0 ? 0.5f : -0.5f, (corner & 2) != 0 ? 0.5f : -0.5f, (corner & 4) != 0 ? 0.5f : -0.5f }, place);
            }
            triangles.push_back({ corners[0], corners[1], corners[2] });
            triangles.push_back({ corners[0], corners[2], corners[3] });
        }
    }
}

TEST_CASE("A wall hides what's behind it, and nothing beside, before or through it")
{
    engine::Blockers blockers;
    const engine::View view = lookFrom({ 0.0f, 1.0f, 10.0f }, { 0.0f, 1.0f, 0.0f });
    blockers.look(view);
    CHECK_FALSE(blockers.hides({ 0.0f, 1.0f, -5.0f }, 0.5f)); // Nothing's there yet

    blockers.addBox(CUBE, engine::makeScale({ 8.0f, 6.0f, 0.4f }));
    blockers.look(view);
    CHECK(blockers.hides({ 0.0f, 1.0f, -5.0f }, 0.5f));
    CHECK_FALSE(blockers.hides({ 0.0f, 1.0f, 5.0f }, 0.5f));
    CHECK_FALSE(blockers.hides({ 0.0f, 1.0f, 0.0f }, 1.0f)); // Sticks out of the front
    CHECK_FALSE(blockers.hides({ 6.0f, 1.0f, -1.0f }, 0.5f));
    CHECK_FALSE(blockers.hides({ 0.0f, 1.0f, 12.0f }, 0.5f)); // Behind the eye

    // It goes along when everything's moved, and hides nothing until there's a view from there
    blockers.move({ 100.0f, 0.0f, 0.0f });
    CHECK_FALSE(blockers.hides({ 0.0f, 1.0f, -5.0f }, 0.5f));
    blockers.look(lookFrom({ 100.0f, 1.0f, 10.0f }, { 100.0f, 1.0f, 0.0f }));
    CHECK(blockers.hides({ 100.0f, 1.0f, -5.0f }, 0.5f));
    blockers.clear();
    CHECK_FALSE(blockers.hides({ 100.0f, 1.0f, -5.0f }, 0.5f));
}

TEST_CASE("A door left open a crack shows what's in the next room, however far off it is")
{
    for (const float away : { 3.0f, 10.0f, 40.0f, 90.0f })
    {
        engine::Blockers blockers;
        blockers.addBox(CUBE, engine::makeScale({ 200.0f, 200.0f, 0.2f }) * engine::makeTranslation({ -100.0f, 0.0f, 0.0f }));
        blockers.addBox(CUBE, engine::makeScale({ 200.0f, 200.0f, 0.2f }) * engine::makeTranslation({ 100.03f, 0.0f, 0.0f }));
        blockers.look(lookFrom({ 0.015f, 1.0f, away }, { 1.7f, 1.0f, 0.0f }));
        CHECK_FALSE(blockers.hides({ 0.0f, 1.0f, -6.0f }, 0.8f));
        CHECK(blockers.hides({ 8.0f + away * 0.1f, 1.0f, -6.0f }, 0.8f));
    }
}

TEST_CASE("Nothing that shows between boxes is ever skipped")
{
    Random random(7);
    Count all;
    for (int scene = 0; scene < 40; scene++)
    {
        engine::Blockers blockers;
        blockers.neverRests = true;
        Triangles triangles;
        for (int i = 0; i < 14; i++)
        {
            const Vector3 size = { random.get(0.1f, 9.0f), random.get(1.0f, 9.0f), random.get(0.1f, 9.0f) };
            const engine::Quaternion turn = engine::fromAxisAngle(normalize(Vector3{ random.get(-0.3f, 0.3f), 1.0f, 0.0f }), random.get(0.0f, 6.0f));
            const Vector3 place = { random.get(-15.0f, 15.0f), random.get(0.0f, 3.0f), random.get(-15.0f, 15.0f) };
            addBox(blockers, triangles, engine::makeScale(size) * engine::makeRotation(turn) * engine::makeTranslation(place));
        }
        for (int look = 0; look < 8; look++)
        {
            const Vector3 eye = { random.get(-22.0f, 22.0f), random.get(0.0f, 7.0f), random.get(-22.0f, 22.0f) };
            const engine::View view = lookFrom(eye, { random.get(-5.0f, 5.0f), random.get(0.0f, 4.0f), random.get(-5.0f, 5.0f) });
            blockers.look(view);
            const Count count = tryBalls(blockers, triangles, view, { &eye, 1 }, 30.0f, random);
            all.hidden += count.hidden;
            all.inView += count.inView;
            all.wrong += count.wrong;
        }
    }
    MESSAGE("Skipped ", all.hidden, " of ", all.inView);
    CHECK(all.wrong == 0);
    CHECK(all.hidden > all.inView / 10);
}

TEST_CASE("Hills hide what's behind them, and nothing that shows, from either eye")
{
    constexpr int ACROSS = 66; // Doesn't split evenly
    constexpr float SIZE = 60.0f;
    std::vector<float> heights;
    for (int i = 0; i < ACROSS * ACROSS; i++)
    {
        const std::div_t place = std::div(i, ACROSS);
        heights.push_back(3.0f + 3.0f * std::sin((float)place.rem * 0.21f) * std::cos((float)place.quot * 0.17f + (float)place.rem * 0.05f));
    }
    const auto cornerAt = [&heights](int x, int z)
    { return Vector3{ (float)x * SIZE / (float)(ACROSS - 1) - SIZE * 0.5f, heights[(std::size_t)(z * ACROSS + x)], (float)z * SIZE / (float)(ACROSS - 1) - SIZE * 0.5f }; };
    Triangles triangles;
    for (int z = 0; z + 1 < ACROSS; z++)
    {
        for (int x = 0; x + 1 < ACROSS; x++)
        {
            triangles.push_back({ cornerAt(x, z), cornerAt(x, z + 1), cornerAt(x + 1, z) });
            triangles.push_back({ cornerAt(x + 1, z), cornerAt(x, z + 1), cornerAt(x + 1, z + 1) });
        }
    }
    engine::Blockers blockers;
    blockers.neverRests = true;
    blockers.addGround(heights, ACROSS, SIZE);
    Random random(3);
    Count all;
    for (int look = 0; look < 40; look++)
    {
        const int x = (int)random.get(2.0f, (float)ACROSS - 2.0f);
        const int z = (int)random.get(2.0f, (float)ACROSS - 2.0f);
        const Vector3 eye = cornerAt(x, z) + Vector3{ 0.0f, random.get(0.3f, 4.0f), 0.0f };
        engine::View view = lookFrom(eye, { random.get(-20.0f, 20.0f), random.get(0.0f, 5.0f), random.get(-20.0f, 20.0f) });
        view.isBothEyes = look % 2 == 0;
        view.eyeApart = view.isBothEyes ? Vector3{ view.view.m0, view.view.m4, view.view.m8 } * 0.03f : Vector3{};
        const std::array<Vector3, 2> eyes = { eye - view.eyeApart, eye + view.eyeApart };
        blockers.look(view);
        const Count count = tryBalls(blockers, triangles, view, eyes, SIZE * 0.5f, random);
        all.hidden += count.hidden;
        all.inView += count.inView;
        all.wrong += count.wrong;
    }
    MESSAGE("Skipped ", all.hidden, " of ", all.inView);
    CHECK(all.wrong == 0);
    CHECK(all.hidden > all.inView / 10);
}

TEST_CASE("Views without distance hide nothing, and too many triangles are left out")
{
    engine::Blockers blockers;
    blockers.addBox(CUBE, engine::makeScale({ 8.0f, 6.0f, 0.4f }));
    engine::View view = lookFrom({ 0.0f, 1.0f, 10.0f }, { 0.0f, 1.0f, 0.0f });
    view.projection.m11 = 0.0f;
    view.projection.m15 = 1.0f;
    blockers.look(view);
    CHECK_FALSE(blockers.hides({ 0.0f, 1.0f, -5.0f }, 0.5f));

    for (std::size_t i = 0; i < engine::Blockers::MOST_TRIANGLES; i++)
    {
        blockers.addTriangles(std::array<Vector3, 3>{ Vector3{ 0.0f, 0.0f, 0.0f }, Vector3{ 1.0f, 0.0f, 0.0f }, Vector3{ 0.0f, 1.0f, 0.0f } });
    }
    CHECK(blockers.getCount() == engine::Blockers::MOST_TRIANGLES);
}

TEST_CASE("In the open blockers rest, and wake again soon after there's something to hide")
{
    engine::Blockers blockers;
    blockers.addBox(CUBE, engine::makeScale({ 8.0f, 6.0f, 0.4f }));
    const engine::View before = lookFrom({ 0.0f, 1.0f, 10.0f }, { 0.0f, 1.0f, 0.0f });
    const engine::View away = lookFrom({ 0.0f, 1.0f, 10.0f }, { 0.0f, 1.0f, 20.0f });
    int hidden = 0;
    for (int i = 0; i < 10; i++)
    {
        blockers.look(before);
        hidden += blockers.hides({ 0.0f, 1.0f, -5.0f }, 0.5f) ? 1 : 0;
    }
    CHECK(hidden == 10);

    blockers.look(away);
    CHECK_FALSE(blockers.hides({ 0.0f, 1.0f, 20.0f }, 0.5f));
    int late = 0;
    for (; late < 100; late++)
    {
        blockers.look(before);
        if (blockers.hides({ 0.0f, 1.0f, -5.0f }, 0.5f))
        {
            break;
        }
    }
    CHECK(late > 5);
    CHECK(late < 60);
}
