#include "AsepriteTiles.h"

#include <algorithm>
#include <map>
#include <memory>
#include <utility>

#include "AsepriteBytes.h"
#include "core/Assert.h"

// What Aseprite calls tilemaps: layers that are made of tiles, which look the same wherever they are
namespace engine
{
    using Pixel = LayeredPicture::Pixel;
    using Pixels = LayeredPicture::Pixels;
    using TileSet = LayeredPicture::TileSet;

    namespace
    {
        // Rounds down, below nought as well
        int divide(int value, int by)
        {
            CORE_ASSERT(by > 0);
            return value >= 0 ? value / by : -((-value + by - 1) / by);
        }

        // Changes a set's tiles so that some places look different
        class TileChange
        {
        public:
            TileChange(const TileSet& set, aseprite::PlacedTiles placed, Pixel clear) : mSet(set), mPlaced(std::move(placed)), mClear(clear), mValues(*set.pValues) {}

            // How a place looks before any of it
            std::vector<Pixel> look(int x, int y) const;
            void change(int x, int y, const std::vector<Pixel>& wanted);
            // Has room for these places, and says how far the first one moved
            void makeRoom(int left, int up, int across, int down);

            const aseprite::PlacedTiles& getPlaced() const { return mPlaced; }
            const std::vector<Pixel>& getValues() const { return mValues; }
            [[nodiscard]] bool isMoved() const { return mIsMoved; } // Another tile is somewhere

        private:
            std::uint32_t findTile(const std::vector<Pixel>& wanted);

            const TileSet& mSet;
            aseprite::PlacedTiles mPlaced;
            Pixel mClear;
            std::vector<Pixel> mValues;
            bool mIsMoved = false;
        };

        std::vector<Pixel> TileChange::look(int x, int y) const
        {
            const std::uint32_t place = mPlaced.get(x, y);
            const std::uint32_t tile = place & mPlaced.tileBits;
            std::vector<Pixel> pixels((std::size_t)mSet.width * (std::size_t)mSet.height, mClear);
            if (tile == 0 || (int)tile >= mSet.getCount())
            {
                return pixels;
            }
            for (int i = 0; i < (int)pixels.size(); i++)
            {
                pixels[(std::size_t)i] = (*mSet.pValues)[aseprite::findTilePixel(mPlaced, mSet, place, i % mSet.width, i / mSet.width)];
            }
            CORE_ASSERT(!pixels.empty());
            return pixels;
        }

        std::uint32_t TileChange::findTile(const std::vector<Pixel>& wanted)
        {
            const std::size_t size = wanted.size();
            CORE_ASSERT(size == (std::size_t)mSet.width * (std::size_t)mSet.height);
            for (std::size_t tile = 1; tile * size < mValues.size(); tile++)
            {
                if (std::equal(wanted.begin(), wanted.end(), mValues.begin() + (std::ptrdiff_t)(tile * size)))
                {
                    return (std::uint32_t)tile;
                }
            }
            mValues.insert(mValues.end(), wanted.begin(), wanted.end());
            CORE_ASSERT(mValues.size() % size == 0);
            return (std::uint32_t)(mValues.size() / size) - 1;
        }

        void TileChange::change(int x, int y, const std::vector<Pixel>& wanted)
        {
            const std::vector<Pixel> before = look(x, y);
            const std::uint32_t place = mPlaced.get(x, y);
            const std::uint32_t tile = place & mPlaced.tileBits;
            const bool isEmptied = std::all_of(wanted.begin(), wanted.end(), [this](Pixel pixel) { return pixel == mClear; });
            CORE_ASSERT(x >= 0 && y >= 0 && x < mPlaced.across && y < mPlaced.down);
            CORE_ASSERT(before.size() == wanted.size());
            if (tile == 0 || (int)tile >= mSet.getCount() || isEmptied)
            {
                mPlaced.places[(std::size_t)y * (std::size_t)mPlaced.across + (std::size_t)x] = isEmptied ? 0 : findTile(wanted);
                mIsMoved = true;
                return;
            }
            for (int i = 0; i < (int)wanted.size(); i++)
            {
                if (wanted[(std::size_t)i] != before[(std::size_t)i])
                {
                    mValues[aseprite::findTilePixel(mPlaced, mSet, place, i % mSet.width, i / mSet.width)] = wanted[(std::size_t)i];
                }
            }
        }

        void TileChange::makeRoom(int left, int up, int across, int down)
        {
            aseprite::PlacedTiles larger = mPlaced;
            CORE_ASSERT(left >= 0 && up >= 0);
            CORE_ASSERT(across >= left + mPlaced.across && down >= up + mPlaced.down);
            larger.across = across;
            larger.down = down;
            larger.places.assign((std::size_t)across * (std::size_t)down, 0);
            for (int i = 0; i < across * down; i++)
            {
                larger.places[(std::size_t)i] = mPlaced.get(i % across - left, i / across - up);
            }
            mPlaced = std::move(larger);
        }
    }

