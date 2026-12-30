#include <doctest/doctest.h>

#include <vector>

#include <engine/Touch.h>
#include <engine/TouchControls.h>

namespace
{
    constexpr double FRAME = 1.0 / 60.0;

    // Holds the same fingers for a number of frames
    void hold(engine::Touch& touch, const std::vector<engine::Touch::Contact>& contacts, int frames)
    {
        for (int i = 0; i < frames; i++)
        {
            touch.update(contacts, FRAME);
        }
    }
}

TEST_CASE("A quick tap points first, then clicks once, then goes away")
{
    engine::Touch touch;
    touch.update({ { 1, { 100.0f, 50.0f } } }, FRAME);
    CHECK(touch.pointer().visible);
    CHECK_FALSE(touch.pointer().down);

    touch.update({}, FRAME);
    CHECK(touch.pointer().down);
    CHECK(touch.pointer().position.x == doctest::Approx(100.0f));

    touch.update({}, FRAME);
    CHECK(touch.pointer().visible);
    CHECK_FALSE(touch.pointer().down);
    touch.update({}, FRAME);
    CHECK_FALSE(touch.pointer().visible);
}

TEST_CASE("A drag presses where the finger landed and then follows it")
{
    engine::Touch touch;
    touch.update({ { 1, { 100.0f, 50.0f } } }, FRAME);
    touch.update({ { 1, { 130.0f, 50.0f } } }, FRAME);
    CHECK(touch.pointer().down);
    CHECK(touch.pointer().position.x == doctest::Approx(100.0f));
    CHECK(touch.drag().x == doctest::Approx(0.0f));

    touch.update({ { 1, { 140.0f, 50.0f } } }, FRAME);
    CHECK(touch.pointer().position.x == doctest::Approx(140.0f));
    CHECK(touch.drag().x == doctest::Approx(40.0f));
    touch.update({}, FRAME);
    CHECK_FALSE(touch.pointer().down);
    CHECK(touch.pointer().position.x == doctest::Approx(140.0f));
}

TEST_CASE("Two fingers pinch and slide without ever pressing")
{
    engine::Touch touch;
    touch.update({ { 1, { 100.0f, 100.0f } } }, FRAME);
    touch.update({ { 1, { 100.0f, 100.0f } }, { 2, { 200.0f, 100.0f } } }, FRAME);
    CHECK(touch.pinch() == doctest::Approx(1.0f));
    touch.update({ { 1, { 100.0f, 110.0f } }, { 2, { 300.0f, 110.0f } } }, FRAME);
    CHECK(touch.pinch() == doctest::Approx(2.0f));
    CHECK(touch.slide().y == doctest::Approx(10.0f));
    CHECK_FALSE(touch.pointer().down);

    // The finger left behind doesn't turn into a press
    for (int i = 0; i < 20; i++)
    {
        touch.update({ { 2, { 300.0f, 110.0f } } }, FRAME);
        CHECK_FALSE(touch.pointer().down);
    }
}

TEST_CASE("Controls are held separately, and leave the mouse to the next finger")
{
    engine::Touch touch;
    touch.addZone(0, { 0.0f, 0.0f, 50.0f, 50.0f });
    touch.addZone(1, { 100.0f, 0.0f, 50.0f, 50.0f });
    touch.update({ { 1, { 10.0f, 10.0f } }, { 2, { 110.0f, 10.0f } } }, FRAME);
    REQUIRE(touch.inZone(0) != nullptr);
    REQUIRE(touch.inZone(1) != nullptr);
    CHECK_FALSE(touch.pointer().visible);

    // A finger keeps its control after sliding off it, and a third one drags the view
    const engine::Touch::Contact stick = { 1, { 80.0f, 90.0f } };
    hold(touch, { stick, { 3, { 300.0f, 200.0f } } }, 10);
    REQUIRE(touch.inZone(0) != nullptr);
    CHECK(touch.inZone(0)->start.x == doctest::Approx(10.0f));
    CHECK(touch.inZone(0)->position.x == doctest::Approx(80.0f));
    CHECK(touch.inZone(1) == nullptr);
    CHECK(touch.pointer().down);
    touch.update({ stick, { 3, { 320.0f, 200.0f } } }, FRAME);
    CHECK(touch.drag().x == doctest::Approx(20.0f));
    CHECK(touch.pinch() == doctest::Approx(1.0f));
}

