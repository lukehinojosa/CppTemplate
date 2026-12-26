#pragma once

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
}
