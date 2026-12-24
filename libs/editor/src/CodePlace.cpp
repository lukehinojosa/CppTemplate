#include "editor/CodePlace.h"

#include <algorithm>
#include <cctype>
#include <charconv>
#include <filesystem>
#include <string_view>

#include <core/Assert.h>

namespace editor
{
    namespace
    {
        constexpr int MOST_LINES = 10000000;

        // A number at some place in a text, which is then put after it. Nought when there's none.
        int takeNumber(std::string_view text, std::size_t& at)
        {
            CORE_ASSERT(at <= text.size());
            int number = 0;
            const std::from_chars_result result = std::from_chars(text.data() + at, text.data() + text.size(), number);
            if (result.ec != std::errc() || number < 1 || number > MOST_LINES)
            {
                return 0;
            }
            at = (std::size_t)(result.ptr - text.data());
            CORE_ASSERT(at <= text.size());
            return number;
        }

        [[nodiscard]] bool isCode(std::string_view path)
        {
            constexpr std::string_view ENDINGS = " .cpp .h .hpp .c .cc .inl .txt .cmake .hlsl .hlsli .yaml .json .py .java .kt .mm .m ";
            const std::size_t dot = path.rfind('.');
            CORE_ASSERT(path.find('\n') == std::string_view::npos);
            return dot != std::string_view::npos && ENDINGS.find(" " + std::string(path.substr(dot)) + " ") != std::string_view::npos;
        }
    }

    CodePlace findCodePlace(const std::string& line)
    {
        const std::string_view text = std::string_view(line).substr(0, line.find('\n'));
        for (std::size_t i = 1; i < text.size(); i++)
        {
            // Such as: file.cpp(12,5), file.cpp:12:5 or CMakeLists.txt:12
            const bool isStart = text[i] == '(' || text[i] == ':';
            if (!isStart || i + 1 >= text.size() || std::isdigit((unsigned char)text[i + 1]) == 0)
            {
                continue;
            }
            std::string_view path = text.substr(0, i);
            const std::size_t label = path.rfind(": "); // Such as the "BUILD: " in front
            path = label != std::string_view::npos ? path.substr(label + 2) : path;
            for (const std::string_view before : { std::string_view("CMake Error at "), std::string_view("In file included from "), std::string_view("from ") })
            {
                path = path.starts_with(before) ? path.substr(before.size()) : path;
            }
            const std::size_t first = path.find_first_not_of(' ');
            path = first != std::string_view::npos ? path.substr(first) : std::string_view();
            if (!isCode(path))
            {
                continue;
            }
            CodePlace place;
            std::size_t at = i + 1;
            place.path = path;
            place.line = takeNumber(text, at);
            const bool hasColumn = at + 1 < text.size() && (text[at] == ':' || text[at] == ',');
            at += hasColumn ? 1 : 0;
            place.column = hasColumn ? takeNumber(text, at) : 0;
            CORE_ASSERT(!place.path.empty());
            return place;
        }
        return {};
    }

    std::vector<std::string> makeCodeArguments(const std::string& program, const std::string& path, int line)
    {
        CORE_ASSERT(!program.empty());
        CORE_ASSERT(line >= 0);
        std::string name = std::filesystem::path(program).stem().string();
        std::transform(name.begin(), name.end(), name.begin(), [](char letter) { return (char)std::tolower((unsigned char)letter); });
        const auto isOne = [&name](const std::vector<std::string>& names) { return std::any_of(names.begin(), names.end(), [&name](const std::string& start) { return name.starts_with(start); }); };
        if (line > 0 && isOne({ "clion", "rider", "idea" }))
        {
            return { program, "--line", std::to_string(line), path };
        }
        if (line > 0 && isOne({ "code", "codium", "cursor" }))
        {
            return { program, "-g", path + ":" + std::to_string(line) };
        }
        return { program, path };
    }
}
