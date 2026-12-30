#pragma once

#include <chrono>
#include <memory>
#include <vector>

#include <asio.hpp>

#include "DnsMessage.h"

namespace moonlight
{
    // Tells everyone on this computer's networks that Moonlight can connect to it, whenever they ask
    class Announcer
    {
    public:
        static constexpr std::uint16_t PORT = 5353; // The same for everyone

        Announcer() = default;
        ~Announcer();
        Announcer(const Announcer&) = delete;
        Announcer& operator=(const Announcer&) = delete;

        // On the network of each of these addresses. How many of them that worked for.
        std::size_t start(const Announcement& own, const std::vector<std::string>& addresses, std::uint16_t port = PORT);
        // Tells them that it's gone
        void stop();
        // Hears and answers without waiting
        void update();

    private:
        using Clock = std::chrono::steady_clock;

        struct Place
        {
            explicit Place(asio::io_context& context) : socket(context) {}

            asio::ip::udp::socket socket;
            Announcement own;
            Clock::time_point next{}; // Nobody is to be told more often than this
            int unasked = 0; // How often it was said without being asked
            bool isWanted = true;
            bool isKindWanted = false;
        };

        [[nodiscard]] static bool open(Place& place, std::uint16_t port);
        static void hear(Place& place);
        void tell(Place& place, const Bytes& message) const;

        asio::io_context mContext;
        std::vector<std::unique_ptr<Place>> mPlaces;
        std::uint16_t mPort = PORT;
    };
}
