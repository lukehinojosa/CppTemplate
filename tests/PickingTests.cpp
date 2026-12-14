#include <doctest/doctest.h>

#include <engine/Picking.h>

namespace
{
    const engine::Camera3D CAMERA = { { 0.0f, 0.0f, 10.0f }, {}, { 0.0f, 1.0f, 0.0f }, 60.0f, engine::Projection::PERSPECTIVE };
    const engine::Rectangle RIGHT_HALF = { 400.0f, 0.0f, 400.0f, 600.0f };
}

TEST_CASE("The middle of a view looks straight ahead, wherever it is in the window")
{
    const engine::Ray ray = engine::makeRay({ 600.0f, 300.0f }, CAMERA, RIGHT_HALF);
    CHECK(ray.direction.x == doctest::Approx(0.0f));
    CHECK(ray.direction.y == doctest::Approx(0.0f));
    CHECK(ray.direction.z == doctest::Approx(-1.0f));
}

TEST_CASE("A ray through where a point is seen passes through the point")
{
    const engine::Vector3 point = { 1.5f, -2.0f, 3.0f };
    const engine::Vector2 seen = engine::findInWindow(point, CAMERA, RIGHT_HALF);
    CHECK(engine::contains(RIGHT_HALF, seen));
    const engine::RayHit hit = engine::castSphere(engine::makeRay(seen, CAMERA, RIGHT_HALF), point, 0.1f);
    REQUIRE(hit.isHit);
    CHECK(hit.distance == doctest::Approx(engine::distance(CAMERA.position, point) - 0.1f).epsilon(0.01));
}

TEST_CASE("Rays hit what's in front of them")
{
    const engine::Ray ray = { { 0.0f, 0.0f, 10.0f }, { 0.0f, 0.0f, -2.0f } };
    const engine::RayHit box = engine::castBox(ray, { { -1.0f, -1.0f, -1.0f }, { 1.0f, 1.0f, 1.0f } });
    REQUIRE(box.isHit);
    CHECK(box.distance == doctest::Approx(9.0f));
    CHECK(box.normal.z == doctest::Approx(1.0f));
    CHECK_FALSE(engine::castBox(ray, { { 2.0f, -1.0f, -1.0f }, { 3.0f, 1.0f, 1.0f } }).isHit);
    CHECK_FALSE(engine::castSphere(ray, { 0.0f, 0.0f, 20.0f }, 1.0f).isHit);

    const engine::Vector3 a = { -1.0f, -1.0f, 4.0f };
    const engine::Vector3 b = { 1.0f, -1.0f, 4.0f };
    const engine::Vector3 c = { 0.0f, 1.0f, 4.0f };
    CHECK(engine::castTriangle(ray, a, b, c).distance == doctest::Approx(6.0f));
    CHECK(engine::castTriangle(ray, c, b, a).isHit);
}
