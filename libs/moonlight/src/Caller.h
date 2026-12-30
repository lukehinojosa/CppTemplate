#pragma once

#include <chrono>
#include <memory>
#include <optional>
#include <string>

#include <asio.hpp>
#include <mbedtls/ssl.h>

#include "Request.h"
#include "moonlight/Identity.h"

namespace moonlight
{
    // How connections are encrypted: with our certificate, and asking for that of whoever calls
    class SecureSetup
    {
    public:
        // While that stays as it is
        explicit SecureSetup(Identity& identity);
        ~SecureSetup();
        SecureSetup(const SecureSetup&) = delete;
        SecureSetup& operator=(const SecureSetup&) = delete;

        [[nodiscard]] bool isReady() const { return mIsReady; }
        const mbedtls_ssl_config& getConfig() const { return mConfig; }

    private:
        mbedtls_ssl_config mConfig{};
        bool mIsReady = false;
    };

    // Someone who asks for one thing, is answered, and leaves
    class Caller
    {
    public:
        // Encrypted, if there's a setup for that
        Caller(asio::ip::tcp::socket socket, const SecureSetup* pSetup);
        ~Caller();
        Caller(const Caller&) = delete;
        Caller& operator=(const Caller&) = delete;

        // Takes in and sends off what it can without waiting
        void update();
        // What was asked, once
        std::optional<Request> takeRequest();
        // Or whatever they said so far, for who knows by themselves when that's all. Nothing more is heard once it's taken.
        std::string_view getReceived() const;
        std::string takeReceived();
        void answer(std::string text);
        // Leaves the time it takes to type a PIN
        void bePatient();
        [[nodiscard]] bool isGone() const { return mIsGone; }

        [[nodiscard]] bool isSecure() const { return mIsSecure; }
        // Why it couldn't be encrypted, or empty
        const std::string& getTrouble() const { return mTrouble; }
        // The one it proved to be its own, or empty
        ByteView getCertificate() const;
        const std::string& getAddress() const { return mAddress; }
        // This computer's, on the network it came through
        const std::string& getOwnAddress() const { return mOwnAddress; }

    private:
        using Clock = std::chrono::steady_clock;

        // Whether they're still there. Each does as much as goes without waiting.
        [[nodiscard]] bool greet();
        void explain(int result);
        [[nodiscard]] bool receive();
        [[nodiscard]] bool send();
        [[nodiscard]] bool readSome(std::span<unsigned char> room, std::size_t& count);
        [[nodiscard]] bool writeSome(std::string_view text, std::size_t& count);

        asio::ip::tcp::socket mSocket;
        mbedtls_ssl_context mSecure{};
        std::string mAddress;
        std::string mOwnAddress;
        std::string mTrouble;
        std::string mReceived;
        std::string mAnswer;
        std::size_t mSent = 0;
        Clock::time_point mEnd;
        bool mIsSecure = false;
        bool mIsGreeted = false;
        bool mIsHeard = false;
        bool mIsGone = false;
    };
}
