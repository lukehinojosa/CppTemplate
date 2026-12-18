#include "engine/Tilemap.h"

#include <algorithm>
#include <cmath>
#include <utility>

#include "core/Assert.h"
#include "core/Threads.h"
#include "engine/Draw2D.h"

namespace engine
{
    namespace
    {
        constexpr int SPREAD = 1; // Pixels added round each tile

        // Which tiles a stretch covers, from the first to the one after the last
        std::pair<int, int> findRange(float start, float size, int tile, int count)
        {
            CORE_ASSERT(tile > 0);
            CORE_ASSERT(size >= 0.0f);
            const int first = std::clamp((int)std::floor(start / (float)tile), 0, count);
            const int last = std::clamp((int)std::ceil((start + size) / (float)tile), 0, count);
            return { first, last };
        }
    }

    Tilemap::Tilemap(int width, int height, int tileWidth, int tileHeight) : mWidth(width), mHeight(height), mTileWidth(tileWidth), mTileHeight(tileHeight)
    {
        CORE_ASSERT(width > 0 && height > 0);
        CORE_ASSERT(tileWidth > 0 && tileHeight > 0);
    }

    Image Tilemap::spreadTiles(const Image& picture, TileSet& set)
    {
        if (picture.isEmpty() || !CORE_ASSERT(set.columns > 0 && set.count > 0 && set.tileWidth > 0 && set.tileHeight > 0))
        {
            return {};
        }
        const int rows = (set.count + set.columns - 1) / set.columns;
        const int wide = set.tileWidth + SPREAD * 2;
        const int high = set.tileHeight + SPREAD * 2;
        Image spread(wide * set.columns, high * rows, { 0, 0, 0, 0 });
        for (int y = 0; y < spread.getHeight(); y++)
        {
            for (int x = 0; x < spread.getWidth(); x++)
            {
                // The nearest pixel that's inside the tile
                const int inX = std::clamp(x % wide - SPREAD, 0, set.tileWidth - 1);
                const int inY = std::clamp(y % high - SPREAD, 0, set.tileHeight - 1);
                const int fromX = set.margin + x / wide * (set.tileWidth + set.spacing) + inX;
                const int fromY = set.margin + y / high * (set.tileHeight + set.spacing) + inY;
                if (fromX < picture.getWidth() && fromY < picture.getHeight())
                {
                    spread.setPixel(x, y, picture.getPixel(fromX, fromY));
                }
            }
        }
        CORE_ASSERT(!spread.isEmpty());
        return spread;
    }

    int Tilemap::addTileSet(TileSet set)
    {
        const Image picture(set.picture);
        return addTileSet(std::move(set), picture);
    }

    int Tilemap::addTileSet(TileSet set, const Image& picture)
    {
        if (!CORE_ASSERT(set.tileWidth > 0 && set.tileHeight > 0))
        {
            return -1;
        }
        if (set.count == 0 && !picture.isEmpty())
        {
            set.columns = (picture.getWidth() - set.margin * 2 + set.spacing) / (set.tileWidth + set.spacing);
            set.count = set.columns * ((picture.getHeight() - set.margin * 2 + set.spacing) / (set.tileHeight + set.spacing));
        }
        set.infos.resize((std::size_t)std::max(set.count, 0));
        std::shared_ptr<Image> pSpread = std::make_shared<Image>(spreadTiles(picture, set));
        mSetPictures.push_back({ set.picture, std::move(pSpread), nullptr });
        mSets.push_back(std::move(set));
        CORE_ASSERT(mSets.size() == mSetPictures.size());
        return (int)mSets.size() - 1;
    }

    int Tilemap::addLayer(const std::string& name)
    {
        CORE_ASSERT(mWidth > 0 && mHeight > 0);
        TileLayer layer;
        layer.name = name;
        layer.tiles.resize((std::size_t)mWidth * (std::size_t)mHeight);
        mLayers.push_back(std::move(layer));
        mLayerPictures.emplace_back();
        CORE_ASSERT(mLayers.size() == mLayerPictures.size());
        return (int)mLayers.size() - 1;
    }

    bool Tilemap::load(const std::string& path)
    {
        const bool isRead = read(path);
        const std::size_t most = mSetPictures.size() + mLayerPictures.size() + 1;
        for (std::size_t i = 0; i < most && isRead && !finish(); i++)
        {
        }
        return isRead;
    }

