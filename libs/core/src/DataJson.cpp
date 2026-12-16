#include "core/Data.h"

#include <algorithm>
#include <array>
#include <cerrno>
#include <cmath>
#include <cstdio>
#include <cstdlib>

#include "core/Assert.h"

namespace core
{
    namespace
    {
        // As few digits as still give the same number back, counting nearly all of them having been floats
        std::string writeNumber(double number)
        {
            std::array<char, 40> text{};
            CORE_ASSERT(std::isfinite(number));
            for (const int digits : { 6, 9, 15, 17 })
            {
                const int length = std::snprintf(text.data(), text.size(), "%.*g", digits, number);
                CORE_ASSERT(length > 0 && (std::size_t)length < text.size());
                const double again = std::strtod(text.data(), nullptr);
                const bool isFloat = (double)(float)number == number;
                if (again == number || (isFloat && (float)again == (float)number))
                {
                    break;
                }
            }
            std::string written = text.data();
            if (written.find_first_of(".e") == std::string::npos)
            {
                written += ".0"; // Or it'd be read as a whole number
            }
            return written;
        }

        void writeText(const std::string& text, std::string& out)
        {
            constexpr std::string_view SPECIAL = "\"\\\n\t\r";
            constexpr std::string_view LETTERS = "\"\\ntr";
            static_assert(SPECIAL.size() == LETTERS.size());
            out += '"';
            for (const char letter : text)
            {
                const std::size_t special = SPECIAL.find(letter);
                if (special != std::string_view::npos)
                {
                    out += '\\';
                    out += LETTERS[special];
                }
                else if ((unsigned char)letter < 0x20)
                {
                    std::array<char, 8> code{};
                    const int length = std::snprintf(code.data(), code.size(), "\\u%04x", (unsigned int)(unsigned char)letter);
                    CORE_ASSERT(length == 6);
                    out += code.data();
                }
                else
                {
                    out += letter;
                }
            }
            out += '"';
        }

        // A Unicode number as the bytes text is kept in
        void addLetter(unsigned int code, std::string& out)
        {
            CORE_ASSERT(code <= 0x10FFFF);
            if (code < 0x80)
            {
                out += (char)code;
                return;
            }
            constexpr std::array<unsigned int, 4> STARTS = { 0, 0xC0, 0xE0, 0xF0 };
            const std::size_t more = code < 0x800 ? 1 : code < 0x10000 ? 2 : 3;
            CORE_ASSERT(more < STARTS.size());
            out += (char)(unsigned char)(STARTS[more] | (code >> (6 * more)));
            for (std::size_t left = more; left > 0; left--)
            {
                out += (char)(unsigned char)(0x80 | ((code >> (6 * (left - 1))) & 0x3F));
            }
        }
    }

    // Keeps a list of what's still open, as nothing may call itself
    class Data::Writer
    {
    public:
        explicit Writer(bool isSpread) : mIsSpread(isSpread) {}

        std::string write(const Data& data)
        {
            CORE_ASSERT(mOpen.empty() && mOut.empty());
            start(data);
            // Bounded: each pass writes one more value or closes one
            while (!mOpen.empty())
            {
                Open& open = mOpen.back();
                const Data& holder = *open.pHolder;
                const std::size_t index = open.next;
                open.next++;
                if (index == holder.mItems.size())
                {
                    mOpen.pop_back();
                    startLine();
                    mOut += holder.isGroup() ? '}' : ']';
                    continue;
                }
                CORE_ASSERT(index < holder.mItems.size());
                if (index > 0)
                {
                    mOut += mIsSpread ? "," : ", ";
                }
                startLine();
                if (holder.isGroup())
                {
                    writeText(holder.mNames[index], mOut);
                    mOut += ": ";
                }
                start(holder.mItems[index]);
            }
            CORE_ASSERT(!mOut.empty());
            return std::move(mOut);
        }

    private:
        struct Open
        {
            const Data* pHolder = nullptr;
            std::size_t next = 0;
        };

        void startLine()
        {
            if (mIsSpread)
            {
                mOut += '\n';
                mOut.append(mOpen.size() * 2, ' ');
            }
        }

        [[nodiscard]] static bool hasOthersInside(const Data& data)
        {
            return std::any_of(data.mItems.begin(), data.mItems.end(), [](const Data& item) { return item.isList() || item.isGroup(); });
        }

