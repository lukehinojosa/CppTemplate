#include <algorithm>
#include <cstdlib>
#include <utility>

#include "core/Assert.h"
#include "engine/Storage.h"
#include "engine/Tilemap.h"
#include "engine/Tools.h"

// Reads maps and tilesets as Tiled saves them
namespace engine
{
    namespace
    {
        // Tiled's list of properties as a plain group
        core::Data readProperties(const core::Data& thing)
        {
            core::Data group = core::Data::makeGroup();
            const core::Data& list = thing.get("properties");
            CORE_ASSERT(list.isList() || list.isNothing());
            for (std::size_t i = 0; i < list.getCount(); i++)
            {
                group.set(list.at(i).get("name").getText(), list.at(i).get("value"));
            }
            CORE_ASSERT(group.getCount() <= list.getCount());
            return group;
        }

        // Written "#rrggbb", or "#aarrggbb"
        Color readColor(const std::string& text, Color fallback)
        {
            if (text.size() != 7 && text.size() != 9)
            {
                return fallback;
            }
            CORE_ASSERT(text.front() == '#');
            const unsigned long bits = std::strtoul(text.c_str() + 1, nullptr, 16);
            const unsigned long solidity = text.size() == 9 ? bits >> 24 & 255 : 255;
            CORE_ASSERT(solidity <= 255);
            return { (unsigned char)(bits >> 16 & 255), (unsigned char)(bits >> 8 & 255), (unsigned char)(bits & 255), (unsigned char)solidity };
        }

        TileShape readShape(const core::Data& properties)
        {
            TileShape shape;
            shape.isSolid = properties.get("solid").getFlag();
            shape.isPlatform = properties.get("platform").getFlag();
            const std::string pole = properties.get("pole").getText();
            shape.pole = pole == "up" ? Pole::UP : pole == "across" ? Pole::ACROSS : Pole::NONE;
            const std::string slope = properties.get("slope").getText();
            if (!slope.empty())
            {
                char* pRest = nullptr;
                shape.left = std::clamp(std::strtof(slope.c_str(), &pRest), 0.0f, 1.0f);
                shape.right = std::clamp(std::strtof(pRest, nullptr), 0.0f, 1.0f);
                shape.isSolid = true;
            }
            CORE_ASSERT(shape.left >= 0.0f && shape.right >= 0.0f);
            return shape;
        }

        Vector2 readPair(const core::Data& thing, const char* pX, const char* pY, float fallback)
        {
            return { (float)thing.get(pX).getNumber(fallback), (float)thing.get(pY).getNumber(fallback) };
        }
    }

    // One use, for one file
    class Tilemap::Reader
    {
    public:
        Reader(Tilemap& map, std::string path) : mMap(map), mPath(std::move(path)) {}

        [[nodiscard]] bool read()
        {
            const core::Result<core::Data> file = readData(mPath);
            if (!file)
            {
                logWarning("TILEMAP: can't read %s: %s", mPath.c_str(), file.getError().c_str());
                return false;
            }
            const core::Data& map = file.getValue();
            mMap.mWidth = (int)map.get("width").getWhole();
            mMap.mHeight = (int)map.get("height").getWhole();
            mMap.mTileWidth = (int)map.get("tilewidth").getWhole();
            mMap.mTileHeight = (int)map.get("tileheight").getWhole();
            mMap.mProperties = engine::readProperties(map);
            mMap.mBackground = readColor(map.get("backgroundcolor").getText(), { 0, 0, 0, 0 });
            if (map.get("infinite").getFlag())
            {
                measure(map);
            }
            if (mMap.mWidth <= 0 || mMap.mHeight <= 0 || mMap.mTileWidth <= 0 || mMap.mTileHeight <= 0 || map.get("orientation").getText() != "orthogonal")
            {
                logWarning("TILEMAP: %s isn't a map of square tiles", mPath.c_str());
                return false;
            }
            for (std::size_t i = 0; i < map.get("tilesets").getCount(); i++)
            {
                readSet(map.get("tilesets").at(i));
            }
            readLayers(map);
            CORE_ASSERT(mMap.mLayers.size() == mMap.mLayerPictures.size());
            return true;
        }

    private:
        // A map without edges is as big as what's on it
        void measure(const core::Data& map)
        {
            int left = 0;
            int top = 0;
            int right = 1;
            int bottom = 1;
            bool isFirst = true;
            for (std::size_t i = 0; i < map.get("layers").getCount(); i++)
            {
                const core::Data& chunks = map.get("layers").at(i).get("chunks");
                for (std::size_t j = 0; j < chunks.getCount(); j++)
                {
                    const core::Data& chunk = chunks.at(j);
                    const int x = (int)chunk.get("x").getWhole();
                    const int y = (int)chunk.get("y").getWhole();
                    left = isFirst ? x : std::min(left, x);
                    top = isFirst ? y : std::min(top, y);
                    right = std::max(isFirst ? x + 1 : right, x + (int)chunk.get("width").getWhole());
                    bottom = std::max(isFirst ? y + 1 : bottom, y + (int)chunk.get("height").getWhole());
                    isFirst = false;
                }
            }
            CORE_ASSERT(right > left && bottom > top);
            CORE_ASSERT(mMap.mLayers.empty());
            mLeft = left;
            mTop = top;
            mMap.mWidth = right - left;
            mMap.mHeight = bottom - top;
        }

