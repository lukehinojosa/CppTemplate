#include "OpenXrInput.h"

#include <algorithm>
#include <iterator>

#include <raylib.h>

#include <core/Assert.h>
#include <core/FixedVector.h>

#include "OpenXrTools.h"

namespace engine::openxr
{
    namespace
    {
        using Use = OpenXrInput::Use;

        struct ActionInfo
        {
            Use use;
            XrActionType type;
            const char* pName;
            const char* pLabel; // What players see if their headset lets them change the controls
        };

        constexpr ActionInfo ACTIONS[] = {
            { Use::GRIP, XR_ACTION_TYPE_POSE_INPUT, "grip", "Hand" },
            { Use::AIM, XR_ACTION_TYPE_POSE_INPUT, "aim", "Pointing" },
            { Use::TRIGGER, XR_ACTION_TYPE_FLOAT_INPUT, "trigger", "Trigger" },
            { Use::SQUEEZE, XR_ACTION_TYPE_FLOAT_INPUT, "squeeze", "Squeeze" },
            { Use::STICK, XR_ACTION_TYPE_VECTOR2F_INPUT, "stick", "Stick" },
            { Use::LOWER_BUTTON, XR_ACTION_TYPE_BOOLEAN_INPUT, "lower_button", "A or X" },
            { Use::UPPER_BUTTON, XR_ACTION_TYPE_BOOLEAN_INPUT, "upper_button", "B or Y" },
            { Use::STICK_BUTTON, XR_ACTION_TYPE_BOOLEAN_INPUT, "stick_button", "Stick press" },
            { Use::MENU_BUTTON, XR_ACTION_TYPE_BOOLEAN_INPUT, "menu_button", "Menu" },
            { Use::RUMBLE, XR_ACTION_TYPE_VIBRATION_OUTPUT, "rumble", "Rumble" },
        };
        static_assert(std::size(ACTIONS) == OpenXrInput::NUM_USES);

        constexpr const char* HANDS[] = { "/user/hand/left", "/user/hand/right" };

        struct Control
        {
            Use use;
            const char* pLeft; // Null when that hand hasn't got one
            const char* pRight;
        };

        constexpr Control TOUCH[] = {
            { Use::GRIP, "/input/grip/pose", "/input/grip/pose" },
            { Use::AIM, "/input/aim/pose", "/input/aim/pose" },
            { Use::TRIGGER, "/input/trigger/value", "/input/trigger/value" },
            { Use::SQUEEZE, "/input/squeeze/value", "/input/squeeze/value" },
            { Use::STICK, "/input/thumbstick", "/input/thumbstick" },
            { Use::LOWER_BUTTON, "/input/x/click", "/input/a/click" },
            { Use::UPPER_BUTTON, "/input/y/click", "/input/b/click" },
            { Use::STICK_BUTTON, "/input/thumbstick/click", "/input/thumbstick/click" },
            { Use::MENU_BUTTON, "/input/menu/click", nullptr },
            { Use::RUMBLE, "/output/haptic", "/output/haptic" },
        };

        constexpr Control INDEX[] = {
            { Use::GRIP, "/input/grip/pose", "/input/grip/pose" },
            { Use::AIM, "/input/aim/pose", "/input/aim/pose" },
            { Use::TRIGGER, "/input/trigger/value", "/input/trigger/value" },
            { Use::SQUEEZE, "/input/squeeze/value", "/input/squeeze/value" },
            { Use::STICK, "/input/thumbstick", "/input/thumbstick" },
            { Use::LOWER_BUTTON, "/input/a/click", "/input/a/click" },
            { Use::UPPER_BUTTON, "/input/b/click", "/input/b/click" },
            { Use::STICK_BUTTON, "/input/thumbstick/click", "/input/thumbstick/click" },
            { Use::RUMBLE, "/output/haptic", "/output/haptic" },
        };

