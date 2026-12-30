#pragma once

#include <span>
#include <string>
#include <string_view>

#include "GameObject.h"

// The events that the engine's own components tell of. Those in code of its own have onClick(), onTouch() and onKnock() for
// the same.
namespace objects
{
    // Whether it's one of these, or of those in InputEvents.h
    [[nodiscard]] bool isUsualEvent(std::string_view name);
    // Those that happen to something at one moment, so that sounds and effects can go off with them
    std::span<const std::string_view> getBehaviourEvents();
    [[nodiscard]] bool isBehaviourEvent(std::string_view name);

    // By a Button
    struct Clicked
    {
        static constexpr const char* TYPE = "Clicked";
    };

    // By a Body that's a trigger, when something comes into it
    struct Entered
    {
        static constexpr const char* TYPE = "Entered";

        Reference<GameObject> other;

        void visit(Properties& values) { values("other", other); }
    };

    struct Left
    {
        static constexpr const char* TYPE = "Left";

        Reference<GameObject> other;

        void visit(Properties& values) { values("other", other); }
    };

    // By a Body or a Character, when something solid runs into it or it into that
    struct Knocked
    {
        static constexpr const char* TYPE = "Knocked";

        Reference<GameObject> other; // None when it isn't part of any object
        float speed = 0.0f; // Metres a second

        void visit(Properties& values)
        {
            values("other", other);
            values("speed", speed);
        }
    };

    // By a Body or a Character that goes into water
    struct EnteredWater
    {
        static constexpr const char* TYPE = "EnteredWater";

        float speed = 0.0f; // Metres a second

        void visit(Properties& values) { values("speed", speed); }
    };

    struct LeftWater
    {
        static constexpr const char* TYPE = "LeftWater";
    };

    // By a Character whose head goes under water
    struct WentUnder
    {
        static constexpr const char* TYPE = "WentUnder";
    };

    struct CameUp
    {
        static constexpr const char* TYPE = "CameUp";

        float seconds = 0.0f; // That they were under

        void visit(Properties& values) { values("seconds", seconds, { .unit = "s" }); }
    };

    // By a Walker when what they do changes: idle, walk, run, jump, fall, wade, swim or dive, whatever their looks call those, or another move
    // they were told to do. By a Model or a Sprite that nobody walks about as when it goes on to another of its own.
    struct Began
    {
        static constexpr const char* TYPE = "Began";

        std::string move{};

        void visit(Properties& values) { values("move", move); }
    };

    // By a Model, at the end of an animation that doesn't go round
    struct Finished
    {
        static constexpr const char* TYPE = "Finished";

        std::string move{};

        void visit(Properties& values) { values("move", move); }
    };

    // By a Model, at a mark in what it does. They're put there in the editor, or by whoever made the model. A Walker tells of
    // "land", and of "footstep" or, in water, "stroke" when their looks have no marks for that.
    struct Reached
    {
        static constexpr const char* TYPE = "Reached";

        std::string mark{}; // Such as "footstep"
        std::string move{};

        void visit(Properties& values)
        {
            values("mark", mark);
            values("move", move);
        }
    };

    // By a Pickup, when the player takes it
    struct PickedUp
    {
        static constexpr const char* TYPE = "PickedUp";

        std::string what{}; // The name it counts for
        int worth = 1;

        void visit(Properties& values)
        {
            values("what", what);
            values("worth", worth);
        }
    };

    // By a Door, when it starts to
    struct Opened
    {
        static constexpr const char* TYPE = "Opened";
    };

    struct Closed
    {
        static constexpr const char* TYPE = "Closed";
    };

    // By a Door, a Goal or anything else that wants something first, when the player hasn't got it
    struct Refused
    {
        static constexpr const char* TYPE = "Refused";

        std::string needs{};
        int amount = 1;

        void visit(Properties& values)
        {
            values("needs", needs);
            values("amount", amount);
        }
    };

    // By Health, with how much is left
    struct Hurt
    {
        static constexpr const char* TYPE = "Hurt";

        Reference<GameObject> by; // None when it wasn't an object
        float left = 0.0f;

        void visit(Properties& values)
        {
            values("by", by);
            values("left", left);
        }
    };

    struct Healed
    {
        static constexpr const char* TYPE = "Healed";

        float left = 0.0f;

        void visit(Properties& values) { values("left", left); }
    };

    // When there's none left
    struct Died
    {
        static constexpr const char* TYPE = "Died";
    };

    // By a Patrol, when it goes after someone
    struct Noticed
    {
        static constexpr const char* TYPE = "Noticed";

        Reference<GameObject> who;

        void visit(Properties& values) { values("who", who); }
    };

    struct LostSight
    {
        static constexpr const char* TYPE = "LostSight";
    };

    // By a Talker, with each line
    struct Said
    {
        static constexpr const char* TYPE = "Said";

        std::string line{};

        void visit(Properties& values) { values("line", line); }
    };

    // By a Talker that has got what they wanted, or given what they have
    struct Agreed
    {
        static constexpr const char* TYPE = "Agreed";

        std::string gives{}; // The name of what the player has one more of, or empty

        void visit(Properties& values) { values("gives", gives); }
    };

    // By a Checkpoint, when the player goes back there from then on
    struct Remembered
    {
        static constexpr const char* TYPE = "Remembered";
    };

    // By a Goal, once the level is won
    struct Won
    {
        static constexpr const char* TYPE = "Won";
    };

    // By a Lifter
    struct Lifted
    {
        static constexpr const char* TYPE = "Lifted";

        Reference<GameObject> what;

        void visit(Properties& values) { values("what", what); }
    };

    struct TookSand
    {
        static constexpr const char* TYPE = "TookSand";

        float litres = 0.0f;

        void visit(Properties& values) { values("litres", litres); }
    };

    struct LetSandGo
    {
        static constexpr const char* TYPE = "LetSandGo";

        float speed = 0.0f; // Metres a second

        void visit(Properties& values) { values("speed", speed, { .unit = "m/s" }); }
    };

    struct LetGo
    {
        static constexpr const char* TYPE = "LetGo";

        Reference<GameObject> what;

        void visit(Properties& values) { values("what", what); }
    };
}
