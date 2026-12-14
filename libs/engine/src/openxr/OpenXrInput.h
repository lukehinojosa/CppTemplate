#pragma once

#include <array>

#include <openxr/openxr.h>

#include "OpenXrSession.h"
#include "engine/Headset.h"

namespace engine::openxr
{
    // The two controllers. OpenXR works by naming what the game wants and suggesting a button for it on each kind.
    class OpenXrInput
    {
    public:
        using Hands = std::array<HandController, Headset::NUM_HANDS>;

        enum class Use
        {
            GRIP,
            AIM,
            TRIGGER,
            SQUEEZE,
            STICK,
            LOWER_BUTTON,
            UPPER_BUTTON,
            STICK_BUTTON,
            MENU_BUTTON,
            RUMBLE
        };
        static constexpr std::size_t NUM_USES = (std::size_t)Use::RUMBLE + 1;

        [[nodiscard]] bool start(const OpenXrSession& session);
        void read(const OpenXrSession& session, Hands& hands) const;
        void rumble(const OpenXrSession& session, Hand hand, float strength, float seconds) const;

    private:
        [[nodiscard]] bool createActions(XrInstance instance);
        [[nodiscard]] bool createSpaces(const OpenXrSession& session);
        void suggestControls(XrInstance instance) const;
        void readHand(const OpenXrSession& session, std::size_t hand, HandController& controller) const;

        XrAction actionFor(Use use) const { return mActions[(std::size_t)use]; }
        XrActionStateGetInfo askAbout(Use use, std::size_t hand) const;
        float readAmount(XrSession session, Use use, std::size_t hand) const;
        [[nodiscard]] bool readButton(XrSession session, Use use, std::size_t hand) const;
        Vector2 readStick(XrSession session, std::size_t hand) const;

        XrActionSet mActionSet = XR_NULL_HANDLE; // All of these go with the instance
        std::array<XrAction, NUM_USES> mActions{};
        std::array<XrPath, Headset::NUM_HANDS> mHandPaths{};
        std::array<XrSpace, Headset::NUM_HANDS> mGripSpaces{};
        std::array<XrSpace, Headset::NUM_HANDS> mAimSpaces{};
    };
}
