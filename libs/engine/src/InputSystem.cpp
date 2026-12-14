#include "engine/InputSystem.h"
#include "engine/Input.h"
#include "engine/InterfaceEvent.h"
#include "Platform.h"

#include <algorithm>
#include <charconv>
#include <cmath>
#include <cstdio>
#include <cstring>

#include <imgui.h>
#include <raylib.h>

#include <core/EventSystem.h>

#include "core/Assert.h"

namespace engine
{
    namespace
    {
        constexpr int NINTENDO = 0x057E;
        constexpr std::size_t MAX_HELD_KEYS = 512; // Every key raylib knows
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

        core::EventSystem* pEventSystem = core::EventSystem::getInstance();
        if (pEventSystem == nullptr)
        {
            return;
        }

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
        updateKeys(*pEventSystem);
        updateMouse(*pEventSystem);
    }

    void InputSystem::updateKeys(core::EventSystem& events)
    {
        CORE_ASSERT(mHeldKeys.size() <= MAX_HELD_KEYS);
        // Releases first, so a key tapped within one frame still reports both
        for (auto it = mHeldKeys.begin(); it != mHeldKeys.end();)
        {
            if (isKeyReleased(*it) || !isKeyDown(*it))
            {
                events.fireEvent(KeyboardEvent(*it, InputAction::RELEASED));
                it = mHeldKeys.erase(it);
            }
            else
            {
                ++it;
            }
        }

        const bool imguiOwnsKeyboard = mRespectImGui && ImGui::GetCurrentContext() != nullptr && ImGui::GetIO().WantCaptureKeyboard;
        Key key = (Key)GetKeyPressed();
        for (int read = 0; read < MAX_KEYS_PER_FRAME && key != Key::NONE; read++, key = (Key)GetKeyPressed())
        {
            if (imguiOwnsKeyboard)
            {
                continue;
            }
            if (std::find(mHeldKeys.begin(), mHeldKeys.end(), key) == mHeldKeys.end())
            {
                mHeldKeys.push_back(key);
            }
            events.fireEvent(KeyboardEvent(key, InputAction::PRESSED));
        }
        CORE_ASSERT(key == Key::NONE);
    }

    void InputSystem::updateMouse(core::EventSystem& events)
    {
        if (!CORE_ASSERT(IsWindowReady()))
        {
            return;
        }
        if (mRespectImGui && ImGui::GetCurrentContext() != nullptr && ImGui::GetIO().WantCaptureMouse)
        {
            return;
        }
        const MouseButton buttons[] = { MouseButton::LEFT, MouseButton::RIGHT, MouseButton::MIDDLE };
        const Vector2 position = getMousePosition();
        for (MouseButton button : buttons)
        {
            if (isMousePressed(button))
            {
                events.fireEvent(MouseEvent(position, button, InputAction::PRESSED));
            }
            if (isMouseReleased(button))
            {
                events.fireEvent(MouseEvent(position, button, InputAction::RELEASED));
            }
        }
    }

    void InputSystem::updateGamepads()
    {
        if (!CORE_ASSERT(IsWindowReady()))
        {
            return;
        }

        core::EventSystem* pEventSystem = core::EventSystem::getInstance();
        if (!CORE_ASSERT(pEventSystem != nullptr))
        {
            return;
        }
        for (int pad = 0; pad < NUM_PADS; ++pad)
        {
            const bool connected = pad == HEADSET_PAD ? mHeadsetPad.isConnected : IsGamepadAvailable(pad);
            if (connected != mPadConnected[pad])
            {
                mPadConnected[pad] = connected;
                pEventSystem->fireEvent(GamepadConnectionEvent(pad, connected));
            }
            if (connected)
            {
                updateGamepad(pad, *pEventSystem);
            }
        }
    }

    void InputSystem::updateGamepad(int pad, core::EventSystem& events)
    {
        if (!CORE_ASSERT(pad >= 0))
        {
            return;
        }
        if (!CORE_ASSERT(isGamepadConnected(pad)))
        {
            return;
        }
        for (int number = (int)PadButton::DPAD_UP; number < NUM_PAD_BUTTONS; ++number)
        {
            const PadButton button = (PadButton)number;
            if (isGamepadButtonPressed(pad, button))
            {
                events.fireEvent(GamepadButtonEvent(pad, button, InputAction::PRESSED));
            }
            if (isGamepadButtonReleased(pad, button))
            {
                events.fireEvent(GamepadButtonEvent(pad, button, InputAction::RELEASED));
            }
        }
    }

