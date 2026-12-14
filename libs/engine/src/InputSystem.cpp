#include "engine/InputSystem.h"
#include "engine/InterfaceEvent.h"
#include "Platform.h"

#include <algorithm>
#include <charconv>
#include <cmath>
#include <cstdio>
#include <cstring>

#include <imgui.h>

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
        bool switchProButton(const SwitchProState& state, int button)
        {
            if (!CORE_ASSERT(button >= 0) || !CORE_ASSERT(button <= GAMEPAD_BUTTON_RIGHT_THUMB))
            {
                return false;
            }

            switch (button)
            {
            case GAMEPAD_BUTTON_LEFT_FACE_UP:
                return state.up;
            case GAMEPAD_BUTTON_LEFT_FACE_RIGHT:
                return state.right;
            case GAMEPAD_BUTTON_LEFT_FACE_DOWN:
                return state.down;
            case GAMEPAD_BUTTON_LEFT_FACE_LEFT:
                return state.left;
            case GAMEPAD_BUTTON_RIGHT_FACE_UP:
                return state.x;
            case GAMEPAD_BUTTON_RIGHT_FACE_RIGHT:
                return state.a;
            case GAMEPAD_BUTTON_RIGHT_FACE_DOWN:
                return state.b;
            case GAMEPAD_BUTTON_RIGHT_FACE_LEFT:
                return state.y;
            case GAMEPAD_BUTTON_LEFT_TRIGGER_1:
                return state.l;
            case GAMEPAD_BUTTON_LEFT_TRIGGER_2:
                return state.zl;
            case GAMEPAD_BUTTON_RIGHT_TRIGGER_1:
                return state.r;
            case GAMEPAD_BUTTON_RIGHT_TRIGGER_2:
                return state.zr;
            case GAMEPAD_BUTTON_MIDDLE_LEFT:
                return state.minus;
            case GAMEPAD_BUTTON_MIDDLE:
                return state.home;
            case GAMEPAD_BUTTON_MIDDLE_RIGHT:
                return state.plus;
            case GAMEPAD_BUTTON_LEFT_THUMB:
                return state.leftStick;
            case GAMEPAD_BUTTON_RIGHT_THUMB:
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
            if (IsKeyReleased(*it) || !IsKeyDown(*it))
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
        int key = GetKeyPressed();
        for (int read = 0; read < MAX_KEYS_PER_FRAME && key != KEY_NULL; read++, key = GetKeyPressed())
        {
            if (imguiOwnsKeyboard)
            {
                continue;
            }
            const KeyboardKey pressed = static_cast<KeyboardKey>(key);
            if (std::find(mHeldKeys.begin(), mHeldKeys.end(), pressed) == mHeldKeys.end())
            {
                mHeldKeys.push_back(pressed);
            }
            events.fireEvent(KeyboardEvent(pressed, InputAction::PRESSED));
        }
        CORE_ASSERT(key == KEY_NULL);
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
        const MouseButton buttons[] = { MOUSE_BUTTON_LEFT, MOUSE_BUTTON_RIGHT, MOUSE_BUTTON_MIDDLE };
        const Vector2 position = GetMousePosition();
        for (MouseButton button : buttons)
        {
            if (IsMouseButtonPressed(button))
            {
                events.fireEvent(MouseEvent(position, button, InputAction::PRESSED));
            }
            if (IsMouseButtonReleased(button))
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
        for (int button = GAMEPAD_BUTTON_LEFT_FACE_UP; button <= GAMEPAD_BUTTON_RIGHT_THUMB; ++button)
        {
            const GamepadButton padButton = static_cast<GamepadButton>(button);
            if (isGamepadButtonPressed(pad, button))
            {
                events.fireEvent(GamepadButtonEvent(pad, padButton, InputAction::PRESSED));
            }
            if (isGamepadButtonReleased(pad, button))
            {
                events.fireEvent(GamepadButtonEvent(pad, padButton, InputAction::RELEASED));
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

    bool InputSystem::isGamepadButtonDown(int gamepad, int button) const
    {
        if (!CORE_ASSERT(gamepad >= -1))
        {
            return false;
        }
        if (!CORE_ASSERT(button >= 0))
        {
            return false;
        }
        if (gamepad == HEADSET_PAD)
        {
            return button < HeadsetPad::NUM_BUTTONS && mHeadsetPad.buttons[(std::size_t)button];
        }
        if (isDirectSwitchPro(gamepad))
        {
            return switchProButton(mSwitchPro.getState(), button);
        }
        return IsGamepadButtonDown(gamepad, button);
    }

    bool InputSystem::isGamepadButtonPressed(int gamepad, int button) const
    {
        if (!CORE_ASSERT(gamepad >= -1))
        {
            return false;
        }
        if (!CORE_ASSERT(button >= 0))
        {
            return false;
        }
        if (gamepad == HEADSET_PAD)
        {
            return isGamepadButtonDown(gamepad, button) && !mHeadsetPadBefore.buttons[(std::size_t)button];
        }
        if (isDirectSwitchPro(gamepad))
        {
            return switchProButton(mSwitchPro.getState(), button) && !switchProButton(mSwitchProBefore, button);
        }
        return IsGamepadButtonPressed(gamepad, button);
    }

    bool InputSystem::isGamepadButtonReleased(int gamepad, int button) const
    {
        if (!CORE_ASSERT(gamepad >= 0) || !CORE_ASSERT(button >= 0 && button < HeadsetPad::NUM_BUTTONS))
        {
            return false;
        }
        if (gamepad == HEADSET_PAD)
        {
            return !isGamepadButtonDown(gamepad, button) && mHeadsetPadBefore.buttons[(std::size_t)button];
        }
        if (isDirectSwitchPro(gamepad))
        {
            return !isGamepadButtonDown(gamepad, button) && switchProButton(mSwitchProBefore, button);
        }
        return IsGamepadButtonReleased(gamepad, button);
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