        void start(const Data& data)
        {
            CORE_ASSERT(data.isGroup() || data.mNames.empty());
            CORE_ASSERT(!data.isGroup() || data.mNames.size() == data.mItems.size());
            if (!data.isList() && !data.isGroup())
            {
                writePlain(data);
                return;
            }
            if (data.isGroup() || (mIsSpread && hasOthersInside(data)) || !mIsSpread)
            {
                mOut += data.isGroup() ? '{' : '[';
                if (data.mItems.empty())
                {
                    mOut += data.isGroup() ? '}' : ']';
                    return;
                }
                mOpen.push_back({ &data, 0 });
                return;
            }
            // Numbers and the like read best side by side
            mOut += '[';
            for (std::size_t i = 0; i < data.mItems.size(); i++)
            {
                mOut += i > 0 ? ", " : "";
                writePlain(data.mItems[i]);
            }
            mOut += ']';
        }

        void writePlain(const Data& data)
        {
            switch (data.mKind)
            {
            case Kind::FLAG:
                mOut += data.mWhole != 0 ? "true" : "false";
                break;
            case Kind::WHOLE:
                mOut += std::to_string(data.mWhole);
                break;
            case Kind::NUMBER:
                mOut += writeNumber(data.mNumber);
                break;
            case Kind::TEXT:
                writeText(data.mText, mOut);
                break;
            case Kind::NOTHING:
            case Kind::LIST:
            case Kind::GROUP:
                CORE_ASSERT(data.isNothing());
                mOut += "null";
                break;
            }
        }

        std::vector<Open> mOpen;
        std::string mOut;
        bool mIsSpread = true;
    };

    std::string Data::write(bool isSpread) const
    {
        return Writer(isSpread).write(*this);
    }

    class Data::Reader
    {
    public:
        explicit Reader(std::string_view json) : mJson(json) {}

        Result<Data> read()
        {
            Data all;
            Data* pInto = &all;
            CORE_ASSERT(mAt == 0);
            // Bounded: each pass reads one more value or gives up
            while (pInto != nullptr)
            {
                if (!readValue(*pInto) || !findNext(pInto))
                {
                    return Result<Data>::failure(mError + " at line " + std::to_string(countLine()));
                }
            }
            skipSpace();
            if (mAt != mJson.size())
            {
                return Result<Data>::failure("something is left over at line " + std::to_string(countLine()));
            }
            CORE_ASSERT(mOpen.empty());
            return all;
        }

    private:
        char peek() const { return mAt < mJson.size() ? mJson[mAt] : '\0'; }
        void skipSpace() { mAt = std::min(mJson.find_first_not_of(" \t\r\n", mAt), mJson.size()); }

        [[nodiscard]] bool take(char wanted)
        {
            skipSpace();
            if (peek() != wanted)
            {
                return false;
            }
            mAt++;
            return true;
        }

        [[nodiscard]] bool fail(const char* pError)
        {
            mError = pError;
            return false;
        }

        std::size_t countLine() const
        {
            const std::string_view before = mJson.substr(0, std::min(mAt, mJson.size()));
            return 1 + (std::size_t)std::count(before.begin(), before.end(), '\n');
        }

        [[nodiscard]] bool readValue(Data& into)
        {
            skipSpace();
            CORE_ASSERT(mAt <= mJson.size());
            CORE_ASSERT(into.isNothing());
            const char first = peek();
            mIsNew = first == '{' || first == '[';
            if (mIsNew)
            {
                mAt++;
                if (mOpen.size() >= DEEPEST)
                {
                    return fail("too many values inside values");
                }
                into = first == '{' ? makeGroup() : makeList();
                mOpen.push_back(&into);
                return true;
            }
            if (first == '"')
            {
                into = Data(std::string());
                return readText(into.mText);
            }
            if (first == '-' || (first >= '0' && first <= '9'))
            {
                return readNumber(into);
            }
            return readWord("true", Data(true), into) || readWord("false", Data(false), into) || readWord("null", Data(), into) ||
                   fail("a value is missing");
        }

        [[nodiscard]] bool readWord(std::string_view word, const Data& meaning, Data& into)
        {
            CORE_ASSERT(!word.empty());
            CORE_ASSERT(!meaning.isList() && !meaning.isGroup());
            if (mJson.substr(std::min(mAt, mJson.size()), word.size()) != word)
            {
                return false;
            }
            mAt += word.size();
            into = meaning;
            return true;
        }

