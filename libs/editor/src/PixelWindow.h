#pragma once

#include <array>
#include <cstdint>
#include <functional>
#include <map>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include <imgui.h>

#include <engine/Texture.h>
#include <engine/TileSheet.h>

#include "editor/Artwork.h"
#include "editor/Drawings.h"
#include "editor/Window.h"

namespace editor
{
    // For drawing with pixels: the drawings that are open, their layers and frames, and how they move
    class PixelWindow : public Window
    {
    public:
        static constexpr const char* TITLE = "Pixel Editor";
        static constexpr int LARGEST_BRUSH = 32; // Pixels across

        struct DirectionLabel
        {
            std::string_view name; // As it's typed
            const char* pLabel;
        };
        // In the order that files have them
        static constexpr std::array<DirectionLabel, 4> DIRECTIONS = { { { "forward", "Forwards" }, { "backward", "Backwards" }, { "there-and-back", "There and back" }, { "back-and-there", "Back and there" } } };

        PixelWindow();

        void onDraw() override;
        void onUpdate(float dt) override;
        [[nodiscard]] bool hasKeys(int shortcut) const override;
        void onSave(core::Data& data) const override;
        void onLoad(const core::Data& data) override;

        // Asks for a name and a size, with a name to begin with and whatever in the Library it's to be the looks of
        void startNew(const std::string& name, const std::string& thing);

    private:
        friend struct PixelTester; // In tests/EditorPixelTests.cpp

        enum class Tool
        {
            PENCIL,
            ERASER,
            FILL,
            PICK,
            LINE,
            BOX,
            OVAL,
            SELECT,
            WAND,
            MOVE
        };
        struct ToolLabel
        {
            Tool tool;
            const char* pIcon;
            const char* pLabel;
            const char* pHelp;
            ImGuiKey key;
        };
        static const std::array<ToolLabel, 10> TOOLS;

        // How one drawing is looked at, and the pictures that takes
        struct Sight
        {
            engine::Vector2 middle{}; // Which of its pixels is in the middle of the window
            float zoom = 0.0f; // Of the screen's pixels for one of its own, or 0 until it has been fitted
            int from = 0; // Frames that are chosen together
            int to = 0;
            int version = -1; // Of the drawing, when the picture was made
            int around = -1; // When the others were
            int frame = -1;
            int moving = -1; // The frame in the small picture
            engine::Image mixed{}; // The frame that's in sight
            engine::Texture picture{};
            engine::Texture before{};
            engine::Texture after{};
            engine::Texture small{};
            engine::TileSheet tiles{}; // Of the frame that's in sight, when it's cut into some
        };

        // What the mouse is doing until it's let go of
        struct Stroke
        {
            Tool tool = Tool::PENCIL;
            std::vector<Dot> path{};
            bool isOther = false; // With the right button
            bool isMovingSelected = false;
            bool isRefused = false; // As there's nothing to draw on
        };

        // Where the drawing is on the screen
        struct Spread
        {
            ImVec2 corner{}; // Of the drawing's own top left
            ImVec2 low{}; // Of the window's part for it
            ImVec2 high{};
            float zoom = 1.0f;

            ImVec2 show(Dot dot) const { return { corner.x + (float)dot.x * zoom, corner.y + (float)dot.y * zoom }; }
            Dot find(ImVec2 place) const;
        };

        // How a drawing is cut into tiles, for the lines round them
        struct TileGrid
        {
            Dot first{}; // The corner of the first one
            int width = 0;
            int height = 0;
            int spacing = 0;
            int columns = 0;
            int rows = 0;
        };

        Drawings& getDrawings() const;
        Sight& getSight(const Drawings::Drawing& drawing) { return mSights[drawing.path]; }
        void useLater(const std::string& command, const std::vector<std::pair<std::string, core::Data>>& values);

        // In PixelWindow.cpp
        void drawStart();
        void drawTabs();
        void drawFileButtons(Drawings::Drawing& drawing);
        void drawNew();
        void drawOpen();
        void drawElsewhere(Drawings::Drawing& drawing);
        void drawOptions(Artwork& artwork);
        void drawSizing(Artwork& artwork);
        void drawSight(Artwork& artwork);
        void drawTools();
        void drawHints(const Artwork& artwork) const;
        void save(const Drawings::Drawing& drawing, bool isTried);
        void readKeys(Drawings::Drawing& drawing);
        void readEditingKeys(Artwork& artwork);
        // Something the artwork said it can't do is shown over the drawing for a moment
        void tell(const Artwork::Done& done);

