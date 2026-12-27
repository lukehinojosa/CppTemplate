#pragma once

#include <functional>
#include <map>
#include <memory>
#include <optional>
#include <string>
#include <vector>

#include <core/Result.h>
#include <engine/PaintedTiles.h>
#include <engine/TileSheet.h>
#include <objects/Tiles.h>

#include "Edits.h"
#include "ProjectFiles.h"

namespace editor
{
    // Some tiles to paint with at once, row by row from the top left. Where one of them is empty, what's there stays.
    struct TileStamp
    {
        int width = 0;
        int height = 0;
        std::vector<std::string> tiles{};

        [[nodiscard]] bool isEmpty() const;
        // Empty outside of it
        const std::string& get(int column, int row) const;
        static TileStamp make(const std::string& tile) { return { 1, 1, { tile } }; }
        // As text, such as "A1 A2 / B1 B2" with a stroke between rows and a dot where there's nothing
        std::string write() const;
        static core::Result<TileStamp> read(const std::string& text);

        enum class Turn
        {
            FLIP_X,
            FLIP_Y,
            RIGHT
        };
        [[nodiscard]] TileStamp turned(Turn how) const;

        friend bool operator==(const TileStamp&, const TileStamp&) = default;
    };

    // What there's to be in some cells, or empty to have nothing there
    using TileChanges = std::map<engine::TileCell, std::string>;

    // What each tool does to what's painted, without doing it. Stamps go on as a pattern from the first cell.
    TileChanges brushTiles(const std::vector<engine::TileCell>& path, const TileStamp& stamp);
    TileChanges eraseTiles(const std::vector<engine::TileCell>& path);
    TileChanges boxTiles(engine::TileCell from, engine::TileCell to, const TileStamp& stamp);
    // Everything alike that's joined to that cell, inside of what's painted. None when it's outside of that.
    TileChanges fillTiles(const engine::PaintedTiles& tiles, engine::TileCell from, const TileStamp& stamp);
    TileStamp takeTiles(const engine::PaintedTiles& tiles, engine::TileArea area);
    // Each cell on the way from one to the other, both of them too
    std::vector<engine::TileCell> lineTiles(engine::TileCell from, engine::TileCell to);

    // Paints the layers of tiles in the scene that's open. The Tile Painter says with what, and the Scene window where.
    class TilePainter
    {
    public:
        enum class Tool
        {
            BRUSH,
            BOX,
            FILL,
            ERASER,
            TAKE
        };

        // Finds the changes to an object, whichever scene it's in
        using Finder = std::function<Edits&(objects::Id)>;
        // The files have to outlive it
        TilePainter(const ProjectFiles& files, Finder find) : mFiles(files), mFind(std::move(find)) {}

        // A drawing of the project as tiles, whether or not it's in a scene. Null when it can't be read, and not cut yet when it
        // isn't isRead().
        const engine::TileSheet* findSheet(const std::string& path);
        // Files of the project that were written to, which are read again once they're asked for
        void noteChanged(const std::vector<std::string>& paths);
        // Before the window closes
        void unload() { mSheets.clear(); }

        // Whether the mouse paints in the Scene window
        [[nodiscard]] bool isOn() const { return mIsOn; }
        void setOn(bool isOn);
        Tool getTool() const { return mTool; }
        void setTool(Tool tool) { mTool = tool; }
        const TileStamp& getStamp() const { return mStamp; }
        // Goes on with the brush if nothing could be painted with the tool
        void setStamp(TileStamp stamp);

        // The layer that's painted: one that's chosen, or else the last one, or else the first there is. Null when there's none.
        objects::Tiles* findLayer(const std::vector<Edits*>& all);
        // From the front to the back
        static std::vector<objects::Tiles*> listLayers(const std::vector<Edits*>& all);

        // While the mouse is held. Straight on from the last stroke if it's a line.
        void press(objects::Tiles& layer, engine::TileCell cell, bool isLine);
        void drag(engine::TileCell cell);
        // Keeps it as one change
        void letGo();
        // Puts everything back
        void giveUp();
        [[nodiscard]] bool isPainting() const { return mStroke.has_value(); }
        // Where the box is that's being dragged, or nothing
        std::optional<engine::TileArea> getBox() const;
        // What would be painted if it was pressed there
        TileChanges preview(engine::TileCell cell) const;

        // All of them as one change
        [[nodiscard]] Edits::Outcome change(objects::Tiles& layer, const TileChanges& changes);

    private:
        struct Stroke
        {
            objects::Id object{};
            Tool tool = Tool::BRUSH;
            engine::PaintedTiles before{};
            std::vector<engine::TileCell> path{};
            TileChanges shown{};
        };

        objects::Tiles* findStroked() const;
        void show(TileChanges changes);

        const ProjectFiles& mFiles;
        Finder mFind;
        std::map<std::string, std::unique_ptr<engine::TileSheet>, std::less<>> mSheets; // By path
        Tool mTool = Tool::BRUSH;
        TileStamp mStamp;
        bool mIsOn = false;
        objects::Id mLayer{};
        std::optional<Stroke> mStroke;
        std::optional<engine::TileCell> mLast; // Where the last stroke ended
    };
}
