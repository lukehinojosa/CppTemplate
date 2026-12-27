#include "engine/LayeredPicture.h"

#include <algorithm>
#include <map>
#include <optional>
#include <utility>

#include <raylib.h>

#include "AsepriteBytes.h"
#include "AsepriteParts.h"
#include "core/Assert.h"

namespace engine
{
    namespace
    {
        using Pixel = LayeredPicture::Pixel;
        using Pixels = LayeredPicture::Pixels;
        using Layer = LayeredPicture::Layer;
        using Cel = LayeredPicture::Cel;
        using Tag = LayeredPicture::Tag;

        constexpr int MOST_ACROSS = 16384;

        struct TileSet
        {
            int width = 0;
            int height = 0;
            int count = 0;
            std::vector<unsigned char> bytes;
        };

        // One of a set's, somewhere in a layer
        struct PlacedTile
        {
            int tile = 0;
            int x = 0; // In pixels
            int y = 0;
            bool isTurned = false;
            bool isFlippedX = false;
            bool isFlippedY = false;
        };

        class Reader
        {
        public:
            explicit Reader(std::span<const unsigned char> bytes) : mBytes(bytes) {}
            core::Result<LayeredPicture> read(std::size_t most);

        private:
            // What a note in the file is about, which is whatever came before it
            enum class About
            {
                FRAME,
                PICTURE,
                LAYER,
                CEL,
                TAGS,
                NOTHING
            };

            [[nodiscard]] bool readStart();
            [[nodiscard]] bool readFrame();
            void readChunk(int kind, std::span<const unsigned char> bytes);
            void keep(int kind, std::span<const unsigned char> bytes);
            void readLayer(ByteReader& chunk);
            void readCel(ByteReader& chunk);
            void readTags(ByteReader& chunk);
            void readPalette(ByteReader& chunk);
            void readOldPalette(ByteReader& chunk, int scale);
            void readTileSet(ByteReader& chunk);
            Pixel readPixel(const unsigned char* pPixel) const;
            std::shared_ptr<const Pixels> readPixels(std::span<const unsigned char> bytes, int width, int height) const;
            std::shared_ptr<const Pixels> readTiles(ByteReader& chunk, std::uint32_t number) const;
            void drawTile(Pixels& pixels, const TileSet& tiles, const PlacedTile& placed) const;

            ByteReader mBytes;
            LayeredPicture mPicture;
            int mFrames = 0;
            std::size_t mPixelBytes = 4;
            bool mHasStrengths = false; // For whole layers
            bool mHasIds = false;
            bool mHasNewPalette = false;
            std::map<std::uint32_t, TileSet> mTileSets;
            About mAbout = About::FRAME;
            std::vector<std::optional<std::size_t>> mNoted; // The tags that the next notes are about
        };

        bool Reader::readStart()
        {
            constexpr int MAGIC = 0xA5E0;
            const std::span<const unsigned char> start = mBytes.take(LayeredPicture::START_SIZE);
            if (mBytes.isShort())
            {
                return false;
            }
            std::copy(start.begin(), start.end(), mPicture.start.begin());
            ByteReader bytes(start);
            bytes.skip(4);
            const int magic = bytes.readWord();
            mFrames = bytes.readWord();
            mPicture.width = bytes.readWord();
            mPicture.height = bytes.readWord();
            const int bits = bytes.readWord();
            const std::uint32_t flags = bytes.readLong();
            bytes.skip(10);
            mPicture.clear = (Pixel)bytes.readByte();
            mHasStrengths = (flags & aseprite::HAS_STRENGTHS) != 0;
            mHasIds = (flags & aseprite::HAS_IDS) != 0;
            mPixelBytes = (std::size_t)bits / 8;
            const bool hasFineSize = mPicture.width > 0 && mPicture.height > 0 && mPicture.width <= MOST_ACROSS && mPicture.height <= MOST_ACROSS;
            const bool isFine = magic == MAGIC && hasFineSize && (bits == 8 || bits == 16 || bits == 32) && mFrames > 0;
            mPicture.kind = isFine ? (LayeredPicture::Kind)bits : LayeredPicture::Kind::COLORS;
            CORE_ASSERT(!bytes.isShort());
            return isFine;
        }

