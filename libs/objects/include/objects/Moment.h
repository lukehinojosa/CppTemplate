#pragma once

#include <cstddef>
#include <memory>
#include <vector>

#include "Id.h"

namespace objects
{
    // How a World was while it played, for going back to. World::keepMoment() makes them. One shares what hasn't changed with
    // the one before it, so many of them take little room.
    struct Moment
    {
        // An object with its components, or for none, the rest of what a world has
        struct Part
        {
            Id id;
            std::vector<std::byte> bytes;
        };
        using Shared = std::shared_ptr<const Part>;

        double seconds = 0.0; // It had been played for
        std::vector<Shared> objects{}; // In the order they were made
        Shared pRest{};
    };
}
