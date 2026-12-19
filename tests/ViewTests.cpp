#include <cmath>

#include <doctest/doctest.h>

#include <engine/FieldOfView.h>

#include <engine/Font.h>
#include <engine/Frustum.h>
#include <engine/View.h>

#include <raylib.h>
#include <raymath.h>

namespace
{
    Camera3D makeCamera(engine::Projection projection)
    {
        Camera3D camera{};
        camera.position = { 3.0f, 4.0f, 10.0f };
        camera.target = { 0.0f, 1.0f, 0.0f };
        camera.up = { 0.0f, 1.0f, 0.0f };
        camera.fovy = projection == engine::Projection::PERSPECTIVE ? 60.0f : 12.0f;
        camera.projection = projection;
        return camera;
    }

    // Where a point in the world lands in a view, from -1 to 1 each way
    Vector2 project(const engine::View& view, Vector3 point)
    {
        const Quaternion eye = QuaternionTransform({ point.x, point.y, point.z, 1.0f }, view.view);
        const Quaternion clip = QuaternionTransform(eye, view.projection);
        return { clip.x / clip.w, clip.y / clip.w };
    }
}

TEST_CASE("A view has what the camera looks at in its middle, and knows where the eye is")
{
    for (engine::Projection projection : { engine::Projection::PERSPECTIVE, engine::Projection::ORTHOGRAPHIC })
    {
        const Camera3D camera = makeCamera(projection);
        const engine::View view = engine::makeView(camera, Rectangle{ 100.0f, 50.0f, 400.0f, 200.0f });
        const Vector2 middle = project(view, camera.target);
        CHECK(middle.x == doctest::Approx(0.0f));
        CHECK(middle.y == doctest::Approx(0.0f));
        CHECK(view.position.z == 10.0f);
        CHECK(view.target.id == 0u);
    }
}

TEST_CASE("A view's shape decides how much it shows sideways, so nothing is stretched")
{
    for (engine::Projection projection : { engine::Projection::PERSPECTIVE, engine::Projection::ORTHOGRAPHIC })
    {
        const Camera3D camera = makeCamera(projection);
        const Vector3 point = { 1.5f, 2.0f, 1.0f };
        const Vector2 square = project(engine::makeView(camera, Rectangle{ 0.0f, 0.0f, 300.0f, 300.0f }), point);
        const Vector2 wide = project(engine::makeView(camera, Rectangle{ 0.0f, 0.0f, 600.0f, 300.0f }), point);
        CHECK(wide.x == doctest::Approx(square.x / 2.0f));
        CHECK(wide.y == doctest::Approx(square.y));
    }
}

TEST_CASE("Views side by side meet on whole pixels, with no gap or overlap")
{
    const Camera3D camera = makeCamera(engine::Projection::PERSPECTIVE);
    const float third = 1001.0f / 3.0f;
    float edge = 0.0f;
    for (int i = 0; i < 3; i++)
    {
        const engine::View view = engine::makeView(camera, Rectangle{ third * (float)i, 0.0f, third, 99.5f });
        CHECK(view.area.x == edge);
        edge = view.area.x + view.area.width;
    }
    CHECK(edge == 1001.0f);

    // A window squeezed to nothing still gives numbers that can be drawn with
    const engine::View empty = engine::makeView(camera, Rectangle{ 0.0f, 0.0f, 0.0f, 0.0f });
    CHECK(empty.area.width == 1.0f);
    CHECK(FloatEquals(empty.projection.m0, empty.projection.m5) == 1);
}

TEST_CASE("A view over a texture covers all of it")
{
    RenderTexture2D target{};
    target.id = 7;
    target.texture.width = 640;
    target.texture.height = 480;
    const engine::View view = engine::makeTextureView(makeCamera(engine::Projection::PERSPECTIVE), target);
    CHECK(view.target.id == 7u);
    CHECK(view.area.width == 640.0f);
    CHECK(view.area.height == 480.0f);
}

TEST_CASE("Only what no view could show counts as out of sight")
{
    for (engine::Projection projection : { engine::Projection::PERSPECTIVE, engine::Projection::ORTHOGRAPHIC })
    {
        const Camera3D camera = makeCamera(projection);
        const engine::View view = engine::makeView(camera, Rectangle{ 0.0f, 0.0f, 400.0f, 200.0f });
        const engine::Frustum frustum(MatrixMultiply(view.view, view.projection));
        const Vector3 forward = Vector3Normalize(Vector3Subtract(camera.target, camera.position));
        const Vector3 behind = Vector3Subtract(camera.position, Vector3Scale(forward, 5.0f));
        CHECK(frustum.canSee(camera.target, 0.0f));
        CHECK_FALSE(frustum.canSee(behind, 1.0f));
        CHECK(frustum.canSee(behind, 6.0f));

        // Anything that lands in the picture has to count as seen
        int seen = 0;
        for (int i = 0; i < 4000; i++)
        {
            const Vector3 point = { (float)(i % 20) * 2.0f - 20.0f, (float)(i / 20 % 10) * 2.0f - 8.0f, (float)(i / 200) * 2.0f - 25.0f };
            const Vector2 place = project(view, point);
            const bool isAhead = Vector3DotProduct(Vector3Subtract(point, camera.position), forward) > 0.1f;
            const bool isInPicture = isAhead && std::abs(place.x) < 0.999f && std::abs(place.y) < 0.999f;
            seen += isInPicture ? 1 : 0;
            CHECK((!isInPicture || frustum.canSee(point, 0.0f)));
        }
        CHECK(seen > 0);
    }
}

