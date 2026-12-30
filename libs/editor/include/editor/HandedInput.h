#pragma once

#include <functional>
#include <vector>

#include <core/FixedVector.h>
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

    // What's done on something else, such as a phone, given to the game that plays here right before each of its frames
    class HandedInput
    {
    public:
        using Source = std::function<FarFingers()>;

        // From now on the game is laid out for fingers, and those are asked for each frame. Null for this computer only.
        void setSource(Source source);
        [[nodiscard]] bool hasSource() const { return mSource != nullptr; }
        // Puts what's done in there. Nothing counts while the game doesn't move.
        void update(engine::GameArea& area, bool isPlaying, float dt);

    private:
        Source mSource;
        std::vector<engine::Touch::Contact> mContacts;
        bool mWasPrimary = false; // Before there was a source
    };
}