        void readSet(const core::Data& used)
        {
            core::Data set = used;
            std::string path = mPath;
            const std::string source = used.get("source").getText();
            if (!source.empty())
            {
                path = findBeside(mPath, source);
                core::Result<core::Data> file = readData(path);
                if (!file)
                {
                    logWarning("TILEMAP: can't read the tileset %s, which has to be saved as .tsj: %s", path.c_str(), file.getError().c_str());
                    return;
                }
                set = file.takeValue();
            }
            TileSet tiles;
            tiles.name = set.get("name").getText();
            tiles.firstNumber = (int)used.get("firstgid").getWhole(1);
            tiles.tileWidth = (int)set.get("tilewidth").getWhole();
            tiles.tileHeight = (int)set.get("tileheight").getWhole();
            tiles.columns = (int)set.get("columns").getWhole();
            tiles.count = (int)set.get("tilecount").getWhole();
            tiles.margin = (int)set.get("margin").getWhole();
            tiles.spacing = (int)set.get("spacing").getWhole();
            tiles.picture = findBeside(path, set.get("image").getText());
            if (tiles.tileWidth <= 0 || tiles.tileHeight <= 0 || tiles.columns <= 0 || tiles.count <= 0)
            {
                logWarning("TILEMAP: the tileset %s has to be a single picture", tiles.name.c_str());
                return;
            }
            tiles.infos.resize((std::size_t)tiles.count);
            for (std::size_t i = 0; i < set.get("tiles").getCount(); i++)
            {
                readTile(set.get("tiles").at(i), tiles);
            }
            CORE_ASSERT(tiles.firstNumber > 0);
            const Image picture(tiles.picture);
            if (picture.isEmpty())
            {
                logWarning("TILEMAP: can't read the picture %s", tiles.picture.c_str());
            }
            const int added = mMap.addTileSet(std::move(tiles), picture);
            CORE_ASSERT(added >= 0);
        }

        static void readTile(const core::Data& tile, TileSet& set)
        {
            const std::int64_t index = tile.get("id").getWhole(-1);
            if (!CORE_ASSERT(index >= 0 && index < (std::int64_t)set.infos.size()))
            {
                return;
            }
            TileSet::Info& info = set.infos[(std::size_t)index];
            info.properties = engine::readProperties(tile);
            info.shape = engine::readShape(info.properties);
            for (std::size_t i = 0; i < tile.get("animation").getCount(); i++)
            {
                const core::Data& frame = tile.get("animation").at(i);
                const int shown = std::clamp((int)frame.get("tileid").getWhole(), 0, set.count - 1);
                info.frames.push_back({ shown, (float)frame.get("duration").getNumber(100.0) / 1000.0f });
            }
            CORE_ASSERT(info.frames.size() <= tile.get("animation").getCount());
        }

        // Layers can be in groups, which move, fade and hide all that's in them
        struct Open
        {
            const core::Data* pLayers = nullptr;
            std::size_t next = 0;
            Vector2 offset{};
            Vector2 parallax = { 1.0f, 1.0f };
            float opacity = 1.0f;
            bool isVisible = true;
        };

        void readLayers(const core::Data& map)
        {
            std::vector<Open> open = { { &map.get("layers"), 0, {}, { 1.0f, 1.0f }, 1.0f, true } };
            // Bounded: each pass reads one more layer or leaves a group
            while (!open.empty())
            {
                if (open.back().next == open.back().pLayers->getCount())
                {
                    open.pop_back();
                    continue;
                }
                const core::Data& layer = open.back().pLayers->at(open.back().next);
                open.back().next++;
                CORE_ASSERT(open.size() <= core::Data::DEEPEST);
                Open inside = open.back();
                inside.offset += readPair(layer, "offsetx", "offsety", 0.0f);
                const Vector2 parallax = readPair(layer, "parallaxx", "parallaxy", 1.0f);
                inside.parallax = { inside.parallax.x * parallax.x, inside.parallax.y * parallax.y };
                inside.opacity *= (float)layer.get("opacity").getNumber(1.0);
                inside.isVisible = inside.isVisible && layer.get("visible").getFlag(true);
                const std::string kind = layer.get("type").getText();
                if (kind == "group")
                {
                    inside.pLayers = &layer.get("layers");
                    inside.next = 0;
                    open.push_back(inside);
                }
                else if (kind == "objectgroup")
                {
                    readObjects(layer, inside.offset);
                }
                else
                {
                    readLayer(layer, inside);
                }
            }
            CORE_ASSERT(mMap.mLayers.size() == mMap.mLayerPictures.size());
        }

