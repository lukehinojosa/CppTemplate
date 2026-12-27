#include "engine/LayeredPicture.h"

#include <algorithm>
#include <functional>
#include <iterator>
#include <map>
#include <random>
#include <utility>

#include "AsepriteBytes.h"
#include "AsepriteParts.h"
#include "AsepriteTiles.h"
#include "core/Assert.h"

namespace engine
{
    namespace
    {
        using Pixels = LayeredPicture::Pixels;
        using Layer = LayeredPicture::Layer;
        using Cel = LayeredPicture::Cel;
        using Tag = LayeredPicture::Tag;
        using KeptPart = LayeredPicture::KeptPart;

        class Writer
        {
        public:
            explicit Writer(const LayeredPicture& picture) : mPicture(picture) {}
            std::vector<unsigned char> write();

        private:
            void writeFrame(ByteWriter& file, std::size_t frame);
            void writeStart(ByteWriter& file, std::size_t size) const;
            // What a file starts with, which later frames only have some of
            void writeFirst();
            void writeKept(const std::vector<KeptPart>& parts);
            void writePalette(const std::vector<LayeredPicture::PaletteColor>& palette);
            void writeLayer(const Layer& layer, std::size_t number);
            void writeTags();
            void writeCel(const Cel& cel, std::size_t frame);
            void add(int kind, const ByteWriter& chunk);
            [[nodiscard]] bool hasIds() const { return (mPicture.start[14] & aseprite::HAS_IDS) != 0; }

            const LayeredPicture& mPicture;
            ByteWriter mFrame; // The one that's being put together
            std::uint32_t mChunks = 0; // In that
            std::map<std::pair<int, const Pixels*>, std::size_t> mWritten; // The first frame with each, for the others to link to
        };

        void Writer::add(int kind, const ByteWriter& chunk)
        {
            constexpr std::size_t START = 6;
            CORE_ASSERT(kind > 0);
            mFrame.writeLong((std::uint32_t)(chunk.getSize() + START));
            mFrame.writeWord(kind);
            mFrame.write(chunk.getBytes());
            mChunks++;
            CORE_ASSERT(mFrame.getSize() >= START);
        }

        void Writer::writeKept(const std::vector<KeptPart>& parts)
        {
            CORE_ASSERT(parts.empty() || parts.front().kind > 0);
            for (const KeptPart& part : parts)
            {
                const std::uint32_t number = part.kind == aseprite::TILE_SET ? ByteReader(part.bytes).readLong() : 0;
                const std::map<std::uint32_t, LayeredPicture::TileSet>::const_iterator set = part.kind == aseprite::TILE_SET ? mPicture.tileSets.find(number) : mPicture.tileSets.end();
                ByteWriter chunk;
                chunk.write(set != mPicture.tileSets.end() && set->second.isChanged ? aseprite::writeTileSet(part.bytes, set->second, mPicture.kind) : part.bytes);
                add(part.kind, chunk);
            }
        }

        void Writer::writeFirst()
        {
            const LayeredPicture::Frame& first = mPicture.frames.front();
            std::vector<KeptPart> early;
            std::vector<KeptPart> late;
            bool isEarly = true;
            for (const KeptPart& part : first.kept)
            {
                isEarly = part.kind == aseprite::NOTE ? isEarly : part.kind == aseprite::COLOR_PROFILE || part.kind == aseprite::OTHER_FILES; // As notes are about what's before them
                (isEarly ? early : late).push_back(part);
            }
            writeKept(early);
            writePalette(first.palette);
            writeKept(mPicture.kept);
            writeKept(late);
            for (std::size_t i = 0; i < mPicture.layers.size(); i++)
            {
                writeLayer(mPicture.layers[i], i);
            }
            writeTags();
            CORE_ASSERT(early.size() + late.size() == first.kept.size());
        }

