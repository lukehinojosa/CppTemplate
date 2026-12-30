#include "Request.h"

#include <algorithm>

#include "Crypto.h"
#include "core/Assert.h"

namespace moonlight
{
    namespace
    {
        constexpr std::string_view LINE_END = "\r\n";
        constexpr std::size_t MOST_VALUES = 64;

        // "%20" as the letter it stands for, and a plus as a space
        std::string readEscaped(std::string_view text)
        {
            std::string result;
            for (std::size_t i = 0; i < text.size(); i++)
            {
                const std::optional<Bytes> byte = text[i] == '%' && i + 2 < text.size() ? readHex(text.substr(i + 1, 2)) : std::nullopt;
                result += byte.has_value() ? (char)byte->front() : text[i] == '+' ? ' ' : text[i];
                i += byte.has_value() ? 2 : 0;
            }
            CORE_ASSERT(result.size() <= text.size());
            return result;
        }

        std::string escape(std::string_view text)
        {
            std::string result;
            for (const char letter : text)
            {
                const std::string_view instead = letter == '&' ? "&amp;" : letter == '<' ? "&lt;" : letter == '>' ? "&gt;" : letter == '"' ? "&quot;" : "";
                instead.empty() ? result.push_back(letter) : (void)result.append(instead);
            }
            CORE_ASSERT(result.size() >= text.size());
            return result;
        }
    }

    std::string_view Request::get(std::string_view name) const
    {
        const auto it = std::find_if(values.begin(), values.end(), [name](const std::pair<std::string, std::string>& value) { return value.first == name; });
        return it != values.end() ? std::string_view(it->second) : std::string_view();
    }

    bool Request::has(std::string_view name) const
    {
        return !get(name).empty();
    }

    bool isWholeRequest(std::string_view text)
    {
        return text.find("\r\n\r\n") != std::string_view::npos;
    }

    std::optional<Request> readRequest(std::string_view text)
    {
        constexpr std::string_view METHOD = "GET ";
        const std::string_view line = text.substr(0, text.find(LINE_END));
        const std::size_t end = line.rfind(" HTTP/1.");
        if (!line.starts_with(METHOD) || end == std::string_view::npos || end <= METHOD.size() || line[METHOD.size()] != '/')
        {
            return std::nullopt;
        }
        const std::string_view target = line.substr(METHOD.size(), end - METHOD.size());
        const std::size_t mark = target.find('?');
        Request request;
        request.path = target.substr(0, mark);
        std::string_view rest = mark != std::string_view::npos ? target.substr(mark + 1) : std::string_view();
        for (std::size_t i = 0; i < MOST_VALUES && !rest.empty(); i++)
        {
            const std::string_view one = rest.substr(0, rest.find('&'));
            const std::size_t equals = one.find('=');
            request.values.emplace_back(readEscaped(one.substr(0, equals)), equals != std::string_view::npos ? readEscaped(one.substr(equals + 1)) : std::string());
            rest.remove_prefix(std::min(one.size() + 1, rest.size()));
        }
        CORE_ASSERT(!request.path.empty());
        CORE_ASSERT(request.values.size() <= MOST_VALUES);
        return request;
    }

    std::string writeAnswer(std::string_view status, std::string_view type, std::string_view body)
    {
        std::string text = "HTTP/1.1 ";
        CORE_ASSERT(!status.empty());
        CORE_ASSERT(!type.empty());
        text.append(status).append("\r\nContent-Type: ").append(type);
        text.append("\r\nContent-Length: ").append(std::to_string(body.size()));
        text.append("\r\nConnection: close\r\n\r\n").append(body);
        return text;
    }

    XmlWriter::XmlWriter(int status, std::string_view message)
    {
        mText = "<?xml version=\"1.0\" encoding=\"utf-8\"?>\n<root status_code=\"" + std::to_string(status) + "\"";
        if (!message.empty())
        {
            mText += " status_message=\"" + escape(message) + "\"";
        }
        mText += ">";
    }

    void XmlWriter::add(std::string_view name, std::string_view value)
    {
        open(name);
        mText += escape(value);
        close(name);
    }

    void XmlWriter::add(std::string_view name, int value)
    {
        add(name, std::to_string(value));
    }

    void XmlWriter::open(std::string_view name)
    {
        CORE_ASSERT(!name.empty());
        mText.append("<").append(name).append(">");
        mDepth++;
    }

    void XmlWriter::close(std::string_view name)
    {
        CORE_ASSERT(mDepth > 0);
        mText.append("</").append(name).append(">");
        mDepth--;
    }

    std::string XmlWriter::finish() const
    {
        CORE_ASSERT(mDepth == 0);
        return writeAnswer("200 OK", "application/xml", mText + "</root>");
    }
}