    bool Tilemap::finish()
    {
        CORE_ASSERT(core::isMainThread());
        for (std::vector<Picture>* pPictures : { &mSetPictures, &mLayerPictures })
        {
            for (Picture& picture : *pPictures)
            {
                if (picture.pImage == nullptr)
                {
                    continue;
                }
                if (!picture.pImage->isEmpty())
                {
                    picture.pTexture = std::make_shared<Texture>(*picture.pImage);
                    picture.pTexture->setSmoothing(Smoothing::NONE);
                }
                picture.pImage.reset();
                return false;
            }
        }
        CORE_ASSERT(mSets.size() == mSetPictures.size());
        return true;
    }

    bool Tilemap::reloadIfEdited()
    {
        if (!mFiles.haveChanged())
        {
            return false;
        }
        CORE_ASSERT(!mPath.empty());
        Tilemap edited;
        if (!edited.load(std::string(mPath)))
        {
            return false;
        }
        edited.mSeconds = mSeconds;
        *this = std::move(edited);
        CORE_ASSERT(mWidth > 0);
        return true;
    }

    const TileSet* Tilemap::findSet(int number) const
    {
        const auto it = std::find_if(mSets.begin(), mSets.end(), [number](const TileSet& set) { return set.has(number); });
        return it == mSets.end() ? nullptr : &*it;
    }

    const TileSet::Info* Tilemap::getInfo(Tile tile) const
    {
        const TileSet* pSet = tile.isEmpty() ? nullptr : findSet(tile.getNumber());
        return pSet != nullptr ? &pSet->infos[(std::size_t)(tile.getNumber() - pSet->firstNumber)] : nullptr;
    }

    int Tilemap::findFrame(const TileSet& set, int index) const
    {
        CORE_ASSERT(index >= 0 && (std::size_t)index < set.infos.size());
        const std::vector<TileSet::Frame>& frames = set.infos[(std::size_t)index].frames;
        float length = 0.0f;
        for (const TileSet::Frame& frame : frames)
        {
            length += frame.seconds;
        }
        if (length <= 0.0f)
        {
            return index;
        }
        float left = (float)std::fmod(mSeconds, (double)length);
        for (const TileSet::Frame& frame : frames)
        {
            if (left < frame.seconds)
            {
                return frame.index;
            }
            left -= frame.seconds;
        }
        CORE_ASSERT(!frames.empty());
        return frames.back().index;
    }

    void Tilemap::drawTile(Tile tile, Rectangle area, Color tint) const
    {
        const TileSet* pSet = tile.isEmpty() ? nullptr : findSet(tile.getNumber());
        if (pSet == nullptr)
        {
            return;
        }
        const std::shared_ptr<Texture>& pTexture = mSetPictures[(std::size_t)(pSet - mSets.data())].pTexture;
        if (pTexture == nullptr || !pTexture->isLoaded())
        {
            return;
        }
        const int index = findFrame(*pSet, tile.getNumber() - pSet->firstNumber);
        const int row = index / pSet->columns;
        const float left = (float)(index % pSet->columns * (pSet->tileWidth + SPREAD * 2) + SPREAD) / (float)pTexture->getWidth();
        const float top = (float)(row * (pSet->tileHeight + SPREAD * 2) + SPREAD) / (float)pTexture->getHeight();
        const float wide = (float)pSet->tileWidth / (float)pTexture->getWidth();
        const float high = (float)pSet->tileHeight / (float)pTexture->getHeight();
        const float right = area.x + area.width;
        const float bottom = area.y + area.height;
        const Vector2 corners[4] = { { area.x, area.y }, { area.x, bottom }, { right, bottom }, { right, area.y } };
        constexpr Vector2 SIDES[4] = { { 0.0f, 0.0f }, { 0.0f, 1.0f }, { 1.0f, 1.0f }, { 1.0f, 0.0f } };
        Vector2 places[4] = {};
        for (int i = 0; i < 4; i++)
        {
            // Back from where a corner is on the map to where it is in the tile
            const Vector2 flipped = { tile.has(Tile::FLIP_X) ? 1.0f - SIDES[i].x : SIDES[i].x, tile.has(Tile::FLIP_Y) ? 1.0f - SIDES[i].y : SIDES[i].y };
            const Vector2 side = tile.has(Tile::TURNED) ? Vector2{ flipped.y, flipped.x } : flipped;
            places[i] = { left + side.x * wide, top + side.y * high };
        }
        drawTexture(pTexture->getHandle(), corners, places, tint);
    }

    void Tilemap::draw(Rectangle seen) const
    {
        for (int i = 0; i < getLayerCount(); i++)
        {
            if (getLayer(i).isVisible)
            {
                drawLayer(i, seen);
            }
        }
    }

