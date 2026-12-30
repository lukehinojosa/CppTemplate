#include "SoundPackets.h"

#include <array>
#include <cstddef>
#include <initializer_list>
#include <utility>

#include "Crypto.h"
#include "ErrorCorrection.h"
#include "core/Assert.h"

namespace moonlight
{
    namespace
    {
        constexpr std::uint8_t PLAIN = 0x80;
        constexpr std::uint8_t SOUND = 97; // Which kind of packet it is
        constexpr std::uint8_t EXTRA = 127;

        // Each with its highest byte first
        void add(Bytes& to, std::uint32_t number, int bytes)
        {
            CORE_ASSERT(bytes > 0 && bytes <= 4);
            for (int i = bytes - 1; i >= 0; i--)
            {
                to.push_back((std::uint8_t)(number >> 8 * i));
            }
        }

        Bytes begin(std::uint8_t kind, std::uint16_t number, std::uint32_t time)
        {
            Bytes packet = { PLAIN, kind };
            add(packet, number, 2);
            add(packet, time, 4);
            add(packet, 0, 4);
            return packet;
        }
    }

    void SoundPackets::start(Shape shape)
    {
        CORE_ASSERT(shape.milliseconds > 0);
        CORE_ASSERT(!shape.isEncrypted || shape.key.size() == KEY_SIZE);
        mShape = std::move(shape);
        mBlock.clear();
        mNumber = 0;
        mIsWhole = true;
    }

    std::vector<Bytes> SoundPackets::pack(ByteView sound)
    {
        const std::uint16_t number = mNumber++;
        const std::size_t place = number % SOUND_PIECES;
        std::array<std::uint8_t, BLOCK_SIZE> start{};
        for (std::size_t i = 0; i < sizeof(std::uint32_t); i++)
        {
            start[i] = (std::uint8_t)((mShape.number + number) >> (24 - 8 * i));
        }
        const Bytes payload = mShape.isEncrypted ? encryptChain(mShape.key, start, sound) : Bytes(sound.begin(), sound.end());
        CORE_ASSERT(!sound.empty());
        if (place == 0)
        {
            mBlock.clear();
            mIsWhole = true;
        }
        // They can only make up for each other if all are as large
        mIsWhole = mIsWhole && !payload.empty() && mBlock.size() == place * payload.size();
        if (payload.empty())
        {
            return {};
        }
        mBlock.insert(mBlock.end(), payload.begin(), payload.end());
        std::vector<Bytes> packets = { begin(SOUND, number, (std::uint32_t)number * (std::uint32_t)mShape.milliseconds) };
        packets.front().insert(packets.front().end(), payload.begin(), payload.end());
        if (place + 1 == SOUND_PIECES && mIsWhole)
        {
            addExtras(packets);
        }
        CORE_ASSERT(packets.size() <= 1 + SOUND_EXTRAS);
        return packets;
    }

    void SoundPackets::addExtras(std::vector<Bytes>& packets) const
    {
        const std::size_t size = mBlock.size() / SOUND_PIECES;
        const std::uint16_t first = (std::uint16_t)(mNumber - SOUND_PIECES);
        CORE_ASSERT(size > 0 && mBlock.size() % SOUND_PIECES == 0);
        CORE_ASSERT(first % SOUND_PIECES == 0);
        const Bytes extras = makeSoundExtras(mBlock);
        for (std::size_t i = 0; i < SOUND_EXTRAS; i++)
        {
            Bytes packet = begin(EXTRA, (std::uint16_t)(first + SOUND_PIECES - 1 + i), 0);
            packet.push_back((std::uint8_t)i);
            packet.push_back(SOUND);
            add(packet, first, 2);
            add(packet, (std::uint32_t)first * (std::uint32_t)mShape.milliseconds, 4);
            add(packet, 0, 4);
            const auto it = extras.begin() + (std::ptrdiff_t)(i * size);
            packet.insert(packet.end(), it, it + (std::ptrdiff_t)size);
            packets.push_back(std::move(packet));
        }
    }
}
