#pragma once

#include <string>
#include <vector>

namespace net
{
    // One of this computer's, on a network it's connected to
    struct OwnAddress
    {
        std::string name; // Of the way there, such as "Wi-Fi"
        std::string host;
        bool isLikely = false; // It leads somewhere, rather than being for programs on this computer
    };

    // The likely ones first. Empty when it isn't connected to any.
    std::vector<OwnAddress> listOwnAddresses();
}
