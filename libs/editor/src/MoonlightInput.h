#pragma once

#include <array>
#include <cstdint>
#include <deque>
#include <optional>
#include <string>
#include <variant>
#include <vector>

#include <moonlight/Host.h>

#include "editor/HandedInput.h"

namespace editor
{
    // The key for one as Windows numbers them, or NONE
    engine::Key findKey(int windowsKey);
    // What a US keyboard types with it, or nought
    int findLetter(engine::Key key, bool isShifted, bool isCapital);

    // Most phones turn fingers into a mouse, before it's sent
    enum class Pointing
    {
        AUTOMATIC, // A finger if it's only ever moved while it's pressed, as no hand does that with a mouse
        FINGER,
        MOUSE
    };

    // Plays the game with what's done in Moonlight: the mouse, keys, fingers, pens and controllers there. What went down and up
    // again between two frames is spread over the next ones, so the game sees all of it.
    class MoonlightInput : public InputSource
    {
    public:
        // From now on it comes from there, until that's null
        void setHost(moonlight::Host* pHost);
        void hear(std::vector<moonlight::Input> inputs);

        void give(Handed& handed, const Moment& moment) override;
        [[nodiscard]] bool isInCharge() const override { return true; }
        // Passes on what the game wants of the controllers there, once it's something else than before
        void tell(moonlight::Host& host, const engine::FarWishes& wishes);

        int countPads() const;
        std::uint32_t getHeard() const { return mHeard; }
        // Such as "mouse_places 12, buttons 4"
        std::string describeHeard() const;

        // What a mouse there is taken for
        void setPointing(Pointing pointing);
        Pointing getPointing() const { return mPointing; }
        [[nodiscard]] bool isForFingers() const { return mIsForFingers; }
        // Whether nothing there says where on the screen it points, so it can't be taken for a finger
        [[nodiscard]] bool isLost() const;

    private:
        static constexpr std::size_t MOST_PADS = engine::InputSystem::MAX_FAR_PADS;

        struct HeldKey
        {
            engine::Key key = engine::Key::NONE;
            std::uint8_t with = 0; // That aren't held themselves
            float untilRepeat = 0.0f;
        };

        struct HeldFinger
        {
            std::uint32_t theirs = 0; // Its number there, where it's used again
            FarFinger finger;
        };

        // A finger that comes as a mouse
        struct Tap
        {
            std::optional<engine::Vector2> at; // Where that is, if it said so
            int hovers = 0; // How often it moved since it was last pressed
            bool hasLeft = false;
            bool hasRight = false; // Which phones press in place of the other when a finger stays
            bool isLifting = false; // Unless that comes next
        };

        struct HeldPad
        {
            engine::FarPad pad;
            engine::Vector3 turned{}; // All that it said in this frame
            int turns = 0;
            float quiet = 0.0f; // Seconds since it last said so
            bool isFeeling = false; // As it was last told
            engine::FarWishes::Shake shake; // The same
        };

        // Each says whether it was taken. If not, it would undo something in this frame, so it has to wait for the next one.
        [[nodiscard]] bool take(const moonlight::Input& input);
        [[nodiscard]] bool take(const moonlight::MouseMove& move);
        [[nodiscard]] bool take(const moonlight::MousePlace& place);
        [[nodiscard]] bool take(const moonlight::MouseButton& button);
        [[nodiscard]] bool take(const moonlight::MouseWheel& wheel);
        [[nodiscard]] bool take(const moonlight::KeyChange& change);
        [[nodiscard]] bool take(const moonlight::Typing& typing);
        [[nodiscard]] bool take(const moonlight::FingerChange& change);
        [[nodiscard]] bool take(const moonlight::PenChange& change);
        [[nodiscard]] bool take(const moonlight::PadChange& change);
        [[nodiscard]] bool take(const moonlight::PadArrival& arrival);
        [[nodiscard]] bool take(const moonlight::PadMotion& motion);
        [[nodiscard]] bool take(const moonlight::AllLetGo& all);

        void beginFrame(float dt);
        void letGo();
        void useMouse();
        [[nodiscard]] bool canTap() const;
        // Whether there are fingers on the screen that came as such
        [[nodiscard]] bool isTouched() const;
        void touch(moonlight::FingerChange::Kind kind);
        void endTap();
        [[nodiscard]] bool isHeld(engine::Key key) const;
        void type(engine::Key key, std::uint8_t with);
        void giveKeys(Handed& handed);
        void giveMouse(Handed& handed) const;
        void givePads(Handed& handed);

        moonlight::Host* mpHost = nullptr;
        std::deque<moonlight::Input> mWaiting;
        std::uint32_t mHeard = 0;
        std::array<std::uint32_t, std::variant_size_v<moonlight::Input>> mKinds{}; // How many of each
        bool mIsHurrying = false; // So much waits that nothing can wait for a later frame

        bool mIsForFingers = false;
        std::vector<HeldFinger> mHeldFingers;
        FingerKeeper mFingers;
        int mNextFinger = 1;

        Pointing mPointing = Pointing::AUTOMATIC;
        Tap mTap;
        bool mIsRealMouse = false;

        std::vector<HeldKey> mKeys;
        std::vector<engine::Key> mChangedKeys; // In this frame
        std::deque<int> mLetters; // That are still to be typed
        bool mIsCapital = false;

        bool mHasMouse = false; // It was the last thing used to point
        engine::FarMouse mMouse;
        std::array<bool, 3> mChangedButtons{};

        std::array<HeldPad, MOST_PADS> mPads;
        std::array<std::array<bool, engine::NUM_PAD_BUTTONS>, MOST_PADS> mChangedPads{};
    };
}
