#pragma once

#include "Headset.h"
#include "TextureHandle.h"

struct ImFont;

namespace engine
{
    // Where the panel floats, in the player's own space. It stays put until the player turns or walks away from it,
    // then glides round to be in front of them again.
    struct PanelPlace
    {
        Vector3 anchor{}; // Where the player's head was
        float yaw = 0.0f; // Which way it is from there
        bool isMoving = false;
    };

    PanelPlace placePanel(const Pose& head);
    PanelPlace followHead(const PanelPlace& place, const Pose& head, float dt);
    Pose getPanelPose(const PanelPlace& place);
    // In metres, for a picture of this many pixels
    Vector2 getPanelSize(float width, float height);

    struct PanelHit
    {
        Vector2 spot{}; // From 0 to 1 across and down
        float distance = 0.0f;
    };

    // Where a hand points on the panel. False when it's pointing elsewhere.
    [[nodiscard]] bool findPanelHit(const Pose& panel, Vector2 size, const Pose& aim, PanelHit& hit);

    // The game's menus and other 2D drawing on a panel in the world, as a headset has no screen to draw them on. Either
    // hand points at it like a mouse: the trigger clicks and the stick scrolls. Game runs it.
    class HeadsetPanel
    {
    public:
        // Moves the panel and works out where the player points. Once per frame while the headset is shown.
        void update(const Headset& headset, float dt);
        // Forgets where it was, so it starts in front of the player next time
        void reset();
        void unload();

        // Everything drawn between these goes on the panel
        void beginLayer(Headset& headset);
        void endLayer(Headset& headset) const;
        // Around the GUI, for letters that can be read in a headset: the usual ones are made of single pixels, which
        // only look right on a screen. A font the game chose itself is kept.
        void beginGui();
        void endGui();
        // Around everything in the world, so that a panel shown by the headset itself only shows through its own hole
        void beginWorld() const;
        void endWorld() const;
        // Draws the panel, the pointer and the controllers into the view being drawn
        void draw(const Headset& headset) const;

        // Whether the hand is on a menu, so its trigger and stick aren't for the game
        [[nodiscard]] bool isUsing(Hand hand) const { return mIsOnMenu && hand == mPointing; }

    private:
        // Finds where a hand points, and whether it's on the panel
        [[nodiscard]] bool point(const Headset& headset, Hand hand, PanelHit& hit) const;
        void drawPanel(const Pose& panel) const;
        // Leaves the eyes see-through where the panel is, for the headset to show it there by itself
        void cutHole(const Pose& panel) const;
        void drawCorners(const Pose& panel) const;
        void drawPointer(const Headset& headset) const;
        static void drawController(const HandController& hand);

        TargetHandle mLayer{}; // For when the headset has nowhere to draw it
        TargetHandle mDrawn{}; // What this frame's went into
        ImFont* mpFont = nullptr; // Dear ImGui's own
        bool mIsApart = false; // Whether the headset shows it by itself
        bool mIsFontChanged = false;
        PanelPlace mPlace;
        Vector2 mSize{};
        PanelHit mHit;
        Hand mPointing = Hand::RIGHT;
        bool mIsPlaced = false;
        bool mIsHit = false;
        bool mIsDown = false; // The trigger, as a mouse button
        bool mIsOnMenu = false;
    };
}
