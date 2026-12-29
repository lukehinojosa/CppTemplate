#pragma once

#include <span>
#include <string>
#include <string_view>
#include <vector>

// Finds the animations that go with what someone does by their names, so that a script can ask for "walk" whatever an artist
// called it, and has something to do for those that aren't there
namespace objects
{
    // The words a name is made of, in small letters: "HeroWalk_2" is hero, walk and 2
    std::vector<std::string> splitName(std::string_view name);

    // Which way someone goes in a picture, for those drawn once for each
    enum class Heading
    {
        ANY,
        DOWN,
        UP,
        LEFT,
        RIGHT
    };

    struct MoveChoice
    {
        std::string name{}; // Empty when nothing would do, and then a plain stand-in has to
        bool isOwn = false; // Made for it, rather than another in its place
        bool isFlipped = false; // It's drawn facing the other way
    };

    // Those that anyone who walks about can use: idle, walk, run, jump, fall, wade, swim and dive
    std::span<const std::string_view> getUsualMoves();
    // The best of those there are for one of the usual ones
    MoveChoice chooseMove(std::span<const std::string> names, std::string_view wanted, Heading heading = Heading::ANY);
    // Whether one is for any of the usual ones, rather than something else such as a wave
    [[nodiscard]] bool isUsualMove(const std::string& name);
    // What's done for one, such as "Yours" or "Your walk, faster"
    std::string describeMove(std::span<const std::string> names, std::string_view wanted);
}
