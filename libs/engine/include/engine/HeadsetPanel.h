#pragma once

#include "Headset.h"
#include "TextureHandle.h"

namespace engine
{
    // Where the panel floats, in the player's own space. It stays put until the player turns or walks away from it,
    // then glides round to be in front of them again, unless they have put it somewhere themselves.
    struct PanelPlace
    {
        Vector3 anchor{}; // Where the player's head was
        float yaw = 0.0f; // Which way it is from there
        float distance = 1.6f; // Metres along the ground
        float drop = 0.1f; // Below eye level, where it's comfortable to look
        float tilt = 0.0f; // Radians; negative faces up
        bool isMoving = false;
        bool isSet = false; // By the player, so it stays there
    };

    PanelPlace placePanel(const Pose& head);
    PanelPlace followHead(const PanelPlace& place, const Pose& head, float dt);
    Pose getPanelPose(const PanelPlace& place);
    // With its middle somewhere the player chose, facing their head
    PanelPlace setPanel(const PanelPlace& place, const Pose& head, Vector3 middle);
    // In front of the player again, about as near and as high as they had it
    PanelPlace returnPanel(const PanelPlace& place, const Pose& head);
    // How wide the panel is after two hands that held it moved apart or together. It grows by just as much as they moved.
    float stretchPanel(float width, float apartBefore, float apart);
    // In metres, for a picture of this many pixels
    Vector2 getPanelSize(float width, float height);

    struct PanelHit
    {
        Vector2 spot{}; // From 0 to 1 across and down
        float distance = 0.0f;
    };

    // Where a hand points on the panel. False when it's pointing elsewhere.
    [[nodiscard]] bool findPanelHit(const Pose& panel, Vector2 size, const Pose& aim, PanelHit& hit);

    // What's under the panel for moving it out of the way
    enum class PanelPart
    {
        NONE,
        BAR, // Carries the panel
        HIDE
    };
    PanelPart findPanelPart(const Pose& panel, Vector2 size, const Pose& aim, float& distance);

    // What the menu button does for the panel. It always brings back a hidden one, and the game doesn't see that press.
    enum class PanelButton
    {
        SHOWS, // The game has it while the panel is there, for pausing
        TOGGLES // It hides the panel too, and the game never sees it
    };

    // The game's menus and other 2D drawing on a panel in the world, as a headset has no screen to draw them on. Either
    // hand points at it like a mouse: the trigger clicks and the stick scrolls. A bar under it appears when pointed near:
    // gripping there carries the panel, gripping with the other hand too stretches it, and the stick sends it nearer or
    // further. The trigger on the button beside the bar hides it. Games may show, hide and set it up; the rest is Game's.
    class HeadsetPanel
    {
    public:
        // Showing it again puts it in front of the player
        void setShown(bool isShown);
        [[nodiscard]] bool isShown() const { return mIsShown; }
        // Whether there's a bar for moving and hiding it
        void setMovable(bool isMovable) { mIsMovable = isMovable; }
        void setMenuButton(PanelButton button) { mMenuButton = button; }

        // Moves the panel and works out where the player points. Once per frame while the headset is shown.
        void update(const Headset& headset, float dt);
        // Nothing on it is pointed at or pressed until the next update()
        void letGo();
        // Forgets where it was, so it starts in front of the player next time
        void reset();
        void unload();

        // Everything drawn between these goes on the panel
        void beginLayer(Headset& headset);
        void endLayer(Headset& headset) const;
        // Around everything in the world, so that a panel shown by the headset itself only shows through its own hole
        void beginWorld() const;
        void endWorld() const;
        // Draws the panel, the pointer and the controllers into the view being drawn
        void draw(const Headset& headset) const;
        // Whether the eyes have a hole where the headset shows the panel by itself, so other places have to draw it behind
        [[nodiscard]] bool isApart() const { return mIsApart && mIsDrawn; }
        // Draws only the panel, for showing behind an eye's picture
        void drawBehind(const Headset& headset) const;

        // Whether the hand is on a menu or holding the panel, so its trigger, grip and stick aren't for the game
        [[nodiscard]] bool isUsing(Hand hand) const { return hand == mPointing ? mIsOnMenu || mIsHolding || mPart != PanelPart::NONE : mIsStretching; }
        // Whether the menu button is showing or hiding the panel, so it isn't for the game
        [[nodiscard]] bool isUsingMenuButton() const { return mIsMenuTaken; }

    private:
        void readMenuButton(const Headset& headset);
        void pickHand(const Headset& headset);
        // The other hand, if it's gripping while this one carries the panel
        void stretch(const Headset& headset);
        // Carries or hides the panel with the bar under it
        void useBar(const Headset& headset, float dt);
        void carry(const Headset& headset, float dt);
        // Finds where a hand points, and whether it's on the panel
        [[nodiscard]] bool point(const Headset& headset, Hand hand, PanelHit& hit) const;
        void drawPanel(const Pose& panel) const;
        // Leaves the eyes see-through where the panel is, for the headset to show it there by itself. The rest of its screen can
        // keep the opacity it has, which costs a little more.
        void cutHole(const Pose& panel, bool isRestKept) const;
        void drawCorners(const Pose& panel) const;
        // What of it is drawn this frame, for the headset
        PanelDrawn describe() const;
        [[nodiscard]] bool hasLaser() const { return mIsDrawn && (mIsOnMenu || mIsCarrying || mPart != PanelPart::NONE); }
        float getLaserLength() const { return mIsOnMenu ? mHit.distance : mReach; }
        void drawBar(const Pose& panel) const;
        void drawPointer(const Headset& headset) const;
        static void drawController(const HandController& hand);

        TargetHandle mLayer{}; // For when the headset has nowhere to draw it
        TargetHandle mDrawn{}; // What this frame's went into
        bool mStartsAtTop = false; // How that's stored
        bool mIsApart = false; // Whether the headset shows it by itself
        PanelPlace mPlace;
        Vector2 mSize{};
        PanelHit mHit;
        Hand mPointing = Hand::RIGHT;
        PanelPart mPart = PanelPart::NONE; // What the hand points at under the panel
        PanelButton mMenuButton = PanelButton::SHOWS;
        Vector3 mHeldAt{}; // The bar, as the hand carrying it sees it
        float mScale = 1.0f; // The player's own size for it, against the usual
        float mApart = -1.0f; // Metres between the hands when both took hold, or below 0
        float mWidthBefore = 0.0f; // And how wide it was
        float mReach = 0.0f; // How far the laser goes to the bar
        float mBarSeconds = 0.0f; // Left for the bar to stay in sight
        bool mIsShown = true;
        bool mIsDrawn = false; // Whether this frame has it
        bool mIsMovable = true;
        bool mIsHolding = false; // What was pressed on the bar or its button is still held
        bool mIsCarrying = false;
        bool mIsStretching = false; // The other hand has hold of it, or hasn't let go yet
        bool mIsPulled = false; // The trigger
        bool mIsGripped = false;
        bool mIsMenuDown = false;
        bool mIsMenuTaken = false;
        bool mIsPlaced = false;
        bool mIsReturning = false;
        bool mIsHit = false;
        bool mIsDown = false; // The trigger, as a mouse button
        bool mIsOnMenu = false;
    };
}