        // In PixelCanvas.cpp
        void drawCanvas(Drawings::Drawing& drawing);
        Spread findSpread(const Drawings::Drawing& drawing, ImVec2 low, ImVec2 size);
        void lookAround(Sight& sight, const Spread& spread);
        void drawPictures(const Artwork& artwork, const Sight& sight, const Spread& spread) const;
        void drawGuides(const Artwork& artwork, const Spread& spread) const;
        void drawSelected(const Artwork& artwork, const Spread& spread) const;
        void drawBrush(const Artwork& artwork, const Spread& spread) const;
        void beginStroke(Artwork& artwork, Dot dot);
        void continueStroke(Artwork& artwork, Dot dot);
        void endStroke(Artwork& artwork);
        void pickColor(const Artwork& artwork, Dot dot, bool isOther);
        [[nodiscard]] bool isPicking() const; // While a key is held, whatever the tool is
        Brush getBrush(bool isOther, bool isErased) const;
        void updatePictures(const Drawings::Drawing& drawing, float dt);

        // In PixelTiles.cpp. Nothing when it isn't cut into any, and neither is the layer that's drawn on.
        std::optional<TileGrid> findTiles(const Drawings::Drawing& drawing) const;
        static std::optional<engine::TilePlace> findTile(const TileGrid& grid, Dot dot);
        void drawTileLines(const TileGrid& grid, const Spread& spread) const;
        // The one under the mouse beside others, as they'd be painted
        void drawFitting(const Drawings::Drawing& drawing, const Sight& sight);
        // As the drawing is now, once a stroke is done
        void updateTiles(const Drawings::Drawing& drawing, Sight& sight, bool isOld) const;

        // In PixelColors.cpp
        void drawColors(Artwork& artwork);
        void drawSwatches();
        void drawPalette(Artwork& artwork);
        void drawMoving(const Artwork& artwork, const Sight& sight);
        void takeColor(engine::Color color, bool isOther);

        // In PixelTimeline.cpp
        void drawTimeline(Drawings::Drawing& drawing);
        void drawFrameButtons(Artwork& artwork, Sight& sight);
        void drawMoveBar(Artwork& artwork, Sight& sight, float left, float wide);
        void drawNumbers(Artwork& artwork, Sight& sight, float left, float wide);
        void drawLayerRow(Artwork& artwork, Sight& sight, int layer, float left, float wide);
        void drawLayerName(Artwork& artwork, int layer, float left);
        void drawCelMenu(Artwork& artwork, int layer, int frame);
        void drawFrameMenu(Artwork& artwork, Sight& sight);
        void drawLayerMenu(Artwork& artwork, int layer);
        void drawMovePopup(Artwork& artwork, const Sight& sight);
        void drawUsualMoves(const Artwork& artwork);
        void startMove(const Artwork& artwork, const Sight& sight, int move);
        // The frame that's shown so many seconds into some of them
        static int findFrame(const Artwork::Picture& picture, const Artwork::Picture::Tag& move, double seconds);
        // The one that the chosen frame is in, or all there is
        Artwork::Picture::Tag findShownMove(const Artwork& artwork) const;

        std::map<std::string, Sight> mSights; // By path
        std::vector<std::function<void()>> mLater; // Until everything is drawn, as they can close what's being drawn
        Tool mTool = Tool::PENCIL;
        std::optional<Stroke> mStroke;
        std::optional<Dot> mPointed; // What the mouse is over
        engine::TilePlace mTile; // The one that was last pointed at
        std::optional<Dot> mLast; // Where the last stroke ended
        engine::Color mFront = engine::BLACK;
        engine::Color mBack = engine::BLANK;
        engine::Color mTaken = engine::BLACK; // The one that the front was before it was changed
        int mSize = 1;
        bool mIsRound = false;
        bool mIsFilled = false;
        bool mIsJoined = true;
        bool mHasCleanCorners = true;
        bool mIsMirroredAcross = false;
        bool mIsMirroredDown = false;
        bool mHasGhosts = true;
        bool mHasGrid = true;
        bool mIsPlaying = false;
        double mSeconds = 0.0; // That it has been
        bool mHasFocus = false;
        int mFocusedFor = 0; // Frames
        engine::Image mCopied;
        Dot mCopiedFrom{};
        std::string mTold; // What couldn't be done
        float mToldFor = 0.0f; // Seconds left

        bool mIsNewWanted = false;
        std::string mNewName;
        std::string mNewThing;
        std::string mNewKind = "character";
        int mNewWidth = 32;
        int mNewHeight = 32;
        std::string mSearch;
        std::string mShownTab; // Which was in front, to notice another
        int mSizeWidth = 32;
        int mSizeHeight = 32;
        Artwork::Anchor mAnchor{};
        bool mIsStretched = false;
        std::string mLayerName; // Being typed
        int mRenamed = -1;
        int mMove = -1; // That's being changed, or -1 for a new one
        Artwork::Picture::Tag mTag{};
        bool mIsMoveWanted = false;
        float mTimelineHeight = 132.0f;
        float mScrolled = 0.0f; // Down the frames, which the names go along with
    };
}
