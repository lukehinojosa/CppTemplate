#include "ErrorCorrection.h"

#include <array>
#include <cstring>
#include <vector>

#include "core/Assert.h"

namespace moonlight
{
    namespace
    {
        using Word = std::uint64_t; // Eight bytes that are worked on at once
        using Words = std::vector<Word>;

        constexpr int BITS = 8;
        constexpr Word LOW_BITS = 0x0101010101010101;
        constexpr Word ALL_BUT_HIGH = 0x7F7F7F7F7F7F7F7F;

        // Twice each byte, in the arithmetic this is done in
        constexpr Word twice(Word bytes)
        {
            const Word over = (bytes >> 7) & LOW_BITS;
            return ((bytes & ALL_BUT_HIGH) << 1) ^ over ^ (over << 2) ^ (over << 3) ^ (over << 4);
        }

        constexpr std::uint8_t multiply(std::uint8_t a, std::uint8_t b)
        {
            Word result = 0;
            Word times = a;
            for (int bit = 0; bit < BITS; bit++)
            {
                result ^= (b >> bit & 1) != 0 ? times : 0;
                times = twice(times);
            }
            return (std::uint8_t)result;
        }

        // What each byte has to be multiplied with to give one
        constexpr std::array<std::uint8_t, 256> makeInverses()
        {
            constexpr int POWER = 254;
            std::array<std::uint8_t, 256> inverses{};
            for (std::size_t i = 1; i < inverses.size(); i++)
            {
                std::uint8_t result = 1;
                std::uint8_t square = (std::uint8_t)i;
                for (int power = POWER; power > 0; power /= 2)
                {
                    result = power % 2 != 0 ? multiply(result, square) : result;
                    square = multiply(square, square);
                }
                inverses[i] = result;
            }
            return inverses;
        }

        constexpr std::array<std::uint8_t, 256> INVERSES = makeInverses();

        // What each piece of sound counts for in each of the extra ones, as Wolf has it from what Moonlight expects
        constexpr std::array<std::array<std::uint8_t, SOUND_PIECES>, SOUND_EXTRAS> SOUND_SHARES = { { { 0x77, 0x40, 0x38, 0x0E }, { 0xC7, 0xA7, 0x0D, 0x6C } } };

        void add(Words& to, const Words& what)
        {
            CORE_ASSERT(to.size() == what.size());
            for (std::size_t i = 0; i < to.size(); i++)
            {
                to[i] ^= what[i];
            }
        }
    }

    void makeExtras(ByteView pieces, std::span<std::uint8_t> extras, std::size_t pieceSize)
    {
        CORE_ASSERT(pieceSize > 0 && pieces.size() % pieceSize == 0 && extras.size() % pieceSize == 0);
        const std::size_t count = pieces.size() / pieceSize;
        const std::size_t extraCount = extras.size() / pieceSize;
        if (!CORE_ASSERT(count + extraCount <= MOST_PIECES))
        {
            return;
        }
        std::vector<Words> sums(extraCount, Words((pieceSize + sizeof(Word) - 1) / sizeof(Word)));
        Words times(extraCount > 0 ? sums.front().size() : 0);
        for (std::size_t i = 0; i < count && extraCount > 0; i++)
        {
            times.back() = 0;
            std::memcpy(times.data(), pieces.data() + i * pieceSize, pieceSize);
            for (int bit = 0; bit < BITS; bit++)
            {
                for (std::size_t j = 0; j < extraCount; j++)
                {
                    if ((INVERSES[(extraCount + i) ^ j] >> bit & 1) != 0)
                    {
                        add(sums[j], times);
                    }
                }
                for (Word& word : times)
                {
                    word = twice(word);
                }
            }
        }
        for (std::size_t j = 0; j < extraCount; j++)
        {
            std::memcpy(extras.data() + j * pieceSize, sums[j].data(), pieceSize);
        }
    }

    Bytes makeSoundExtras(ByteView pieces)
    {
        const std::size_t size = pieces.size() / SOUND_PIECES;
        Bytes extras(size * SOUND_EXTRAS);
        CORE_ASSERT(size > 0);
        CORE_ASSERT(pieces.size() % SOUND_PIECES == 0);
        for (std::size_t i = 0; i < SOUND_EXTRAS; i++)
        {
            for (std::size_t j = 0; j < size * SOUND_PIECES; j++)
            {
                extras[i * size + j % size] ^= multiply(pieces[j], SOUND_SHARES[i][j / size]);
            }
        }
        return extras;
    }
}
