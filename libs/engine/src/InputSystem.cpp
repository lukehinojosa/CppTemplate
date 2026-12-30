#include "engine/InputSystem.h"
#include "engine/Input.h"
#include "Platform.h"

#include <algorithm>
#include <charconv>
#include <cmath>
#include <cstdio>
#include <cstring>

#include <imgui.h>
#include <raylib.h>

#include "core/Assert.h"

namespace engine
{
    namespace
    {
        constexpr int NINTENDO = 0x057E;
        constexpr double MOTION_KEPT = 3.0; // Seconds after someone last asked for it
        constexpr int MAX_KEYS_PER_FRAME = 64; // More than raylib queues

        // raylib names buttons by position, so the bottom face button is the Switch's B and the right one its A
        bool switchProButton(const SwitchProState& state, PadButton button)
        {
            if (!CORE_ASSERT((int)button >= 0) || !CORE_ASSERT((int)button < NUM_PAD_BUTTONS))
            {
                return false;
            }

            switch (button)
            {
            case PadButton::DPAD_UP:
                return state.up;
            case PadButton::DPAD_RIGHT:
                return state.right;
            case PadButton::DPAD_DOWN:
                return state.down;
            case PadButton::DPAD_LEFT:
                return state.left;
            case PadButton::FACE_UP:
                return state.x;
            case PadButton::FACE_RIGHT:
                return state.a;
            case PadButton::FACE_DOWN:
                return state.b;
            case PadButton::FACE_LEFT:
                return state.y;
            case PadButton::LEFT_BUMPER:
                return state.l;
            case PadButton::LEFT_TRIGGER:
                return state.zl;
            case PadButton::RIGHT_BUMPER:
                return state.r;
            case PadButton::RIGHT_TRIGGER:
                return state.zr;
            case PadButton::BACK:
                return state.minus;
            case PadButton::GUIDE:
                return state.home;
            case PadButton::START:
                return state.plus;
            case PadButton::LEFT_STICK:
                return state.leftStick;
            case PadButton::RIGHT_STICK:
                return state.rightStick;
            default:
                return false;
            }
        }
    }

    void InputSystem::update()
    {
        if (!CORE_ASSERT(IsWindowReady()))
        {
            return;
        }
        startInput();

        mPresses.clear();
        mNow = GetTime();
        mSwitchProBefore = mSwitchPro.getState();
        bool nintendoConnected = false;
        for (int pad = 0; pad < MAX_PADS; ++pad)
        {
            nintendoConnected = nintendoConnected || (mPadConnected[pad] && getGamepadVendor(pad) == NINTENDO);
        }
        mSwitchPro.update(mNow, nintendoConnected);
        mSwitchProSeconds = GetTime() - mNow;
        CORE_ASSERT(mSwitchProSeconds >= 0.0);

        updateGamepads();
        updateMotion();
        readKeys();
        readMouse();
    }

    void InputSystem::readKeys()
    {
        const bool imguiOwnsKeyboard = mRespectImGui && ImGui::GetCurrentContext() != nullptr && ImGui::GetIO().WantCaptureKeyboard;
        Key key = (Key)GetKeyPressed();
        for (int read = 0; read < MAX_KEYS_PER_FRAME && key != Key::NONE; read++, key = (Key)GetKeyPressed())
        {
            if (!imguiOwnsKeyboard)
            {
                mPresses.push_back({ .kind = Press::Kind::KEY, .key = key });
            }
        }
        CORE_ASSERT(key == Key::NONE);
        CORE_ASSERT(mPresses.empty() || !imguiOwnsKeyboard || mPresses.back().kind != Press::Kind::KEY);
    }

    void InputSystem::readMouse()
    {
        CORE_ASSERT(IsWindowReady());
        if (mRespectImGui && ImGui::GetCurrentContext() != nullptr && ImGui::GetIO().WantCaptureMouse)
        {
            return;
        }
        for (const MouseButton button : { MouseButton::LEFT, MouseButton::RIGHT, MouseButton::MIDDLE })
        {
            if (isMousePressed(button))
            {
                mPresses.push_back({ .kind = Press::Kind::MOUSE, .mouseButton = button, .position = getMousePosition() });
            }
        }
    }