        // What every headset can pretend to have
        constexpr Control SIMPLE[] = {
            { Use::GRIP, "/input/grip/pose", "/input/grip/pose" },
            { Use::AIM, "/input/aim/pose", "/input/aim/pose" },
            { Use::TRIGGER, "/input/select/click", "/input/select/click" },
            { Use::MENU_BUTTON, "/input/menu/click", "/input/menu/click" },
            { Use::RUMBLE, "/output/haptic", "/output/haptic" },
        };

        struct Profile
        {
            const char* pPath;
            const Control* pControls;
            std::size_t numControls;
        };

        constexpr Profile PROFILES[] = {
            { "/interaction_profiles/oculus/touch_controller", TOUCH, std::size(TOUCH) },
            { "/interaction_profiles/valve/index_controller", INDEX, std::size(INDEX) },
            { "/interaction_profiles/khr/simple_controller", SIMPLE, std::size(SIMPLE) },
        };

        XrPath pathOf(XrInstance instance, const char* pText)
        {
            CORE_ASSERT(pText != nullptr);
            XrPath path = XR_NULL_PATH;
            return worked(xrStringToPath(instance, pText, &path), pText) ? path : XR_NULL_PATH;
        }
    }

    bool OpenXrInput::start(const OpenXrSession& session)
    {
        if (!CORE_ASSERT(session.getSession() != XR_NULL_HANDLE) || !CORE_ASSERT(mActionSet == XR_NULL_HANDLE))
        {
            return false;
        }
        for (std::size_t hand = 0; hand < Headset::NUM_HANDS; hand++)
        {
            mHandPaths[hand] = pathOf(session.getInstance(), HANDS[hand]);
        }
        if (!createActions(session.getInstance()))
        {
            return false;
        }
        suggestControls(session.getInstance());
        if (!createSpaces(session))
        {
            return false;
        }
        XrSessionActionSetsAttachInfo info{};
        info.type = XR_TYPE_SESSION_ACTION_SETS_ATTACH_INFO;
        info.countActionSets = 1;
        info.actionSets = &mActionSet;
        return worked(xrAttachSessionActionSets(session.getSession(), &info), "Connecting the controllers");
    }

    bool OpenXrInput::createActions(XrInstance instance)
    {
        CORE_ASSERT(instance != XR_NULL_HANDLE);
        XrActionSetCreateInfo setInfo{};
        setInfo.type = XR_TYPE_ACTION_SET_CREATE_INFO;
        copyName(setInfo.actionSetName, sizeof(setInfo.actionSetName), "game");
        copyName(setInfo.localizedActionSetName, sizeof(setInfo.localizedActionSetName), "Game");
        if (!worked(xrCreateActionSet(instance, &setInfo, &mActionSet), "Setting up the controllers"))
        {
            return false;
        }
        for (const ActionInfo& action : ACTIONS)
        {
            XrActionCreateInfo info{};
            info.type = XR_TYPE_ACTION_CREATE_INFO;
            info.actionType = action.type;
            copyName(info.actionName, sizeof(info.actionName), action.pName);
            copyName(info.localizedActionName, sizeof(info.localizedActionName), action.pLabel);
            info.countSubactionPaths = (uint32_t)mHandPaths.size();
            info.subactionPaths = mHandPaths.data();
            if (!worked(xrCreateAction(mActionSet, &info, &mActions[(std::size_t)action.use]), action.pName))
            {
                return false;
            }
        }
        CORE_ASSERT(actionFor(Use::RUMBLE) != XR_NULL_HANDLE);
        return true;
    }

