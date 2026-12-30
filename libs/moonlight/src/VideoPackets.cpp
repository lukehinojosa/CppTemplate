#include "VideoPackets.h"

#include <algorithm>
#include <array>
#include <cstring>

#include "ErrorCorrection.h"
#include "core/Assert.h"

namespace moonlight
{
    namespace
    {
        constexpr std::size_t RTP_SIZE = 16; // With four bytes that nobody uses
        constexpr std::size_t ABOUT_SIZE = 16; // Of what Moonlight wants to know of each packet
        constexpr std::size_t EXTRA_PERCENT = 20;
        constexpr std::size_t MOST_TOGETHER = 90; // Packets, and larger pictures go in several blocks
        constexpr std::size_t BLOCKS = 3;

        constexpr std::uint8_t HAS_PICTURE = 1;
        constexpr std::uint8_t IS_END = 2;
        constexpr std::uint8_t IS_START = 4;

        void writeNumber(std::uint8_t* pTo, std::uint32_t number)
        {
            for (int i = 0; i < 4; i++)
            {
                pTo[i] = (std::uint8_t)(number >> (i * 8));
            }
        }
    }

    void VideoPackets::start(const Shape& shape)
    {
        CORE_ASSERT(shape.size >= LEAST_SIZE && shape.size <= MOST_SIZE);
        CORE_ASSERT(shape.leastExtras < MOST_TOGETHER);
        mShape = shape;
        mNumber = 0;
        mPicture = 0;
        mPackets.clear();
    }

    std::size_t VideoPackets::getSize() const
    {
        return mShape.size + RTP_SIZE;
    }

    ByteView VideoPackets::get(std::size_t which) const
    {
        CORE_ASSERT(which < getCount());
        return ByteView(mPackets).subspan(which * getSize(), getSize());
    }

    VideoPackets::Block VideoPackets::planBlock(std::size_t which, std::size_t blocks, std::size_t packets) const
    {
        const std::size_t each = (packets + blocks - 1) / blocks;
        Block block;
        block.start = std::min(which * each, packets);
        block.count = std::min(each, packets - block.start);
        block.which = which;
        block.last = blocks - 1;
        const std::size_t room = MOST_PIECES - block.count;
        const std::size_t wanted = std::max((block.count * EXTRA_PERCENT + 99) / 100, mShape.leastExtras);
        const bool isUsual = wanted <= room && wanted > mShape.leastExtras;
        block.percent = isUsual ? EXTRA_PERCENT : std::min(wanted, room) * 100 / block.count;
        block.extras = (block.count * block.percent + 99) / 100; // As the phone works it out from the percentage
        CORE_ASSERT(block.count > 0);
        CORE_ASSERT(block.count + block.extras <= MOST_PIECES);
        return block;
    }

    // What every packet of a block says of itself. Lost ones are worked out from the rest, all but this.
    void VideoPackets::mark(std::uint8_t* pPacket, const Block& block, std::size_t place) const
    {
        const std::uint32_t number = mNumber + (std::uint32_t)place;
        std::uint8_t* pAbout = pPacket + RTP_SIZE;
        CORE_ASSERT(place < block.count + block.extras);
        CORE_ASSERT(block.percent <= 0xFF);
        pPacket[0] = 0x90;
        pPacket[2] = (std::uint8_t)(number >> 8);
        pPacket[3] = (std::uint8_t)number;
        writeNumber(pAbout + 4, mPicture);
        pAbout[10] = 0x10;
        pAbout[11] = (std::uint8_t)(block.which << 4 | block.last << 6);
        writeNumber(pAbout + 12, (std::uint32_t)(place << 12 | block.count << 22 | block.percent << 4));
    }

    void VideoPackets::addBlock(const Block& block, std::size_t packets)
    {
        const std::size_t size = getSize();
        const std::size_t room = mShape.size - ABOUT_SIZE;
        const std::size_t from = mPackets.size();
        const std::uint32_t first = mNumber - (std::uint32_t)(from / size); // Of this picture
        mPackets.resize(from + (block.count + block.extras) * size, 0);
        std::uint8_t* pStart = mPackets.data() + from;
        for (std::size_t i = 0; i < block.count; i++)
        {
            const std::size_t which = block.start + i;
            const std::size_t taken = which * room;
            std::uint8_t* pPacket = pStart + i * size;
            std::uint8_t* pAbout = pPacket + RTP_SIZE;
            writeNumber(pAbout, (first + (std::uint32_t)which) << 8);
            pAbout[8] = (std::uint8_t)(HAS_PICTURE | (which == 0 ? IS_START : 0) | (which + 1 == packets ? IS_END : 0));
            std::memcpy(pAbout + ABOUT_SIZE, mPayload.data() + taken, std::min(room, mPayload.size() - taken));
        }
        makeExtras({ pStart, block.count * size }, { pStart + block.count * size, block.extras * size }, size);
        for (std::size_t i = 0; i < block.count + block.extras; i++)
        {
            mark(pStart + i * size, block, i);
        }
        mNumber += (std::uint32_t)(block.count + block.extras);
        CORE_ASSERT(mPackets.size() % size == 0);
        CORE_ASSERT(block.start + block.count <= packets);
    }

    bool VideoPackets::pack(ByteView picture, bool isWhole)
    {
        constexpr std::size_t AHEAD = 8;
        const std::size_t room = mShape.size - ABOUT_SIZE;
        const std::size_t packets = (picture.size() + AHEAD + room - 1) / room;
        mPackets.clear();
        CORE_ASSERT(!picture.empty());
        if (packets > MOST_PIECES * BLOCKS)
        {
            return false;
        }
        const std::size_t last = picture.size() + AHEAD - (packets - 1) * room; // What's in the last one, as the rest of it is empty
        const std::array<std::uint8_t, AHEAD> ahead = { 1, 0, 0, (std::uint8_t)(isWhole ? 2 : 1), (std::uint8_t)last, (std::uint8_t)(last >> 8), 0, 0 };
        mPayload.assign(ahead.begin(), ahead.end());
        mPayload.insert(mPayload.end(), picture.begin(), picture.end());
        mPicture++;
        const std::size_t blocks = packets > MOST_TOGETHER ? BLOCKS : 1;
        for (std::size_t i = 0; i < blocks; i++)
        {
            addBlock(planBlock(i, blocks, packets), packets);
        }
        CORE_ASSERT(getCount() >= packets);
        return true;
    }
}