    void Tilemap::drawLayer(int layer, Rectangle seen) const
    {
        if (!CORE_ASSERT(layer >= 0 && layer < getLayerCount()))
        {
            return;
        }
        // Further away ones are shifted along with the view, so they seem to move less
        const TileLayer& chosen = getLayer(layer);
        const Vector2 middle = { seen.x + seen.width / 2.0f, seen.y + seen.height / 2.0f };
        const Vector2 shift = chosen.offset + Vector2{ middle.x * (1.0f - chosen.parallax.x), middle.y * (1.0f - chosen.parallax.y) };
        if (chosen.tiles.empty())
        {
            drawPicture(chosen, { seen.x, seen.y, seen.width, seen.height });
            return;
        }
        CORE_ASSERT(chosen.tiles.size() == (std::size_t)mWidth * (std::size_t)mHeight);
        const std::pair<int, int> columns = findRange(seen.x - shift.x, seen.width, mTileWidth, mWidth);
        // Taller tiles stand up from their row, so ones from further down can be in sight
        int tallest = mTileHeight;
        for (const TileSet& set : mSets)
        {
            tallest = std::max(tallest, set.tileHeight);
        }
        const std::pair<int, int> rows = findRange(seen.y - shift.y, seen.height + (float)(tallest - mTileHeight), mTileHeight, mHeight);
        for (int y = rows.first; y < rows.second; y++)
        {
            for (int x = columns.first; x < columns.second; x++)
            {
                const Tile tile = chosen.tiles[getIndex(x, y)];
                const TileSet* pSet = tile.isEmpty() ? nullptr : findSet(tile.getNumber());
                if (pSet != nullptr)
                {
                    const float bottom = (float)((y + 1) * mTileHeight) + shift.y;
                    drawTile(tile, { (float)(x * mTileWidth) + shift.x, bottom - (float)pSet->tileHeight, (float)pSet->tileWidth, (float)pSet->tileHeight },
                             chosen.tint);
                }
            }
        }
    }

    void Tilemap::drawPicture(const TileLayer& layer, Rectangle seen) const
    {
        const std::size_t index = (std::size_t)(&layer - mLayers.data());
        CORE_ASSERT(index < mLayerPictures.size());
        const std::shared_ptr<Texture>& pTexture = mLayerPictures[index].pTexture;
        if (pTexture == nullptr || !pTexture->isLoaded())
        {
            return;
        }
        const Vector2 middle = { seen.x + seen.width / 2.0f, seen.y + seen.height / 2.0f };
        const Vector2 place = layer.offset + Vector2{ middle.x * (1.0f - layer.parallax.x), middle.y * (1.0f - layer.parallax.y) };
        const float width = (float)pTexture->getWidth();
        CORE_ASSERT(width > 0.0f);
        const int first = layer.isRepeating ? (int)std::floor((seen.x - place.x) / width) : 0;
        const int last = layer.isRepeating ? (int)std::floor((seen.x + seen.width - place.x) / width) : 0;
        for (int i = first; i <= last; i++)
        {
            drawTexture(pTexture->getHandle(), { place.x + (float)i * width, place.y }, layer.tint);
        }
    }

    int Tilemap::findLayer(std::string_view name) const
    {
        const auto it = std::find_if(mLayers.begin(), mLayers.end(), [name](const TileLayer& layer) { return layer.name == name; });
        return it == mLayers.end() ? -1 : (int)(it - mLayers.begin());
    }

    Tile Tilemap::getTile(int layer, int x, int y) const
    {
        if (!CORE_ASSERT(layer >= 0 && layer < getLayerCount()) || !isInside(x, y) || getLayer(layer).tiles.empty())
        {
            return {};
        }
        return getLayer(layer).tiles[getIndex(x, y)];
    }

    void Tilemap::setTile(int layer, int x, int y, Tile tile)
    {
        if (CORE_ASSERT(layer >= 0 && layer < getLayerCount()) && CORE_ASSERT(isInside(x, y)) && CORE_ASSERT(!getLayer(layer).tiles.empty()))
        {
            getLayer(layer).tiles[getIndex(x, y)] = tile;
        }
    }

    ai::GridPoint Tilemap::getCell(Vector2 point) const
    {
        return { (int)std::floor(point.x / (float)mTileWidth), (int)std::floor(point.y / (float)mTileHeight) };
    }

    Rectangle Tilemap::getCellArea(int x, int y) const
    {
        return { (float)(x * mTileWidth), (float)(y * mTileHeight), (float)mTileWidth, (float)mTileHeight };
    }

