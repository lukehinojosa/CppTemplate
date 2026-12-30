#include "QrCode.h"

#include <algorithm>
#include <cstdlib>

#include <core/Assert.h>

namespace editor
{
    namespace
    {
        // How many bytes each size has room for, and how many more help to read it when some can't be seen
        struct Room
        {
            std::size_t bytes;
            std::size_t extra;
        };

        constexpr std::array<Room, 5> ROOMS = { { { 19, 7 }, { 34, 10 }, { 55, 15 }, { 80, 20 }, { 108, 26 } } };
        constexpr std::uint32_t FORMAT = 0x77C4; // Says how the rest is written, always the same here
        constexpr int FORMAT_BITS = 15;

        std::size_t findDot(int x, int y)
        {
            return (std::size_t)y * QrCode::LARGEST + (std::size_t)x;
        }

        // In the field of 256 numbers that these codes count in
        std::uint8_t multiply(std::uint8_t a, std::uint8_t b)
        {
            std::uint32_t result = 0;
            for (int i = 7; i >= 0; i--)
            {
                result = (result << 1) ^ ((result >> 7) * 0x11D);
                result ^= ((std::uint32_t)b >> i & 1) * a;
            }
            CORE_ASSERT(result < 256);
            return (std::uint8_t)result;
        }

        // What's left after dividing by the code's polynomial
        void addExtra(std::vector<std::uint8_t>& bytes, std::size_t count)
        {
            CORE_ASSERT(count > 0);
            CORE_ASSERT(!bytes.empty());
            std::vector<std::uint8_t> divisor(count, 0);
            divisor.back() = 1;
            std::uint8_t root = 1;
            for (std::size_t i = 0; i < count; i++)
            {
                for (std::size_t j = 0; j < count; j++)
                {
                    divisor[j] = (std::uint8_t)(multiply(divisor[j], root) ^ (j + 1 < count ? divisor[j + 1] : 0));
                }
                root = multiply(root, 2);
            }
            std::vector<std::uint8_t> left(count, 0);
            for (const std::uint8_t byte : bytes)
            {
                const std::uint8_t factor = (std::uint8_t)(byte ^ left.front());
                std::rotate(left.begin(), left.begin() + 1, left.end());
                left.back() = 0;
                for (std::size_t j = 0; j < count; j++)
                {
                    left[j] = (std::uint8_t)(left[j] ^ multiply(divisor[j], factor));
                }
            }
            bytes.insert(bytes.end(), left.begin(), left.end());
        }

        std::vector<std::uint8_t> writeBytes(std::string_view text, const Room& room)
        {
            std::vector<std::uint8_t> bytes;
            CORE_ASSERT(text.size() + 2 <= room.bytes);
            // Four bits for the kind and eight for the length come first, so every letter is half a byte along
            std::uint8_t before = (std::uint8_t)(0x40 | text.size() >> 4);
            std::uint8_t last = (std::uint8_t)text.size();
            for (const char letter : text)
            {
                bytes.push_back(before);
                before = (std::uint8_t)(last << 4 | (std::uint8_t)letter >> 4);
                last = (std::uint8_t)letter;
            }
            bytes.push_back(before);
            bytes.push_back((std::uint8_t)(last << 4));
            for (std::size_t i = 0; bytes.size() < room.bytes; i++)
            {
                bytes.push_back(i % 2 == 0 ? 0xEC : 0x11);
            }
            CORE_ASSERT(bytes.size() == room.bytes);
            addExtra(bytes, room.extra);
            return bytes;
        }
    }

    bool QrCode::make(std::string_view text)
    {
        const auto it = std::find_if(ROOMS.begin(), ROOMS.end(), [&text](const Room& room) { return text.size() + 2 <= room.bytes; });
        if (it == ROOMS.end())
        {
            return false;
        }
        const int version = (int)(it - ROOMS.begin()) + 1;
        mSize = 17 + version * 4;
        mDots.fill(false);
        mIsFixed.fill(false);
        CORE_ASSERT(mSize <= LARGEST);
        placePatterns(version);
        placeFormat();
        placeBits(writeBytes(text, *it));
        CORE_ASSERT(isDark(0, 0));
        return true;
    }

    bool QrCode::isDark(int x, int y) const
    {
        const bool isInside = x >= 0 && y >= 0 && x < mSize && y < mSize;
        return isInside && mDots[findDot(x, y)];
    }

    void QrCode::fix(int x, int y, bool isDark)
    {
        if (x >= 0 && y >= 0 && x < mSize && y < mSize)
        {
            mDots[findDot(x, y)] = isDark;
            mIsFixed[findDot(x, y)] = true;
        }
    }

    void QrCode::placeSquare(int x, int y, int reach)
    {
        CORE_ASSERT(reach > 0);
        CORE_ASSERT(mSize > 0);
        for (int down = -reach; down <= reach; down++)
        {
            for (int across = -reach; across <= reach; across++)
            {
                const int ring = std::max(std::abs(across), std::abs(down));
                fix(x + across, y + down, reach == 2 ? ring != 1 : ring != 2 && ring != 4);
            }
        }
    }

    void QrCode::placePatterns(int version)
    {
        CORE_ASSERT(version >= 1 && version <= (int)ROOMS.size());
        CORE_ASSERT(mSize == 17 + version * 4);
        for (int i = 0; i < mSize; i++)
        {
            fix(6, i, i % 2 == 0);
            fix(i, 6, i % 2 == 0);
        }
        placeSquare(3, 3, 4);
        placeSquare(mSize - 4, 3, 4);
        placeSquare(3, mSize - 4, 4);
        if (version > 1)
        {
            placeSquare(mSize - 7, mSize - 7, 2);
        }
    }

    void QrCode::placeFormat()
    {
        CORE_ASSERT(mSize > 0);
        CORE_ASSERT(FORMAT >> FORMAT_BITS == 0);
        for (int i = 0; i < FORMAT_BITS; i++)
        {
            const bool isSet = (FORMAT >> i & 1) != 0;
            // Twice, around the first corner and shared between the other two
            const int along = i < 6 ? i : i < 8 ? i + 1 : i == 8 ? 7 : 14 - i;
            i < 8 ? fix(8, along, isSet) : fix(along, 8, isSet);
            i < 8 ? fix(mSize - 1 - i, 8, isSet) : fix(8, mSize - FORMAT_BITS + i, isSet);
        }
        fix(8, mSize - 8, true);
    }

    void QrCode::placeBits(std::span<const std::uint8_t> bytes)
    {
        std::size_t bit = 0;
        CORE_ASSERT(!bytes.empty());
        // In columns two wide from the right, up and then down, leaving out the one with the dotted line
        for (int pair = 0; pair < (mSize - 1) / 2; pair++)
        {
            const int right = mSize - 1 - pair * 2;
            const int column = right <= 6 ? right - 1 : right;
            for (int i = 0; i < mSize * 2; i++)
            {
                const int x = column - i % 2;
                const int y = pair % 2 == 0 ? mSize - 1 - i / 2 : i / 2;
                const std::size_t place = findDot(x, y);
                if (mIsFixed[place])
                {
                    continue;
                }
                const bool isSet = bit < bytes.size() * 8 && (bytes[bit / 8] >> (7 - bit % 8) & 1) != 0;
                mDots[place] = isSet != ((x + y) % 2 == 0); // Or large parts could be all of one colour
                bit++;
            }
        }
        CORE_ASSERT(bit >= bytes.size() * 8);
    }
}
