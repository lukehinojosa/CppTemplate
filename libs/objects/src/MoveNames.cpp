#include "objects/MoveNames.h"

#include <algorithm>
#include <array>
#include <cctype>

#include <core/Assert.h>

namespace objects
{
    namespace
    {
        struct UsualMove
        {
            std::string_view name;
            std::string_view words; // That it can be called by, with a space around each
            std::string_view instead; // The one that stands in for it, or empty
            std::string_view how; // Of that one, as people are told
        };

        constexpr std::array<UsualMove, 8> MOVES = { {
            { "idle", " idle stand standing breathe breathing rest ", "", "" },
            { "walk", " walk walking walks stroll move moving ", "run", "Your run, slower" },
            { "run", " run running sprint jog dash ", "walk", "Your walk, faster" },
            { "jump", " jump jumping leap hop ", "fall", "Your fall" },
            { "fall", " fall falling drop air midair ", "jump", "Your jump, held at its end" },
            { "wade", " wade wading ", "walk", "Your walk" },
            { "swim", " swim swimming paddle float floating ", "walk", "Your walk" },
            { "dive", " dive diving underwater ", "swim", "Your swim" },
        } };
        constexpr std::array<std::string_view, 8> NAMES = { MOVES[0].name, MOVES[1].name, MOVES[2].name, MOVES[3].name, MOVES[4].name, MOVES[5].name, MOVES[6].name, MOVES[7].name };

        // In Heading's order
        constexpr std::array<std::string_view, 5> HEADINGS = { "", " down south front forward ", " up north back away ", " left west ", " right east side " };
        constexpr std::string_view WHOLE_PICTURE = "all"; // What everything in a drawing without any moves is called

        [[nodiscard]] bool hasAny(const std::vector<std::string>& words, std::string_view wanted)
        {
            CORE_ASSERT(wanted.empty() || (wanted.starts_with(' ') && wanted.ends_with(' ')));
            const auto isIn = [wanted](const std::string& word) { return !word.empty() && wanted.find(" " + word + " ") != std::string_view::npos; };
            return std::any_of(words.begin(), words.end(), isIn);
        }

        const UsualMove* findUsual(std::string_view name)
        {
            const auto it = std::find_if(MOVES.begin(), MOVES.end(), [name](const UsualMove& move) { return move.name == name; });
            return it != MOVES.end() ? &*it : nullptr;
        }

        Heading findOther(Heading heading)
        {
            return heading == Heading::LEFT ? Heading::RIGHT : heading == Heading::RIGHT ? Heading::LEFT : heading;
        }

        // How well one drawn for some heading does for another. Nought is for not at all.
        int rateHeading(const std::vector<std::string>& words, Heading heading)
        {
            constexpr int SAME = 4;
            constexpr int PLAIN = 3;
            constexpr int MIRRORED = 2;
            CORE_ASSERT((std::size_t)heading < HEADINGS.size());
            const bool hasOne = std::any_of(HEADINGS.begin(), HEADINGS.end(), [&words](std::string_view each) { return hasAny(words, each); });
            if (!hasOne || heading == Heading::ANY)
            {
                return hasOne ? 1 : PLAIN;
            }
            const bool isSame = hasAny(words, HEADINGS[(std::size_t)heading]);
            const bool isMirrored = findOther(heading) != heading && hasAny(words, HEADINGS[(std::size_t)findOther(heading)]);
            return isSame ? SAME : isMirrored ? MIRRORED : 0;
        }

        constexpr int MOST_INSTEAD = 3; // One that stands in can have one itself

        // Without looking for another in its place
        MoveChoice chooseOwn(std::span<const std::string> names, const UsualMove& wanted, Heading heading)
        {
            constexpr int EXACT = 100;
            MoveChoice best;
            int highest = 0;
            for (const std::string& name : names)
            {
                const std::vector<std::string> words = splitName(name);
                if (name == WHOLE_PICTURE || !hasAny(words, wanted.words))
                {
                    continue;
                }
                // The plainest name wins, so that "walk" is before "walk tired"
                const int rating = (rateHeading(words, heading) + 1) * EXACT - (int)words.size();
                if (rating > highest)
                {
                    const bool facesLeft = hasAny(words, HEADINGS[(std::size_t)Heading::LEFT]); // As drawings usually don't
                    const bool isAcross = heading == Heading::LEFT || heading == Heading::RIGHT;
                    highest = rating;
                    best = { .name = name, .isOwn = true, .isFlipped = isAcross && (heading == Heading::LEFT) != facesLeft };
                }
            }
            CORE_ASSERT(best.name.empty() == (highest == 0));
            return best;
        }
    }

    std::vector<std::string> splitName(std::string_view name)
    {
        std::vector<std::string> words(1);
        bool wasSmall = false;
        for (const char letter : name)
        {
            const bool isLetter = std::isalnum((unsigned char)letter) != 0;
            const bool isLarge = std::isupper((unsigned char)letter) != 0;
            if ((!isLetter || (isLarge && wasSmall)) && !words.back().empty())
            {
                words.emplace_back();
            }
            if (isLetter)
            {
                words.back() += (char)std::tolower((unsigned char)letter);
            }
            wasSmall = isLetter && !isLarge;
        }
        CORE_ASSERT(!words.empty());
        return words;
    }

    std::span<const std::string_view> getUsualMoves()
    {
        return NAMES;
    }

    MoveChoice chooseMove(std::span<const std::string> names, std::string_view wanted, Heading heading)
    {
        const UsualMove* pWanted = findUsual(wanted);
        if (!CORE_ASSERT(pWanted != nullptr))
        {
            return {};
        }
        MoveChoice choice = chooseOwn(names, *pWanted, heading);
        const UsualMove* pInstead = findUsual(pWanted->instead);
        for (int i = 0; i < MOST_INSTEAD && choice.name.empty() && pInstead != nullptr; i++)
        {
            choice = chooseOwn(names, *pInstead, heading);
            choice.isOwn = false;
            pInstead = findUsual(pInstead->instead);
        }
        CORE_ASSERT(!choice.isOwn || !choice.name.empty());
        return choice;
    }

    bool isUsualMove(const std::string& name)
    {
        const std::vector<std::string> words = splitName(name);
        CORE_ASSERT(!words.empty());
        return name == WHOLE_PICTURE || std::any_of(MOVES.begin(), MOVES.end(), [&words](const UsualMove& move) { return hasAny(words, move.words); });
    }

    std::string describeMove(std::span<const std::string> names, std::string_view wanted)
    {
        const MoveChoice choice = chooseMove(names, wanted);
        const UsualMove* pWanted = findUsual(wanted);
        CORE_ASSERT(pWanted != nullptr);
        if (choice.isOwn || choice.name.empty() || pWanted == nullptr)
        {
            return choice.isOwn ? "Yours" : "A plain stand-in";
        }
        const UsualMove* pInstead = findUsual(pWanted->instead);
        for (int i = 0; i < MOST_INSTEAD && pInstead != nullptr && chooseOwn(names, *pInstead, Heading::ANY).name != choice.name; i++)
        {
            pWanted = pInstead;
            pInstead = findUsual(pWanted->instead);
        }
        return std::string(pWanted->how);
    }
}
