#pragma once

#include <array>
#include <cstddef>
#include <memory>

#include "Camera.h"
#include "Quality.h"
#include "TextureHandle.h"
#include "View.h"

namespace engine
{
    class HeadsetDevice;
    struct HeadsetFrame;
    struct HeadsetPad;

    enum class HeadsetOrigin
    {
        SEATED, // The player's head starts where the camera is, so a game made for a screen needs no changes
        STANDING // The camera's position is the floor under the player, for games where height and walking about matter
    };

    enum class Hand
    {
        LEFT,
        RIGHT
    };

    struct Pose
    {
        Vector3 position{};
        Quaternion orientation{ 0.0f, 0.0f, 0.0f, 1.0f }; // Facing -z with +y up
    };

    // One controller. Its poses are in the world, and everything is at rest while it isn't tracked.
    struct HandController
    {
        bool isTracked = false;
        Pose grip; // The middle of the fist
        Pose aim; // Where it points, for lasers and shooting
        float trigger = 0.0f; // 0 to 1
        float squeeze = 0.0f;
        Vector2 stick{}; // Right is +x, back is +y
        bool lowerButton = false; // A or X
        bool upperButton = false; // B or Y
        bool stickButton = false;
        bool menuButton = false;
    };

    // How finely the eyes are drawn
    struct EyeDetail
    {
        float highest = 1.0f; // The most scale goes up to; changing this is slow
        float scale = 1.0f; // Each way, of the size the headset asks for
        int samples = 4;
        Foveation foveation = Foveation::NONE;
        bool isSharpened = false;
    };

    // What an eye sees, in part of a texture measured from its bottom left
    struct EyePicture
    {
        TextureHandle texture{};
        Rectangle part{};
        bool startsAtTop = false; // Its top row is stored first, and it's measured from there
    };

    using EyePictures = std::array<EyePicture, 2>; // The left one first

    // What the window shows while the player is in the headset
    enum class ShownEyes
    {
        LEFT,
        RIGHT,
        BOTH // Side by side
    };

    // Somewhere to draw the panel with the menus by itself
    struct PanelTarget
    {
        TargetHandle target{};
        bool startsAtTop = false; // As in EyePicture
    };

    // Where the player's own space sits in the world
    struct PlayerSpace
    {
        Vector3 position{};
        float yaw = 0.0f; // Radians; 0 faces -z and turning left is positive
    };

    // The space a camera gives: its position, and which way it faces along the ground. Looking up and down is left out,
    // as tilting the world under a player makes them ill.
    PlayerSpace playerSpaceOf(const Camera3D& camera);
    Pose toWorld(const PlayerSpace& space, const Pose& pose);

    // One place between a headset's eyes that sees everything either does, for drawing both at once
    struct JoinedEyes
    {
        Pose pose;
        ViewEdges edges;
        std::array<Matrix, 2> moves{}; // From where something lands in this view to where it does in each eye's
    };
    JoinedEyes joinEyes(const std::array<Pose, 2>& poses, const std::array<ViewEdges, 2>& edges);

    // Where the player's space is, as seen from where it was
    Pose findMove(const PlayerSpace& before, const PlayerSpace& now);

    // From where something is as seen by an eye to where it was for the same eye before, when moved takes places in the
    // player's space back to where they were in it
    Matrix findWayBack(const Pose& eye, const Pose& oldEye, const Matrix& moved);
    // Takes places on something the player carries back to where they were in the player's space
    Matrix findCarried(const Pose& now, const Pose& before);
    Matrix toMatrix(const Pose& pose);

    // Which way something faces along the ground
    float getYaw(const Pose& pose);

    // What was drawn of the menus' panel, in the player's space. Places on it are in metres from its middle.
    struct PanelDrawn
    {
        Pose pose;
        Vector2 size{};
        unsigned int picture = 0; // The panel is see-through where this is
        Vector4 bar{}; // The one to carry it by: its left, right and height, and half how thick it is. 0 for none.
        Vector3 button{}; // Where the one beside it is, and half how wide it is
        Hand pointing = Hand::RIGHT;
        float laser = 0.0f; // How long it is, or 0 for none
    };

    // A VR headset and its controllers. Game owns one and runs it; games read it, and may start and stop it.
    class Headset
    {
    public:
        static constexpr std::size_t NUM_EYES = 2;
        static constexpr std::size_t NUM_HANDS = 2;

        Headset();
        ~Headset();
        Headset(const Headset&) = delete;
        Headset& operator=(const Headset&) = delete;

        // Whether this build has VR at all
        [[nodiscard]] static bool isBuiltIn();

        // False when this build has no VR, or there's no headset to be found; the log says which. Needs the window.
        // Browsers only let players start VR themselves, so there it puts an "Enter VR" button on the page, unless the
        // player has just clicked something. The frame rate is for Quest apps and browsers, and 0 leaves it open.
        [[nodiscard]] bool start(HeadsetOrigin origin, float frameRate = 0.0f);
        void stop();
        // Never starts after being told so, as when the window is something else's that hasn't asked for it
        void setAllowed(bool isAllowed) { mIsAllowed = isAllowed; }

        // Whether it's been started and hasn't been stopped or lost since. It may not be on anyone's head.
        [[nodiscard]] bool isStarted() const;
        // Whether the player is seeing the game in it right now
        [[nodiscard]] bool isShown() const;

        // In the world. Only while it's shown.
        Pose getHead() const;
        const HandController& getHand(Hand hand) const;

