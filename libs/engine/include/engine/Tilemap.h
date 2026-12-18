#pragma once

#include <cstdint>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

#include <ai/GridPath.h>
#include <core/Data.h>

#include "Color.h"
#include "Math.h"
#include "Texture.h"
#include "WatchedFiles.h"

namespace engine
{
    // A tile's number in its map, with 0 for none, and which way round it is
    struct Tile
    {
        static constexpr std::uint32_t FLIP_X = 0x80000000u;
        static constexpr std::uint32_t FLIP_Y = 0x40000000u;
        static constexpr std::uint32_t TURNED = 0x20000000u; // Swaps its x and y, before any flip
        static constexpr std::uint32_t NUMBER = 0x0FFFFFFFu;

        std::uint32_t bits = 0;

        int getNumber() const { return (int)(bits & NUMBER); }
        [[nodiscard]] bool isEmpty() const { return getNumber() == 0; }
        [[nodiscard]] bool has(std::uint32_t flag) const { return (bits & flag) != 0; }
    };

    // A thin bar through the middle of a tile that can be held on to but not stood on, such as a pole or a vine
    enum class Pole
    {
        NONE,
        UP,
        ACROSS
    };

    // What can be stood on, which a tile in Tiled says with its properties: "solid" or "platform" ticked, or "slope" with
    // the heights of its left and right sides such as "0 1", from 0 at the bottom to 1 at the top. "pole" is "up" or "across".
    struct TileShape
    {
        bool isSolid = false;
        bool isPlatform = false; // Only from above, so it can be jumped up through
        float left = 1.0f;
        float right = 1.0f;
        Pole pole = Pole::NONE;

        [[nodiscard]] bool isSlope() const { return isSolid && (left != 1.0f || right != 1.0f); }
        [[nodiscard]] bool isBlock() const { return isSolid && !isSlope(); }
    };

    // A picture cut into tiles of the same size
    struct TileSet
    {
        struct Frame
        {
            int index = 0;
            float seconds = 0.1f;
        };

        struct Info
        {
            TileShape shape;
            std::vector<Frame> frames; // For one that moves, such as water
            core::Data properties;
        };

        std::string name;
        std::string picture; // Its path
        int firstNumber = 1; // Of its tiles in the map
        int tileWidth = 16;
        int tileHeight = 16;
        int columns = 1;
        int count = 0;
        int margin = 0; // Round the whole picture, in pixels
        int spacing = 0; // Between tiles
        std::vector<Info> infos; // One for each tile

        [[nodiscard]] bool has(int number) const { return number >= firstNumber && number < firstNumber + count; }
    };

    struct TileLayer
    {
        std::string name;
        std::vector<Tile> tiles; // Row by row from the top left. Empty for a layer that's one big picture.
        std::string picture;
        Vector2 offset{};
        Vector2 parallax = { 1.0f, 1.0f }; // Less than 1 seems further away, as it moves less with the view
        Color tint = WHITE;
        bool isVisible = true;
        bool isRepeating = false; // Its picture, across
        core::Data properties;
    };

    // Something placed on the map that isn't a tile, such as a door or where the player starts
    struct MapObject
    {
        std::string name;
        std::string kind; // Its class in Tiled
        Rectangle area{}; // Without a size when it's only a point
        float angle = 0.0f; // Degrees clockwise about the top left
        Tile tile; // When it's a picture
        std::vector<Vector2> points; // Of a line or a shape, on the map
        core::Data properties;

        Vector2 getPosition() const { return { area.x, area.y }; }
        Vector2 getMiddle() const { return { area.x + area.width / 2.0f, area.y + area.height / 2.0f }; }
    };

    // A 2D level made of tiles, from Tiled (mapeditor.org) saved as JSON, or made in code. Positions are in pixels from its
    // top left, with y going down.
    class Tilemap
    {
    public:
        Tilemap() = default;
        Tilemap(int width, int height, int tileWidth, int tileHeight); // In tiles, then in pixels

        // A .tmj or .json file. Its tilesets can be in files of their own, as .tsj or .json.
        [[nodiscard]] bool load(const std::string& path);
        // The same in two parts, for a Loader: any thread can read it, then the main one calls finish() until it gives true
        [[nodiscard]] bool read(const std::string& path);
        [[nodiscard]] bool finish();
        // Loads it again if any of its files has been edited, and gives true so the game can make what it has from the
        // map again. A file with a mistake in it changes nothing.
        [[nodiscard]] bool reloadIfEdited();