TEST_CASE("Text in the world turns to whoever is looking, and stays upright")
{
    const engine::View view = engine::makeView(makeCamera(engine::Projection::PERSPECTIVE), Rectangle{ 0.0f, 0.0f, 400.0f, 200.0f });
    const Vector3 place = { -2.0f, 1.0f, 3.0f };
    const Matrix facing = engine::faceView(view, place);
    const Vector3 middle = Vector3Transform({ 0.0f, 0.0f, 0.0f }, facing);
    CHECK(Vector3Distance(middle, place) == doctest::Approx(0.0f));
    // A step out of the front goes straight towards the eye
    const Vector3 front = Vector3Transform({ 0.0f, 0.0f, 1.0f }, facing);
    CHECK(Vector3Distance(front, view.position) == doctest::Approx(Vector3Distance(place, view.position) - 1.0f));
    const Vector3 right = Vector3Transform({ 1.0f, 0.0f, 0.0f }, facing);
    CHECK(right.y == doctest::Approx(place.y)); // Level
    CHECK(project(view, right).x > project(view, place).x); // And not mirrored
    CHECK(Vector3Transform({ 0.0f, 1.0f, 0.0f }, facing).y > place.y);
}

TEST_CASE("Text in the world can be straight above, below or where the eye is")
{
    const engine::View view = engine::makeView(makeCamera(engine::Projection::PERSPECTIVE), Rectangle{ 0.0f, 0.0f, 400.0f, 200.0f });
    for (const float height : { -5.0f, 0.0f, 5.0f })
    {
        const Vector3 place = Vector3Add(view.position, { 0.0f, height, 0.0f });
        const Matrix facing = engine::faceView(view, place);
        CHECK(MatrixDeterminant(facing) == doctest::Approx(1.0f));
    }
}

TEST_CASE("Both of a headset's eyes see text facing the same way")
{
    const engine::ViewEdges edges;
    const Rectangle area = { 0.0f, 0.0f, 100.0f, 100.0f };
    engine::View left = engine::makeEyeView({ -0.03f, 1.7f, 0.0f }, QuaternionIdentity(), edges, {}, area);
    engine::View right = engine::makeEyeView({ 0.03f, 1.7f, 0.0f }, QuaternionIdentity(), edges, {}, area);
    CHECK(left.head.x == left.position.x);
    left.head = right.head = { 0.0f, 1.7f, 0.0f };
    const Matrix fromLeft = engine::faceView(left, { 0.5f, 1.5f, -1.0f });
    const Matrix fromRight = engine::faceView(right, { 0.5f, 1.5f, -1.0f });
    CHECK(fromLeft.m0 == fromRight.m0);
    CHECK(fromLeft.m8 == fromRight.m8);
}

TEST_CASE("A field of view zooms, widens with speed, and takes its time")
{
    constexpr float FRAME = 1.0f / 60.0f;
    constexpr float CHOSEN = 90.0f;
    engine::FieldOfView view;
    CHECK(view.update(CHOSEN, FRAME) == doctest::Approx(CHOSEN));

    // Half as much to either side isn't half the angle
    view.multiplier = 0.5f;
    const float first = view.update(CHOSEN, FRAME);
    CHECK(first < CHOSEN);
    CHECK(first > 60.0f);
    view.finish();
    CHECK(view.update(CHOSEN, FRAME) == doctest::Approx(53.13f).epsilon(0.001));

    view.multiplier = 1.0f;
    view.seconds = 0.0f;
    view.topSpeed = 100.0f;
    view.atTopSpeed = 1.5f;
    view.speed = 50.0f;
    const float halfway = view.update(CHOSEN, FRAME);
    view.speed = 100.0f;
    const float fastest = view.update(CHOSEN, FRAME);
    CHECK(halfway > CHOSEN);
    CHECK(fastest > halfway);
    view.speed = 1000.0f;
    CHECK(view.update(CHOSEN, FRAME) == doctest::Approx(fastest));

    view.multiplier = 1000.0f;
    CHECK(view.update(CHOSEN, FRAME) == doctest::Approx(150.0f));
}

TEST_CASE("A field of view gets to the same place at any frame rate")
{
    engine::FieldOfView slow;
    engine::FieldOfView quick;
    slow.update(45.0f, 0.0f);
    quick.update(45.0f, 0.0f);
    slow.multiplier = 2.0f;
    quick.multiplier = 2.0f;
    float atSlow = 0.0f;
    float atQuick = 0.0f;
    for (int i = 0; i < 12; i++)
    {
        atQuick = quick.update(45.0f, 1.0f / 120.0f);
        atSlow = i % 4 == 0 ? slow.update(45.0f, 1.0f / 30.0f) : atSlow;
    }
    CHECK(atSlow == doctest::Approx(atQuick).epsilon(0.001));
}
