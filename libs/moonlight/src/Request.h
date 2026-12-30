#pragma once

#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace moonlight
{
    // What Moonlight asks for, such as /pair?salt=12&uniqueid=34
    struct Request
    {
        std::string path;
        std::vector<std::pair<std::string, std::string>> values;

        // Empty when it has none by that name
        std::string_view get(std::string_view name) const;
        [[nodiscard]] bool has(std::string_view name) const;
    };

    // Whether all of it is there
    [[nodiscard]] bool isWholeRequest(std::string_view text);
    // Nothing when it isn't one that could be answered
    std::optional<Request> readRequest(std::string_view text);
    // The whole of an answer, after which there's nothing more
    std::string writeAnswer(std::string_view status, std::string_view type, std::string_view body);

    // Writes what Moonlight reads: a root with a status, and values by name in it
    class XmlWriter
    {
    public:
        // 200 for all is well, and otherwise what's wrong in words, which Moonlight shows
        explicit XmlWriter(int status = 200, std::string_view message = {});

        void add(std::string_view name, std::string_view value);
        void add(std::string_view name, int value);
        void open(std::string_view name);
        void close(std::string_view name);
        // All of it, ready to be sent
        std::string finish() const;

    private:
        std::string mText;
        int mDepth = 0;
    };
}
