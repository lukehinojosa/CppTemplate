#include "engine/Translations.h"

#include <algorithm>
#include <array>
#include <cstdio>
#include <set>
#include <utility>

#include <raylib.h>

#include "Platform.h"
#include "Plurals.h"
#include "core/Assert.h"
#include "core/Config.h"
#include "engine/Tools.h"

namespace engine
{
    namespace
    {
        const std::string NOTHING;
        constexpr int LAST_USUAL_LETTER = 0x17F; // Fonts are loaded with these anyway
        using Word = std::pair<const std::string, std::string>;

        std::string_view getFamily(std::string_view code)
        {
            CORE_ASSERT(!code.empty());
            return code.substr(0, code.find_first_of("-_"));
        }

        char simplify(char letter)
        {
            return letter == '_' ? '-' : letter >= 'A' && letter <= 'Z' ? (char)(letter - 'A' + 'a') : letter;
        }

        // "EN_gb" is the same as "en-GB"
        [[nodiscard]] bool isSameCode(std::string_view first, std::string_view second)
        {
            return std::equal(first.begin(), first.end(), second.begin(), second.end(), [](char a, char b)
            {
                return simplify(a) == simplify(b);
            });
        }

        void addLetters(const std::string& text, std::set<int>& letters)
        {
            const char* pNext = text.c_str();
            const char* pEnd = pNext + text.size();
            // Bounded: every letter moves it at least a byte closer to the end
            while (pNext < pEnd)
            {
                int bytes = 0;
                const int letter = GetCodepointNext(pNext, &bytes);
                if (letter > LAST_USUAL_LETTER)
                {
                    letters.insert(letter);
                }
                pNext += std::max(bytes, 1);
            }
        }

        // From left to right, so a value with braces in it stays as it is
        std::string fillBlanks(const std::string& text, std::initializer_list<Translations::Blank> blanks, const Translations::Blank& count)
        {
            std::string filled;
            std::size_t at = 0;
            // Bounded: each time moves it past another brace
            while (at < text.size())
            {
                const std::size_t open = std::min(text.find('{', at), text.size());
                const std::size_t close = text.find('}', open);
                filled.append(text, at, open - at);
                if (close == std::string::npos)
                {
                    filled.append(text, open);
                    break;
                }
                const std::string_view name = std::string_view(text).substr(open + 1, close - open - 1);
                const Translations::Blank* pFound = std::find_if(blanks.begin(), blanks.end(), [name](const Translations::Blank& blank)
                {
                    return blank.name == name;
                });
                const bool isCount = pFound == blanks.end() && !count.name.empty() && name == count.name;
                filled += isCount ? count.value : pFound != blanks.end() ? pFound->value : text.substr(open, close + 1 - open);
                at = close + 1;
                CORE_ASSERT(at > open);
            }
            CORE_ASSERT(at <= text.size());
            return filled;
        }
    }

    bool Translations::open(const std::vector<std::string>& codes, const std::string& folder)
    {
        CORE_ASSERT(!codes.empty());
        CORE_ASSERT(!folder.empty());
        const std::string before = isEmpty() ? "" : getLanguage();
        mLanguages.clear();
        mFiles.clear();
        mCodes = codes;
        mFolder = folder;
        mChoice = 0;
        bool isFirstRead = false;
        for (std::size_t i = 0; i < codes.size(); i++)
        {
            const bool isRead = read(codes[i]);
            isFirstRead = isFirstRead || (isRead && i == 0);
            mFiles.add(core::Config::findFile(mFolder + "/" + codes[i] + ".yaml"));
        }
        mVersion++;
        if (!before.empty() && !choose(before))
        {
            logWarning("The language %s is gone", before.c_str());
        }
        reportMissing();
        return isFirstRead;
    }

    bool Translations::read(const std::string& code)
    {
        CORE_ASSERT(!code.empty());
        core::Config settings;
        if (!settings.load(core::Config::findFile(mFolder + "/" + code + ".yaml")))
        {
            return false;
        }
        add(code, settings);
        CORE_ASSERT(!isEmpty());
        return true;
    }

