#include <array>

#include <doctest/doctest.h>

#include <engine/Bindings.h>
#include <engine/Frustum.h>
#include <engine/Headset.h>
#include <engine/HeadsetPad.h>
#include <engine/HeadsetPanel.h>
#include <engine/InputSystem.h>

#include <raylib.h>
#include <raymath.h>

namespace
{
    const Vector3 UP = { 0.0f, 1.0f, 0.0f };

    void checkNear(Vector3 value, Vector3 expected)
    {
        CHECK(Vector3Distance(value, expected) == doctest::Approx(0.0f).epsilon(0.001));
    }

    engine::Pose headFacing(float yaw, Vector3 position = {})
    {
        return { position, QuaternionFromAxisAngle(UP, yaw) };
    }

    Vector3 facing(const engine::Pose& pose)
    {
        return Vector3RotateByQuaternion({ 0.0f, 0.0f, -1.0f }, pose.orientation);
    }
}

TEST_CASE("The player's space takes the camera's place and heading, but stays level")
{
    Camera3D camera{};
    camera.position = { 2.0f, 5.0f, 3.0f };
    camera.target = { 12.0f, -5.0f, 3.0f }; // Towards +x and well down
    camera.up = UP;
    const engine::PlayerSpace space = engine::playerSpaceOf(camera);
    const engine::Pose head = engine::toWorld(space, {});
    checkNear(head.position, camera.position);
    checkNear(facing(head), { 1.0f, 0.0f, 0.0f });

    // A step forward in the room is a step the way the camera faces
    checkNear(engine::toWorld(space, { { 0.0f, 0.0f, -1.0f } }).position, { 3.0f, 5.0f, 3.0f });
}

TEST_CASE("A camera looking straight down still gives the player a heading")
{
    Camera3D camera{};
    camera.position = { 0.0f, 10.0f, 0.0f };
    camera.up = { 0.0f, 0.0f, -1.0f };
    CHECK(engine::playerSpaceOf(camera).yaw == doctest::Approx(0.0f));
    camera.up = { -1.0f, 0.0f, 0.0f };
    CHECK(engine::playerSpaceOf(camera).yaw == doctest::Approx(PI / 2.0f));
}

TEST_CASE("An eye's view sees further on the side its edges reach further")
{
    RenderTexture2D target{};
    target.id = 3;
    target.texture.width = 800;
    target.texture.height = 900;
    const engine::ViewEdges edges = { -2.0f, 1.0f, -1.0f, 1.5f };
    const engine::View view = engine::makeEyeView({ 1.0f, 2.0f, 3.0f }, QuaternionIdentity(), edges, target,
                                                   { 400.0f, 0.0f, 400.0f, 900.0f });
    CHECK(view.target.id == 3u);
    CHECK(view.area.x == 400.0f);
    CHECK(view.area.width == 400.0f);
    checkNear(view.position, { 1.0f, 2.0f, 3.0f });

    // The corners of what it sees, ten units ahead, land on the corners of the picture
    const Quaternion low = QuaternionTransform(QuaternionTransform({ 1.0f - 20.0f, 2.0f - 10.0f, -7.0f, 1.0f }, view.view), view.projection);
    CHECK(low.x / low.w == doctest::Approx(-1.0f));
    CHECK(low.y / low.w == doctest::Approx(-1.0f));
    const Quaternion high = QuaternionTransform(QuaternionTransform({ 1.0f + 10.0f, 2.0f + 15.0f, -7.0f, 1.0f }, view.view), view.projection);
    CHECK(high.x / high.w == doctest::Approx(1.0f));
    CHECK(high.y / high.w == doctest::Approx(1.0f));
}

