#include <algorithm>

#include <doctest/doctest.h>

#include <engine/FrameRatePicker.h>

namespace
{
    // A headset that does as it's asked, with a scene that needs this long for each frame
    struct Player
    {
        engine::FrameRatePicker picker;
        float rate = 0.0f;
        int changes = 0;

        Player()
        {
            engine::FrameRatePicker::Rates rates;
            for (float each : { 72.0f, 90.0f, 120.0f })
            {
                (void)rates.push(each);
            }
            picker.start(rates);
            rate = picker.getRate();
        }

        void play(double seconds, double needed)
        {
            double time = 0.0;
            for (int i = 0; i < 200000 && time < seconds; i++)
            {
                const double budget = 1.0 / (double)rate;
                const double frame = std::max(needed, budget);
                time += frame;
                const float wanted = picker.update(frame, budget);
                changes += wanted > 0.0f ? 1 : 0;
                rate = wanted > 0.0f ? wanted : rate;
            }
        }
    };
}

TEST_CASE("A light scene starts at the highest frame rate and stays")
{
    Player player;
    CHECK(player.rate == 120.0f);
    player.play(600.0, 0.004);
    CHECK(player.rate == 120.0f);
    CHECK(player.changes == 0);
}

TEST_CASE("A scene that's too much goes down only as far as it must, and stays there")
{
    Player player;
    player.play(6.0, 0.0095);
    CHECK(player.changes == 0); // A less sharp picture gets a chance first
    player.play(60.0, 0.0095);
    CHECK(player.rate == 90.0f);
    player.play(600.0, 0.004);
    CHECK(player.rate == 90.0f);
    CHECK(player.changes == 1);
}

TEST_CASE("The heaviest scene ends at the lowest rate")
{
    Player player;
    player.play(120.0, 0.016);
    CHECK(player.rate == 72.0f);
    CHECK(player.changes == 2);
}

TEST_CASE("Hitches with calm between them don't lower the rate")
{
    Player player;
    for (int i = 0; i < 50; i++)
    {
        player.play(2.0, 0.02);
        player.play(2.0, 0.004);
    }
    CHECK(player.changes == 0);
}

TEST_CASE("It gives up when the headset keeps a rate of its own")
{
    Player player;
    for (int i = 0; i < 10000; i++)
    {
        CHECK(player.picker.update(1.0 / 60.0, 1.0 / 60.0) == 0.0f);
    }
    CHECK(player.picker.getRate() == 0.0f);
}
