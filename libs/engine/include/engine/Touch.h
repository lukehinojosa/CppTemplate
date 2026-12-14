#pragma once

#include <string>
#include <vector>

#include <raylib.h>

#include <core/FixedVector.h>

namespace engine
{
    // Fingers as input, in GUI units. One on an on-screen control belongs to it until it lifts, so several can be held
    // at once. Anywhere else, one finger is the mouse and two pinch and slide the camera.
    class Touch
    {
    public:
        static constexpr int MAX_FINGERS = 10;

        struct Contact
        {
            int id = 0; // never reused, so a lifted finger can't be mistaken for the next one
            Vector2 position{};
        };

        struct Finger
        {
            int id = 0;
            Vector2 start{};
            Vector2 position{};
            Vector2 delta{}; // since last frame
            int zone = -1;
            double age = 0.0;
            bool spent = false; // already part of a press or a pinch, so it can't start another
            bool present = true;
        };

        struct Pointer
        {
            Vector2 position{};
            bool visible = false;
            bool down = false;
        };

        // Takes every finger on the screen this frame
        void update(const std::vector<Contact>& contacts, double dt);

        // Marks where a control is. Call every frame it's on screen; it takes fingers that land there next frame.
        void addZone(int zone, Rectangle area);

        // The finger holding a control, or null
        [[nodiscard]] const Finger* inZone(int zone) const;

        const std::vector<Finger>& getFingers() const { return mFingers; }

        // The finger standing in for the mouse. It presses a moment late, in case a second finger makes it a pinch.
        const Pointer& pointer() const { return mPointer; }

        // How far the one finger being dragged moved this frame
        Vector2 drag() const { return mDrag; }

        // How far two fingers moved together this frame
        Vector2 slide() const { return mSlide; }

        // How much further apart two fingers are than last frame; 1 when they aren't moving
        float pinch() const { return mPinch; }

        // Whether fingers are the main way to point on this device, so the GUI should be laid out for them
        [[nodiscard]] bool isPrimary() const { return mPrimary; }
        void setPrimary(bool primary) { mPrimary = primary; }

    private:
        enum class State
        {
            Idle,
            Waiting,
            Tapping,
            Pressed,
            Gesture
        };

        struct Zone
        {
            int id = 0;
            Rectangle area{};
        };

        void updateFingers(const std::vector<Contact>& contacts, double dt);
        using LooseFingers = core::FixedVector<Finger*, MAX_FINGERS>;

        void addFinger(const Contact& contact);

        // Moves the finger standing in for the mouse on to its next state
        void updatePointer(const LooseFingers& loose);
        void startPointer(const LooseFingers& loose);
        void decidePress(const LooseFingers& loose, const Finger* pFinger);
        void dragPointer(const LooseFingers& loose, const Finger* pFinger);

        std::vector<Finger> mFingers;
        std::vector<Zone> mZones;
        Pointer mPointer;
        State mState = State::Idle;
        int mPointerId = -1;
        Vector2 mDrag{};
        Vector2 mSlide{};
        float mPinch = 1.0f;
        bool mPrimary = false;
    };

    // The fingers on the game's own screen
    Touch& touch();

    // Starts listening for fingers in the browser. Must come before InitWindow, so raylib doesn't handle them as well.
    void listenForTouch();

    // Reads the fingers and moves the mouse to match. Once per frame, before anything reads input.
    void pollTouch(double dt);

    // Asks for a line of text with the device's own dialog and keyboard. False if it was cancelled or there's no browser.
    [[nodiscard]] bool askForText(const char* prompt, std::string& text);
}