        void readLayer(const core::Data& from, const Open& place)
        {
            const bool isPicture = from.get("type").getText() == "imagelayer";
            const int index = mMap.addLayer(from.get("name").getText());
            CORE_ASSERT(index >= 0);
            CORE_ASSERT(place.opacity >= 0.0f);
            TileLayer& layer = mMap.getLayer(index);
            layer.offset = place.offset;
            layer.parallax = place.parallax;
            layer.tint = readColor(from.get("tintcolor").getText(), WHITE);
            layer.tint.a = (unsigned char)((float)layer.tint.a * std::clamp(place.opacity, 0.0f, 1.0f));
            layer.isVisible = place.isVisible;
            layer.properties = engine::readProperties(from);
            if (isPicture)
            {
                layer.tiles.clear();
                layer.isRepeating = from.get("repeatx").getFlag();
                layer.picture = findBeside(mPath, from.get("image").getText());
                std::shared_ptr<Image> pImage = std::make_shared<Image>(layer.picture);
                mMap.mLayerPictures.back() = { layer.picture, std::move(pImage), nullptr };
                return;
            }
            if (from.has("chunks"))
            {
                for (std::size_t i = 0; i < from.get("chunks").getCount(); i++)
                {
                    const core::Data& chunk = from.get("chunks").at(i);
                    readTiles(chunk, (int)chunk.get("x").getWhole() - mLeft, (int)chunk.get("y").getWhole() - mTop, index);
                }
                return;
            }
            readTiles(from, 0, 0, index);
        }

        void readTiles(const core::Data& from, int left, int top, int layer)
        {
            const core::Data& tiles = from.get("data");
            const std::int64_t width = from.get("width").getWhole();
            if (!tiles.isList() || width <= 0)
            {
                logWarning("TILEMAP: %s has to be saved with its Tile Layer Format as CSV", mPath.c_str());
                return;
            }
            for (std::size_t i = 0; i < tiles.getCount(); i++)
            {
                const int x = left + (int)((std::int64_t)i % width);
                const int y = top + (int)((std::int64_t)i / width);
                const std::int64_t bits = tiles.at(i).getWhole();
                CORE_ASSERT(bits >= 0 && bits <= 0xFFFFFFFF);
                if (mMap.isInside(x, y))
                {
                    mMap.setTile(layer, x, y, { (std::uint32_t)bits });
                }
            }
            CORE_ASSERT(layer < mMap.getLayerCount());
        }

        void readObjects(const core::Data& layer, Vector2 offset)
        {
            const Vector2 start = offset - Vector2{ (float)(mLeft * mMap.mTileWidth), (float)(mTop * mMap.mTileHeight) };
            const core::Data& objects = layer.get("objects");
            CORE_ASSERT(objects.isList() || objects.isNothing());
            for (std::size_t i = 0; i < objects.getCount(); i++)
            {
                const core::Data& from = objects.at(i);
                MapObject object;
                object.name = from.get("name").getText();
                object.kind = from.get("class").getText(from.get("type").getText());
                const Vector2 position = readPair(from, "x", "y", 0.0f) + start;
                const Vector2 size = readPair(from, "width", "height", 0.0f);
                object.tile.bits = (std::uint32_t)from.get("gid").getWhole();
                // One with a picture is placed by its bottom left
                object.area = { position.x, object.tile.isEmpty() ? position.y : position.y - size.y, size.x, size.y };
                object.angle = (float)from.get("rotation").getNumber();
                object.properties = engine::readProperties(from);
                const core::Data& points = from.has("polygon") ? from.get("polygon") : from.get("polyline");
                for (std::size_t j = 0; j < points.getCount(); j++)
                {
                    object.points.push_back(position + readPair(points.at(j), "x", "y", 0.0f));
                }
                mMap.mObjects.push_back(std::move(object));
            }
            CORE_ASSERT(mMap.mObjects.size() >= objects.getCount());
        }

        Tilemap& mMap;
        std::string mPath;
        int mLeft = 0; // Of a map without edges
        int mTop = 0;
    };

    bool Tilemap::read(const std::string& path)
    {
        *this = Tilemap();
        if (!Reader(*this, path).read())
        {
            *this = Tilemap();
            return false;
        }
        mPath = path;
        mFiles.add(path);
        for (const std::vector<Picture>* pPictures : { &mSetPictures, &mLayerPictures })
        {
            for (const Picture& picture : *pPictures)
            {
                if (!picture.path.empty())
                {
                    mFiles.add(picture.path);
                }
            }
        }
        return true;
    }
}