    void Translations::add(const std::string& code, const core::Config& settings)
    {
        CORE_ASSERT(!code.empty());
        Language language;
        language.code = code;
        language.name = settings.get("name", code);
        language.font = settings.get("font", std::string());
        language.titleFont = settings.get("title_font", std::string());
        language.decimalPoint = settings.get("decimal_point", language.decimalPoint);
        language.thousands = settings.get("thousands", language.thousands);
        for (const core::Config::Setting& setting : settings.getAll("words"))
        {
            language.words[setting.key] = setting.text;
        }
        const auto known = std::find_if(mLanguages.begin(), mLanguages.end(), [&code](const Language& each)
        {
            return each.code == code;
        });
        if (known != mLanguages.end())
        {
            *known = std::move(language);
        }
        else
        {
            mLanguages.push_back(std::move(language));
        }
        collectLetters();
        mVersion++;
        CORE_ASSERT(!mLanguages.empty());
    }

    void Translations::reload()
    {
        CORE_ASSERT(!mCodes.empty());
        for (const std::string& code : mCodes)
        {
            if (!read(code))
            {
                logWarning("Keeping the words of %s as they were", code.c_str());
            }
        }
        reportMissing();
        CORE_ASSERT(mChoice >= 0);
    }

    void Translations::reloadIfEdited()
    {
        if (mFiles.haveChanged())
        {
            reload();
        }
    }

    int Translations::findLanguage(const std::string& code) const
    {
        int like = -1;
        for (std::size_t i = 0; i < mLanguages.size() && !code.empty(); i++)
        {
            if (isSameCode(mLanguages[i].code, code))
            {
                return (int)i;
            }
            if (like < 0 && isSameCode(getFamily(mLanguages[i].code), getFamily(code)))
            {
                like = (int)i;
            }
        }
        return like;
    }

    bool Translations::choose(const std::string& code)
    {
        const int found = findLanguage(code);
        if (found < 0)
        {
            return false;
        }
        choose(found);
        CORE_ASSERT(mChoice == found);
        return true;
    }

    void Translations::choose(int choice)
    {
        if (!CORE_ASSERT(choice >= 0 && (std::size_t)choice < mLanguages.size()) || choice == mChoice)
        {
            return;
        }
        mChoice = choice;
        collectLetters();
        mVersion++;
        CORE_ASSERT(mVersion > 0);
    }

    void Translations::chooseSystemLanguage()
    {
        CORE_ASSERT(!isEmpty());
        for (const std::string& code : getSystemLanguages())
        {
            if (choose(code))
            {
                break;
            }
        }
        CORE_ASSERT(mChoice >= 0);
    }

    const std::string& Translations::getLanguage() const
    {
        return CORE_ASSERT(!isEmpty()) ? mLanguages[(std::size_t)mChoice].code : NOTHING;
    }

    const std::string& Translations::getFont() const
    {
        return isEmpty() ? NOTHING : mLanguages[(std::size_t)mChoice].font;
    }

    const std::string& Translations::getTitleFont() const
    {
        return isEmpty() ? NOTHING : mLanguages[(std::size_t)mChoice].titleFont;
    }

    std::vector<std::string> Translations::getNames() const
    {
        std::vector<std::string> names;
        names.reserve(mLanguages.size());
        for (const Language& language : mLanguages)
        {
            names.push_back(language.name);
        }
        return names;
    }

    const std::string* Translations::find(std::string_view key) const
    {
        CORE_ASSERT(!key.empty());
        if (isEmpty())
        {
            return nullptr;
        }
        for (const Language* pLanguage : { &mLanguages[(std::size_t)mChoice], &mLanguages.front() })
        {
            const auto it = pLanguage->words.find(key);
            if (it != pLanguage->words.end())
            {
                return &it->second;
            }
        }
        return nullptr;
    }

    std::string Translations::get(std::string_view key) const
    {
        const std::string* pFound = find(key);
        return pFound != nullptr ? *pFound : std::string(key);
    }

