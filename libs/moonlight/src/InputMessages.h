#pragma once

#include <optional>
#include <vector>

#include "Crypto.h"
#include "moonlight/Input.h"

namespace moonlight
{
    // What a phone said about its input, out of a message on the control channel. Nothing when that makes no sense, or it's
    // something nobody here has a use for.
    std::optional<Input> readInput(ByteView body);

    // Puts it behind what waits already, or into the last of that when nothing is lost by it, as with a mouse that moves on
    void addInput(std::vector<Input>& waiting, Input next);

    // How a controller is asked to shake, each from 0 to 1, or to say how it's moved
    constexpr std::uint16_t SHAKE = 0x010B;
    constexpr std::uint16_t FEEL_MOTION = 0x5501;
    Bytes writeShake(int pad, float heavy, float light);
    Bytes writeMotionWish(int pad, bool isTurning, int timesPerSecond);
}
