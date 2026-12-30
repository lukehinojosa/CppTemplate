#pragma once

#include <cstddef>
#include <string>
#include <vector>

#include "Color.h"
#include "Math.h"
#include "Touch.h"

namespace engine
{
    // An on-screen stick for the left thumb and round buttons in the corners, built on Touch. They appear with the
    // first touch. Distances are in GUI units, and everything is sized to the screen.
    class TouchControls
    {
    public:
        enum class Stick
        {
            NONE,
            FLOATING, // Appears wherever the thumb lands on the left of the screen, and stays there until it's lifted
            FOLLOWING, // The same, but pulled along by a thumb that goes past its rim, so turning back is quick
            FIXED // Stays in its corner, leaving the rest of the screen free
        };

        enum class Corner
        {
            BOTTOM_RIGHT,
            TOP_RIGHT,
            BOTTOM_LEFT,
            TOP_LEFT
        };

        struct Button
        {
            std::string label;
            Corner corner = Corner::BOTTOM_RIGHT;
            Vector2 place{}; // How many buttons in from the corner, across and then up or down
            float size = 1.0f;
            Color color = { 230, 240, 255, 255 };

            // Worked out by update()
            Vector2 centre{};
            float radius = 0.0f;
            bool down = false;
            bool pressed = false;
            bool released = false;
        };

        explicit TouchControls(Stick stick = Stick::FLOATING) : mStick(stick) {}

        // Returns the button's number, for isDown() and the rest
        int addButton(Button button);

        // Every frame the controls are in use, after the fingers are read. The second is for the game's own screen.
        void update(Touch& touch, float width, float height);
        void update();

        // Call when a keyboard or controller is used, to hide them until the next touch
        void hide() { mVisible = false; }
        [[nodiscard]] bool isVisible() const { return mVisible; }

        // How far the stick is pushed, up to 1 in any direction. Down is +y.
        Vector2 getStick() const { return mPush; }

        [[nodiscard]] bool isDown(int button) const { return getButton(button).down; }
        [[nodiscard]] bool isPressed(int button) const { return getButton(button).pressed; }
        [[nodiscard]] bool isReleased(int button) const { return getButton(button).released; }
        const Button& getButton(int button) const;

        // In onDraw2D, after whatever the controls lie over
        void draw() const;

    private:
        void arrange(float width, float height);
        void updateButtons(const Touch& touch);
        void addZones(Touch& touch, float width, float height) const;
        void drawButton(const Button& button) const;
        void updateStick(const Touch& touch);
        int buttonAt(Vector2 position) const;

        Stick mStick;
        std::vector<Button> mButtons;
        std::vector<char> mHeld; // Which buttons a finger is on, kept so updating doesn't allocate
        bool mVisible = false;

        int mStickFinger = -1;
        Vector2 mRest{}; // Where the stick sits when it isn't held
        Vector2 mBase{};
        Vector2 mKnob{};
        Vector2 mPush{};
        float mStickRadius = 0.0f;
    };
}
