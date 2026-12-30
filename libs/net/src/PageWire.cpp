#include "PageWire.h"

#include <algorithm>
#include <array>
#include <bit>

#include "core/Assert.h"

namespace net
{
    namespace
    {
        constexpr std::string_view LINE_END = "\r\n";
        constexpr std::string_view REQUEST_END = "\r\n\r\n";
        constexpr std::string_view SOCKET_WORDS = "258EAFA5-E914-47DA-95CA-C5AB0DC85B11"; // The same for everyone, from the standard
        constexpr std::size_t MOST_LINES = 100;
        constexpr std::size_t BLOCK = 64;
        constexpr std::size_t MASK = 4;

        using Hash = std::array<std::uint32_t, 5>;

        // One step of SHA-1, which is all that browsers accept here. It isn't what keeps anyone out.
        void mix(Hash& hash, std::span<const std::uint8_t> block)
        {
            if (!CORE_ASSERT(block.size() == BLOCK))
            {
                return;
            }
            std::array<std::uint32_t, 80> words{};
            for (std::size_t i = 0; i < words.size(); i++)
            {
                const std::uint32_t given = i < 16 ? (std::uint32_t)block[i * 4] << 24 | (std::uint32_t)block[i * 4 + 1] << 16 | (std::uint32_t)block[i * 4 + 2] << 8 | block[i * 4 + 3] : 0;
                words[i] = i < 16 ? given : std::rotl(words[i - 3] ^ words[i - 8] ^ words[i - 14] ^ words[i - 16], 1);
            }
            std::uint32_t a = hash[0];
            std::uint32_t b = hash[1];
            std::uint32_t c = hash[2];
            std::uint32_t d = hash[3];
            std::uint32_t e = hash[4];
            for (std::size_t i = 0; i < words.size(); i++)
            {
                const std::uint32_t part = i < 20 ? ((b & c) | (~b & d)) + 0x5A827999u : i < 40 ? (b ^ c ^ d) + 0x6ED9EBA1u : i < 60 ? ((b & c) | (b & d) | (c & d)) + 0x8F1BBCDCu : (b ^ c ^ d) + 0xCA62C1D6u;
                const std::uint32_t next = std::rotl(a, 5) + part + e + words[i];
                e = d;
                d = c;
                c = std::rotl(b, 30);
                b = a;
                a = next;
            }
            hash = { hash[0] + a, hash[1] + b, hash[2] + c, hash[3] + d, hash[4] + e };
            CORE_ASSERT(words[0] == ((std::uint32_t)block[0] << 24 | (std::uint32_t)block[1] << 16 | (std::uint32_t)block[2] << 8 | block[3]));
        }

        std::array<std::uint8_t, 20> hashText(std::string_view text)
        {
            std::vector<std::uint8_t> bytes(text.begin(), text.end());
            bytes.push_back(0x80);
            bytes.resize((bytes.size() + 8 + BLOCK - 1) / BLOCK * BLOCK);
            const std::uint64_t bits = (std::uint64_t)text.size() * 8;
            for (std::size_t i = 0; i < 8; i++)
            {
                bytes[bytes.size() - 1 - i] = (std::uint8_t)(bits >> (i * 8));
            }
            CORE_ASSERT(bytes.size() % BLOCK == 0);
            Hash hash = { 0x67452301u, 0xEFCDAB89u, 0x98BADCFEu, 0x10325476u, 0xC3D2E1F0u };
            for (std::size_t i = 0; i < bytes.size(); i += BLOCK)
            {
                mix(hash, std::span(bytes).subspan(i, BLOCK));
            }
            std::array<std::uint8_t, 20> result{};
            for (std::size_t i = 0; i < result.size(); i++)
            {
                result[i] = (std::uint8_t)(hash[i / 4] >> (24 - i % 4 * 8));
            }
            CORE_ASSERT(hash.size() * 4 == result.size());
            return result;
        }

        std::string writeBase64(std::span<const std::uint8_t> bytes)
        {
            constexpr std::string_view LETTERS = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
            std::string text;
            CORE_ASSERT(!bytes.empty());
            for (std::size_t i = 0; i < bytes.size(); i += 3)
            {
                const std::size_t left = std::min<std::size_t>(bytes.size() - i, 3);
                const std::uint32_t three = (std::uint32_t)bytes[i] << 16 | (left > 1 ? (std::uint32_t)bytes[i + 1] << 8 : 0u) | (left > 2 ? (std::uint32_t)bytes[i + 2] : 0u);
                text += LETTERS[three >> 18 & 63];
                text += LETTERS[three >> 12 & 63];
                text += left > 1 ? LETTERS[three >> 6 & 63] : '=';
                text += left > 2 ? LETTERS[three & 63] : '=';
            }
            CORE_ASSERT(text.size() == (bytes.size() + 2) / 3 * 4);
            return text;
        }

        std::string_view trim(std::string_view text)
        {
            const std::size_t first = text.find_first_not_of(" \t");
            const std::size_t last = text.find_last_not_of(" \t");
            return first == std::string_view::npos ? std::string_view() : text.substr(first, last - first + 1);
        }

        [[nodiscard]] bool isSame(std::string_view a, std::string_view b)
        {
            const auto lower = [](char letter) { return letter >= 'A' && letter <= 'Z' ? (char)(letter - 'A' + 'a') : letter; };
            return std::equal(a.begin(), a.end(), b.begin(), b.end(), [&lower](char x, char y) { return lower(x) == lower(y); });
        }

