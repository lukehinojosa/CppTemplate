#pragma once

#include <string>

#include <array>
#include <vector>

#include <core/FixedVector.h>
#include <core/Trackable.h>

#include "HeadsetPad.h"
#include "Keys.h"
#include "Math.h"
#include "Press.h"
#include "SwitchProController.h"

namespace engine
{
    enum class Stick
    {
        LEFT,
        RIGHT
    };

    // How a controller shakes, for a moment
    struct Rumble
    {
        float heavy = 0.5f; // The slow motor, from 0 to 1, for thuds
        float light = 0.5f; // The quick one, for buzzing
        float seconds = 0.2f;
    };

    // What the player presses, and the gamepads they have. Components can also hear of presses as events; see
    // objects/InputEvents.h.
    class InputSystem : public core::Trackable
    {
    public:
        static constexpr int MAX_PADS = 4; // That plug in
        static constexpr int HEADSET_PAD = MAX_PADS; // A VR headset's controllers, numbered after those
        static constexpr int NUM_PADS = MAX_PADS + 1;
        using RawButtons = core::FixedVector<bool, 64>;
        using RawAxes = core::FixedVector<float, 16>;
        using RawHats = core::FixedVector<int, 8>;

        void update();

        // This frame's state of a VR headset's controllers, which then count as a gamepad. Set before update().
        void setHeadsetPad(const HeadsetPad& pad);

        // What was pressed since the last frame, in order. What ImGui is using, such as a text box, is left out.
        const std::vector<Press>& getPresses() const { return mPresses; }
        // Whether that's still down
        [[nodiscard]] bool isHeld(const Press& press) const;
        void setRespectImGui(bool respect) { mRespectImGui = respect; }

        [[nodiscard]] bool isGamepadConnected(int gamepad) const;

        // A VR headset's controllers if they're in use, then the lowest numbered gamepad, or -1 when there's none
        int getFirstGamepad() const;

        // The controller's USB vendor: 0x054C Sony, 0x057E Nintendo, 0x045E Microsoft. 0 when it can't be told,
        // as in the browser.
        int getGamepadVendor(int gamepad) const;

        // What the controller calls itself, such as "Xbox Controller"; empty when there is none
        std::string getGamepadName(int gamepad) const;

        // SDL's ID for the controller model, as used by its controller mappings; empty when unavailable
        std::string getGamepadGuid(int gamepad) const;

        // False for a controller with no known button layout: raylib then reads none of its buttons or sticks
        [[nodiscard]] bool hasGamepadLayout(int gamepad) const;

        // The controller's own buttons, axes and hats, numbered as it reports them, before any layout is applied.
        // Empty in the browser.
        RawButtons getRawButtons(int gamepad) const;
        RawAxes getRawAxes(int gamepad) const;
        RawHats getRawHats(int gamepad) const; // Bit flags: 1 up, 2 right, 4 down, 8 left

        // A stick's position with a radial deadzone removed, rescaled so each axis still reaches -1 and 1. Down is +y.
        Vector2 getStick(int gamepad, Stick stick, float deadzone) const;

        // Use these rather than raylib's own: a Switch Pro controller read directly is answered from that connection
        [[nodiscard]] bool isGamepadButtonDown(int gamepad, PadButton button) const;
        [[nodiscard]] bool isGamepadButtonPressed(int gamepad, PadButton button) const;
        [[nodiscard]] bool isGamepadButtonReleased(int gamepad, PadButton button) const;

        // Shakes one, if it can, in place of whatever it was doing. In VR that's both hands.
        void rumble(int gamepad, const Rumble& rumble);
        // How hard the player wants it, from 0 for never to 1. Game sets it from setting::RUMBLE.
        void setRumbleStrength(float strength);
        // What a headset's controllers were asked to do since the last time, which Game passes on
        Rumble takeHeadsetRumble();

        // Whether this gamepad is a Switch Pro controller being read directly rather than through raylib
        [[nodiscard]] bool isDirectSwitchPro(int gamepad) const;
        const SwitchProController& getSwitchPro() const { return mSwitchPro; }

        // How long the Switch Pro connection took during the last update, for profiling
        double getSwitchProSeconds() const { return mSwitchProSeconds; }

    private:
        void updateGamepads();
        void readPad(int pad);
        void readKeys();
        void readMouse();

        std::vector<Press> mPresses;
        std::array<bool, NUM_PADS> mPadConnected{};
        HeadsetPad mHeadsetPad;
        HeadsetPad mHeadsetPadBefore; // Last frame's state, for presses
        SwitchProController mSwitchPro;
        SwitchProState mSwitchProBefore; // Last frame's state, for presses
        Rumble mHeadsetRumble{ 0.0f, 0.0f, 0.0f };
        float mRumbleStrength = 1.0f;
        double mNow = 0.0;
        double mSwitchProSeconds = 0.0;
        bool mRespectImGui = true;
    };
}