        // Where the next value goes, after closing whatever ends here. Null once everything has ended.
        [[nodiscard]] bool findNext(Data*& pInto)
        {
            // Bounded: each pass closes one, or returns
            while (!mOpen.empty())
            {
                Data& holder = *mOpen.back();
                CORE_ASSERT(mOpen.size() <= DEEPEST);
                CORE_ASSERT(holder.isList() || holder.isGroup());
                if (take(holder.isGroup() ? '}' : ']'))
                {
                    mOpen.pop_back();
                    mIsNew = false;
                    continue;
                }
                if (!mIsNew && !take(','))
                {
                    return fail("a comma or an end is missing");
                }
                mIsNew = false;
                if (!holder.isGroup())
                {
                    pInto = &holder.add(Data());
                    return true;
                }
                std::string name;
                skipSpace();
                if (peek() != '"' || !readText(name) || !take(':'))
                {
                    return fail("a name and its colon are missing");
                }
                pInto = &holder[name];
                return true;
            }
            pInto = nullptr;
            return true;
        }

        [[nodiscard]] bool readNumber(Data& into)
        {
            const std::size_t end = std::min(mJson.find_first_not_of("+-0123456789.eE", mAt), mJson.size());
            const std::string text(mJson.substr(mAt, end - mAt));
            CORE_ASSERT(!text.empty());
            char* pEnd = nullptr;
            errno = 0;
            const long long whole = std::strtoll(text.c_str(), &pEnd, 10);
            if (text.find_first_of(".eE") == std::string::npos && errno == 0)
            {
                into = Data((std::int64_t)whole);
            }
            else
            {
                into = Data(std::strtod(text.c_str(), &pEnd));
            }
            CORE_ASSERT(pEnd != nullptr);
            if (pEnd != text.c_str() + text.size())
            {
                return fail("a number makes no sense");
            }
            mAt = end;
            return true;
        }

        [[nodiscard]] bool readText(std::string& text)
        {
            CORE_ASSERT(peek() == '"');
            CORE_ASSERT(text.empty());
            mAt++;
            // Bounded: each pass reads at least one letter
            while (mAt < mJson.size())
            {
                const std::size_t end = std::min(mJson.find_first_of("\"\\", mAt), mJson.size());
                text.append(mJson.substr(mAt, end - mAt));
                mAt = end + 1;
                if (end < mJson.size() && mJson[end] == '"')
                {
                    return true;
                }
                if (end < mJson.size() && !readEscape(text))
                {
                    return false;
                }
            }
            return fail("some text has no end");
        }

        [[nodiscard]] bool readEscape(std::string& text)
        {
            constexpr std::string_view LETTERS = "\"\\/bfnrt";
            constexpr std::string_view MEANINGS = "\"\\/\b\f\n\r\t";
            static_assert(LETTERS.size() == MEANINGS.size());
            const char letter = peek();
            CORE_ASSERT(mAt > 0);
            mAt++;
            const std::size_t known = LETTERS.find(letter);
            if (known != std::string_view::npos)
            {
                text += MEANINGS[known];
                return true;
            }
            unsigned int code = 0;
            if (letter != 'u' || !readCode(code))
            {
                return fail("some text has a \\ that makes no sense");
            }
            // Less usual letters come as two of these
            if (code >= 0xD800 && code < 0xE000)
            {
                unsigned int second = 0;
                const bool isWhole = code < 0xDC00 && mJson.substr(std::min(mAt, mJson.size()), 2) == "\\u";
                mAt += 2;
                if (!isWhole || !readCode(second) || second < 0xDC00 || second > 0xDFFF)
                {
                    return fail("some text has half a letter");
                }
                code = 0x10000 + ((code - 0xD800) << 10) + (second - 0xDC00);
            }
            addLetter(code, text);
            return true;
        }

        [[nodiscard]] bool readCode(unsigned int& code)
        {
            constexpr std::string_view DIGITS = "0123456789abcdef0123456789ABCDEF";
            CORE_ASSERT(code == 0);
            CORE_ASSERT(mAt <= mJson.size());
            for (int i = 0; i < 4; i++)
            {
                const std::size_t digit = mAt < mJson.size() ? DIGITS.find(mJson[mAt]) : std::string_view::npos;
                if (digit == std::string_view::npos)
                {
                    return false;
                }
                code = code * 16 + (unsigned int)(digit % 16);
                mAt++;
            }
            return true;
        }

        std::string_view mJson;
        std::size_t mAt = 0;
        std::vector<Data*> mOpen; // Each is the last in the one before it, so none of them move until it's closed
        bool mIsNew = false; // The last of those has nothing in it yet
        std::string mError = "it's damaged";
    };

    Result<Data> Data::read(std::string_view json)
    {
        return Reader(json).read();
    }
}
