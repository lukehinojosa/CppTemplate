#pragma once

#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <vector>

// How browsers ask for a page, and what goes through a WebSocket. PageServer uses it.
namespace net
{
    struct PageRequest
    {
        std::string path;
        std::string host; // As the browser was told it
        std::string origin; // The page it comes from, if it does
        std::string socketKey; // When it wants a WebSocket
    };

    // Whether all of it is there
    [[nodiscard]] bool isWholeRequest(std::string_view text);
    // Nothing when it isn't one that could be answered
    [[nodiscard]] std::optional<PageRequest> readRequest(std::string_view text);
    // The whole of an answer, after which there's nothing more
    std::string writeAnswer(std::string_view status, std::string_view type, std::string_view body);
    // Agrees to a WebSocket with that key
    std::string writeAgreement(std::string_view socketKey);

    enum class FrameKind
    {
        TEXT = 1,
        BYTES = 2,
        CLOSE = 8
    };

    void addFrame(std::vector<std::uint8_t>& to, FrameKind kind, std::span<const std::uint8_t> message);

    struct HeardFrame
    {
        std::size_t size = 0; // How much of what was received it took, or 0 when it isn't all there yet
        int kind = 0;
        std::string message;
        bool isWrong = false; // Nothing after it can be trusted either
    };

    HeardFrame readFrame(std::string_view received, std::size_t mostBytes);
}
