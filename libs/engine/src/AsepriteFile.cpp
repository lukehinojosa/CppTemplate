#include "AsepriteFile.h"

#include <algorithm>
#include <array>
#include <cstdint>
#include <map>
#include <optional>
#include <utility>

#include <raylib.h>

#include "AsepriteBytes.h"
#include "AsepriteMixing.h"
#include "core/Assert.h"

namespace engine
{
    namespace
    {
        constexpr int MOST_ACROSS = 16384;

        struct Layer
        {
            bool isSeen = false;
            bool isBackground = false; // Nothing in it is see-through
            int mixing = 0;
            int strength = 255;
            std::uint32_t tiles = 0; // The number of its set, if it's made of them
        };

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

        // One layer's part of one frame
        struct Cel
        {
            int layer = 0;
            int x = 0;
            int y = 0;
            int strength = 255;
            int order = 0;
            std::optional<int> sameAs{}; // An earlier frame's
            Image picture{};
        };

        class Reader
        {
        public:
            explicit Reader(std::span<const unsigned char> bytes) : mBytes(bytes) {}
            core::Result<AsepriteFile> read(std::size_t most);

        private:
            [[nodiscard]] bool readStart();
            [[nodiscard]] bool readFrame(AsepriteFile& file);
            void readChunk(int kind, ByteReader& chunk, AsepriteFile& file);
            void readLayer(ByteReader& chunk);
            void readCel(ByteReader& chunk);
            void readTags(ByteReader& chunk, AsepriteFile& file) const;
            void readPalette(ByteReader& chunk);
            void readOldPalette(ByteReader& chunk, int scale);
            void readTileSet(ByteReader& chunk);
            Image readPixels(std::span<const unsigned char> pixels, int width, int height, bool isBackground) const;
            Image readTiles(ByteReader& chunk, const Layer& layer) const;
            void drawTile(Image& picture, const TileSet& tiles, const PlacedTile& placed, bool isBackground) const;
            Color readPixel(const unsigned char* pPixel, bool isBackground) const;
            const Cel* findCel(std::size_t frame, int layer) const;
            Image mix(std::size_t frame) const;

            ByteReader mBytes;
            int mFrames = 0;
            int mWidth = 0;
            int mHeight = 0;
            int mPixelBytes = 4;
            int mClear = 0; // The colour that stands for nothing, when they go by number
            bool mHasStrengths = false; // For whole layers
            bool mHasNewPalette = false;
            std::array<Color, 256> mPalette{};
            std::vector<Layer> mLayers;
            std::vector<bool> mGroups; // Whether each that the last layer was inside is seen, outermost first
            std::map<std::uint32_t, TileSet> mTileSets;
            std::vector<std::vector<Cel>> mCels; // By frame
        };

        bool Reader::readStart()
        {
            constexpr int MAGIC = 0xA5E0;
            mBytes.skip(4);
            const int magic = mBytes.readWord();
            mFrames = mBytes.readWord();
            mWidth = mBytes.readWord();
            mHeight = mBytes.readWord();
            const int bits = mBytes.readWord();
            mHasStrengths = (mBytes.readLong() & 1u) != 0;
            mBytes.skip(10);
            mClear = mBytes.readByte();
            mBytes.skip(99);
            mPixelBytes = bits / 8;
            const bool hasFineSize = mWidth > 0 && mHeight > 0 && mWidth <= MOST_ACROSS && mHeight <= MOST_ACROSS;
            return magic == MAGIC && hasFineSize && (bits == 8 || bits == 16 || bits == 32) && mFrames > 0 && !mBytes.isShort();
        }

        bool Reader::readFrame(AsepriteFile& file)
        {
            constexpr int MAGIC = 0xF1FA;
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
            mCels.emplace_back();
            // Bounded: each time goes past another part of the frame
            while (!frame.isAtEnd() && !frame.isShort())
            {
                const std::uint32_t chunkSize = frame.readLong();
                const int kind = frame.readWord();
                if (chunkSize < 6)
                {
                    return false;
                }
                ByteReader chunk(frame.take(chunkSize - 6));
                readChunk(kind, chunk, file);
            }
            file.frames.push_back({ {}, (float)std::max(milliseconds, 1) / 1000.0f });
            CORE_ASSERT(file.frames.size() == mCels.size());
            return magic == MAGIC && !frame.isShort() && !mBytes.isShort(); // It may still be being saved
        }

