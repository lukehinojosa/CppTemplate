#include <algorithm>

#include <doctest/doctest.h>

#include <engine/FrameRatePicker.h>

namespace
{
    // A headset that does as it's asked, with a scene that needs this long for each frame
    struct Player
    {
        engine::FrameRatePicker picker;
        float rate = 72.0f;
        int changes = 0;

        Player()
        {
            engine::FrameRatePicker::Rates rates;
            for (float each : { 72.0f, 90.0f, 120.0f })
            {
                (void)rates.push(each);
            }
            picker.start(rates);
        }

        void play(double seconds, double needed, bool isSharpest = true)
        {
            double time = 0.0;
            for (int i = 0; i < 200000 && time < seconds; i++)
            {
                const double budget = 1.0 / (double)rate;
                const double frame = std::max(needed, budget);
                time += frame;
                const float wanted = picker.update(frame, budget, isSharpest);
                changes += wanted > 0.0f ? 1 : 0;
                rate = wanted > 0.0f ? wanted : rate;
            }
        }
    };
}

TEST_CASE("A light scene climbs to the highest frame rate and stays")
{
    Player player;
    player.play(60.0, 0.004);
    CHECK(player.rate == 120.0f);
    player.play(600.0, 0.004);
    CHECK(player.changes == 2);
}

TEST_CASE("A scene in between settles on the rate it can hold, and seldom tries more")
{
    Player player;
    player.play(60.0, 0.0095);
    player.changes = 0;
    player.play(1200.0, 0.0095);
    CHECK(player.changes <= 20);
    player.play(4.0, 0.0095);
    CHECK(player.rate == 90.0f);
}

TEST_CASE("A heavy scene keeps the lowest rate, as does one that isn't at its sharpest")
{
    Player heavy;
    heavy.play(120.0, 0.016);
    CHECK(heavy.rate == 72.0f);
    CHECK(heavy.changes == 0);
    Player blurred;
    blurred.play(120.0, 0.004, false);
    CHECK(blurred.changes == 0);
}

TEST_CASE("The rate drops when the scene gets heavier, but not for one hitch")
{
    Player player;
    player.play(60.0, 0.004);
    player.play(0.05, 0.05);
    CHECK(player.rate == 120.0f);
    player.play(5.0, 0.0135);
    CHECK(player.rate == 72.0f);
    CHECK_FALSE(player.picker.isRaised());
}

TEST_CASE("It gives up when the headset keeps a rate of its own")
{
    Player player;
    for (int i = 0; i < 10000; i++)
    {
        (void)player.picker.update(1.0 / 60.0, 1.0 / 60.0, true);
    }
    CHECK_FALSE(player.picker.isRaised());
    CHECK(player.picker.update(1.0 / 72.0, 1.0 / 72.0, true) == 0.0f);
}