        // Where the player's space is, for things that move along with them, and where their head is within it
        const PlayerSpace& getSpace() const { return mSpace; }
        Pose getHeadInSpace() const;
        // A little more than both eyes see, for pictures that have to be drawn before they are. Only while it's shown.
        View getWideView() const;

        // Whether the player has just been recentred, so where they are in their space has jumped
        [[nodiscard]] bool wasRecentred() const;

        // Shakes a controller; strength is from 0 to 1
        void rumble(Hand hand, float strength, float seconds);

        // The plain controllers drawn where the player's hands are; turn them off to draw your own
        void setShowControllers(bool show) { mShowControllers = show; }
        [[nodiscard]] bool showsControllers() const { return mShowControllers; }

        // Computers only, as elsewhere there's no window to see
        void setShownEyes(ShownEyes shown) { mShownEyes = shown; }
        ShownEyes getShownEyes() const { return mShownEyes; }

        // Has the headset show the panel with the menus by itself, as sharp as its screens, rather than as part of the
        // scene. It's on unless turned off, which saves a Quest about a millisecond a frame and can leave a busy scene sharper.
        // Browsers ignore it.
        void setSharpPanel(bool isSharp) { mIsPanelSharp = isSharp; }
        [[nodiscard]] bool isPanelSharp() const { return mIsPanelSharp; }

        // Has a Quest make every other frame by itself, by moving on what the last one showed (Meta calls it Application
        // SpaceWarp). The game then draws half as many frames, at the lowest rate unless one is set, so they can be much
        // sharper. Things that move by themselves move at half the rate, apart from the hands and the panel. Off at first.
        // Virtual Desktop decides for itself, so there this keeps the picture sharp until its own Spacewarp steps in.
        void setFillsFrames(bool isFilling) { mWantsFilled = isFilling; }
        [[nodiscard]] bool wantsFilledFrames() const { return mWantsFilled; }
        // Whether that's up to the game, so worth a switch in a menu. With Virtual Desktop it's up to the player's settings there.
        [[nodiscard]] bool canChooseFilling() const;
        // Whether it's doing so
        [[nodiscard]] bool isFillingFrames() const { return getScreensPerFrame() > 1; }
        // How many times the screens change for each frame the game draws
        [[nodiscard]] int getScreensPerFrame() const;
        // How many frames the game drew over the last half second or so, as a rate for each second
        float getDrawnRate() const { return mDrawnRate; }
        // How many the player's eyes saw, which counts those the headset made
        float getShownRate() const { return mDrawnRate * (float)getScreensPerFrame(); }

        // Turns the camera about the player's head, so they stay where they are. Radians, and left is positive.
        void turn(Camera3D& camera, float angle) const;

        // The rest is Game's. Waits until the headset wants a frame and reads where everything is.
        void beginFrame(const Camera3D& camera);
        // Whether the headset is pacing the game, rather than the window
        [[nodiscard]] bool isPacing() const;
        double getFrameSeconds() const;
        // How long until this frame is seen, give or take a steady amount. It grows while frames queue up.
        double getLeadSeconds() const;
        // How long a frame lasts when the game keeps up
        double getBudgetSeconds() const;
        // How long its graphics card has needed for each frame lately. 0 when it doesn't say, or has nothing new to say.
        double getGpuSeconds() const;
        // The share of the graphics card's time its own software leaves for the game. 0 when it doesn't say.
        double getShareLeft() const;
        // How many times its usual resolution it can be drawn at each way, when there's time to spare
        float getSharpest() const;
        // The lowest frame rate it can be asked for from this one up, or 0 if there's none
        [[nodiscard]] float findFrameRate(float atLeast) const;
        void askForFrameRate(float rate);
        // The controllers as a gamepad, so controls made for one work in VR
        HeadsetPad makePad() const;

        // Somewhere to draw the panel with the menus so that the headset shows it by itself, as sharp as its screens.
        // False where it has to be drawn along with the world.
        [[nodiscard]] bool openPanel(int width, int height, PanelTarget& panel);
        // Once it's been drawn
        void placePanel(const PanelDrawn& panel);

        // Adds a view for each eye with nowhere to draw yet, for what has to be worked out before they're drawn. openEyes()
        // then keeps to where they were. False where both are drawn at once, and in browsers.
        [[nodiscard]] bool findEyes(const Camera3D& camera, ViewList& views);
        // Adds a view for each eye, or one for both where they can be drawn at once. False when there's nothing to draw into this frame.
        [[nodiscard]] bool openEyes(const Camera3D& camera, ViewList& views, const EyeDetail& detail);
        // Finishes both eyes, and gives their pictures to show in the window until endFrame(). They're empty in browsers,
        // which keep them to themselves, and where there's no window to see.
        EyePictures closeEyes();
        void endFrame();

    private:
        void placeHands();
        void addEyes(ViewList& views) const;
        void countFrame();

        std::unique_ptr<HeadsetDevice> mpDevice;
        std::unique_ptr<HeadsetFrame> mpFrame;
        PlayerSpace mSpace;
        std::array<HandController, NUM_HANDS> mHands{};
        ShownEyes mShownEyes = ShownEyes::LEFT;
        bool mShowControllers = true;
        bool mIsPanelSharp = true;
        bool mWantsFilled = false;
        float mDrawnRate = 0.0f;
        double mCountedSeconds = 0.0; // Since the rate was last worked out
        int mCountedFrames = 0;
        bool mIsStarted = false;
        bool mIsAllowed = true;
    };
}