        void Writer::writePalette(const std::vector<LayeredPicture::PaletteColor>& palette)
        {
            if (palette.empty())
            {
                return;
            }
            ByteWriter chunk;
            chunk.writeLong((std::uint32_t)palette.size());
            chunk.writeLong(0);
            chunk.writeLong((std::uint32_t)palette.size() - 1);
            chunk.writeZeros(8);
            for (const LayeredPicture::PaletteColor& each : palette)
            {
                chunk.writeWord(each.name.empty() ? 0 : 1);
                for (const unsigned char part : { each.color.r, each.color.g, each.color.b, each.color.a })
                {
                    chunk.writeByte(part);
                }
                if (!each.name.empty())
                {
                    chunk.writeText(each.name);
                }
            }
            CORE_ASSERT(chunk.getSize() > palette.size());
            add(aseprite::PALETTE, chunk);
        }

        void Writer::writeLayer(const Layer& layer, std::size_t number)
        {
            constexpr std::size_t ID_SIZE = 16;
            ByteWriter chunk;
            chunk.writeWord((int)layer.flags);
            chunk.writeWord((int)layer.sort);
            chunk.writeWord(layer.depth);
            chunk.writeZeros(4);
            chunk.writeWord(layer.mixing);
            chunk.writeByte(layer.strength);
            chunk.writeZeros(3);
            chunk.writeText(layer.name);
            if (layer.sort == Layer::Sort::TILES)
            {
                chunk.writeLong(layer.tiles);
            }
            if (hasIds() && layer.id.size() == ID_SIZE)
            {
                chunk.write(layer.id);
            }
            else if (hasIds()) // A new one's, which is the same each time it's written
            {
                std::minstd_rand random((unsigned int)std::hash<std::string>()(layer.name + std::to_string(number)));
                for (std::size_t i = 0; i < ID_SIZE; i++)
                {
                    const int byte = (int)((random() >> 8u) & 255u);
                    chunk.writeByte(i == 6 ? (byte & 0x0f) | 0x40 : i == 8 ? (byte & 0x3f) | 0x80 : byte);
                }
            }
            CORE_ASSERT(layer.strength >= 0 && layer.strength <= 255);
            add(aseprite::LAYER, chunk);
            writeKept(layer.kept);
        }

        void Writer::writeTags()
        {
            if (mPicture.tags.empty())
            {
                return;
            }
            ByteWriter chunk;
            chunk.writeWord((int)mPicture.tags.size());
            chunk.writeZeros(8);
            for (const Tag& tag : mPicture.tags)
            {
                chunk.writeWord(tag.from);
                chunk.writeWord(tag.to);
                chunk.writeByte((int)tag.direction);
                chunk.writeWord(tag.repeats);
                chunk.writeZeros(6);
                chunk.writeByte(tag.color.r);
                chunk.writeByte(tag.color.g);
                chunk.writeByte(tag.color.b);
                chunk.writeByte(0);
                chunk.writeText(tag.name);
                CORE_ASSERT(tag.from <= tag.to && (std::size_t)tag.to < mPicture.frames.size());
            }
            add(aseprite::TAGS, chunk);
            for (const Tag& tag : mPicture.tags) // A note for each, which has its colour
            {
                constexpr std::uint32_t HAS_COLOR = 2;
                ByteWriter note;
                note.writeLong(HAS_COLOR);
                for (const unsigned char part : { tag.color.r, tag.color.g, tag.color.b, (unsigned char)255 })
                {
                    note.writeByte(part);
                }
                tag.kept.empty() ? add(aseprite::NOTE, note) : writeKept({ tag.kept.front() });
            }
            CORE_ASSERT(mChunks > mPicture.tags.size());
        }