namespace
{
    constexpr float WIDTH = 960.0f;
    constexpr float HEIGHT = 540.0f;

    // One frame of a game: read the fingers, then let the controls see them
    void step(engine::Touch& touch, engine::TouchControls& controls, const std::vector<engine::Touch::Contact>& contacts)
    {
        touch.update(contacts, FRAME);
        controls.update(touch, WIDTH, HEIGHT);
    }
}

TEST_CASE("The touch stick appears under the thumb and reaches full tilt")
{
    engine::Touch touch;
    engine::TouchControls controls;
    step(touch, controls, {});
    CHECK_FALSE(controls.isVisible());

    step(touch, controls, { { 1, { 200.0f, 350.0f } } });
    CHECK(controls.isVisible());
    CHECK(controls.getStick().x == 0.0f);

    step(touch, controls, { { 1, { 210.0f, 350.0f } } });
    CHECK(controls.getStick().x == 0.0f);

    // Well past the rim, the stick stays where it is, so only coming back to there lets go of it
    step(touch, controls, { { 1, { 400.0f, 350.0f } } });
    CHECK(controls.getStick().x == doctest::Approx(1.0f));
    CHECK(controls.getStick().y == doctest::Approx(0.0f));
    step(touch, controls, { { 1, { 310.0f, 350.0f } } });
    CHECK(controls.getStick().x == doctest::Approx(1.0f));
    step(touch, controls, { { 1, { 205.0f, 350.0f } } });
    CHECK(controls.getStick().x == 0.0f);

    step(touch, controls, { { 1, { 200.0f, 420.0f } } });
    CHECK(controls.getStick().y > 0.5f);
    step(touch, controls, {});
    CHECK(controls.getStick().y == 0.0f);

    // Neither the stick nor a button moves the mouse or the camera
    CHECK_FALSE(touch.pointer().visible);
}

TEST_CASE("A stick that follows is pulled along, so coming back a little already lets go of it")
{
    engine::Touch touch;
    engine::TouchControls controls(engine::TouchControls::Stick::FOLLOWING);
    step(touch, controls, {});
    step(touch, controls, { { 1, { 200.0f, 350.0f } } });
    step(touch, controls, { { 1, { 400.0f, 350.0f } } });
    CHECK(controls.getStick().x == doctest::Approx(1.0f));
    step(touch, controls, { { 1, { 310.0f, 350.0f } } });
    CHECK(controls.getStick().x == 0.0f);
}

TEST_CASE("Touch buttons press once, work beside the stick, and pass to the next when slid across")
{
    engine::Touch touch;
    engine::TouchControls controls;
    const int jump = controls.addButton({ .label = "Jump" });
    const int fire = controls.addButton({ .label = "Fire", .place = { 1.0f, 0.0f } });
    step(touch, controls, {});
    const engine::Vector2 onJump = controls.getButton(jump).centre;
    const engine::Vector2 onFire = controls.getButton(fire).centre;
    CHECK(onFire.x < onJump.x);
    CHECK(onJump.x + controls.getButton(jump).radius < WIDTH);

    const engine::Touch::Contact thumb = { 1, { 200.0f, 350.0f } };
    step(touch, controls, { thumb, { 2, onJump } });
    CHECK(controls.isPressed(jump));
    CHECK(controls.isDown(jump));
    step(touch, controls, { { 1, { 200.0f, 250.0f } }, { 2, onJump } });
    CHECK_FALSE(controls.isPressed(jump));
    CHECK(controls.isDown(jump));
    CHECK(controls.getStick().y < -0.9f);

    step(touch, controls, { thumb, { 2, onFire } });
    CHECK(controls.isReleased(jump));
    CHECK(controls.isPressed(fire));
    step(touch, controls, { thumb });
    CHECK(controls.isReleased(fire));
    CHECK_FALSE(controls.isDown(fire));
}
