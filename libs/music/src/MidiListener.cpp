#include "music/Midi.h"

#include <core/Assert.h>

namespace music
{
    std::optional<MidiPress> MidiListener::hear(std::uint8_t byte)
    {
        constexpr std::uint8_t CLOCKS = 0xF8; // From here on they can come in the middle of others
        constexpr std::uint8_t SYSTEM = 0xF0;
        if (byte >= CLOCKS)
        {
            return {};
        }
        if (byte >= 0x80)
        {
            mStatus = byte >= SYSTEM ? 0 : byte;
            mCount = 0;
            return {};
        }
        if (mStatus == 0)
        {
            return {};
        }
        const int kind = mStatus >> 4;
        const std::size_t needed = kind == 0xC || kind == 0xD ? 1 : 2;
        CORE_ASSERT(mCount < needed);
        mValues[mCount] = byte;
        mCount++;
        if (mCount < needed)
        {
            return {};
        }
        mCount = 0;
        if (kind != 0x8 && kind != 0x9)
        {
            return {};
        }
        CORE_ASSERT(mValues[0] < 128 && mValues[1] < 128);
        const bool isDown = kind == 0x9 && mValues[1] > 0; // Many send no loudness for letting go
        return MidiPress{ .isDown = isDown, .channel = mStatus & 0xF, .key = mValues[0], .loud = (float)mValues[1] / 127.0f };
    }
}
