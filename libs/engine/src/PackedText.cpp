#include "PackedText.h"

#include <charconv>
#include <cstdlib>
#include <system_error>

#include <core/Assert.h>

namespace engine
{
    namespace
    {
        constexpr std::string_view LETTERS = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
        constexpr std::uint32_t MORE = 32; // Added to a letter's number when others follow for the same number
        constexpr char ZEROS = '.'; // Before how many zeros there are
        constexpr std::uint32_t WORTH_IT = 3; // Fewer zeros than this are written one by one
        static_assert(LETTERS.size() == MORE * 2);
    }

    std::optional<SquareName> SquareName::read(std::string_view text)
    {
        constexpr int FURTHEST = 512;
        SquareName name;
        const char* pEnd = text.data() + text.size();
        const std::from_chars_result x = std::from_chars(text.data(), text.data() + text.size(), name.x);
        const bool hasBoth = x.ec == std::errc() && x.ptr != pEnd && *x.ptr == ',';
        const std::from_chars_result z = hasBoth ? std::from_chars(x.ptr + 1, pEnd, name.z) : x;
        const bool isGood = hasBoth && z.ec == std::errc() && z.ptr == pEnd && std::abs(name.x) <= FURTHEST && std::abs(name.z) <= FURTHEST;
        CORE_ASSERT(!isGood || !text.empty());
        return isGood ? std::optional(name) : std::nullopt;
    }

    void PackedText::addNumber(std::uint32_t number)
    {
        std::uint32_t left = number;
        while (left >= MORE) // Bounded: by the bits of a number
        {
            mText += LETTERS[(left % MORE) + MORE];
            left /= MORE;
        }
        CORE_ASSERT(left < MORE);
        mText += LETTERS[left];
    }

    void PackedText::addStep(std::int32_t step)
    {
        if (step == 0)
        {
            mZeros++;
            return;
        }
        if (mZeros >= WORTH_IT)
        {
            mText += ZEROS;
            addNumber(mZeros);
        }
        else
        {
            mText.append(mZeros, LETTERS[0]);
        }
        mZeros = 0;
        addNumber(step > 0 ? (std::uint32_t)step * 2 : (std::uint32_t)(-(std::int64_t)step) * 2 - 1);
        CORE_ASSERT(!mText.empty());
    }

    std::uint32_t PackedText::takeNumber()
    {
        constexpr int MOST_LETTERS = 7; // For 32 bits
        std::uint32_t number = 0;
        std::uint32_t worth = 1;
        for (int i = 0; i < MOST_LETTERS && !mLeft.empty(); i++)
        {
            const std::size_t letter = LETTERS.find(mLeft.front());
            if (letter == std::string_view::npos)
            {
                break;
            }
            mLeft.remove_prefix(1);
            number += ((std::uint32_t)letter % MORE) * worth;
            worth *= MORE;
            if (letter < MORE)
            {
                return number;
            }
        }
        mIsGood = false;
        mLeft = {};
        CORE_ASSERT(!isGood());
        return 0;
    }

    std::int32_t PackedText::takeStep()
    {
        if (mZeros == 0 && !mLeft.empty() && mLeft.front() == ZEROS)
        {
            mLeft.remove_prefix(1);
            mZeros = takeNumber();
        }
        if (mZeros > 0)
        {
            mZeros--;
            return 0;
        }
        const std::uint32_t number = mLeft.empty() ? 0 : takeNumber();
        CORE_ASSERT(mIsGood || number == 0);
        return number % 2 == 0 ? (std::int32_t)(number / 2) : -(std::int32_t)(number / 2) - 1;
    }
}