    std::string Translations::fill(std::string_view key, std::initializer_list<Blank> blanks) const
    {
        return fillBlanks(get(key), blanks, {});
    }

    std::string Translations::count(std::string_view key, long long number, std::initializer_list<Blank> blanks) const
    {
        const std::string* pFound = findForm(key, number);
        return fillBlanks(pFound != nullptr ? *pFound : std::string(key), blanks, { "count", formatNumber((double)number) });
    }

    const std::string* Translations::findForm(std::string_view key, long long number) const
    {
        CORE_ASSERT(!key.empty());
        if (isEmpty())
        {
            return nullptr;
        }
        const std::string* pFound = findForm(mLanguages[(std::size_t)mChoice], key, number);
        // The first language's words go with the first language's way of counting
        pFound = pFound != nullptr ? pFound : findForm(mLanguages.front(), key, number);
        return pFound != nullptr ? pFound : find(key);
    }

    const std::string* Translations::findForm(const Language& language, std::string_view key, long long number)
    {
        const std::string start = std::string(key) + ".";
        CORE_ASSERT(start.size() > 1);
        CORE_ASSERT(!language.code.empty());
        // One for exactly that number comes first, as in "No coins"
        for (const std::string& form : { std::to_string(number), std::string(getPluralForm(language.code, number)), std::string("other") })
        {
            const auto it = language.words.find(start + form);
            if (it != language.words.end())
            {
                return &it->second;
            }
        }
        return nullptr;
    }

    std::string Translations::formatNumber(double number, int decimals) const
    {
        constexpr std::size_t GROUP = 3;
        std::array<char, 64> text{};
        const int length = std::snprintf(text.data(), text.size(), "%.*f", std::clamp(decimals, 0, 9), number);
        if (!CORE_ASSERT(length > 0) || !CORE_ASSERT(length < (int)text.size()))
        {
            return {};
        }
        const std::string plain = text.data();
        const std::size_t point = std::min(plain.find('.'), plain.size());
        const std::size_t first = plain.front() == '-' ? 1 : 0;
        const Language usual;
        const Language& language = isEmpty() ? usual : mLanguages[(std::size_t)mChoice];
        std::string shown = plain.substr(0, first);
        for (std::size_t i = first; i < point; i++)
        {
            if (i > first && (point - i) % GROUP == 0)
            {
                shown += language.thousands;
            }
            shown += plain[i];
        }
        return point < plain.size() ? shown + language.decimalPoint + plain.substr(point + 1) : shown;
    }

    void Translations::collectLetters()
    {
        std::set<int> letters;
        CORE_ASSERT(!isEmpty());
        for (const Language& language : mLanguages)
        {
            addLetters(language.name, letters);
        }
        for (const Word& word : mLanguages[(std::size_t)mChoice].words)
        {
            addLetters(word.second, letters);
        }
        mLetters.clear();
        for (const int letter : letters)
        {
            int bytes = 0;
            const char* pBytes = CodepointToUTF8(letter, &bytes);
            mLetters.append(pBytes, (std::size_t)bytes);
        }
        CORE_ASSERT(mLetters.size() >= letters.size());
    }

    void Translations::reportMissing() const
    {
        for (const Language& language : mLanguages)
        {
            int missing = 0;
            const std::string* pExample = nullptr;
            for (const Word& word : mLanguages.front().words)
            {
                const std::size_t dot = word.first.rfind('.');
                // Languages differ in which forms they have, so those only need one for the rest
                const std::string rest = dot == std::string::npos ? "" : word.first.substr(0, dot) + ".other";
                const bool isThere = language.words.contains(word.first) || (!rest.empty() && language.words.contains(rest));
                missing += isThere ? 0 : 1;
                pExample = isThere || pExample != nullptr ? pExample : &word.first;
            }
            if (pExample != nullptr)
            {
                logWarning("%s is missing %d words, such as %s", language.name.c_str(), missing, pExample->c_str());
            }
            CORE_ASSERT(missing >= 0);
        }
        CORE_ASSERT(mChoice >= 0);
    }

    std::vector<std::string> getSystemLanguages()
    {
        return platform::languages();
    }
}
