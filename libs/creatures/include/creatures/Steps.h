#pragma once

#include <span>
#include <vector>

#include "Style.h"

namespace creatures
{
    // Which foot steps when, for any number of legs. It knows nothing of where the feet are, so it suits 2D creatures too.
    // Every leg keeps its own time, and each is drawn towards where the gait wants it, so a change of gait, a lost leg or a
    // foot that had to hurry sorts itself out over the next few steps.
    class Steps
    {
    public:
        struct Leg
        {
            int pair = 0; // Counted from the back
            int side = 0; // 1 for left, -1 for right and 0 for one in the middle
            bool isWalking = true; // Not while it's busy with something else
            float hurt = 0.0f; // From 0 to 1

            bool isUp = false;
            float part = 0.5f; // How far it is through its time in the air, or its time on the ground
            float start = 0.0f; // When it comes down, as a share of a whole step
        };

        Steps() = default;
        Steps(const Style& style, std::vector<Leg> legs, float hipHeight, float gravity);

        // How fast the fastest leg has to go, and how far it can go in one step, in metres
        void update(float speed, float longestStep, float dt);

        std::span<const Leg> getLegs() const { return mLegs; }
        // Busy legs are left out, and the others share the steps between them
        void setWalking(int leg, bool isWalking);
        // A hurt leg limps: it's on the ground for less of each step, and pushes less
        void setHurt(int leg, float hurt);
        // Off the ground now, whether or not it's time, such as when it can't stretch any further
        void lift(int leg);
        // Down again before it was expected
        void land(int leg);
        // All of them on the ground, such as after a jump
        void landAll();
        // Straight back into its stride, with the first of the front legs coming down and the others on their way
        void landRunning();

        [[nodiscard]] bool isMoving() const { return mIsMoving; }
        // The gait being used, changing smoothly from one to the next. Its name is the one it's changing to.
        const Gait& getGait() const { return mNow; }
        int getGaitNumber() const { return mGait; }
        // How much of a step a foot is on the ground for
        float getGroundShare() const { return mGroundSeconds / (mGroundSeconds + mAirSeconds); }
        float getGroundSeconds() const { return mGroundSeconds; }
        float getAirSeconds() const { return mAirSeconds; }
        // The same for one leg, which is only different when it's hurt
        float getGroundShare(const Leg& leg) const { return getGroundShare() * (1.0f - SPARED * leg.hurt); }
        float getGroundSeconds(int leg) const;
        float getAirSeconds(int leg) const;
        // How far through a whole step they are together, from 0 to 1
        float getPhase() const { return mPhase; }
        // Speed for the size of the legs, which styles go by
        float getRelativeSpeed() const { return mRelativeSpeed; }
        // Standing still is 0 and walking on is 1, with everything between when starting and stopping
        float getLiveliness() const { return mLiveliness; }
        int countWalking() const;
        // How far the body is above its middle height, in metres. Each foot pushes while it's down, and in between it falls.
        float getRise() const { return mRise; }
        // From 0 for a walk to 1 for a run, which has times with no foot down
        float getSpring() const;

    private:
        static constexpr float SPARED = 0.5f; // Of its time on the ground that a leg loses when it's as hurt as can be

        void pickTimes(float speed, float longestStep);
        void placeStarts();
        void setOff();
        void blendGait(float dt);
        void advance(Leg& leg, float dt) const;
        void updateRise(float dt);
        float findRise() const;
        // Where in a whole step a leg should be
        float findWanted(const Leg& leg, float phase) const;

        Style mStyle;
        std::vector<Leg> mLegs;
        Gait mNow;
        int mGait = 0;
        int mPairs = 0;
        float mHeight = 1.0f;
        float mGravity = 9.81f;
        float mRelativeSpeed = 0.0f;
        float mGroundSeconds = 0.5f;
        float mAirSeconds = 0.25f;
        float mPhase = 0.0f;
        float mLiveliness = 0.0f;
        float mRise = 0.0f;
        float mRiseLeft = 0.0f; // Of how it was before a change of gait, fading away
        bool mIsMoving = false;
    };
}
