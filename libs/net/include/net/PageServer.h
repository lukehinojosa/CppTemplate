#pragma once

#include <cstddef>
#include <cstdint>
#include <memory>
#include <optional>
#include <span>
#include <string>
#include <string_view>

#include "TcpSocket.h"

namespace net
{
    // Gives one page to a browser and then talks with it through a WebSocket. Only someone who has the whole address gets it,
    // as that ends in a key. One browser at a time, the newest. Safe to poll once per frame (desktop only, built on Asio).
    class PageServer
    {
    public:
        // Of one message from the page
        static constexpr std::size_t MOST_HEARD = 4096;
        // The page has to say something at least this often, or it counts as gone
        static constexpr double MOST_SILENCE = 10.0;

        PageServer();
        ~PageServer();
        PageServer(const PageServer&) = delete;
        PageServer& operator=(const PageServer&) = delete;

        // The page is at /<key>, and its WebSocket at /<key>/live. Port 0 lets the OS pick a free one. False if it's taken.
        [[nodiscard]] bool open(std::string page, std::string key, std::uint16_t port, Reach reach);
        void close();
        [[nodiscard]] bool isOpen() const;
        std::uint16_t getLocalPort() const;

        // Takes in and sends off what it can without waiting
        void update();
        // Whether the page is there and listening
        [[nodiscard]] bool isConnected() const;
        // How many have connected so far, to tell a new one from the one before
        int getConnections() const;

        // Queues one message, or false when there's nobody for it
        [[nodiscard]] bool send(std::span<const std::uint8_t> message);
        [[nodiscard]] bool sendText(std::string_view message);
        // The next message from the page, or nothing
        [[nodiscard]] std::optional<std::string> receive();
        // Bytes queued but not yet handed to the OS
        std::size_t getPendingSendBytes() const;

    private:
        struct Caller;
        struct Impl;

        void accept();
        void hear(Caller& caller);
        void answer(Caller& caller);
        void welcome(Caller& caller, std::string_view socketKey);
        void readPage();
        void writePage();
        void letGo();

        std::unique_ptr<Impl> mpImpl;
    };
}
