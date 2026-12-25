#include "editor/Search.h"

#include <algorithm>
#include <cctype>

#include <core/Assert.h>

namespace editor
{
    namespace
    {
        constexpr int SAME = 100;
        constexpr int STARTS = 80;
        constexpr int STARTS_A_WORD = 65;
        constexpr int INSIDE = 45;
        constexpr int INITIALS = 40; // Such as "sb" for Step Back
        constexpr int OTHER_SAME = 35; // As a whole word of what else it's known by
        constexpr int OTHER_START = 25;
        constexpr int OTHER_INSIDE = 15;
        constexpr int HELP = 5;
        constexpr int LONGEST = 9; // The most that a long name takes off

        bool isLetter(char letter)
        {
            return std::isalnum((unsigned char)letter) != 0;
        }

        // Also in the middle of a name from code, such as at the B of DoorBell
        bool startsWord(std::string_view text, std::size_t at)
        {
            CORE_ASSERT(at < text.size());
            const bool isCapital = std::isupper((unsigned char)text[at]) != 0;
            return isLetter(text[at]) && (at == 0 || !isLetter(text[at - 1]) || (isCapital && std::islower((unsigned char)text[at - 1]) != 0));
        }

        bool isAt(std::string_view text, std::size_t at, std::string_view word)
        {
            const auto isSame = [](char a, char b) { return std::tolower((unsigned char)a) == std::tolower((unsigned char)b); };
            return at + word.size() <= text.size() && std::equal(word.begin(), word.end(), text.begin() + (std::ptrdiff_t)at, isSame);
        }

        struct Spots
        {
            bool isAnywhere = false;
            bool startsOne = false;
            bool isWhole = false; // All of a word
        };

        Spots findSpots(std::string_view text, std::string_view word)
        {
            CORE_ASSERT(!word.empty());
            Spots spots;
            for (std::size_t i = 0; i + word.size() <= text.size(); i++)
            {
                if (isAt(text, i, word))
                {
                    const std::size_t end = i + word.size();
                    const bool starts = !isLetter(word.front()) || startsWord(text, i);
                    spots.isAnywhere = true;
                    spots.startsOne = spots.startsOne || starts;
                    spots.isWhole = spots.isWhole || (starts && (end == text.size() || !isLetter(text[end]) || startsWord(text, end)));
                }
            }
            return spots;
        }

        std::string findInitials(std::string_view name)
        {
            std::string initials;
            for (std::size_t i = 0; i < name.size(); i++)
            {
                initials += startsWord(name, i) ? std::string(1, name[i]) : std::string();
            }
            CORE_ASSERT(initials.size() <= name.size());
            return initials;
        }

        int rateWord(std::string_view name, std::string_view other, std::string_view help, std::string_view word)
        {
            const Spots inName = findSpots(name, word);
            if (inName.isAnywhere)
            {
                return isAt(name, 0, word) ? (name.size() == word.size() ? SAME : STARTS) : inName.startsOne ? STARTS_A_WORD : INSIDE;
            }
            if (word.size() > 1 && isAt(findInitials(name), 0, word))
            {
                return INITIALS;
            }
            const Spots inOther = findSpots(other, word);
            if (inOther.isAnywhere)
            {
                return inOther.isWhole ? OTHER_SAME : inOther.startsOne ? OTHER_START : OTHER_INSIDE;
            }
            CORE_ASSERT(HELP < OTHER_INSIDE);
            return findSpots(help, word).startsOne ? HELP : 0;
        }
    }

    std::string Found::getKey() const
    {
        CORE_ASSERT(!target.empty());
        CORE_ASSERT((int)kind <= (int)Kind::FILE);
        return target + (given.isGroup() && given.getCount() > 0 ? " " + given.write(false) : std::string());
    }

    int rateMatch(std::string_view name, std::string_view other, std::string_view help, const std::vector<std::string>& words)
    {
        CORE_ASSERT(!name.empty());
        int all = 0;
        for (const std::string& word : words)
        {
            const int rate = word.empty() ? SAME : rateWord(name, other, help, word);
            if (rate == 0)
            {
                return 0;
            }
            all += rate;
        }
        const int length = std::min((int)name.size() / 4, LONGEST);
        const int average = words.empty() ? SAME : all / (int)words.size();
        CORE_ASSERT(average <= SAME);
        return std::max(1, average * 10 - length);
    }

    void sortFound(std::vector<Found>& found)
    {
        std::erase_if(found, [](const Found& each) { return each.score <= 0; });
        const auto isBetter = [](const Found& one, const Found& other)
        {
            return one.score != other.score ? one.score > other.score : one.kind != other.kind ? one.kind < other.kind : one.name < other.name;
        };
        std::stable_sort(found.begin(), found.end(), isBetter);
        CORE_ASSERT(std::is_sorted(found.begin(), found.end(), isBetter));
        CORE_ASSERT(found.empty() || found.back().score > 0);
    }
}