    void InputSystem::setHeadsetPad(const HeadsetPad& pad)
    {
        mHeadsetPadBefore = mHeadsetPad;
        mHeadsetPad = pad;
    }

    bool InputSystem::isGamepadConnected(int gamepad) const
    {
        return gamepad >= 0 && gamepad < NUM_PADS && mPadConnected[gamepad];
    }

    int InputSystem::getGamepadVendor(int gamepad) const
    {
        CORE_ASSERT(gamepad >= 0);
        // SDL-style GUIDs hold the vendor in bytes 4 and 5, low byte first
        const char* pGuid = platform::gamepadGuid(gamepad);
        unsigned int low = 0;
        unsigned int high = 0;
        if (pGuid == nullptr || std::strlen(pGuid) < 12 || std::from_chars(pGuid + 8, pGuid + 10, low, 16).ptr != pGuid + 10 ||
            std::from_chars(pGuid + 10, pGuid + 12, high, 16).ptr != pGuid + 12)
        {
            return 0;
        }
        CORE_ASSERT(low <= 0xFF && high <= 0xFF);
        return (int)(low | (high << 8));
    }

    std::string InputSystem::getGamepadName(int gamepad) const
    {
        CORE_ASSERT(gamepad >= 0);
        const char* pName = GetGamepadName(gamepad);
        return pName == nullptr ? std::string() : std::string(pName);
    }

    std::string InputSystem::getGamepadGuid(int gamepad) const
    {
        const char* pGuid = platform::gamepadGuid(gamepad);
        return pGuid == nullptr ? std::string() : std::string(pGuid);
    }

    bool InputSystem::isDirectSwitchPro(int gamepad) const
    {
        if (!isGamepadConnected(gamepad) || !mSwitchPro.isLive(mNow) || getGamepadVendor(gamepad) != NINTENDO)
        {
            return false;
        }
        // The product sits after the vendor in the ID, low byte first: 0920 is the Pro Controller's 2009
        const char* pGuid = platform::gamepadGuid(gamepad);
        return pGuid != nullptr && std::strlen(pGuid) >= 20 && std::strncmp(pGuid + 16, "0920", 4) == 0;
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
        if (gamepad == HEADSET_PAD)
        {
            return mHeadsetPad.isDown(button);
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
        if (gamepad == HEADSET_PAD)
        {
            return isGamepadButtonDown(gamepad, button) && !mHeadsetPadBefore.isDown(button);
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
        if (gamepad == HEADSET_PAD)
        {
            return !isGamepadButtonDown(gamepad, button) && mHeadsetPadBefore.isDown(button);
        }
        if (isDirectSwitchPro(gamepad))
        {
            return !isGamepadButtonDown(gamepad, button) && switchProButton(mSwitchProBefore, button);
        }
        return IsGamepadButtonReleased(gamepad, (int)button);
    }

    bool InputSystem::hasGamepadLayout(int gamepad) const
    {
        return gamepad == HEADSET_PAD || isDirectSwitchPro(gamepad) || platform::hasGamepadLayout(gamepad);
    }

    InputSystem::RawButtons InputSystem::getRawButtons(int gamepad) const
    {
        return platform::rawButtons(gamepad);
    }

    InputSystem::RawAxes InputSystem::getRawAxes(int gamepad) const
    {
        return platform::rawAxes(gamepad);
    }

    InputSystem::RawHats InputSystem::getRawHats(int gamepad) const
    {
        return platform::rawHats(gamepad);
    }

    int InputSystem::getFirstGamepad() const
    {
        if (mPadConnected[HEADSET_PAD])
        {
            return HEADSET_PAD;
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
        if (gamepad == HEADSET_PAD)
        {
            position = isRight ? mHeadsetPad.rightStick : mHeadsetPad.leftStick;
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
