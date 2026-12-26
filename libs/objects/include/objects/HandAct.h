#pragma once

#include <string>

#include <core/Data.h>
#include <core/Result.h>

#include "Id.h"

namespace objects
{
    class World;

    // Something that's done by hand in a game while it plays, to see what comes of it
    struct HandAct
    {
        enum class Kind
        {
            ACT, // An object does something it can be told to
            TELL, // An event is told of, with what it usually carries, by an object or by nobody
            TRY // A link does what it's for, whatever is on the way there
        };

        Kind kind = Kind::ACT;
        Id of{}; // The object, or the link
        std::string name{}; // Of the action or the event
        std::string with{}; // What the action takes
    };

    // In that world or its Global scene. Fails with why it couldn't be done.
    [[nodiscard]] core::Result<bool> doByHand(World& world, const HandAct& act);

    // For sending one to another program
    core::Data writeAct(const HandAct& act);
    HandAct readAct(const core::Data& data);
}