    namespace aseprite
    {
        std::optional<PlacedTiles> readPlaces(std::span<const unsigned char> bytes)
        {
            constexpr int BITS = 32;
            ByteReader about(bytes);
            PlacedTiles tiles;
            tiles.across = about.readWord();
            tiles.down = about.readWord();
            const int bits = about.readWord();
            tiles.tileBits = about.readLong();
            tiles.flippedX = about.readLong();
            tiles.flippedY = about.readLong();
            tiles.turned = about.readLong();
            about.skip(10);
            const std::size_t count = (std::size_t)tiles.across * (std::size_t)tiles.down;
            const std::vector<unsigned char> places = bits == BITS && !about.isShort() ? inflate(about.takeRest(), count * 4) : std::vector<unsigned char>();
            if (places.empty())
            {
                return std::nullopt;
            }
            ByteReader each(places);
            tiles.places.resize(count);
            std::generate(tiles.places.begin(), tiles.places.end(), [&each]() { return each.readLong(); });
            CORE_ASSERT(!each.isShort());
            CORE_ASSERT(tiles.places.size() == count);
            return tiles;
        }

        std::vector<unsigned char> writePlaces(const PlacedTiles& tiles)
        {
            ByteWriter bytes;
            ByteWriter places;
            CORE_ASSERT(tiles.places.size() == (std::size_t)tiles.across * (std::size_t)tiles.down);
            std::for_each(tiles.places.begin(), tiles.places.end(), [&places](std::uint32_t place) { places.writeLong(place); });
            bytes.writeWord(tiles.across);
            bytes.writeWord(tiles.down);
            bytes.writeWord(32);
            for (const std::uint32_t mask : { tiles.tileBits, tiles.flippedX, tiles.flippedY, tiles.turned })
            {
                bytes.writeLong(mask);
            }
            bytes.writeZeros(10);
            bytes.write(deflate(places.getBytes()));
            CORE_ASSERT(bytes.getSize() > 32);
            return bytes.getBytes();
        }

        std::size_t findTilePixel(const PlacedTiles& tiles, const TileSet& set, std::uint32_t place, int x, int y)
        {
            const bool isTurned = (place & tiles.turned) != 0 && set.width == set.height;
            int fromX = isTurned ? y : x;
            int fromY = isTurned ? x : y;
            fromX = (place & tiles.flippedX) != 0 ? set.width - 1 - fromX : fromX;
            fromY = (place & tiles.flippedY) != 0 ? set.height - 1 - fromY : fromY;
            CORE_ASSERT(fromX >= 0 && fromX < set.width);
            CORE_ASSERT(fromY >= 0 && fromY < set.height);
            return ((std::size_t)(place & tiles.tileBits) * (std::size_t)set.height + (std::size_t)fromY) * (std::size_t)set.width + (std::size_t)fromX;
        }

        Pixels drawPlaces(const PlacedTiles& tiles, const TileSet& set, Pixel clear)
        {
            Pixels pixels = { .width = tiles.across * set.width, .height = tiles.down * set.height };
            CORE_ASSERT(set.pValues != nullptr);
            CORE_ASSERT(tiles.places.size() == (std::size_t)tiles.across * (std::size_t)tiles.down);
            pixels.values.assign((std::size_t)pixels.width * (std::size_t)pixels.height, clear);
            for (int i = 0; i < pixels.width * pixels.height; i++)
            {
                const int x = i % pixels.width;
                const int y = i / pixels.width;
                const std::uint32_t place = tiles.get(x / set.width, y / set.height);
                const std::uint32_t tile = place & tiles.tileBits;
                if (tile > 0 && tile < (std::uint32_t)set.getCount()) // The first is always empty
                {
                    pixels.values[(std::size_t)i] = (*set.pValues)[findTilePixel(tiles, set, place, x % set.width, y % set.height)];
                }
            }
            return pixels;
        }

        std::vector<unsigned char> writeTileSet(std::span<const unsigned char> old, const TileSet& set, LayeredPicture::Kind kind)
        {
            constexpr std::size_t COUNT = 8; // Where how many there are is
            constexpr std::size_t NAME = 32;
            constexpr std::uint32_t FROM_ANOTHER_FILE = 1;
            ByteReader about(old);
            about.skip(4);
            const std::uint32_t flags = about.readLong();
            about.skip(NAME - COUNT);
            const std::size_t start = NAME + 2 + about.readText().size() + ((flags & FROM_ANOTHER_FILE) != 0 ? 8 : 0);
            ByteWriter values;
            for (const Pixel value : *set.pValues)
            {
                for (int i = 0; i < (int)kind; i += 8)
                {
                    values.writeByte((int)((value >> (unsigned int)i) & 255u));
                }
            }
            const std::vector<unsigned char> packed = deflate(values.getBytes());
            ByteWriter bytes;
            CORE_ASSERT(!about.isShort() && start <= old.size());
            CORE_ASSERT(!packed.empty());
            bytes.write(old.first(COUNT));
            bytes.writeLong((std::uint32_t)set.getCount());
            bytes.write(old.subspan(COUNT + 4, start - COUNT - 4));
            bytes.writeLong((std::uint32_t)packed.size());
            bytes.write(packed);
            return bytes.getBytes();
        }
    }

