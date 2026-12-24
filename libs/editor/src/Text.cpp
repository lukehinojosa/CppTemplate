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
}