TEST_CASE("The panel stays put for a glance, and comes round when the player turns away")
{
    engine::PanelPlace place = engine::placePanel(headFacing(0.0f));
    place = engine::followHead(place, headFacing(0.5f), 0.02f);
    CHECK(!place.isMoving);
    CHECK(place.yaw == doctest::Approx(0.0f));

    for (int i = 0; i < 200; i++)
    {
        place = engine::followHead(place, headFacing(1.5f, { 1.0f, 0.0f, 0.0f }), 0.02f);
    }
    CHECK(!place.isMoving);
    CHECK(place.yaw == doctest::Approx(1.5f).epsilon(0.05));
    CHECK(place.anchor.x == doctest::Approx(1.0f).epsilon(0.05));

    // From just one side of behind to the other is a small turn, not nearly a whole one
    place = engine::placePanel(headFacing(3.0f));
    place = engine::followHead(place, headFacing(-3.0f), 0.02f);
    CHECK(!place.isMoving);
}

TEST_CASE("A panel the player puts somewhere faces them, and stays there until it's called back")
{
    const engine::Pose head = headFacing(0.4f, { 1.0f, 1.6f, 2.0f });
    for (const Vector3 middle : { Vector3{ 2.5f, 1.0f, 1.0f }, Vector3{ -0.5f, 2.6f, 3.0f }, Vector3{ 1.0f, 1.6f, 4.0f } })
    {
        engine::PanelPlace place = engine::setPanel(engine::placePanel(head), head, middle);
        const engine::Pose panel = engine::getPanelPose(place);
        checkNear(panel.position, middle);
        // Its front is towards their eyes
        checkNear(facing(panel), Vector3Normalize(Vector3Subtract(middle, head.position)));

        place = engine::followHead(place, headFacing(3.0f), 1.0f);
        checkNear(engine::getPanelPose(place).position, middle);

        const engine::Pose later = headFacing(2.0f, { 0.0f, 1.2f, 0.0f });
        const engine::Pose back = engine::getPanelPose(engine::returnPanel(place, later));
        const Vector3 ahead = Vector3Subtract(back.position, later.position);
        CHECK(std::atan2(-ahead.x, -ahead.z) == doctest::Approx(2.0f));
        CHECK(std::abs(ahead.y) < 0.51f);
    }
    // Straight overhead there's no telling which way it is, so it keeps the way it had
    const engine::PanelPlace above = engine::setPanel(engine::placePanel(head), head, { 1.0f, 3.0f, 2.0f });
    CHECK(above.yaw == doctest::Approx(0.4f));
}

TEST_CASE("Two hands stretch the panel by as much as they move apart")
{
    CHECK(engine::stretchPanel(1.7f, 0.4f, 0.4f) == doctest::Approx(1.7f));
    CHECK(engine::stretchPanel(1.7f, 0.4f, 0.65f) == doctest::Approx(1.95f));
    CHECK(engine::stretchPanel(1.7f, 0.8f, 0.5f) == doctest::Approx(1.4f));
    CHECK(engine::stretchPanel(0.6f, 1.5f, 0.1f) == doctest::Approx(0.5f)); // Never too small to take hold of again
}

TEST_CASE("Under the panel are a bar to carry it by and a button to hide it")
{
    const engine::Pose panel = engine::getPanelPose(engine::placePanel(headFacing(0.7f, { 1.0f, 1.5f, 2.0f })));
    const Vector2 size = engine::getPanelSize(1280.0f, 720.0f);
    const auto find = [&panel, &size](float x, float below)
    {
        const Vector3 offset = { x, -size.y * 0.5f - below, 1.0f };
        float distance = 0.0f;
        const engine::Pose aim = { Vector3Add(panel.position, Vector3RotateByQuaternion(offset, panel.orientation)), panel.orientation };
        return engine::findPanelPart(panel, size, aim, distance);
    };
    CHECK(find(0.0f, 0.06f) == engine::PanelPart::BAR);
    CHECK(find(-0.2f, 0.06f) == engine::PanelPart::BAR);
    CHECK(find(0.2f, 0.06f) == engine::PanelPart::HIDE);
    CHECK(find(0.4f, 0.06f) == engine::PanelPart::NONE);
    CHECK(find(0.0f, -0.05f) == engine::PanelPart::NONE); // On the panel itself, where the menus are
    CHECK(find(0.0f, 0.3f) == engine::PanelPart::NONE);
}

