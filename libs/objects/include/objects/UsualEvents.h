#pragma once

#include <string>
#include <string_view>

#include "GameObject.h"

// The events that the engine's own components tell of. Those in code of its own have onClick(), onTouch() and onKnock() for
// the same.
namespace objects
{
    // Whether it's one of these, or of those in InputEvents.h
    [[nodiscard]] bool isUsualEvent(std::string_view name);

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

    // By a Walker when what they do changes: idle, walk, run, jump or fall, whatever their looks call those, or another move they
    // were told to do. By a Model or a Sprite that nobody walks about as when it goes on to another of its own.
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
    // "land", and of "footstep" when their looks have no marks for that.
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
}