        bool Reader::readFrame()
        {
            constexpr std::uint32_t START = 16;
            const std::uint32_t size = mBytes.readLong();
            if (size < START || mBytes.isShort())
            {
                return false;
            }
            ByteReader frame(mBytes.take(size - 4));
            const int magic = frame.readWord();
            frame.skip(2);
            const int milliseconds = frame.readWord();
            frame.skip(6);
            mPicture.frames.push_back({ .milliseconds = std::max(milliseconds, 1) });
            mAbout = About::FRAME;
            mHasNewPalette = false;
            // Bounded: each time goes past another part of the frame
            while (!frame.isAtEnd() && !frame.isShort())
            {
                const std::uint32_t chunkSize = frame.readLong();
                const int kind = frame.readWord();
                if (chunkSize < 6)
                {
                    return false;
                }
                readChunk(kind, frame.take(chunkSize - 6));
            }
            CORE_ASSERT(!mPicture.frames.empty());
            return magic == aseprite::FRAME && !frame.isShort() && !mBytes.isShort(); // It may still be being saved
        }

        void Reader::readChunk(int kind, std::span<const unsigned char> bytes)
        {
            ByteReader chunk(bytes);
            CORE_ASSERT(!mPicture.frames.empty());
            switch (kind)
            {
            case aseprite::OLD_PALETTE:
                readOldPalette(chunk, 1);
                break;
            case aseprite::OLDEST_PALETTE:
                readOldPalette(chunk, 4);
                break;
            case aseprite::PALETTE:
                readPalette(chunk);
                break;
            case aseprite::LAYER:
                readLayer(chunk);
                break;
            case aseprite::CEL:
                readCel(chunk);
                break;
            case aseprite::TAGS:
                readTags(chunk);
                break;
            case aseprite::NOTE:
            case aseprite::CEL_EXTRA:
                keep(kind, bytes);
                break;
            default: // Such as slices, which aren't part of the picture
                mAbout = About::FRAME;
                keep(kind, bytes);
                if (kind == aseprite::TILE_SET)
                {
                    readTileSet(chunk);
                }
                break;
            }
        }

        void Reader::keep(int kind, std::span<const unsigned char> bytes)
        {
            const LayeredPicture::KeptPart part = { kind, { bytes.begin(), bytes.end() } };
            CORE_ASSERT(kind >= 0);
            switch (mAbout)
            {
            case About::FRAME:
                mPicture.frames.back().kept.push_back(part);
                break;
            case About::PICTURE:
                mPicture.kept.push_back(part);
                break;
            case About::LAYER:
                mPicture.layers.back().kept.push_back(part);
                break;
            case About::CEL:
                mPicture.frames.back().cels.back().kept.push_back(part);
                break;
            case About::TAGS:
                if (!mNoted.empty())
                {
                    mNoted.front().has_value() ? mPicture.tags[*mNoted.front()].kept.push_back(part) : (void)0;
                    mNoted.erase(mNoted.begin());
                }
                break;
            case About::NOTHING:
                break;
            }
        }

        void Reader::readLayer(ByteReader& chunk)
        {
            constexpr std::size_t ID_SIZE = 16;
            Layer layer;
            layer.flags = (unsigned int)chunk.readWord();
            layer.sort = (Layer::Sort)std::clamp(chunk.readWord(), 0, 2);
            layer.depth = chunk.readWord();
            chunk.skip(4);
            layer.mixing = chunk.readWord();
            layer.strength = chunk.readByte();
            layer.strength = mHasStrengths ? layer.strength : 255;
            chunk.skip(3);
            layer.name = chunk.readText();
            layer.tiles = layer.sort == Layer::Sort::TILES ? chunk.readLong() : 0;
            if (mHasIds)
            {
                const std::span<const unsigned char> id = chunk.take(ID_SIZE);
                layer.id.assign(id.begin(), id.end());
            }
            mPicture.layers.push_back(std::move(layer));
            mAbout = About::LAYER;
            CORE_ASSERT(!mPicture.layers.empty());
        }