TEST_CASE("Pointing at the panel gives the spot the laser lands on")
{
    const engine::Pose panel = engine::getPanelPose(engine::placePanel(headFacing(0.7f, { 1.0f, 1.5f, 2.0f })));
    const Vector2 size = engine::getPanelSize(1280.0f, 720.0f);
    CHECK(size.x / size.y == doctest::Approx(1280.0f / 720.0f));

    // A hand in front of a spot a quarter across and down, pointing straight at the panel
    const Vector3 offset = { -size.x * 0.25f, size.y * 0.25f, 0.5f };
    engine::Pose aim = { Vector3Add(panel.position, Vector3RotateByQuaternion(offset, panel.orientation)), panel.orientation };
    engine::PanelHit hit;
    REQUIRE(engine::findPanelHit(panel, size, aim, hit));
    CHECK(hit.spot.x == doctest::Approx(0.25f));
    CHECK(hit.spot.y == doctest::Approx(0.25f));
    CHECK(hit.distance == doctest::Approx(0.5f));

    // Pointing away, past the edge, or from behind it
    aim.orientation = QuaternionMultiply(panel.orientation, QuaternionFromAxisAngle(UP, PI));
    CHECK(!engine::findPanelHit(panel, size, aim, hit));
    aim.orientation = QuaternionMultiply(panel.orientation, QuaternionFromAxisAngle(UP, 1.4f));
    CHECK(!engine::findPanelHit(panel, size, aim, hit));
    aim.orientation = panel.orientation;
    aim.position = Vector3Subtract(panel.position, facing(panel));
    REQUIRE(engine::findPanelHit(panel, size, aim, hit));
    aim.position = Vector3Add(panel.position, facing(panel));
    CHECK(!engine::findPanelHit(panel, size, aim, hit));
}

TEST_CASE("A headset's controllers count as a gamepad, with presses that last one frame")
{
    engine::InputSystem input;
    engine::HeadsetPad pad;
    pad.isConnected = true;
    pad.set(engine::PadButton::FACE_DOWN, true);
    input.setHeadsetPad(pad);
    CHECK(input.isGamepadButtonDown(engine::InputSystem::HEADSET_PAD, engine::PadButton::FACE_DOWN));
    CHECK(input.isGamepadButtonPressed(engine::InputSystem::HEADSET_PAD, engine::PadButton::FACE_DOWN));
    input.setHeadsetPad(pad);
    CHECK(!input.isGamepadButtonPressed(engine::InputSystem::HEADSET_PAD, engine::PadButton::FACE_DOWN));
    input.setHeadsetPad({});
    CHECK(input.isGamepadButtonReleased(engine::InputSystem::HEADSET_PAD, engine::PadButton::FACE_DOWN));
}

TEST_CASE("A headset that was never started does nothing")
{
    engine::Headset headset;
    CHECK(!headset.isStarted());
    CHECK(!headset.isShown());
    CHECK(!headset.isPacing());
    headset.beginFrame({});
    headset.endFrame();
    headset.rumble(engine::Hand::LEFT, 1.0f, 0.1f);
    CHECK(!headset.makePad().isConnected);
    headset.stop();
}

