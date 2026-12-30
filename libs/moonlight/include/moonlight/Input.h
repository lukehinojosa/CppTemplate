#pragma once

#include <cstdint>
#include <string>
#include <variant>

// What someone does at a phone, or whatever else shows a game, in the order they do it
namespace moonlight
{
    struct MouseMove
    {
        float x = 0.0f; // Pixels of the picture
        float y = 0.0f;
    };

    struct MousePlace
    {
        float x = 0.0f; // Shares of the picture's width and height, from its top left
        float y = 0.0f;
    };

    struct MouseButton
    {
        int number = 0; // 1 is the left one, 2 the middle, 3 the right, and others follow
        bool isDown = false;
    };

    struct MouseWheel
    {
        float across = 0.0f; // Notches, to the right
        float up = 0.0f;
    };

    struct KeyChange
    {
        static constexpr std::uint8_t SHIFT = 1;
        static constexpr std::uint8_t CONTROL = 2;
        static constexpr std::uint8_t ALT = 4;

        int key = 0; // As Windows numbers them, by their place on a US keyboard
        std::uint8_t with = 0; // Those that go with it, as phones don't always send them themselves
        bool isDown = false;
    };

    struct Typing
    {
        std::string text; // UTF-8
    };

    struct FingerChange
    {
        enum class Kind
        {
            HELD, // On the screen
            LIFTED,
            ALL_LIFTED
        };

        std::uint32_t id = 0;
        Kind kind = Kind::HELD;
        float x = 0.0f; // As for MousePlace
        float y = 0.0f;
    };

    struct PenChange
    {
        float x = 0.0f; // As for MousePlace
        float y = 0.0f;
        bool isDown = false; // Rather than above the screen
        bool isGone = false;
        bool hasButton = false; // Its first one, held down
    };

    struct PadChange
    {
        // Each in its own bit
        static constexpr std::uint32_t UP = 0x1, DOWN = 0x2, LEFT = 0x4, RIGHT = 0x8, START = 0x10, BACK = 0x20, LEFT_STICK = 0x40, RIGHT_STICK = 0x80;
        static constexpr std::uint32_t LEFT_BUMPER = 0x100, RIGHT_BUMPER = 0x200, GUIDE = 0x400, A = 0x1000, B = 0x2000, X = 0x4000, Y = 0x8000;

        int number = 0;
        bool isGone = false;
        std::uint32_t buttons = 0;
        float leftTrigger = 0.0f; // From 0 to 1
        float rightTrigger = 0.0f;
        float leftX = 0.0f; // From -1 to 1, to the right and up
        float leftY = 0.0f;
        float rightX = 0.0f;
        float rightY = 0.0f;
    };

    // Comes before what one does, but not from older apps
    struct PadArrival
    {
        enum class Maker
        {
            UNKNOWN,
            MICROSOFT,
            SONY,
            NINTENDO
        };

        int number = 0;
        Maker maker = Maker::UNKNOWN;
        bool canFeelMotion = false;
    };

    // One is lying still when it's only pulled by gravity, 9.8 metres a second squared upwards. x is to its right, y up, z towards the player.
    struct PadMotion
    {
        int number = 0;
        bool isTurning = false; // In degrees a second. Or else it's what pulls it, in metres a second squared.
        float x = 0.0f;
        float y = 0.0f;
        float z = 0.0f;
    };

    // Some of it was lost, so nothing counts as held any more
    struct AllLetGo
    {
    };

    using Input = std::variant<MouseMove, MousePlace, MouseButton, MouseWheel, KeyChange, Typing, FingerChange, PenChange, PadChange, PadArrival, PadMotion, AllLetGo>;
}
