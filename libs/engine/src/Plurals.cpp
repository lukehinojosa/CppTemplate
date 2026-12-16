#include "Plurals.h"

#include <array>

#include "core/Assert.h"

namespace engine
{
    namespace
    {
        // Languages that count alike
        enum class Counting
        {
            ONE, // As in English
            NONE, // The same word for any number
            NONE_OR_ONE,
            RUSSIAN,
            POLISH,
            CZECH,
            LITHUANIAN,
            LATVIAN,
            ROMANIAN,
            SLOVENIAN,
            ICELANDIC,
            HEBREW,
            ARABIC
        };

        struct Entry
        {
            std::string_view language;
            Counting counting = Counting::ONE;
        };

        constexpr std::array<Entry, 31> LANGUAGES = { { { "ja", Counting::NONE },
                                                        { "ko", Counting::NONE },
                                                        { "zh", Counting::NONE },
                                                        { "vi", Counting::NONE },
                                                        { "th", Counting::NONE },
                                                        { "id", Counting::NONE },
                                                        { "ms", Counting::NONE },
                                                        { "fr", Counting::NONE_OR_ONE },
                                                        { "pt", Counting::NONE_OR_ONE },
                                                        { "hi", Counting::NONE_OR_ONE },
                                                        { "fa", Counting::NONE_OR_ONE },
                                                        { "bn", Counting::NONE_OR_ONE },
                                                        { "hy", Counting::NONE_OR_ONE },
                                                        { "ru", Counting::RUSSIAN },
                                                        { "uk", Counting::RUSSIAN },
                                                        { "be", Counting::RUSSIAN },
                                                        { "sr", Counting::RUSSIAN },
                                                        { "hr", Counting::RUSSIAN },
                                                        { "bs", Counting::RUSSIAN },
                                                        { "pl", Counting::POLISH },
                                                        { "cs", Counting::CZECH },
                                                        { "sk", Counting::CZECH },
                                                        { "lt", Counting::LITHUANIAN },
                                                        { "lv", Counting::LATVIAN },
                                                        { "ro", Counting::ROMANIAN },
                                                        { "sl", Counting::SLOVENIAN },
                                                        { "is", Counting::ICELANDIC },
                                                        { "mk", Counting::ICELANDIC },
                                                        { "he", Counting::HEBREW },
                                                        { "iw", Counting::HEBREW },
                                                        { "ar", Counting::ARABIC } } };

        Counting findCounting(std::string_view language)
        {
            CORE_ASSERT(!language.empty());
            if (language == "pt-PT") // Unlike in Brazil
            {
                return Counting::ONE;
            }
            const std::string_view family = language.substr(0, language.find_first_of("-_"));
            CORE_ASSERT(!family.empty());
            for (const Entry& entry : LANGUAGES)
            {
                if (entry.language == family)
                {
                    return entry.counting;
                }
            }
            return Counting::ONE;
        }

        [[nodiscard]] bool isBetween(long long number, long long low, long long high)
        {
            return number >= low && number <= high;
        }

        // Where it's the last digits that matter
        const char* getSlavicForm(Counting counting, long long number)
        {
            const long long last = number % 10;
            const bool isTeen = isBetween(number % 100, 11, 19);
            CORE_ASSERT(last >= 0);
            switch (counting)
            {
            case Counting::RUSSIAN:
                return last == 1 && !isTeen ? "one" : isBetween(last, 2, 4) && !isTeen ? "few" : "many";
            case Counting::POLISH:
                return number == 1 ? "one" : isBetween(last, 2, 4) && !isTeen ? "few" : "many";
            case Counting::CZECH:
                return number == 1 ? "one" : isBetween(number, 2, 4) ? "few" : "other";
            case Counting::LITHUANIAN:
                return isTeen || last == 0 ? "other" : last == 1 ? "one" : "few";
            case Counting::LATVIAN:
                return isTeen || last == 0 ? "zero" : last == 1 ? "one" : "other";
            default:
                break;
            }
            CORE_ASSERT(counting == Counting::SLOVENIAN);
            const long long end = number % 100;
            return end == 1 ? "one" : end == 2 ? "two" : isBetween(end, 3, 4) ? "few" : "other";
        }

        const char* getArabicForm(long long number)
        {
            if (number <= 2)
            {
                return number == 0 ? "zero" : number == 1 ? "one" : "two";
            }
            const long long end = number % 100;
            return isBetween(end, 3, 10) ? "few" : end >= 11 ? "many" : "other";
        }
    }

    const char* getPluralForm(std::string_view language, long long number)
    {
        const long long size = number < 0 ? -number : number;
        const Counting counting = findCounting(language);
        CORE_ASSERT(size >= 0);
        switch (counting)
        {
        case Counting::ONE:
            return size == 1 ? "one" : "other";
        case Counting::NONE:
            return "other";
        case Counting::NONE_OR_ONE:
            return size <= 1 ? "one" : "other";
        case Counting::ROMANIAN:
            return size == 1 ? "one" : size == 0 || isBetween(size % 100, 1, 19) ? "few" : "other";
        case Counting::ICELANDIC:
            return size % 10 == 1 && size % 100 != 11 ? "one" : "other";
        case Counting::HEBREW:
            return size == 1 ? "one" : size == 2 ? "two" : "other";
        case Counting::ARABIC:
            return getArabicForm(size);
        default:
            return getSlavicForm(counting, size);
        }
    }
}
