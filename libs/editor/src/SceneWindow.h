#pragma once

#include <map>
#include <optional>
#include <string>
#include <vector>

#include <engine/HostedGame.h>
#include <engine/PaintedTiles.h>
#include <objects/Tiles.h>

#include "SceneMarks.h"
#include "SceneEffects.h"
#include "SceneRenderer.h"
#include "SurfaceParts.h"
#include "editor/Edits.h"
#include "editor/Handles.h"
#include "editor/SceneCamera.h"
#include "editor/SceneSight.h"
#include "editor/Window.h"

namespace editor
{
    // Shows the scene from a camera of its own, to fly around it, choose things and move them. While the game plays it shows the
    // game's objects as they are.
    class SceneWindow : public Window
    {
    public:
        SceneWindow();
        ~SceneWindow() override;

        void onUpdate(float dt) override;
        void onDraw() override;
        void onCommands(Commands& commands) override;
        void onSave(core::Data& data) const override;
        void onLoad(const core::Data& data) override;
        [[nodiscard]] bool hasKeys(int shortcut) const override;

        // The one a command asks for with "from", "at" and "side", or as it is now
        core::Result<SceneCamera> findCamera(const core::Data& given) const;
        // Whatever is in the middle of the view, for something new to stand on
        engine::Vector3 findGround() const;
        // The same along any line, passing over a file that's being dragged in
        engine::Vector3 findGround(const engine::Ray& ray) const;
        [[nodiscard]] bool is2D() const { return mCamera.is2D(); }

    private:
        friend struct EditorTester;

        // What the mouse is being used for
        enum class Doing
        {
            NOTHING,
            LOOKING,
            ORBITING,
            SLIDING,
            ZOOMING,
            PRESSING, // On something to choose, or the start of a box
            BOXING, // Everything in it is chosen
            PAINTING, // With tiles
            SHAPING, // The world
            DRAGGING // One of the handles
        };

        // What the picture was drawn of, as it's only drawn again when some of this changes
        struct Drawn
        {
            const objects::World* pWorld = nullptr;
            int version = 0;
            int files = 0; // Goes up as those that it may show are saved
            int width = 0;
            int height = 0;
            bool hasGrid = false;
            engine::SurfaceView part = engine::SurfaceView::LIT;
            Edits::Ids chosen;
            engine::Bounces bounces = engine::Bounces::NONE;

            friend bool operator==(const Drawn&, const Drawn&) = default;
        };

        // One of the things that are dragged, as it was
        struct Held
        {
            objects::Id id{};
            engine::Vector3 position{};
            engine::Quaternion turn = engine::identity();
            engine::Vector3 scale{};
        };

        // In SceneWindow.cpp
        void drawBar();
        void drawToolButtons();
        void drawSnapMenu();
        void drawCameraMenu();
        void drawPartMenu();
        // What the colours mean, while they aren't the usual ones
        void drawLegend() const;
        [[nodiscard]] bool drawButton(const char* pIcon, const char* pTip, bool isOn, const char* pCommand);
        void fitPicture();
        void drawPicture(Edits& edits);
        void drawMarks(Overlay& overlay);
        // What's painted, where and how, while the mouse does that
        void drawPainting(Overlay& overlay);
        void drawHint(const std::string& text) const;
        void drawWorldPainting(Overlay& overlay);
        // The one that was turned on last turns the other off
        void settlePainters();
        // Where the World Painter points, and all it does while the button is down
        void pointAtWorld(const SceneSight& sight, bool isPointedAt);
        // Each scene has a place of its own that it was last seen from
        void followScene();
        // Where a line meets what's across and up from the middle of the world, which flat games are on
        static engine::Vector3 findOnFlat(const engine::Ray& ray);
        void render(const objects::World& world, const Edits& edits);
        // Of what's chosen, while the game isn't played
        void playEffects(const objects::World& world, const Edits& edits, float dt);

        // In SceneMouse.cpp
        void useMouse(Edits& edits, const SceneSight& sight);
        // Shows a file from the Project window where the mouse is, and adds it once it's let go
        void dragFiles(Edits& edits, const SceneSight& sight);
        void press(const SceneSight& sight);
        void moveCamera();
        void flyCamera();
        void dragOn(const SceneSight& sight);
        void finish(Edits& edits, const SceneSight& sight);
        void putHandles(const SceneSight& sight);
        void holdChosen();
        void placeHeld(const Handles::Change& change);
        void giveUp();
        // The layer that the mouse paints on, or null while it doesn't paint
        objects::Tiles* findPainted() const;
        std::optional<engine::TileCell> findCell(const SceneSight& sight) const;
        std::vector<objects::Id> findUnder(engine::Vector2 spot, const SceneSight& sight) const;
        void chooseUnder(engine::Vector2 spot, const SceneSight& sight);
        void chooseInBox(Edits& edits, const SceneSight& sight);

        // In ViewCommands.cpp
        void addToolCommands(Commands& commands);
        void addSnapCommand(Commands& commands);
        void addViewCommands(Commands& commands);
        void addSideCommands(Commands& commands);
        void addPartCommand(Commands& commands);
        core::Data describeView() const;
        [[nodiscard]] core::Result<core::Data> frame(const Edits::Ids& ids);
        [[nodiscard]] core::Result<core::Data> alignChosen();
        std::optional<engine::Vector3> readPlace(const std::string& text) const;

        SceneRenderer mRenderer;
        SceneEffects mEffects;
        bool mHasEffects = false; // Some to see now
        SceneCamera mCamera;
        engine::Camera3D mShown{}; // That the picture was drawn with
        Drawn mDrawn;
        int mFramesSkipped = 0; // Since it was last drawn, for a game in the headset to have the time
        int mFramesDue = 0; // Until everything in the picture has settled
        engine::GameArea mArea; // In the window's pixels
        engine::Rectangle mSpots{}; // The same in ImGui's units
        std::map<std::string, core::Data, std::less<>> mCameras; // Of each scene
        std::string mScene; // The one it's for now

        Tool mTool = Tool::MOVE;
        bool mIsLocal = false; // Whether the handles lie the way the object does, rather than the world
        bool mIsAtMiddle = false; // Of all that's chosen, rather than at the last one
        Snap mSnap;
        bool mHasGrid = true;
        bool mHasSigns = true;
        engine::SurfaceView mPart = engine::SurfaceView::LIT; // What's shown of surfaces. Not kept, as it would be puzzling the next day.

        Handles mHandles;
        Handles::Grip mPointed = Handles::Grip::NONE;
        int mCompass = -1; // The end of it that's pointed at
        Doing mDoing = Doing::NOTHING;
        engine::Vector2 mPressed{}; // Where the mouse was
        std::vector<Held> mHeld;
        const objects::World* mpHeldWorld = nullptr;
        bool mHasDragged = false;
        bool mWasTiling = false; // Whether the Tile Painter was on
        std::optional<engine::TileCell> mCell; // That the mouse is over, while it paints
        bool mIsShowingFile = false;
        std::vector<objects::Id> mLastUnder; // To choose what's behind with another click
        engine::Vector2 mLastSpot{};
    };

    // Around all that's seen of them and what's inside them
    struct Surround
    {
        engine::Vector3 middle{};
        float radius = 0.0f;
    };
    std::optional<Surround> findSurround(const std::vector<objects::GameObject*>& objects);
    // Nothing when none of them are there
    std::optional<Surround> findSurround(const Edits& edits, const Edits::Ids& ids);
}
