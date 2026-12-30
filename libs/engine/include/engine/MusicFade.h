#pragma once

#include <algorithm>

#include <core/Assert.h>

namespace engine
{
    // Eases the music down under a jingle and back up after it, and out before another track takes over
    class MusicFade
    {
    public:
        // Keeps the music quiet for this long; a shorter one never cuts a longer one off
        void duck(float seconds) { mSeconds = std::max(mSeconds, seconds); }

        // Fades out until the new track starts
        void leaveTrack(float seconds = 1.0f)
        {
            mLeaving = true;
            mTrackSpeed = 1.0f / std::max(seconds, SHORTEST);
        }
        void startTrack(float seconds = 0.0f)
        {
            mLeaving = false;
            mTrackLevel = seconds > 0.0f ? 0.0f : 1.0f;
            mTrackSpeed = 1.0f / std::max(seconds, SHORTEST);
        }
        // Back up from wherever fading out had got to
        void keepTrack() { mLeaving = false; }
        [[nodiscard]] bool isTrackOver() const { return mLeaving && mTrackLevel <= 0.0f; }

        void update(float dt, float quietLevel)
        {
            CORE_ASSERT(dt >= 0.0f);
            CORE_ASSERT(quietLevel >= 0.0f && quietLevel <= 1.0f);
            mTrackLevel = std::clamp(mTrackLevel + (mLeaving ? -dt : dt) * mTrackSpeed, 0.0f, 1.0f);
            float target = mSeconds > 0.0f ? quietLevel : 1.0f;
            mSeconds = std::max(mSeconds - dt, 0.0f);
            if (mLevel > target)
            {
                mLevel = std::max(mLevel - dt * DOWN_SPEED, target);
            }
            else
            {
                mLevel = std::min(mLevel + dt * UP_SPEED, target);
            }
        }

        float getLevel() const { return mLevel * mTrackLevel; }

    private:
        static constexpr float DOWN_SPEED = 5.0f; // Per second
        static constexpr float UP_SPEED = 0.8f;
        static constexpr float SHORTEST = 0.01f; // Seconds

        float mSeconds = 0.0f;
        float mLevel = 1.0f;
        float mTrackLevel = 1.0f;
        float mTrackSpeed = 1.0f;
        bool mLeaving = false;
    };
}