    void InputSystem::updateGamepads()
    {
        CORE_ASSERT(IsWindowReady());
        for (int pad = 0; pad < NUM_PADS; ++pad)
        {
            const Told* pTold = findTold(pad);
            mPadConnected[pad] = pTold != nullptr ? pTold->now.state.isConnected : IsGamepadAvailable(pad);
            if (mPadConnected[pad])
            {
                readPad(pad);
            }
        }
    }

    void InputSystem::readPad(int pad)
    {
        CORE_ASSERT(isGamepadConnected(pad));
        for (int number = (int)PadButton::DPAD_UP; number < NUM_PAD_BUTTONS; ++number)
        {
            const PadButton button = (PadButton)number;
            if (isGamepadButtonPressed(pad, button))
            {
                mPresses.push_back({ .kind = Press::Kind::PAD, .padButton = button, .pad = pad });
            }
        }
    }

    bool InputSystem::isHeld(const Press& press) const
    {
        switch (press.kind)
        {
        case Press::Kind::KEY:
            return isKeyDown(press.key);
        case Press::Kind::MOUSE:
            return isMouseDown(press.mouseButton);
        case Press::Kind::PAD:
            break;
        }
        CORE_ASSERT(press.padButton != PadButton::NONE);
        return isGamepadConnected(press.pad) && isGamepadButtonDown(press.pad, press.padButton);
    }

    const InputSystem::Told* InputSystem::findTold(int gamepad) const
    {
        CORE_ASSERT(gamepad < NUM_PADS);
        return gamepad >= HEADSET_PAD && gamepad < NUM_PADS ? &mTold[(std::size_t)(gamepad - HEADSET_PAD)] : nullptr;
    }

    void InputSystem::setHeadsetPad(const PadState& pad)
    {
        Told& told = mTold.front();
        told.before = told.now.state;
        told.now.state = pad;
    }

    void InputSystem::setFarPads(const FarPads& pads)
    {
        for (std::size_t i = 0; i < pads.size(); i++)
        {
            Told& told = mTold[i + (std::size_t)(FIRST_FAR_PAD - HEADSET_PAD)];
            told.before = told.now.state;
            told.now = pads[i];
        }
    }

    Rumble InputSystem::getFarRumble(int number) const
    {
        const Told* pTold = findTold(FIRST_FAR_PAD + number);
        const float left = pTold != nullptr ? (float)(pTold->rumbleEnd - GetTime()) : 0.0f;
        CORE_ASSERT(number >= 0 && number < MAX_FAR_PADS);
        return left > 0.0f && pTold->now.state.isConnected ? Rumble{ pTold->rumble.heavy, pTold->rumble.light, left } : Rumble{ 0.0f, 0.0f, 0.0f };
    }

    bool InputSystem::isMotionUsed() const
    {
        CORE_ASSERT(std::isfinite(mMotionEnd));
        return mNow < mMotionEnd;
    }

    bool InputSystem::canFeelMotion(int gamepad) const
    {
        const Told* pTold = findTold(gamepad);
        CORE_ASSERT(gamepad >= -1);
        return isGamepadConnected(gamepad) && (pTold != nullptr ? pTold->now.canFeelMotion : platform::hasMotion(gamepad));
    }

    PadMotion InputSystem::getMotion(int gamepad)
    {
        if (!canFeelMotion(gamepad))
        {
            return {};
        }
        mMotionEnd = mNow + MOTION_KEPT;
        if (const Told* pTold = findTold(gamepad); pTold != nullptr)
        {
            return pTold->now.motion;
        }
        CORE_ASSERT(gamepad < MAX_PADS);
        bool& isFeeling = mIsFeeling[(std::size_t)gamepad];
        if (!isFeeling)
        {
            platform::useMotion(gamepad, true);
            isFeeling = true;
        }
        return platform::readMotion(gamepad);
    }

    // So controllers don't wear their batteries out for nothing
    void InputSystem::updateMotion()
    {
        CORE_ASSERT(mNow >= 0.0);
        for (int pad = 0; pad < MAX_PADS; pad++)
        {
            bool& isFeeling = mIsFeeling[(std::size_t)pad];
            if (isFeeling && mPadConnected[pad] && !isMotionUsed())
            {
                platform::useMotion(pad, false);
            }
            isFeeling = isFeeling && mPadConnected[pad] && isMotionUsed();
        }
        CORE_ASSERT(isMotionUsed() || !mIsFeeling.front());
    }

