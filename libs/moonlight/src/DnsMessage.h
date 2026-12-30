#pragma once

#include <array>
#include <cstdint>
#include <string>
#include <vector>

#include "moonlight/Identity.h"

// How computers tell each other on a network what they offer, without anyone who keeps a list (multicast DNS)
namespace moonlight
{
    struct Announcement
    {
        std::string name; // As people see it
        std::string host; // This computer's, only for this. Letters, digits and dashes.
        std::uint16_t port = 0;
        std::array<std::uint8_t, 4> address{};
    };

    struct DnsQuestion
    {
        bool isForUs = false; // For whoever Moonlight can connect to, or for this one by name
        bool isForKinds = false; // For whatever kinds of things there are
    };

    // Nonsense asks for nothing
    DnsQuestion readQuestion(ByteView message, const Announcement& own);
    // All there is to know about it, or that it's gone
    Bytes writeAnnouncement(const Announcement& own, bool isLeaving);
    // That there's something of this kind at all
    Bytes writeKind();
}
