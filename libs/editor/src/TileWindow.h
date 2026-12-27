#pragma once

#include <array>
#include <functional>
#include <map>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

#include <imgui.h>

#include <engine/TileSheet.h>
#include <objects/Tiles.h>

#include "editor/TilePainter.h"
#include "editor/Window.h"

namespace editor
{
    // What to paint a level with, and how: the tiles of a drawing, what each is to stand on, and the layers there are. The
    // painting itself is done in the Scene window.
    class TileWindow : public Window
    {
    public:
        static constexpr const char* TITLE = "Tile Painter";

        struct ToolLabel
        {
            TilePainter::Tool tool;
            std::string_view name; // As it's typed
            const char* pIcon;
            const char* pHelp;
            int key;
        };
        // In the order of TilePainter::Tool
        static const std::array<ToolLabel, 5> TOOLS;

        TileWindow();

        void onDraw() override;
        [[nodiscard]] bool hasKeys(int shortcut) const override;

        // For this window and the Scene one, while either has the keyboard
        [[nodiscard]] static bool isPaintingKey(int shortcut);
        static void readKeys(TilePainter& painter);

    private:
        friend struct TileTester; // In tests/EditorTileTests.cpp

        // Tiles of the drawing between two that were pressed
        struct Picked
        {
            engine::TilePlace first;
            engine::TilePlace last;
        };

        void useLater(const std::string& command, const std::vector<std::pair<std::string, core::Data>>& values);
        // For whoever hasn't painted anything yet
        void drawStart();
        void drawDrawings();
        // Asks how large the tiles of a drawing are
        void drawCutting(const std::string& path);
        void drawPainting(objects::Tiles& layer, const engine::TileSheet& sheet);
        void drawFile(const objects::Tiles& layer, const engine::TileSheet& sheet);
        void drawTools();
        void drawJoins(const engine::TileSheet& sheet, const std::string& path);
        void drawJoinTile(const engine::TileSheet& sheet, const engine::TileJoin& join, const std::string& path);
        void drawSheet(const engine::TileSheet& sheet);
        void pickTiles(const engine::TileSheet& sheet, engine::TilePlace pointed, bool isPressed);
        // For tiles that were picked and could be joined
        void drawJoining(const engine::TileSheet& sheet, const std::string& path);
        void drawShape(const engine::TileSheet& sheet, const std::string& path);
        void drawSlope(const engine::TileShape& shape, const std::string& tiles, const std::string& path);
        void drawLayers(const objects::Tiles& shown);
        void drawLayer(objects::Tiles& layer, bool isShown);
        void drawBottom();

        std::vector<std::function<void()>> mLater; // Until everything is drawn
        std::string mCutting; // The drawing that's asked about, or empty
        std::string mSearch;
        int mWidth = 16;
        int mHeight = 16;
        int mMargin = 0;
        int mSpacing = 0;
        std::optional<Picked> mPicked;
        std::string mJoinName;
        ImVec2 mSheetCorner{}; // Of the tiles, as they were drawn last
        float mTileSide = 0.0f; // How wide each was then
    };
}