        void Reader::readChunk(int kind, ByteReader& chunk, AsepriteFile& file)
        {
            switch (kind)
            {
            case 0x0004:
                readOldPalette(chunk, 1);
                break;
            case 0x0011:
                readOldPalette(chunk, 4);
                break;
            case 0x2004:
                readLayer(chunk);
                break;
            case 0x2005:
                readCel(chunk);
                break;
            case 0x2018:
                readTags(chunk, file);
                break;
            case 0x2019:
                readPalette(chunk);
                break;
            case 0x2023:
                readTileSet(chunk);
                break;
            default: // Such as notes and slices, which aren't part of the picture
                break;
            }
        }

        void Reader::readLayer(ByteReader& chunk)
        {
            constexpr int GROUP = 1;
            constexpr int TILES = 2;
            const int flags = chunk.readWord();
            const int kind = chunk.readWord();
            const std::size_t depth = (std::size_t)chunk.readWord();
            chunk.skip(4);
            const int mixing = chunk.readWord();
            const int strength = chunk.readByte();
            chunk.skip(3);
            (void)chunk.readText();
            mGroups.resize(std::min(depth, mGroups.size()));
            const bool isInSeen = std::find(mGroups.begin(), mGroups.end(), false) == mGroups.end();
            const bool isSeen = (flags & 1) != 0 && (flags & 64) == 0; // Those with 64 are only to draw over
            if (kind == GROUP)
            {
                mGroups.push_back(isSeen);
            }
            const std::uint32_t tiles = kind == TILES ? chunk.readLong() : 0;
            mLayers.push_back({ isSeen && isInSeen && kind != GROUP, (flags & 8) != 0, mixing, mHasStrengths ? strength : 255, tiles });
            CORE_ASSERT(!mLayers.empty());
        }

        Color Reader::readPixel(const unsigned char* pPixel, bool isBackground) const
        {
            CORE_ASSERT(pPixel != nullptr);
            if (mPixelBytes == 4)
            {
                return { pPixel[0], pPixel[1], pPixel[2], pPixel[3] };
            }
            if (mPixelBytes == 2)
            {
                return { pPixel[0], pPixel[0], pPixel[0], pPixel[1] };
            }
            return pPixel[0] == mClear && !isBackground ? BLANK : mPalette[pPixel[0]];
        }

        Image Reader::readPixels(std::span<const unsigned char> pixels, int width, int height, bool isBackground) const
        {
            const std::size_t count = (std::size_t)width * (std::size_t)height;
            if (count == 0 || pixels.size() < count * (std::size_t)mPixelBytes)
            {
                return {};
            }
            Image picture(width, height, BLANK);
            const std::span<Color> places = picture.getPixels();
            CORE_ASSERT(places.size() == count);
            for (std::size_t i = 0; i < count; i++)
            {
                places[i] = readPixel(pixels.data() + i * (std::size_t)mPixelBytes, isBackground);
            }
            return picture;
        }