        Pixel Reader::readPixel(const unsigned char* pPixel) const
        {
            CORE_ASSERT(pPixel != nullptr);
            Pixel value = pPixel[0];
            for (std::size_t i = 1; i < std::min(mPixelBytes, sizeof(Pixel)); i++)
            {
                value |= (Pixel)pPixel[i] << (8u * i);
            }
            return value;
        }

        std::shared_ptr<const Pixels> Reader::readPixels(std::span<const unsigned char> bytes, int width, int height) const
        {
            const std::size_t count = (std::size_t)width * (std::size_t)height;
            if (count == 0 || bytes.size() < count * mPixelBytes)
            {
                return nullptr;
            }
            const std::shared_ptr<Pixels> pPixels = std::make_shared<Pixels>(Pixels{ .width = width, .height = height });
            pPixels->values.resize(count);
            for (std::size_t i = 0; i < count; i++)
            {
                pPixels->values[i] = readPixel(&bytes[i * mPixelBytes]);
            }
            CORE_ASSERT(!pPixels->values.empty());
            return pPixels;
        }

        void Reader::drawTile(Pixels& pixels, const TileSet& tiles, const PlacedTile& placed) const
        {
            const std::size_t start = (std::size_t)placed.tile * (std::size_t)tiles.width * (std::size_t)tiles.height;
            CORE_ASSERT(placed.tile > 0 && placed.tile < tiles.count);
            for (int y = 0; y < tiles.height; y++)
            {
                for (int x = 0; x < tiles.width; x++)
                {
                    int fromX = placed.isTurned ? y : x;
                    int fromY = placed.isTurned ? x : y;
                    fromX = placed.isFlippedX ? tiles.width - 1 - fromX : fromX;
                    fromY = placed.isFlippedY ? tiles.height - 1 - fromY : fromY;
                    const std::size_t at = (start + (std::size_t)fromY * (std::size_t)tiles.width + (std::size_t)fromX) * mPixelBytes;
                    pixels.values[(std::size_t)(placed.y + y) * (std::size_t)pixels.width + (std::size_t)(placed.x + x)] = readPixel(&tiles.bytes[at]);
                }
            }
        }

        std::shared_ptr<const Pixels> Reader::readTiles(ByteReader& chunk, std::uint32_t number) const
        {
            const std::span<const unsigned char> whole = chunk.takeRest();
            ByteReader about(whole);
            const std::shared_ptr<Pixels> pPixels = std::make_shared<Pixels>();
            pPixels->tiles.assign(whole.begin(), whole.end()); // However they look, they're kept
            const int across = about.readWord();
            const int down = about.readWord();
            const int bits = about.readWord();
            const std::uint32_t tileBits = about.readLong();
            const std::uint32_t flipX = about.readLong();
            const std::uint32_t flipY = about.readLong();
            const std::uint32_t turned = about.readLong();
            about.skip(10);
            const std::map<std::uint32_t, TileSet>::const_iterator set = mTileSets.find(number);
            const std::size_t count = (std::size_t)across * (std::size_t)down;
            const std::vector<unsigned char> bytes = bits == 32 ? inflate(about.takeRest(), count * 4) : std::vector<unsigned char>();
            if (bytes.empty() || set == mTileSets.end() || across * set->second.width > MOST_ACROSS || down * set->second.height > MOST_ACROSS)
            {
                return pPixels;
            }
            const TileSet& tiles = set->second;
            ByteReader places(bytes);
            pPixels->width = across * tiles.width;
            pPixels->height = down * tiles.height;
            pPixels->values.assign((std::size_t)pPixels->width * (std::size_t)pPixels->height, mPicture.getClear());
            for (int i = 0; i < across * down; i++)
            {
                const std::uint32_t place = places.readLong();
                const int tile = (int)(place & tileBits);
                if (tile <= 0 || tile >= tiles.count) // The first is always empty
                {
                    continue;
                }
                const bool isTurned = (place & turned) != 0 && tiles.width == tiles.height;
                drawTile(*pPixels, tiles, { tile, i % across * tiles.width, i / across * tiles.height, isTurned, (place & flipX) != 0, (place & flipY) != 0 });
            }
            CORE_ASSERT(!pPixels->values.empty());
            return pPixels;
        }