        void takeHeader(PageRequest& request, std::string_view line)
        {
            const std::size_t colon = line.find(':');
            if (colon == std::string_view::npos)
            {
                return;
            }
            CORE_ASSERT(colon < line.size());
            const std::string_view name = line.substr(0, colon);
            const std::string_view value = trim(line.substr(colon + 1));
            if (isSame(name, "Host"))
            {
                request.host = value;
            }
            else if (isSame(name, "Origin"))
            {
                request.origin = value;
            }
            else if (isSame(name, "Sec-WebSocket-Key"))
            {
                request.socketKey = value;
            }
        }
    }

    bool isWholeRequest(std::string_view text)
    {
        return text.find(REQUEST_END) != std::string_view::npos;
    }

    std::optional<PageRequest> readRequest(std::string_view text)
    {
        constexpr std::string_view GET = "GET ";
        const std::size_t end = text.find(LINE_END);
        const std::string_view first = text.substr(0, end);
        const std::size_t pathEnd = first.find(' ', GET.size());
        if (end == std::string_view::npos || !first.starts_with("GET /") || pathEnd == std::string_view::npos || !first.substr(pathEnd + 1).starts_with("HTTP/1."))
        {
            return std::nullopt;
        }
        PageRequest request;
        request.path = first.substr(GET.size(), pathEnd - GET.size());
        std::string_view left = text.substr(end + LINE_END.size());
        for (std::size_t i = 0; i < MOST_LINES && !left.empty(); i++)
        {
            const std::size_t lineEnd = std::min(left.find(LINE_END), left.size());
            takeHeader(request, left.substr(0, lineEnd));
            left.remove_prefix(std::min(lineEnd + LINE_END.size(), left.size()));
        }
        CORE_ASSERT(!request.path.empty());
        CORE_ASSERT(request.path.front() == '/');
        return request;
    }

    std::string writeAnswer(std::string_view status, std::string_view type, std::string_view body)
    {
        CORE_ASSERT(!status.empty());
        CORE_ASSERT(!type.empty());
        std::string text = "HTTP/1.1 ";
        text.append(status).append("\r\nContent-Type: ").append(type).append("\r\nContent-Length: ").append(std::to_string(body.size()));
        text += "\r\nCache-Control: no-store\r\nReferrer-Policy: no-referrer\r\nX-Content-Type-Options: nosniff\r\nX-Frame-Options: DENY\r\nConnection: close\r\n\r\n";
        text += body;
        return text;
    }

    std::string writeAgreement(std::string_view socketKey)
    {
        CORE_ASSERT(!socketKey.empty());
        const std::string accepted = writeBase64(hashText(std::string(socketKey).append(SOCKET_WORDS)));
        CORE_ASSERT(accepted.size() == 28);
        return "HTTP/1.1 101 Switching Protocols\r\nUpgrade: websocket\r\nConnection: Upgrade\r\nSec-WebSocket-Accept: " + accepted + "\r\n\r\n";
    }

    void addFrame(std::vector<std::uint8_t>& to, FrameKind kind, std::span<const std::uint8_t> message)
    {
        const std::size_t before = to.size();
        const std::size_t size = message.size();
        const int bytes = size < 126 ? 0 : size < 65536 ? 2 : 8;
        to.push_back((std::uint8_t)(0x80 | (int)kind));
        to.push_back((std::uint8_t)(bytes == 0 ? size : bytes == 2 ? 126 : 127));
        for (int i = bytes - 1; i >= 0; i--)
        {
            to.push_back((std::uint8_t)((std::uint64_t)size >> (i * 8)));
        }
        to.insert(to.end(), message.begin(), message.end());
        CORE_ASSERT(to.size() == before + 2 + (std::size_t)bytes + size);
        CORE_ASSERT((int)kind < 16);
    }

    HeardFrame readFrame(std::string_view received, std::size_t mostBytes)
    {
        HeardFrame frame;
        CORE_ASSERT(mostBytes < 65536);
        if (received.size() < 2)
        {
            return frame;
        }
        const std::uint8_t head = (std::uint8_t)received[0];
        const std::uint8_t length = (std::uint8_t)received[1];
        const bool isLong = (length & 127) == 126;
        const std::size_t first = isLong ? 4 : 2;
        if (received.size() < first)
        {
            return frame;
        }
        const std::size_t size = isLong ? (std::size_t)(std::uint8_t)received[2] << 8 | (std::uint8_t)received[3] : (std::size_t)(length & 127);
        // Browsers mask what they send, and what a page of ours says is never split up
        frame.isWrong = (length & 128) == 0 || (head & 0xF0) != 0x80 || (length & 127) == 127 || size > mostBytes;
        if (frame.isWrong || received.size() < first + MASK + size)
        {
            return frame;
        }
        frame.kind = head & 15;
        frame.message = received.substr(first + MASK, size);
        for (std::size_t i = 0; i < size; i++)
        {
            frame.message[i] = (char)(frame.message[i] ^ received[first + i % MASK]);
        }
        frame.size = first + MASK + size;
        CORE_ASSERT(frame.size <= received.size());
        return frame;
    }
}
