#include "StreamMessage.h"

#include <algorithm>
#include <charconv>

#include "core/Assert.h"

namespace moonlight
{
    namespace
    {
        constexpr std::string_view END = "\r\n\r\n";
        constexpr std::size_t MOST_LINES = 512;
        constexpr std::size_t MOST_BODY = 65536;

        std::string_view trim(std::string_view text)
        {
            constexpr std::string_view EMPTY = " \t\r\n";
            const std::size_t start = text.find_first_not_of(EMPTY);
            return start == std::string_view::npos ? std::string_view() : text.substr(start, text.find_last_not_of(EMPTY) - start + 1);
        }

        std::optional<int> readNumber(std::string_view text)
        {
            int number = 0;
            const std::string_view digits = trim(text);
            const std::from_chars_result result = std::from_chars(digits.data(), digits.data() + digits.size(), number);
            return result.ec == std::errc() ? std::optional<int>(number) : std::nullopt;
        }

        // The next line, which is taken off the text
        std::string_view takeLine(std::string_view& text)
        {
            const std::size_t end = text.find('\n');
            const std::string_view line = text.substr(0, end);
            text.remove_prefix(end == std::string_view::npos ? text.size() : end + 1);
            return trim(line);
        }

        // What stands behind a name and a colon in one of the lines, however the name is written
        std::string_view findOption(std::string_view lines, std::string_view name)
        {
            const auto isAlike = [](char a, char b) { return (a | 0x20) == (b | 0x20); };
            CORE_ASSERT(!name.empty());
            for (std::size_t i = 0; i < MOST_LINES && !lines.empty(); i++)
            {
                const std::string_view line = takeLine(lines);
                const std::size_t colon = line.find(':');
                if (colon == name.size() && std::equal(name.begin(), name.end(), line.begin(), isAlike))
                {
                    return trim(line.substr(colon + 1));
                }
            }
            return {};
        }

        std::size_t findBodySize(std::string_view head)
        {
            return (std::size_t)std::max(readNumber(findOption(head, "Content-Length")).value_or(0), 0);
        }
    }

    int StreamMessage::get(std::string_view name, int otherwise) const
    {
        const auto it = std::find_if(values.begin(), values.end(), [name](const std::pair<std::string, std::string>& value) { return value.first == name; });
        CORE_ASSERT(!name.empty());
        return it != values.end() ? readNumber(it->second).value_or(otherwise) : otherwise;
    }

    bool isWholeMessage(std::string_view text)
    {
        const std::size_t end = text.find(END);
        return end != std::string_view::npos && text.size() - end - END.size() >= std::min(findBodySize(text.substr(0, end)), MOST_BODY);
    }

    std::optional<StreamMessage> readMessage(std::string_view text)
    {
        const std::size_t end = text.find(END);
        std::string_view body = end != std::string_view::npos ? text.substr(end + END.size()) : std::string_view();
        std::string_view head = text.substr(0, end);
        const std::string_view line = takeLine(head);
        const std::size_t first = line.find(' ');
        const std::size_t last = line.rfind(" RTSP/1.0");
        if (first == 0 || first == std::string_view::npos || last == std::string_view::npos || last <= first)
        {
            return std::nullopt;
        }
        StreamMessage message;
        message.command = line.substr(0, first);
        message.target = trim(line.substr(first, last - first));
        message.number = readNumber(findOption(head, "CSeq")).value_or(0);
        for (std::size_t i = 0; i < MOST_LINES && !body.empty(); i++)
        {
            const std::string_view value = takeLine(body);
            const std::size_t colon = value.find(':');
            if (value.starts_with("a=") && colon != std::string_view::npos)
            {
                message.values.emplace_back(trim(value.substr(2, colon - 2)), trim(value.substr(colon + 1)));
            }
        }
        CORE_ASSERT(!message.command.empty());
        CORE_ASSERT(message.values.size() <= MOST_LINES);
        return message;
    }

    std::string writeReply(int number, StreamOptions options, std::string_view body)
    {
        std::string text = "RTSP/1.0 200 OK\r\nCSeq: " + std::to_string(number);
        for (const std::pair<std::string_view, std::string>& option : options)
        {
            CORE_ASSERT(!option.first.empty());
            text.append("\r\n").append(option.first).append(": ").append(option.second);
        }
        return text.append(END).append(body);
    }

    std::string writeRefusal(int number, std::string_view status)
    {
        CORE_ASSERT(!status.empty());
        return std::string("RTSP/1.0 ").append(status).append("\r\nCSeq: ").append(std::to_string(number)).append(END);
    }
}
