#include <cmath>
#include <initializer_list>

#include <doctest/doctest.h>

#include <engine/FrameFilling.h>

namespace
{
    constexpr double SCREEN = 1.0 / 120.0;

    void show(engine::FillingWatch& watch, double period, int frames)
    {
        for (int i = 0; i < frames; i++)
        {
            watch.update(period);
        }
    }

    bool wait(engine::FillingWait& filling, double frame, double seconds)
    {
        bool isWaiting = false;
        const int frames = (int)std::ceil(seconds / frame);
        for (int i = 0; i < frames; i++)
        {
            isWaiting = filling.update(true, false, frame, SCREEN);
        }
        return isWaiting;
    }
}

TEST_CASE("A headset that asks for frames twice as long is making every other one")
{
    engine::FillingWatch watch;
    CHECK(watch.getShortest() == 0.0);
    CHECK(watch.getScreens() == 1);
    show(watch, SCREEN, 100);
    CHECK(watch.getScreens() == 1);
    show(watch, SCREEN * 2.0, 3);
    CHECK(watch.getScreens() == 1);
    show(watch, SCREEN * 2.0, 20);
    CHECK(watch.getScreens() == 2);
    CHECK(watch.getShortest() == doctest::Approx(SCREEN));
    show(watch, SCREEN, 20);
    CHECK(watch.getScreens() == 1);
}

TEST_CASE("Another rate isn't mistaken for made frames")
{
    engine::FillingWatch watch;
    show(watch, SCREEN, 100);
    for (double rate : { 90.0, 72.0, 120.0 })
    {
        show(watch, 1.0 / rate, 20);
        CHECK(watch.getScreens() == 1);
        CHECK(watch.getShortest() == doctest::Approx(1.0 / rate));
    }
}

TEST_CASE("Starting while frames are made is put right once they stop")
{
    engine::FillingWatch watch;
    show(watch, SCREEN * 2.0, 50);
    show(watch, SCREEN, 20);
    CHECK(watch.getScreens() == 1);
    CHECK(watch.getShortest() == doctest::Approx(SCREEN));
}

TEST_CASE("The picture stays sharp until the headset steps in, but not forever")
{
    engine::FillingWait filling;
    CHECK(!filling.update(false, false, SCREEN, SCREEN));
    CHECK(wait(filling, SCREEN, 60.0));
    CHECK(wait(filling, SCREEN * 1.5, 5.0));
    CHECK(!filling.update(true, true, SCREEN * 2.0, SCREEN * 2.0));
    CHECK(wait(filling, SCREEN * 1.5, 5.0));
    CHECK(!wait(filling, SCREEN * 1.5, 10.0));
    CHECK(filling.hasGivenUp());
    CHECK(!wait(filling, SCREEN, 60.0));
    CHECK(!filling.update(false, false, SCREEN, SCREEN));
    CHECK(wait(filling, SCREEN, 1.0));
}
