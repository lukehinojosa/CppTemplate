#pragma once

#include <atomic>
#include <string>

#include <asio.hpp>
#include <net/TcpSocket.h>

#include "moonlight/Identity.h"

namespace moonlight
{
    // A port that a phone sends something to first, which tells where to send it things from there. It's for one thread once
    // it's open, but for what says otherwise.
    class PhonePort
    {
    public:
        struct Target
        {
            std::string address; // Which has to match, unless it says the secret
            std::string secret;
        };

        // The port asked for, or another that's free. False when there's none.
        [[nodiscard]] bool open(std::uint16_t port, net::Reach reach, Target target);
        void close();
        [[nodiscard]] bool isOpen() const { return mSocket.is_open(); }
        std::uint16_t getNumber() const { return mNumber; }

        // Hears what the phone sent since the last time
        void listen();
        // Whether it's known where to send to. From any thread.
        [[nodiscard]] bool isFound() const { return mIsFound; }
        // Waits a little when there's no room
        [[nodiscard]] bool send(ByteView packet);

    private:
        asio::io_context mContext;
        asio::ip::udp::socket mSocket{ mContext };
        std::uint16_t mNumber = 0;
        Target mTarget;
        asio::ip::udp::endpoint mPlace; // Of the phone
        std::atomic<bool> mIsFound = false;
    };
}
