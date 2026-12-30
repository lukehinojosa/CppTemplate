#pragma once

#include <cstdint>
#include <vector>

#include "moonlight/Identity.h"

namespace moonlight
{
    // Puts each bit of sound into a packet as Moonlight expects it, with two extra ones after every four that make up for as
    // many lost ones
    class SoundPackets
    {
    public:
        struct Shape
        {
            Bytes key;
            std::uint32_t number = 0; // That the phone chose, which has a part in how each is encrypted
            int milliseconds = 5; // Of sound in each
            bool isEncrypted = true;
        };

        // For another stream, counted from the start
        void start(Shape shape);
        // What to send for the next bit. Empty if it couldn't be encrypted.
        std::vector<Bytes> pack(ByteView sound);
        const Shape& getShape() const { return mShape; }

    private:
        void addExtras(std::vector<Bytes>& packets) const;

        Shape mShape;
        std::vector<std::uint8_t> mBlock; // What was in the last few packets, one after the other
        std::uint16_t mNumber = 0; // Of the next one, from the start again after the last
        bool mIsWhole = true; // Whether all of the block so far is there
    };
}