        void Reader::readCel(ByteReader& chunk)
        {
            Cel cel;
            cel.layer = chunk.readWord();
            cel.x = chunk.readShort();
            cel.y = chunk.readShort();
            cel.strength = chunk.readByte();
            const int sort = chunk.readWord();
            cel.order = chunk.readShort();
            chunk.skip(5);
            mAbout = About::NOTHING;
            if ((std::size_t)cel.layer >= mPicture.layers.size())
            {
                return;
            }
            if (sort == aseprite::LINKED)
            {
                const std::size_t frame = (std::size_t)chunk.readWord();
                const Cel* pFrom = frame < mPicture.frames.size() ? std::as_const(mPicture).findCel(frame, cel.layer) : nullptr;
                if (pFrom != nullptr)
                {
                    cel = { cel.layer, pFrom->x, pFrom->y, pFrom->strength, cel.order, pFrom->pPixels, {} };
                }
            }
            else if (sort == aseprite::PLAIN || sort == aseprite::PACKED)
            {
                const int width = chunk.readWord();
                const int height = chunk.readWord();
                const std::span<const unsigned char> rest = chunk.takeRest();
                const bool isFine = width <= MOST_ACROSS && height <= MOST_ACROSS;
                const std::size_t bytes = isFine ? (std::size_t)width * (std::size_t)height * mPixelBytes : 0;
                cel.pPixels = sort == aseprite::PLAIN ? readPixels(rest, width, height) : readPixels(inflate(rest, bytes), width, height);
            }
            else
            {
                cel.pPixels = readTiles(chunk, mPicture.layers[(std::size_t)cel.layer].tiles);
            }
            CORE_ASSERT(!mPicture.frames.empty());
            if (cel.pPixels != nullptr)
            {
                mPicture.frames.back().cels.push_back(std::move(cel));
                mAbout = About::CEL;
            }
        }

        void Reader::readTags(ByteReader& chunk)
        {
            const int count = chunk.readWord();
            chunk.skip(8);
            mNoted.clear();
            mAbout = About::TAGS;
            for (int i = 0; i < count && !chunk.isShort(); i++)
            {
                Tag tag;
                tag.from = chunk.readWord();
                tag.to = chunk.readWord();
                tag.direction = (Tag::Direction)std::min(chunk.readByte(), (int)Tag::Direction::PINGPONG_REVERSE);
                tag.repeats = chunk.readWord();
                chunk.skip(6);
                tag.color.r = (unsigned char)chunk.readByte();
                tag.color.g = (unsigned char)chunk.readByte();
                tag.color.b = (unsigned char)chunk.readByte();
                chunk.skip(1);
                tag.name = chunk.readText();
                const bool isFine = !chunk.isShort() && tag.from <= tag.to && tag.to < mFrames;
                mNoted.push_back(isFine ? std::optional<std::size_t>(mPicture.tags.size()) : std::nullopt);
                if (isFine)
                {
                    mPicture.tags.push_back(std::move(tag));
                }
            }
            CORE_ASSERT(mNoted.size() <= (std::size_t)count);
        }

        void Reader::readPalette(ByteReader& chunk)
        {
            constexpr std::uint32_t MOST = 65536;
            std::vector<LayeredPicture::PaletteColor>& palette = mPicture.frames.back().palette;
            if (!mHasNewPalette)
            {
                palette = mPicture.frames.size() > 1 ? mPicture.getPalette(mPicture.frames.size() - 2) : std::vector<LayeredPicture::PaletteColor>(); // Rather than the old kind beside it
            }
            mHasNewPalette = true;
            mAbout = mPicture.frames.size() == 1 ? About::PICTURE : About::FRAME;
            const std::uint32_t size = std::min(chunk.readLong(), MOST);
            const std::uint32_t first = chunk.readLong();
            const std::uint32_t last = chunk.readLong();
            chunk.skip(8);
            palette.resize(size);
            for (std::uint32_t i = first; i <= last && i < MOST && !chunk.isShort(); i++)
            {
                LayeredPicture::PaletteColor each;
                const bool hasName = (chunk.readWord() & 1) != 0;
                each.color.r = (unsigned char)chunk.readByte();
                each.color.g = (unsigned char)chunk.readByte();
                each.color.b = (unsigned char)chunk.readByte();
                each.color.a = (unsigned char)chunk.readByte();
                each.name = hasName ? chunk.readText() : std::string();
                if (i < palette.size())
                {
                    palette[i] = std::move(each);
                }
            }
            CORE_ASSERT(palette.size() <= MOST);
        }

