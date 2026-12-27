#include "Text.h"

#include <algorithm>
#include <cctype>

#include <core/Assert.h>

namespace editor
{
    bool hasText(std::string_view text, std::string_view wanted)
    {
        const auto isSame = [](char a, char b) { return std::tolower((unsigned char)a) == std::tolower((unsigned char)b); };
        return std::search(text.begin(), text.end(), wanted.begin(), wanted.end(), isSame) != text.end();
    }

    std::string quote(const std::string& text)
    {
        CORE_ASSERT(text.size() < 10000);
        return text.find(' ') != std::string::npos ? "\"" + text + "\"" : text;
    }

    std::string makeLabel(std::string_view name)
    {
        CORE_ASSERT(!name.empty());
        std::string label;
        for (const char letter : name)
        {
            const bool isCapital = std::isupper((unsigned char)letter) != 0;
            if (isCapital && !label.empty())
            {
                label += ' ';
            }
            label += (char)(label.empty() ? std::toupper((unsigned char)letter) : isCapital ? std::tolower((unsigned char)letter) : letter);
        }
        CORE_ASSERT(label.size() >= name.size());
        return label;
    }

    std::string labelAction(const std::string& action)
    {
        const std::size_t dot = action.rfind('.');
        if (action.empty() || dot == std::string::npos || dot + 1 >= action.size() || dot == 0)
        {
            return action.empty() ? "Nothing yet" : makeLabel(action);
        }
        std::string act = makeLabel(action.substr(dot + 1));
        act.front() = (char)std::tolower((unsigned char)act.front());
        CORE_ASSERT(!act.empty());
        return makeLabel(action.substr(0, dot)) + ": " + act;
    }

    std::string makeEventName(std::string_view text)
    {
        std::string name;
        bool isStart = true;
        for (const char letter : text)
        {
            const bool isLetter = std::isalnum((unsigned char)letter) != 0;
            if (isLetter && !(name.empty() && std::isdigit((unsigned char)letter) != 0))
            {
                name += isStart ? (char)std::toupper((unsigned char)letter) : letter;
            }
            isStart = !isLetter;
        }
        CORE_ASSERT(name.size() <= text.size());
        return name;
    }
}
