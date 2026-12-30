#pragma once

#include <vector>

#include "moonlight/Identity.h"

namespace moonlight
{
    // Cuts each picture of a video into packets as Moonlight expects them, with extra ones that make up for some that are lost
    class VideoPackets
    {
    public:
        // How large they are as Moonlight counts it, and how many extra ones there are at least
        struct Shape
        {
            std::size_t size = 1392;
            std::size_t leastExtras = 2;
        };

        static constexpr std::size_t LEAST_SIZE = 256;
        static constexpr std::size_t MOST_SIZE = 8192;

        // For another video, counted from the start
        void start(const Shape& shape);
        // The next picture. False when it's far too large, and nothing can be sent of it.
        [[nodiscard]] bool pack(ByteView picture, bool isWhole);

        // Those of the last picture, in the order to send them
        std::size_t getCount() const { return mPackets.size() / getSize(); }
        ByteView get(std::size_t which) const;

    private:
        // Those of a picture that make up for each other
        struct Block
        {
            std::size_t start = 0; // Of all of them, extras not counted
            std::size_t count = 0;
            std::size_t extras = 0;
            std::size_t percent = 0;
            std::size_t which = 0;
            std::size_t last = 0;
        };

        std::size_t getSize() const;
        Block planBlock(std::size_t which, std::size_t blocks, std::size_t packets) const;
        void addBlock(const Block& block, std::size_t packets);
        void mark(std::uint8_t* pPacket, const Block& block, std::size_t place) const;

        Shape mShape;
        std::vector<std::uint8_t> mPackets;
        std::vector<std::uint8_t> mPayload; // Of the picture, with what's ahead of it
        std::uint32_t mNumber = 0; // Of the next packet
        std::uint32_t mPicture = 0; // Of this one
    };
}