    void OpenXrInput::suggestControls(XrInstance instance) const
    {
        CORE_ASSERT(instance != XR_NULL_HANDLE);
        for (const Profile& profile : PROFILES)
        {
            core::FixedVector<XrActionSuggestedBinding, NUM_USES * Headset::NUM_HANDS> bindings;
            CORE_ASSERT(profile.numControls <= NUM_USES);
            for (std::size_t i = 0; i < profile.numControls * Headset::NUM_HANDS; i++)
            {
                const Control& control = profile.pControls[i / Headset::NUM_HANDS];
                const std::size_t hand = i % Headset::NUM_HANDS;
                const char* pControl = hand == (std::size_t)Hand::LEFT ? control.pLeft : control.pRight;
                if (pControl != nullptr)
                {
                    const XrPath path = pathOf(instance, TextFormat("%s%s", HANDS[hand], pControl));
                    (void)bindings.push({ actionFor(control.use), path }); // Sized for all of them
                }
            }
            XrInteractionProfileSuggestedBinding info{};
            info.type = XR_TYPE_INTERACTION_PROFILE_SUGGESTED_BINDING;
            info.interactionProfile = pathOf(instance, profile.pPath);
            info.countSuggestedBindings = (uint32_t)bindings.size();
            info.suggestedBindings = bindings.data();
            (void)worked(xrSuggestInteractionProfileBindings(instance, &info), profile.pPath); // The others may still do
        }
    }

    bool OpenXrInput::createSpaces(const OpenXrSession& session)
    {
        bool isMade = true;
        for (std::size_t hand = 0; hand < Headset::NUM_HANDS; hand++)
        {
            CORE_ASSERT(mHandPaths[hand] != XR_NULL_PATH);
            XrActionSpaceCreateInfo info{};
            info.type = XR_TYPE_ACTION_SPACE_CREATE_INFO;
            info.subactionPath = mHandPaths[hand];
            info.poseInActionSpace = identityPose();
            info.action = actionFor(Use::GRIP);
            isMade = worked(xrCreateActionSpace(session.getSession(), &info, &mGripSpaces[hand]), "Tracking a hand") && isMade;
            info.action = actionFor(Use::AIM);
            isMade = worked(xrCreateActionSpace(session.getSession(), &info, &mAimSpaces[hand]), "Tracking a hand") && isMade;
        }
        CORE_ASSERT(!isMade || mAimSpaces[0] != XR_NULL_HANDLE);
        return isMade;
    }

    XrActionStateGetInfo OpenXrInput::askAbout(Use use, std::size_t hand) const
    {
        XrActionStateGetInfo info{};
        info.type = XR_TYPE_ACTION_STATE_GET_INFO;
        info.action = actionFor(use);
        info.subactionPath = mHandPaths[hand];
        return info;
    }

    float OpenXrInput::readAmount(XrSession session, Use use, std::size_t hand) const
    {
        CORE_ASSERT(use == Use::TRIGGER || use == Use::SQUEEZE);
        CORE_ASSERT(hand < Headset::NUM_HANDS);
        const XrActionStateGetInfo info = askAbout(use, hand);
        XrActionStateFloat state{};
        state.type = XR_TYPE_ACTION_STATE_FLOAT;
        if (!worked(xrGetActionStateFloat(session, &info, &state), "Reading a trigger") || state.isActive != XR_TRUE)
        {
            return 0.0f;
        }
        return std::clamp(state.currentState, 0.0f, 1.0f);
    }

    bool OpenXrInput::readButton(XrSession session, Use use, std::size_t hand) const
    {
        CORE_ASSERT(use >= Use::LOWER_BUTTON && use <= Use::MENU_BUTTON);
        CORE_ASSERT(hand < Headset::NUM_HANDS);
        const XrActionStateGetInfo info = askAbout(use, hand);
        XrActionStateBoolean state{};
        state.type = XR_TYPE_ACTION_STATE_BOOLEAN;
        return worked(xrGetActionStateBoolean(session, &info, &state), "Reading a button") && state.isActive == XR_TRUE &&
               state.currentState == XR_TRUE;
    }