    bool LayeredPicture::canChangeTiles(int layer) const
    {
        CORE_ASSERT(layer >= 0 && (std::size_t)layer < layers.size());
        const Layer& made = layers[(std::size_t)layer];
        const std::map<std::uint32_t, TileSet>::const_iterator set = tileSets.find(made.tiles);
        CORE_ASSERT(made.sort == Layer::Sort::TILES || made.tiles == 0);
        return made.sort == Layer::Sort::TILES && set != tileSets.end() && set->second.getCount() > 0;
    }

    void LayeredPicture::changeTiles(std::size_t frame, int layer, const Pixels& wanted, int x, int y)
    {
        if (!CORE_ASSERT(canChangeTiles(layer)) || !CORE_ASSERT(frame < frames.size()))
        {
            return;
        }
        TileSet& set = tileSets.at(layers[(std::size_t)layer].tiles);
        const Cel* pCel = findCel(frame, layer);
        Cel cel = pCel != nullptr ? *pCel : Cel{ .layer = layer };
        const std::shared_ptr<const Pixels> pOld = cel.pPixels;
        const std::optional<aseprite::PlacedTiles> placed = pOld != nullptr ? aseprite::readPlaces(pOld->tiles) : aseprite::PlacedTiles{};
        if (!placed.has_value())
        {
            return;
        }
        const int left = std::min(divide(x - cel.x, set.width), 0);
        const int up = std::min(divide(y - cel.y, set.height), 0);
        const int right = std::max(divide(x + wanted.width - 1 - cel.x, set.width) + 1, placed->across);
        const int bottom = std::max(divide(y + wanted.height - 1 - cel.y, set.height) + 1, placed->down);
        TileChange change(set, *placed, getClear());
        change.makeRoom(-left, -up, right - left, bottom - up);
        const int firstX = cel.x + left * set.width;
        const int firstY = cel.y + up * set.height;
        std::vector<std::pair<std::pair<int, int>, std::vector<Pixel>>> changes;
        for (int i = 0; i < (right - left) * (bottom - up); i++)
        {
            const std::pair<int, int> at = { i % (right - left), i / (right - left) };
            const std::vector<Pixel> before = change.look(at.first, at.second);
            std::vector<Pixel> after = before;
            for (int j = 0; j < (int)after.size(); j++)
            {
                const int fromX = firstX + at.first * set.width + j % set.width - x;
                const int fromY = firstY + at.second * set.height + j / set.width - y;
                const bool isInside = fromX >= 0 && fromY >= 0 && fromX < wanted.width && fromY < wanted.height;
                after[(std::size_t)j] = isInside ? wanted.get(fromX, fromY) : after[(std::size_t)j];
            }
            after != before ? change.change(at.first, at.second, after) : void();
        }
        set.isChanged = set.isChanged || change.getValues() != *set.pValues;
        set.pValues = std::make_shared<const std::vector<Pixel>>(change.getValues());
        if (change.isMoved())
        {
            const Pixels made = { .tiles = aseprite::writePlaces(change.getPlaced()) };
            cel.x = firstX;
            cel.y = firstY;
            cel.pPixels = std::make_shared<const Pixels>(made);
            replaceCel(frame, cel, pOld);
        }
        drawTiles(layers[(std::size_t)layer].tiles);
    }

    void LayeredPicture::replaceCel(std::size_t frame, const Cel& cel, const std::shared_ptr<const Pixels>& pOld)
    {
        CORE_ASSERT(frame < frames.size());
        CORE_ASSERT(cel.pPixels != nullptr);
        if (pOld == nullptr)
        {
            frames[frame].cels.push_back(cel);
            return;
        }
        for (Frame& shown : frames)
        {
            for (Cel& each : shown.cels)
            {
                const bool isIt = each.layer == cel.layer && each.pPixels == pOld; // With those that are linked
                each.x = isIt ? cel.x : each.x;
                each.y = isIt ? cel.y : each.y;
                each.pPixels = isIt ? cel.pPixels : each.pPixels;
            }
        }
    }

    void LayeredPicture::drawTiles(std::uint32_t number)
    {
        const TileSet& set = tileSets.at(number);
        std::map<const Pixels*, std::shared_ptr<const Pixels>> drawn;
        CORE_ASSERT(set.pValues != nullptr);
        for (Frame& frame : frames)
        {
            for (Cel& cel : frame.cels)
            {
                const Layer& layer = layers[(std::size_t)cel.layer];
                if (layer.sort != Layer::Sort::TILES || layer.tiles != number)
                {
                    continue;
                }
                const std::shared_ptr<const Pixels> pBefore = cel.pPixels;
                if (!drawn.contains(pBefore.get()))
                {
                    const std::optional<aseprite::PlacedTiles> placed = aseprite::readPlaces(pBefore->tiles);
                    Pixels pixels = placed.has_value() ? aseprite::drawPlaces(*placed, set, getClear()) : *pBefore;
                    pixels.tiles = pBefore->tiles;
                    drawn[pBefore.get()] = std::make_shared<const Pixels>(std::move(pixels));
                }
                cel.pPixels = drawn.at(pBefore.get());
            }
        }
        CORE_ASSERT(!frames.empty());
    }
}
