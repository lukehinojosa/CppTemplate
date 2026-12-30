#pragma once

#include <memory>
#include <string>
#include <vector>

#include <net/TcpSocket.h>

#include "Crypto.h"

namespace moonlight
{
    // What a phone and this computer tell each other during a stream (ENet), encrypted with a key that only they know. It
    // has input in it too. Only one thread may use it.
    class ControlChannel
    {
    public:
        struct Message
        {
            std::uint16_t kind = 0;
            Bytes body;
        };

        // Who may come
        struct Guest
        {
            std::string address;
            std::uint32_t number = 0; // That it has to say, unless it's too old for that
            Bytes key;
        };

        ControlChannel();
        ~ControlChannel();
        ControlChannel(const ControlChannel&) = delete;
        ControlChannel& operator=(const ControlChannel&) = delete;

        // There, or anywhere that's free. False when nothing can listen here.
        [[nodiscard]] bool open(std::uint16_t port, net::Reach reach, Guest guest);
        void close();
        [[nodiscard]] bool isOpen() const;
        std::uint16_t getPort() const;

        // Waits that long for something to happen, but no longer
        void update(std::uint32_t milliseconds);
        [[nodiscard]] bool isConnected() const;
        // Whether it was connected once, and isn't any more
        [[nodiscard]] bool hasLeft() const;
        // How many milliseconds something takes to get there and back lately, or nought
        int getDelay() const;
        std::vector<Message> takeMessages();
        void send(std::uint16_t kind, ByteView body);
        // Lets it leave once it has heard everything
        void sayGoodbye();

    private:
        struct Impl;
        std::unique_ptr<Impl> mpImpl;
    };
}
