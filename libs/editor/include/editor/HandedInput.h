#pragma once

#include <vector>

#include <core/FixedVector.h>
#include <engine/FarInput.h>
#include <engine/HostedGame.h>
#include <engine/Touch.h>

namespace editor
{
    // One on the game's picture, somewhere else than on this computer
    struct FarFinger
    {
        int id = 0; // Never used again once it's lifted
        float x = 0.0f; // Shares of the picture's width and height, from its top left
        float y = 0.0f;
    };

    using FarFingers = core::FixedVector<FarFinger, engine::Touch::MAX_FINGERS>;

    // Keeps which fingers are down as they're told of, so that even one that was lifted before the next frame counts
    class FingerKeeper
    {
    public:
        void hear(const FarFingers& now);
        // Those that are down, and those that were since the last time
        FarFingers take();
        void clear();

    private:
        FarFingers mNow;
        FarFingers mMissed; // Lifted before anyone took them
        FarFingers mTaken;
    };

    // What's done elsewhere in one frame
    struct Handed
    {
        FarFingers fingers;
        bool isForFingers = false; // So the game is laid out for those
        engine::FarInput input; // The rest
    };

    // Something else to play from than this computer, such as a phone
    class InputSource
    {
    public:
        struct Moment
        {
            bool isPlaying = false; // Or else nothing counts, but it's asked all the same so that nothing is kept for later
            bool isMouseUsedHere = false; // This computer's own, over the game
            float dt = 0.0f;
        };

        virtual ~InputSource() = default;
        virtual void give(Handed& handed, const Moment& moment) = 0;
        // Whether whoever is there started the game, so it doesn't take this computer's mouse and keys too
        [[nodiscard]] virtual bool isInCharge() const { return false; }
    };

    // What's done there, given to the game that plays here right before each of its frames
    class HandedInput
    {
    public:
        // From now on that one is asked each frame, in place of any other. It has to be let go of before it's gone.
        void use(InputSource& source);
        // Unless another is used by now
        void letGo(const InputSource& source);
        [[nodiscard]] bool hasSource() const { return mpSource != nullptr; }
        [[nodiscard]] bool isInCharge() const { return mpSource != nullptr && mpSource->isInCharge(); }
        // Puts what's done in there, which stays where it is until the next time
        void update(engine::GameArea& area, bool isPlaying, float dt);

    private:
        void updateFingers(const engine::GameArea& area, bool isPlaying, float dt);

        InputSource* mpSource = nullptr;
        Handed mHanded;
        std::vector<engine::Touch::Contact> mContacts;
        bool mWasPrimary = false; // Before there was a source
    };
}
