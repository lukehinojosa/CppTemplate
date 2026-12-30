#pragma once

#include <initializer_list>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

// How Moonlight and a computer agree on a stream (RTSP): each says something in plain text, and gets an answer
namespace moonlight
{
    struct StreamMessage
    {
        std::string command; // Such as SETUP
        std::string target; // Such as streamid=video/0/0
        int number = 0; // Which the answer repeats
        std::vector<std::pair<std::string, std::string>> values; // Such as x-nv-video[0].maxFPS and 60

        // The number by that name, or the other one if there's none that makes sense
        int get(std::string_view name, int otherwise) const;
    };

    // Whether all of it is there
    [[nodiscard]] bool isWholeMessage(std::string_view text);
    // Nothing when it makes no sense
    std::optional<StreamMessage> readMessage(std::string_view text);

    // Something like Transport and server_port=47998
    using StreamOptions = std::initializer_list<std::pair<std::string_view, std::string>>;
    std::string writeReply(int number, StreamOptions options = {}, std::string_view body = {});
    std::string writeRefusal(int number, std::string_view status);
}
