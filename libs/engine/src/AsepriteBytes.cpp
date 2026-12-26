#include "AsepriteBytes.h"

#include <algorithm>
#include <limits>

#include <external/stb_image.h>

#include "core/Assert.h"

namespace engine
{
    int ByteReader::readByte()
    {
        if (isAtEnd())
        {
            mIsShort = true;
            return 0;
        }
        const int value = mBytes[mAt];
        mAt++;
        return value;
    }

    int ByteReader::readWord()
    {
        const int low = readByte();
        return low | (readByte() << 8);
    }

    int ByteReader::readShort()
    {
        return (std::int16_t)(std::uint16_t)readWord();
    }

    std::uint32_t ByteReader::readLong()
    {
        const std::uint32_t low = (std::uint32_t)readWord();
        return low | ((std::uint32_t)readWord() << 16);
    }

    std::string ByteReader::readText()
    {
        const std::span<const unsigned char> letters = take((std::size_t)readWord());
        CORE_ASSERT(letters.size() <= mBytes.size());
        return { letters.begin(), letters.end() };
    }

    void ByteReader::skip(std::size_t bytes)
    {
        (void)take(bytes);
    }

    std::span<const unsigned char> ByteReader::take(std::size_t bytes)
    {
        const std::size_t left = mBytes.size() - mAt;
        mIsShort = mIsShort || bytes > left;
        const std::span<const unsigned char> taken = mBytes.subspan(mAt, std::min(bytes, left));
        mAt += taken.size();
        CORE_ASSERT(mAt <= mBytes.size());
        return taken;
    }

    std::vector<unsigned char> inflate(std::span<const unsigned char> packed, std::size_t bytes)
    {
        constexpr std::size_t MOST = std::numeric_limits<int>::max();
        if (packed.empty() || bytes == 0 || packed.size() > MOST || bytes > MOST)
        {
            return {};
        }
        std::vector<unsigned char> whole(bytes);
        const int made = stbi_zlib_decode_buffer((char*)whole.data(), (int)whole.size(), (const char*)packed.data(), (int)packed.size());
        CORE_ASSERT(made <= (int)bytes);
        return made == (int)bytes ? whole : std::vector<unsigned char>();
    }
}