    Vector2 OpenXrInput::readStick(XrSession session, std::size_t hand) const
    {
        CORE_ASSERT(session != XR_NULL_HANDLE);
        CORE_ASSERT(hand < Headset::NUM_HANDS);
        const XrActionStateGetInfo info = askAbout(Use::STICK, hand);
        XrActionStateVector2f state{};
        state.type = XR_TYPE_ACTION_STATE_VECTOR2F;
        if (!worked(xrGetActionStateVector2f(session, &info, &state), "Reading a stick") || state.isActive != XR_TRUE)
        {
            return {};
        }
        // OpenXR has forward as +y, while gamepads here have it as -y
        return { state.currentState.x, -state.currentState.y };
    }

    void OpenXrInput::readHand(const OpenXrSession& session, std::size_t hand, HandController& controller) const
    {
        CORE_ASSERT(hand < Headset::NUM_HANDS);
        CORE_ASSERT(!controller.isTracked);
        const XrActionStateGetInfo info = askAbout(Use::GRIP, hand);
        XrActionStatePose state{};
        state.type = XR_TYPE_ACTION_STATE_POSE;
        if (!worked(xrGetActionStatePose(session.getSession(), &info, &state), "Finding a hand") || state.isActive != XR_TRUE)
        {
            return;
        }
        if (!session.findPose(mGripSpaces[hand], controller.grip) || !session.findPose(mAimSpaces[hand], controller.aim))
        {
            return;
        }
        controller.isTracked = true;
        controller.trigger = readAmount(session.getSession(), Use::TRIGGER, hand);
        controller.squeeze = readAmount(session.getSession(), Use::SQUEEZE, hand);
        controller.stick = readStick(session.getSession(), hand);
        controller.lowerButton = readButton(session.getSession(), Use::LOWER_BUTTON, hand);
        controller.upperButton = readButton(session.getSession(), Use::UPPER_BUTTON, hand);
        controller.stickButton = readButton(session.getSession(), Use::STICK_BUTTON, hand);
        controller.menuButton = readButton(session.getSession(), Use::MENU_BUTTON, hand);
    }

    void OpenXrInput::read(const OpenXrSession& session, Hands& hands) const
    {
        CORE_ASSERT(mActionSet != XR_NULL_HANDLE);
        hands = {};
        XrActiveActionSet active{};
        active.actionSet = mActionSet;
        XrActionsSyncInfo info{};
        info.type = XR_TYPE_ACTIONS_SYNC_INFO;
        info.countActiveActionSets = 1;
        info.activeActionSets = &active;
        const XrResult result = xrSyncActions(session.getSession(), &info);
        // Out of focus means the headset's own menu is open and has the controllers
        if (!worked(result, "Reading the controllers") || result == XR_SESSION_NOT_FOCUSED)
        {
            return;
        }
        for (std::size_t hand = 0; hand < hands.size(); hand++)
        {
            readHand(session, hand, hands[hand]);
        }
    }

    void OpenXrInput::rumble(const OpenXrSession& session, Hand hand, float strength, float seconds) const
    {
        CORE_ASSERT(strength >= 0.0f && strength <= 1.0f);
        CORE_ASSERT(seconds >= 0.0f);
        XrHapticActionInfo info{};
        info.type = XR_TYPE_HAPTIC_ACTION_INFO;
        info.action = actionFor(Use::RUMBLE);
        info.subactionPath = mHandPaths[(std::size_t)hand];
        XrHapticVibration vibration{};
        vibration.type = XR_TYPE_HAPTIC_VIBRATION;
        vibration.amplitude = strength;
        vibration.duration = std::max((XrDuration)((double)seconds * 1e9), (XrDuration)1);
        vibration.frequency = XR_FREQUENCY_UNSPECIFIED;
        // A rumble that doesn't happen changes nothing in the game
        (void)worked(xrApplyHapticFeedback(session.getSession(), &info, reinterpret_cast<const XrHapticBaseHeader*>(&vibration)),
                     "Rumbling");
    }
}
