#include "AsepriteBytes.h"

#include <algorithm>
#include <limits>
#include <memory>

#include <external/sdefl.h>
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

    void ByteWriter::writeWord(int value)
    {
        writeByte(value & 255);
        writeByte((value >> 8) & 255);
    }

    void ByteWriter::writeLong(std::uint32_t value)
    {
        writeWord((int)(value & 0xffffu));
        writeWord((int)(value >> 16u));
    }

    void ByteWriter::writeText(const std::string& text)
    {
        const std::string fits = text.substr(0, std::numeric_limits<std::uint16_t>::max());
        writeWord((int)fits.size());
        mBytes.insert(mBytes.end(), fits.begin(), fits.end());
        CORE_ASSERT(mBytes.size() >= fits.size() + 2);
    }

    std::vector<unsigned char> deflate(std::span<const unsigned char> bytes)
    {
        constexpr std::size_t MOST = std::numeric_limits<int>::max() / 2;
        if (!CORE_ASSERT(!bytes.empty()) || !CORE_ASSERT(bytes.size() <= MOST))
        {
            return {};
        }
        const std::unique_ptr<sdefl> pState = std::make_unique<sdefl>(); // Too large for the stack
        std::vector<unsigned char> packed((std::size_t)sdefl_bound((int)bytes.size()));
        const int size = zsdeflate(pState.get(), packed.data(), bytes.data(), (int)bytes.size(), SDEFL_LVL_DEF);
        CORE_ASSERT(size > 0 && (std::size_t)size <= packed.size());
        packed.resize((std::size_t)size);
        return packed;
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