    bool InputSystem::isGamepadConnected(int gamepad) const
    {
        return gamepad >= 0 && gamepad < NUM_PADS && mPadConnected[gamepad];
    }

    int InputSystem::getGamepadVendor(int gamepad) const
    {
        CORE_ASSERT(gamepad >= 0);
        if (const Told* pTold = findTold(gamepad); pTold != nullptr)
        {
            return pTold->now.vendor;
        }
        // SDL-style GUIDs hold the vendor in bytes 4 and 5, low byte first
        const std::string guid = platform::gamepadGuid(gamepad);
        const char* pVendor = guid.c_str() + 8;
        unsigned int low = 0;
        unsigned int high = 0;
        if (guid.size() < 12 || std::from_chars(pVendor, pVendor + 2, low, 16).ptr != pVendor + 2 ||
            std::from_chars(pVendor + 2, pVendor + 4, high, 16).ptr != pVendor + 4)
        {
            return 0;
        }
        CORE_ASSERT(low <= 0xFF && high <= 0xFF);
        return (int)(low | (high << 8));
    }

    std::string InputSystem::getGamepadName(int gamepad) const
    {
        CORE_ASSERT(gamepad >= 0);
        const char* pName = findTold(gamepad) == nullptr ? GetGamepadName(gamepad) : nullptr;
        return pName == nullptr ? std::string() : std::string(pName);
    }

    std::string InputSystem::getGamepadGuid(int gamepad) const
    {
        return findTold(gamepad) == nullptr ? platform::gamepadGuid(gamepad) : std::string();
    }

    bool InputSystem::isDirectSwitchPro(int gamepad) const
    {
        if (!isGamepadConnected(gamepad) || findTold(gamepad) != nullptr || !mSwitchPro.isLive(mNow) || getGamepadVendor(gamepad) != NINTENDO)
        {
            return false;
        }
        // The product sits after the vendor in the ID, low byte first: 0920 is the Pro Controller's 2009
        const std::string guid = platform::gamepadGuid(gamepad);
        return guid.size() >= 20 && guid.compare(16, 4, "0920") == 0;
    }

    bool InputSystem::isGamepadButtonDown(int gamepad, PadButton button) const
    {
        if (!CORE_ASSERT(gamepad >= -1))
        {
            return false;
        }
        if (!CORE_ASSERT((int)button >= 0))
        {
            return false;
        }
        if (const Told* pTold = findTold(gamepad); pTold != nullptr)
        {
            return pTold->now.state.isDown(button);
        }
        if (isDirectSwitchPro(gamepad))
        {
            return switchProButton(mSwitchPro.getState(), button);
        }
        return IsGamepadButtonDown(gamepad, (int)button);
    }

    bool InputSystem::isGamepadButtonPressed(int gamepad, PadButton button) const
    {
        if (!CORE_ASSERT(gamepad >= -1))
        {
            return false;
        }
        if (!CORE_ASSERT((int)button >= 0))
        {
            return false;
        }
        if (const Told* pTold = findTold(gamepad); pTold != nullptr)
        {
            return pTold->now.state.isDown(button) && !pTold->before.isDown(button);
        }
        if (isDirectSwitchPro(gamepad))
        {
            return switchProButton(mSwitchPro.getState(), button) && !switchProButton(mSwitchProBefore, button);
        }
        return IsGamepadButtonPressed(gamepad, (int)button);
    }

    bool InputSystem::isGamepadButtonReleased(int gamepad, PadButton button) const
    {
        if (!CORE_ASSERT(gamepad >= 0) || !CORE_ASSERT((int)button >= 0))
        {
            return false;
        }
        if (const Told* pTold = findTold(gamepad); pTold != nullptr)
        {
            return !pTold->now.state.isDown(button) && pTold->before.isDown(button);
        }
        if (isDirectSwitchPro(gamepad))
        {
            return !isGamepadButtonDown(gamepad, button) && switchProButton(mSwitchProBefore, button);
        }
        return IsGamepadButtonReleased(gamepad, (int)button);
    }

    void InputSystem::setRumbleStrength(float strength)
    {
        if (CORE_ASSERT(std::isfinite(strength)))
        {
            mRumbleStrength = std::clamp(strength, 0.0f, 1.0f);
        }
    }

