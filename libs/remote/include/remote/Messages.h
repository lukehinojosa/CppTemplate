#pragma once

#include <cstdint>
#include <string>

#include <core/Data.h>
#include <engine/FrameCosts.h>
#include <engine/GameWatcher.h>

// What a running game and the editor tell each other, besides the objects
namespace remote
{
    constexpr int VERSION = 2; // Another one whenever either side couldn't make sense of the other's older messages

    // How a running game is doing
    struct Status
    {
        std::string title{};
        std::string scene{};
        bool isHeld = false;
        int stepsDue = 0;
        bool isInHeadset = false;
        double frameSeconds = 0.0; // For each, lately
        engine::RunningGame::Eye eye{};
        core::Data values = core::Data::makeGroup(); // What's published, by name
    };

    core::Data writeStatus(const Status& status);
    Status readStatus(const core::Data& data);
    core::Data writeCosts(const engine::FrameCosts& costs);
    // Leaves them as they are when it can't be read
    void readCosts(const core::Data& data, engine::FrameCosts& costs);

    core::Data writeNumbers(std::initializer_list<float> numbers);
    float readNumber(const core::Data& list, std::size_t which);
}