TEST_CASE("Both eyes drawn at once each see things where they would alone")
{
    const float halfGap = 0.032f;
    for (float apart : { 0.0f, 0.1f }) // Some headsets turn each eye's picture a little outwards
    {
        const engine::Pose head = headFacing(0.7f, { 1.0f, 1.6f, -2.0f });
        std::array<engine::Pose, 2> eyes;
        for (std::size_t i = 0; i < eyes.size(); i++)
        {
            const float side = i == 0 ? -1.0f : 1.0f;
            const Vector3 aside = Vector3RotateByQuaternion({ side * halfGap, 0.0f, 0.0f }, head.orientation);
            eyes[i] = headFacing(0.7f - side * apart, Vector3Add(head.position, aside));
        }
        const std::array<engine::ViewEdges, 2> edges = { { { -1.2f, 0.9f, -1.1f, 1.0f }, { -0.9f, 1.2f, -1.1f, 1.0f } } };
        const engine::JoinedEyes both = engine::joinEyes(eyes, edges);
        const Rectangle area = { 0.0f, 0.0f, 1.0f, 1.0f };
        const engine::View middle = engine::makeEyeView(both.pose.position, both.pose.orientation, both.edges, {}, area);
        const engine::Frustum seen(MatrixMultiply(middle.view, middle.projection));
        for (Vector3 offset : { Vector3{ 0.2f, 0.1f, -0.5f }, Vector3{ -2.0f, 1.0f, -4.0f }, Vector3{ 20.0f, -5.0f, -60.0f } })
        {
            const Vector3 point = Vector3Add(head.position, Vector3RotateByQuaternion(offset, head.orientation));
            CHECK(seen.canSee(point, 0.0f));
            const Quaternion spot = { point.x, point.y, point.z, 1.0f };
            const Quaternion joined = QuaternionTransform(QuaternionTransform(spot, middle.view), middle.projection);
            for (std::size_t i = 0; i < eyes.size(); i++)
            {
                const engine::View alone = engine::makeEyeView(eyes[i].position, eyes[i].orientation, edges[i], {}, area);
                const Quaternion expected = QuaternionTransform(QuaternionTransform(spot, alone.view), alone.projection);
                const Quaternion moved = QuaternionTransform(joined, both.moves[i]);
                CHECK(moved.x / moved.w == doctest::Approx(expected.x / expected.w).epsilon(0.001));
                CHECK(moved.y / moved.w == doctest::Approx(expected.y / expected.w).epsilon(0.001));
                CHECK(moved.w == doctest::Approx(expected.w).epsilon(0.001));
            }
        }
    }
}

TEST_CASE("Where an eye saw things a frame ago is found again, still or carried")
{
    const engine::PlayerSpace before = { { 3.0f, 0.5f, -7.0f }, 0.4f };
    const engine::PlayerSpace now = { { 3.3f, 0.5f, -7.2f }, 0.5f };
    const engine::Pose oldEye = headFacing(0.1f, { 0.2f, 1.6f, 0.1f });
    const engine::Pose eye = headFacing(0.15f, { 0.25f, 1.62f, 0.05f });
    const engine::Pose oldHand = headFacing(0.8f, { 0.4f, 1.1f, -0.3f });
    const engine::Pose hand = headFacing(0.6f, { 0.35f, 1.2f, -0.35f });
    const Matrix still = engine::findWayBack(eye, oldEye, engine::toMatrix(engine::findMove(before, now)));
    const Matrix carried = engine::findWayBack(eye, oldEye, engine::findCarried(hand, oldHand));
    const auto look = [](const engine::Pose& from, Vector3 point)
    {
        return Vector3Transform(point, MatrixInvert(engine::toMatrix(from)));
    };
    for (Vector3 point : { Vector3{ 0.2f, 0.1f, -0.8f }, Vector3{ -2.0f, 1.0f, -4.0f }, Vector3{ 10.0f, -5.0f, -30.0f } })
    {
        const Vector3 found = Vector3Transform(look(engine::toWorld(now, eye), point), still);
        CHECK(Vector3Distance(found, look(engine::toWorld(before, oldEye), point)) < 0.001f);
        const Vector3 onHand = Vector3Transform(point, engine::toMatrix(hand));
        const Vector3 wasOnHand = Vector3Transform(point, engine::toMatrix(oldHand));
        CHECK(Vector3Distance(Vector3Transform(look(eye, onHand), carried), look(oldEye, wasOnHand)) < 0.001f);
    }
}