        void Reader::readOldPalette(ByteReader& chunk, int scale)
        {
            constexpr std::size_t MOST = 256;
            CORE_ASSERT(scale > 0);
            mAbout = About::PICTURE;
            const int parts = mHasNewPalette ? 0 : chunk.readWord();
            std::vector<LayeredPicture::PaletteColor>& palette = mPicture.frames.back().palette;
            if (parts > 0 && palette.empty() && mPicture.frames.size() > 1)
            {
                palette = mPicture.getPalette(mPicture.frames.size() - 2);
            }
            std::size_t at = 0;
            for (int i = 0; i < parts && !chunk.isShort(); i++)
            {
                at += (std::size_t)chunk.readByte();
                const int count = chunk.readByte();
                for (int j = 0; j < (count == 0 ? 256 : count) && at < MOST && !chunk.isShort(); j++)
                {
                    const int r = std::min(chunk.readByte() * scale, 255);
                    const int g = std::min(chunk.readByte() * scale, 255);
                    const int b = std::min(chunk.readByte() * scale, 255);
                    palette.resize(std::max(palette.size(), at + 1));
                    palette[at].color = { (unsigned char)r, (unsigned char)g, (unsigned char)b, 255 };
                    at++;
                }
            }
        }

        void Reader::readTileSet(ByteReader& chunk)
        {
            constexpr std::uint32_t FROM_ANOTHER_FILE = 1;
            constexpr std::uint32_t IS_HERE = 2;
            const std::uint32_t number = chunk.readLong();
            const std::uint32_t flags = chunk.readLong();
            TileSet set;
            set.count = (int)std::min(chunk.readLong(), 1u << 20);
            set.width = chunk.readWord();
            set.height = chunk.readWord();
            chunk.skip(16);
            (void)chunk.readText();
            chunk.skip((flags & FROM_ANOTHER_FILE) != 0 ? 8 : 0);
            const bool isFine = set.width > 0 && set.height > 0 && set.width <= MOST_ACROSS && set.height <= MOST_ACROSS;
            if ((flags & IS_HERE) == 0 || !isFine)
            {
                return;
            }
            const std::span<const unsigned char> packed = chunk.take(chunk.readLong());
            set.bytes = inflate(packed, (std::size_t)set.width * (std::size_t)set.height * (std::size_t)set.count * mPixelBytes);
            CORE_ASSERT(set.count >= 0);
            if (!set.bytes.empty())
            {
                mTileSets[number] = std::move(set);
            }
        }

        core::Result<LayeredPicture> Reader::read(std::size_t most)
        {
            using Read = core::Result<LayeredPicture>;
            CORE_ASSERT(most > 0);
            if (!readStart())
            {
                return Read::failure("it isn't an Aseprite file");
            }
            for (int i = 0; i < mFrames && mPicture.frames.size() < most; i++)
            {
                if (!readFrame())
                {
                    return Read::failure("frame " + std::to_string(i + 1) + " of it is damaged");
                }
            }
            CORE_ASSERT(!mPicture.frames.empty());
            return std::move(mPicture);
        }
    }

    core::Result<LayeredPicture> LayeredPicture::read(std::span<const unsigned char> bytes, std::size_t most)
    {
        CORE_ASSERT(most > 0);
        return Reader(bytes).read(most);
    }

    core::Result<LayeredPicture> LayeredPicture::read(const std::string& path, std::size_t most)
    {
        CORE_ASSERT(!path.empty());
        int size = 0;
        unsigned char* pBytes = LoadFileData(path.c_str(), &size);
        if (pBytes == nullptr)
        {
            return core::Result<LayeredPicture>::failure("it can't be read");
        }
        CORE_ASSERT(size >= 0);
        core::Result<LayeredPicture> picture = read(std::span<const unsigned char>(pBytes, (std::size_t)size), most);
        UnloadFileData(pBytes);
        return picture;
    }
}