        void Writer::writeCel(const Cel& cel, std::size_t frame)
        {
            if (!CORE_ASSERT(cel.pPixels != nullptr))
            {
                return;
            }
            const Pixels& pixels = *cel.pPixels;
            const std::size_t first = mWritten.try_emplace({ cel.layer, cel.pPixels.get() }, frame).first->second;
            const Cel* pFirst = mPicture.findCel(first, cel.layer);
            const bool isLinked = first < frame && pFirst != nullptr && pFirst->x == cel.x && pFirst->y == cel.y && pFirst->strength == cel.strength;
            ByteWriter chunk;
            chunk.writeWord(cel.layer);
            chunk.writeWord(cel.x);
            chunk.writeWord(cel.y);
            chunk.writeByte(cel.strength);
            chunk.writeWord(isLinked ? aseprite::LINKED : pixels.tiles.empty() ? aseprite::PACKED : aseprite::TILES);
            chunk.writeWord(cel.order);
            chunk.writeZeros(5);
            if (isLinked)
            {
                chunk.writeWord((int)first);
            }
            else if (!pixels.tiles.empty())
            {
                chunk.write(pixels.tiles);
            }
            else
            {
                ByteWriter bytes;
                for (const LayeredPicture::Pixel value : pixels.values)
                {
                    for (int i = 0; i < (int)mPicture.kind; i += 8)
                    {
                        bytes.writeByte((int)((value >> (unsigned int)i) & 255u));
                    }
                }
                chunk.writeWord(pixels.width);
                chunk.writeWord(pixels.height);
                chunk.write(deflate(bytes.getBytes()));
            }
            CORE_ASSERT(first <= frame);
            add(aseprite::CEL, chunk);
            writeKept(cel.kept);
        }

        void Writer::writeFrame(ByteWriter& file, std::size_t frame)
        {
            constexpr std::size_t START = 16;
            constexpr std::uint32_t MOST_BEFORE = 0xffff; // That the older of the two counts can say
            const LayeredPicture::Frame& shown = mPicture.frames[frame];
            mFrame = ByteWriter();
            mChunks = 0;
            if (frame == 0)
            {
                writeFirst();
            }
            else
            {
                writePalette(shown.palette);
                writeKept(shown.kept);
            }
            std::vector<const Cel*> cels;
            std::transform(shown.cels.begin(), shown.cels.end(), std::back_inserter(cels), [](const Cel& cel) { return &cel; });
            std::stable_sort(cels.begin(), cels.end(), [](const Cel* pOne, const Cel* pOther) { return pOne->layer < pOther->layer; });
            for (const Cel* pCel : cels)
            {
                writeCel(*pCel, frame);
            }
            file.writeLong((std::uint32_t)(mFrame.getSize() + START));
            file.writeWord(aseprite::FRAME);
            file.writeWord((int)std::min(mChunks, MOST_BEFORE));
            file.writeWord(shown.milliseconds);
            file.writeZeros(2);
            file.writeLong(mChunks);
            file.write(mFrame.getBytes());
            CORE_ASSERT(shown.milliseconds > 0);
        }

        void Writer::writeStart(ByteWriter& file, std::size_t size) const
        {
            constexpr std::size_t FLAGS = 14;
            constexpr std::size_t CLEAR = 28;
            constexpr std::size_t COLORS = 32;
            const std::span<const unsigned char> old = mPicture.start;
            const std::uint32_t flags = ByteReader(old.subspan(FLAGS)).readLong() | aseprite::HAS_STRENGTHS;
            file.writeLong((std::uint32_t)(size + LayeredPicture::START_SIZE));
            file.writeWord(aseprite::FILE);
            file.writeWord((int)mPicture.frames.size());
            file.writeWord(mPicture.width);
            file.writeWord(mPicture.height);
            file.writeWord((int)mPicture.kind);
            file.writeLong(flags);
            file.write(old.subspan(file.getSize(), CLEAR - file.getSize()));
            file.writeByte((int)mPicture.clear);
            file.write(old.subspan(file.getSize(), COLORS - file.getSize()));
            file.writeWord((int)std::min<std::size_t>(mPicture.getPalette(0).size(), 0xffff));
            file.write(old.subspan(file.getSize()));
            CORE_ASSERT(file.getSize() == LayeredPicture::START_SIZE);
        }

        std::vector<unsigned char> Writer::write()
        {
            ByteWriter frames;
            CORE_ASSERT(!mPicture.frames.empty());
            for (std::size_t i = 0; i < mPicture.frames.size(); i++)
            {
                writeFrame(frames, i);
            }
            ByteWriter file;
            writeStart(file, frames.getSize());
            file.write(frames.getBytes());
            CORE_ASSERT(file.getSize() == frames.getSize() + LayeredPicture::START_SIZE);
            return file.getBytes();
        }
    }

    std::vector<unsigned char> LayeredPicture::write() const
    {
        CORE_ASSERT(width > 0 && height > 0);
        CORE_ASSERT(!frames.empty());
        return Writer(*this).write();
    }
}