    void InputSystem::rumble(int gamepad, const Rumble& rumble)
    {
        if (!CORE_ASSERT(rumble.seconds > 0.0f) || !CORE_ASSERT(std::isfinite(rumble.heavy) && std::isfinite(rumble.light)))
        {
            return;
        }
        if (mRumbleStrength <= 0.0f || !isGamepadConnected(gamepad))
        {
            return;
        }
        const Rumble wanted = { std::clamp(rumble.heavy, 0.0f, 1.0f) * mRumbleStrength, std::clamp(rumble.light, 0.0f, 1.0f) * mRumbleStrength,
                                rumble.seconds };
        if (gamepad == HEADSET_PAD)
        {
            mHeadsetRumble = wanted;
        }
        else if (gamepad >= FIRST_FAR_PAD)
        {
            Told& told = mTold[(std::size_t)(gamepad - HEADSET_PAD)];
            told.rumble = wanted;
            told.rumbleEnd = GetTime() + (double)wanted.seconds;
        }
        else if (isDirectSwitchPro(gamepad))
        {
            mSwitchPro.rumble(wanted.heavy, wanted.light, mNow + (double)wanted.seconds);
        }
        else
        {
            SetGamepadVibration(gamepad, wanted.heavy, wanted.light, wanted.seconds);
        }
    }

    Rumble InputSystem::takeHeadsetRumble()
    {
        const Rumble taken = mHeadsetRumble;
        mHeadsetRumble = { 0.0f, 0.0f, 0.0f };
        return taken;
    }

    bool InputSystem::hasGamepadLayout(int gamepad) const
    {
        return findTold(gamepad) != nullptr || isDirectSwitchPro(gamepad) || platform::hasGamepadLayout(gamepad);
    }

    InputSystem::RawButtons InputSystem::getRawButtons(int gamepad) const
    {
        return findTold(gamepad) == nullptr ? platform::rawButtons(gamepad) : RawButtons();
    }

    InputSystem::RawAxes InputSystem::getRawAxes(int gamepad) const
    {
        return findTold(gamepad) == nullptr ? platform::rawAxes(gamepad) : RawAxes();
    }

    InputSystem::RawHats InputSystem::getRawHats(int gamepad) const
    {
        return findTold(gamepad) == nullptr ? platform::rawHats(gamepad) : RawHats();
    }

    int InputSystem::getFirstGamepad() const
    {
        for (int pad = HEADSET_PAD; pad < NUM_PADS; ++pad)
        {
            if (mPadConnected[pad])
            {
                return pad;
            }
        }
        for (int pad = 0; pad < MAX_PADS; ++pad)
        {
            if (mPadConnected[pad])
            {
                return pad;
            }
        }
        return -1;
    }

    Vector2 InputSystem::getStick(int gamepad, Stick stick, float deadzone) const
    {
        if (!CORE_ASSERT(deadzone >= 0.0f) || !CORE_ASSERT(gamepad >= -1))
        {
            return Vector2();
        }
        if (!isGamepadConnected(gamepad))
        {
            return { 0.0f, 0.0f };
        }
        const bool isRight = stick == Stick::RIGHT;
        Vector2 position{};
        if (const Told* pTold = findTold(gamepad); pTold != nullptr)
        {
            position = isRight ? pTold->now.state.rightStick : pTold->now.state.leftStick;
        }
        else if (isDirectSwitchPro(gamepad))
        {
            const SwitchProState& state = mSwitchPro.getState();
            position = isRight ? Vector2{ state.rightX, -state.rightY } : Vector2{ state.leftX, -state.leftY };
        }
        else
        {
            GamepadAxis axisX = isRight ? GAMEPAD_AXIS_RIGHT_X : GAMEPAD_AXIS_LEFT_X;
            GamepadAxis axisY = isRight ? GAMEPAD_AXIS_RIGHT_Y : GAMEPAD_AXIS_LEFT_Y;
            position = Vector2{ GetGamepadAxisMovement(gamepad, axisX), GetGamepadAxisMovement(gamepad, axisY) };
        }

        float length = std::sqrt(position.x * position.x + position.y * position.y);
        if (length <= deadzone || deadzone >= 1.0f)
        {
            return { 0.0f, 0.0f };
        }
        float scaled = std::min((length - deadzone) / (1.0f - deadzone), 1.0f);
        return { position.x / length * scaled, position.y / length * scaled };
    }
}
