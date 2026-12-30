#pragma once

#include <cstdint>
#include <memory>
#include <optional>
#include <span>
#include <string>
#include <vector>

namespace moonlight
{
    using Bytes = std::vector<std::uint8_t>;
    using ByteView = std::span<const std::uint8_t>;

    // Someone else's, such as the one a phone shows whenever it connects
    class Certificate
    {
    public:
        Certificate();
        ~Certificate();
        Certificate(const Certificate&) = delete;
        Certificate& operator=(const Certificate&) = delete;

        // From text, as they're usually kept. False when it isn't one, or has a kind of key that Moonlight doesn't use.
        [[nodiscard]] bool read(const std::string& text);
        // What tells it from any other, and empty before it's read
        ByteView getBytes() const;
        ByteView getSignature() const;
        // Whether whoever has its key signed that message
        [[nodiscard]] bool hasSigned(ByteView message, ByteView signature) const;

    private:
        struct Impl;
        std::unique_ptr<Impl> mpImpl;
    };

    // Who this computer is to the phones that are paired with it: a key, and a certificate for that. Without the key nobody
    // else can pass for it, so that's never to leave this computer.
    class Identity
    {
    public:
        Identity();
        ~Identity();
        Identity(const Identity&) = delete;
        Identity& operator=(const Identity&) = delete;

        // A new one, which takes up to a second or two
        [[nodiscard]] bool make();
        // One that was made before, both as text. False when they don't belong together.
        [[nodiscard]] bool read(const std::string& certificate, const std::string& key);
        [[nodiscard]] bool isReady() const;

        const std::string& getCertificate() const;
        const std::string& getKey() const;
        ByteView getSignature() const; // Of its certificate
        // Empty if it couldn't
        Bytes sign(ByteView message);
        // As many bytes that nobody can guess, or empty if there are none to be had
        Bytes makeSecret(std::size_t size);

    private:
        friend class SecureSetup;

        struct Impl;
        std::unique_ptr<Impl> mpImpl;
    };
}