        // For maps made in code. Gives the set's number, or the layer's. Call finish() after adding sets with pictures.
        int addTileSet(TileSet set);
        int addTileSet(TileSet set, const Image& picture);
        int addLayer(const std::string& name);

        // Moves animated tiles on
        void update(double dt) { mSeconds += dt; }
        // Only what's in sight, from inside a Camera2D's view. FollowCamera2D::getSeen() gives the area.
        void draw(Rectangle seen) const;
        // One of them, to draw characters in between
        void drawLayer(int layer, Rectangle seen) const;
        // A single tile anywhere, such as for an object that has one
        void drawTile(Tile tile, Rectangle area, Color tint = WHITE) const;

        int getWidth() const { return mWidth; }
        int getHeight() const { return mHeight; }
        int getTileWidth() const { return mTileWidth; }
        int getTileHeight() const { return mTileHeight; }
        Rectangle getArea() const { return { 0.0f, 0.0f, (float)(mWidth * mTileWidth), (float)(mHeight * mTileHeight) }; }
        const core::Data& getProperties() const { return mProperties; }
        Color getBackground() const { return mBackground; }

        int getLayerCount() const { return (int)mLayers.size(); }
        TileLayer& getLayer(int layer) { return mLayers[(std::size_t)layer]; }
        const TileLayer& getLayer(int layer) const { return mLayers[(std::size_t)layer]; }
        int findLayer(std::string_view name) const; // -1 when there's none
        // Empty past the edges
        Tile getTile(int layer, int x, int y) const;
        void setTile(int layer, int x, int y, Tile tile);
        // Null for an empty one
        const TileSet::Info* getInfo(Tile tile) const;
        // Which tile a point is in
        ai::GridPoint getCell(Vector2 point) const;
        Rectangle getCellArea(int x, int y) const;

        // The most solid of all the layers' tiles there. Nothing is, past the edges.
        TileShape getShape(int x, int y) const;
        // Blocks joined into as few rectangles as it can, for giving to a physics world
        std::vector<Rectangle> findSolidAreas() const;
        // For finding ways through it from above, one cell for each tile
        ai::GridMap makeGridMap() const;
        // Swaps tiles so their edges match their neighbours. The set's tiles from this number on are 16, in order of which
        // sides have the same kind next to them: up counts 1, right 2, down 4 and left 8. Past the map's edges counts too.
        void matchEdges(int layer, int firstNumber);

        std::vector<MapObject>& getObjects() { return mObjects; }
        const std::vector<MapObject>& getObjects() const { return mObjects; }
        MapObject* findObject(std::string_view name);
        std::vector<MapObject*> findKind(std::string_view kind);

    private:
        class Reader;

        struct Picture
        {
            std::string path;
            std::shared_ptr<Image> pImage; // Until it's on the graphics card
            std::shared_ptr<Texture> pTexture;
        };

        // Copies each tile with its edges made wider, so its neighbours never show at its edges
        static Image spreadTiles(const Image& picture, TileSet& set);
        const TileSet* findSet(int number) const;
        std::size_t getIndex(int x, int y) const { return (std::size_t)y * (std::size_t)mWidth + (std::size_t)x; }
        [[nodiscard]] bool isInside(int x, int y) const { return x >= 0 && y >= 0 && x < mWidth && y < mHeight; }
        // The one showing now, for a tile that moves
        int findFrame(const TileSet& set, int index) const;
        void drawPicture(const TileLayer& layer, Rectangle seen) const;

        int mWidth = 0;
        int mHeight = 0;
        int mTileWidth = 16;
        int mTileHeight = 16;
        double mSeconds = 0.0;
        std::string mPath;
        WatchedFiles mFiles;
        Color mBackground = { 0, 0, 0, 0 };
        core::Data mProperties;
        std::vector<TileSet> mSets; // In order of their numbers
        std::vector<Picture> mSetPictures; // One for each
        std::vector<Picture> mLayerPictures;
        std::vector<TileLayer> mLayers;
        std::vector<MapObject> mObjects;
    };
}