        void Reader::drawTile(Image& picture, const TileSet& tiles, const PlacedTile& placed, bool isBackground) const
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
                    const std::size_t at = (start + (std::size_t)fromY * (std::size_t)tiles.width + (std::size_t)fromX) * (std::size_t)mPixelBytes;
                    picture.setPixel(placed.x + x, placed.y + y, readPixel(&tiles.bytes[at], isBackground));
                }
            }
        }

        Image Reader::readTiles(ByteReader& chunk, const Layer& layer) const
        {
            const int across = chunk.readWord();
            const int down = chunk.readWord();
            const int bits = chunk.readWord();
            const std::uint32_t number = chunk.readLong();
            const std::uint32_t flipX = chunk.readLong();
            const std::uint32_t flipY = chunk.readLong();
            const std::uint32_t turned = chunk.readLong();
            chunk.skip(10);
            const std::map<std::uint32_t, TileSet>::const_iterator set = mTileSets.find(layer.tiles);
            const std::size_t count = (std::size_t)across * (std::size_t)down;
            const std::vector<unsigned char> bytes = bits == 32 ? inflate(chunk.takeRest(), count * 4) : std::vector<unsigned char>();
            if (bytes.empty() || set == mTileSets.end() || across * set->second.width > MOST_ACROSS || down * set->second.height > MOST_ACROSS)
            {
                return {};
            }
            const TileSet& tiles = set->second;
            ByteReader places(bytes);
            Image picture(across * tiles.width, down * tiles.height, BLANK);
            for (int i = 0; i < across * down; i++)
            {
                const std::uint32_t place = places.readLong();
                const int tile = (int)(place & number);
                if (tile <= 0 || tile >= tiles.count) // The first is always empty
                {
                    continue;
                }
                const bool isTurned = (place & turned) != 0 && tiles.width == tiles.height;
                drawTile(picture, tiles, { tile, i % across * tiles.width, i / across * tiles.height, isTurned, (place & flipX) != 0, (place & flipY) != 0 }, layer.isBackground);
            }
            CORE_ASSERT(!picture.isEmpty());
            return picture;
        }

        void Reader::readCel(ByteReader& chunk)
        {
            constexpr int PLAIN = 0;
            constexpr int LINKED = 1;
            constexpr int PACKED = 2;
            Cel cel;
            cel.layer = chunk.readWord();
            cel.x = chunk.readShort();
            cel.y = chunk.readShort();
            cel.strength = chunk.readByte();
            const int kind = chunk.readWord();
            cel.order = cel.layer + chunk.readShort();
            chunk.skip(5);
            if ((std::size_t)cel.layer >= mLayers.size() || !mLayers[(std::size_t)cel.layer].isSeen)
            {
                return;
            }
            const Layer& layer = mLayers[(std::size_t)cel.layer];
            if (kind == LINKED)
            {
                cel.sameAs = chunk.readWord();
            }
            else if (kind == PLAIN || kind == PACKED)
            {
                const int width = chunk.readWord();
                const int height = chunk.readWord();
                const std::span<const unsigned char> rest = chunk.takeRest();
                const bool isFine = width <= MOST_ACROSS && height <= MOST_ACROSS;
                const std::size_t bytes = isFine ? (std::size_t)width * (std::size_t)height * (std::size_t)mPixelBytes : 0;
                cel.picture = kind == PLAIN ? readPixels(rest, width, height, layer.isBackground) : readPixels(inflate(rest, bytes), width, height, layer.isBackground);
            }
            else
            {
                cel.picture = readTiles(chunk, layer);
            }
            CORE_ASSERT(!mCels.empty());
            mCels.back().push_back(std::move(cel));
        }

        void Reader::readTags(ByteReader& chunk, AsepriteFile& file) const
        {
            constexpr std::array<const char*, 4> DIRECTIONS = { "forward", "reverse", "pingpong", "pingpong_reverse" };
            const int count = chunk.readWord();
            const std::size_t before = file.tags.size();
            chunk.skip(8);
            for (int i = 0; i < count && !chunk.isShort(); i++)
            {
                AsepriteFile::Tag tag;
                tag.from = chunk.readWord();
                tag.to = chunk.readWord();
                tag.direction = DIRECTIONS[std::min((std::size_t)chunk.readByte(), DIRECTIONS.size() - 1)];
                chunk.skip(12);
                tag.name = chunk.readText();
                if (!chunk.isShort() && tag.from <= tag.to && tag.to < mFrames)
                {
                    file.tags.push_back(std::move(tag));
                }
            }
            CORE_ASSERT(file.tags.size() <= before + (std::size_t)count);
        }

        void Reader::readPalette(ByteReader& chunk)
        {
            chunk.skip(4);
            const std::uint32_t first = chunk.readLong();
            const std::uint32_t last = chunk.readLong();
            chunk.skip(8);
            mHasNewPalette = true;
            for (std::uint32_t i = first; i <= last && i < mPalette.size() && !chunk.isShort(); i++)
            {
                const bool hasName = (chunk.readWord() & 1) != 0;
                Color& color = mPalette[i];
                color.r = (unsigned char)chunk.readByte();
                color.g = (unsigned char)chunk.readByte();
                color.b = (unsigned char)chunk.readByte();
                color.a = (unsigned char)chunk.readByte();
                if (hasName)
                {
                    (void)chunk.readText();
                }
            }
            CORE_ASSERT(mHasNewPalette);
        }

        void Reader::readOldPalette(ByteReader& chunk, int scale)
        {
            const int parts = mHasNewPalette ? 0 : chunk.readWord();
            std::size_t at = 0;
            CORE_ASSERT(scale > 0);
            for (int i = 0; i < parts && !chunk.isShort(); i++)
            {
                at += (std::size_t)chunk.readByte();
                const int count = chunk.readByte();
                for (int j = 0; j < (count == 0 ? 256 : count) && at < mPalette.size(); j++)
                {
                    Color& color = mPalette[at];
                    color.r = (unsigned char)std::min(chunk.readByte() * scale, 255);
                    color.g = (unsigned char)std::min(chunk.readByte() * scale, 255);
                    color.b = (unsigned char)std::min(chunk.readByte() * scale, 255);
                    color.a = 255;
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
            set.bytes = inflate(packed, (std::size_t)set.width * (std::size_t)set.height * (std::size_t)set.count * (std::size_t)mPixelBytes);
            CORE_ASSERT(set.count >= 0);
            if (!set.bytes.empty())
            {
                mTileSets[number] = std::move(set);
            }
        }

        const Cel* Reader::findCel(std::size_t frame, int layer) const
        {
            CORE_ASSERT(frame < mCels.size());
            const std::vector<Cel>& cels = mCels[frame];
            const std::vector<Cel>::const_iterator it = std::find_if(cels.begin(), cels.end(), [layer](const Cel& cel) { return cel.layer == layer; });
            return it != cels.end() ? &*it : nullptr;
        }

        Image Reader::mix(std::size_t frame) const
        {
            std::vector<const Cel*> cels;
            CORE_ASSERT(frame < mCels.size());
            for (const Cel& cel : mCels[frame])
            {
                cels.push_back(&cel);
            }
            std::stable_sort(cels.begin(), cels.end(), [](const Cel* pOne, const Cel* pOther) { return std::pair(pOne->order, pOne->layer) < std::pair(pOther->order, pOther->layer); });
            Image mixed(mWidth, mHeight, BLANK);
            for (const Cel* pCel : cels)
            {
                const Layer& layer = mLayers[(std::size_t)pCel->layer];
                const bool isElsewhere = pCel->sameAs.has_value() && (std::size_t)pCel->sameAs.value_or(0) < frame;
                const Cel* pFrom = isElsewhere ? findCel((std::size_t)pCel->sameAs.value_or(0), pCel->layer) : pCel;
                if (pFrom != nullptr && !pFrom->picture.isEmpty())
                {
                    mixOver(mixed, pFrom->picture, { pCel->x, pCel->y, layer.mixing, pCel->strength * layer.strength / 255 });
                }
            }
            CORE_ASSERT(!mixed.isEmpty());
            return mixed;
        }

        core::Result<AsepriteFile> Reader::read(std::size_t most)
        {
            using Read = core::Result<AsepriteFile>;
            AsepriteFile file;
            if (!readStart())
            {
                return Read::failure("it isn't an Aseprite file");
            }
            mPalette.fill(BLACK);
            for (int i = 0; i < mFrames && file.frames.size() < most; i++)
            {
                if (!readFrame(file))
                {
                    return Read::failure("frame " + std::to_string(i + 1) + " of it is damaged");
                }
            }
            CORE_ASSERT(file.frames.size() == mCels.size());
            for (std::size_t i = 0; i < file.frames.size(); i++)
            {
                file.frames[i].picture = mix(i);
            }
            CORE_ASSERT(!file.frames.empty() || most == 0);
            return file;
        }
    }

    core::Result<AsepriteFile> AsepriteFile::read(std::span<const unsigned char> bytes, std::size_t most)
    {
        CORE_ASSERT(most > 0);
        return Reader(bytes).read(most);
    }

    core::Result<AsepriteFile> AsepriteFile::read(const std::string& path, std::size_t most)
    {
        CORE_ASSERT(!path.empty());
        int size = 0;
        unsigned char* pBytes = LoadFileData(path.c_str(), &size);
        if (pBytes == nullptr)
        {
            return core::Result<AsepriteFile>::failure("it can't be read");
        }
        CORE_ASSERT(size >= 0);
        core::Result<AsepriteFile> file = read(std::span<const unsigned char>(pBytes, (std::size_t)size), most);
        UnloadFileData(pBytes);
        return file;
    }

    bool AsepriteFile::isOne(std::string_view path)
    {
        return path.ends_with(".aseprite") || path.ends_with(".ase");
    }
}