    TileShape Tilemap::getShape(int x, int y) const
    {
        TileShape most;
        if (!isInside(x, y))
        {
            return most;
        }
        for (const TileLayer& layer : mLayers)
        {
            const Tile tile = layer.tiles.empty() ? Tile{} : layer.tiles[getIndex(x, y)];
            const TileSet::Info* pInfo = getInfo(tile);
            if (pInfo == nullptr)
            {
                continue;
            }
            TileShape shape = pInfo->shape;
            if (tile.has(Tile::FLIP_X))
            {
                std::swap(shape.left, shape.right);
            }
            if (shape.isBlock())
            {
                return shape;
            }
            const bool isHeld = shape.pole != Pole::NONE && !most.isSolid && !most.isPlatform;
            most = shape.isSolid || (shape.isPlatform && !most.isSolid) || isHeld ? shape : most;
        }
        CORE_ASSERT(!most.isBlock());
        CORE_ASSERT(most.left >= 0.0f && most.left <= 1.0f && most.right >= 0.0f && most.right <= 1.0f);
        return most;
    }

    std::vector<Rectangle> Tilemap::findSolidAreas() const
    {
        std::vector<bool> isLeft((std::size_t)mWidth * (std::size_t)mHeight);
        for (std::size_t i = 0; i < isLeft.size(); i++)
        {
            isLeft[i] = getShape((int)i % mWidth, (int)i / mWidth).isBlock();
        }
        std::vector<Rectangle> areas;
        for (std::size_t i = 0; i < isLeft.size(); i++)
        {
            if (!isLeft[i])
            {
                continue;
            }
            // As far right as it goes, then as far down as all of that does
            const int x = (int)i % mWidth;
            const int y = (int)i / mWidth;
            int right = x;
            for (; right < mWidth && isLeft[getIndex(right, y)]; right++)
            {
            }
            int bottom = y + 1;
            const auto isRowLeft = [this, &isLeft, x, right](int row)
            {
                const auto first = isLeft.begin() + (std::ptrdiff_t)getIndex(x, row);
                return std::all_of(first, first + (right - x), [](bool isThere) { return isThere; });
            };
            for (; bottom < mHeight && isRowLeft(bottom); bottom++)
            {
            }
            CORE_ASSERT(right > x && bottom > y);
            for (int row = y; row < bottom; row++)
            {
                std::fill_n(isLeft.begin() + (std::ptrdiff_t)getIndex(x, row), right - x, false);
            }
            areas.push_back({ (float)(x * mTileWidth), (float)(y * mTileHeight), (float)((right - x) * mTileWidth), (float)((bottom - y) * mTileHeight) });
        }
        CORE_ASSERT(areas.size() <= isLeft.size());
        return areas;
    }

    ai::GridMap Tilemap::makeGridMap() const
    {
        ai::GridMap map(mWidth, mHeight);
        CORE_ASSERT(mWidth > 0 && mHeight > 0);
        for (int y = 0; y < mHeight; y++)
        {
            for (int x = 0; x < mWidth; x++)
            {
                map.setBlocked({ x, y }, getShape(x, y).isSolid);
            }
        }
        CORE_ASSERT(map.getWidth() == mWidth && map.getHeight() == mHeight);
        return map;
    }

    void Tilemap::matchEdges(int layer, int firstNumber)
    {
        constexpr int KINDS = 16;
        if (!CORE_ASSERT(layer >= 0 && layer < getLayerCount()) || !CORE_ASSERT(firstNumber > 0))
        {
            return;
        }
        const auto isSame = [this, layer, firstNumber](int x, int y)
        {
            const int number = getTile(layer, x, y).getNumber();
            return !isInside(x, y) || (number >= firstNumber && number < firstNumber + KINDS);
        };
        for (int y = 0; y < mHeight; y++)
        {
            for (int x = 0; x < mWidth; x++)
            {
                if (isSame(x, y))
                {
                    const int sides = (isSame(x, y - 1) ? 1 : 0) + (isSame(x + 1, y) ? 2 : 0) + (isSame(x, y + 1) ? 4 : 0) + (isSame(x - 1, y) ? 8 : 0);
                    setTile(layer, x, y, { (std::uint32_t)(firstNumber + sides) });
                }
            }
        }
    }

    MapObject* Tilemap::findObject(std::string_view name)
    {
        const auto it = std::find_if(mObjects.begin(), mObjects.end(), [name](const MapObject& object) { return object.name == name; });
        return it == mObjects.end() ? nullptr : &*it;
    }

    std::vector<MapObject*> Tilemap::findKind(std::string_view kind)
    {
        std::vector<MapObject*> found;
        for (MapObject& object : mObjects)
        {
            if (object.kind == kind)
            {
                found.push_back(&object);
            }
        }
        return found;
    }
}
