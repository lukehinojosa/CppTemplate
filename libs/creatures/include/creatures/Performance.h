#pragma once

#include <span>
#include <string_view>
#include <vector>

#include <engine/Math.h>
#include <engine/Skeleton.h>

#include "Moves.h"
#include "Steps.h"

namespace creatures
{
    // Picks a creature's pose out of its Moves: the right part of the right step for each leg, standing when it isn't going
    // anywhere, and whatever it's acting out over the top. It knows nothing of the ground.
    class Performance
    {
    public:
        // Which of the creature's bones belong to a leg
        struct Leg
        {
            std::string paw; // Its name in Moves
            std::string otherPaw; // The one across from it
            int firstBone = 0;
            int bones = 0;
        };

        Performance() = default;
        // The moves have to outlive this. The beat is how many seconds suit the creature's size.
        Performance(const Moves& moves, const engine::Skeleton& skeleton, std::span<const Leg> legs, float hipHeight, float beat, float gravity);

        void update(const Steps& steps, float dt);

        // Anything but a step. Mirrored swaps left and right.
        [[nodiscard]] bool act(int move, bool isMirrored);
        // Carries on to the end from what it's holding, or fades out
        void letGo() { mIsLettingGo = true; }
        void fadeOut() { mIsFading = true; }
        void stop() { mAct = -1; }
        [[nodiscard]] bool isActing() const { return mAct >= 0; }
        [[nodiscard]] bool isActing(int move) const { return mAct == move && move >= 0; }
        [[nodiscard]] bool isFading() const { return mIsFading; }
        const Moves::Move* getAct() const { return mAct >= 0 ? &mpMoves->get(mAct) : nullptr; }
        // In the movement's own seconds. Setting it takes the place of running on by itself this frame.
        float getSeconds() const { return mSeconds; }
        void setSeconds(float seconds);
        // Whether it came to something in the act this frame, such as a hit
        [[nodiscard]] bool hasReached(float seconds) const { return mBefore < seconds && mSeconds >= seconds; }
        // How much faster its size makes it go than the one the moves were made for
        float getPace() const { return mPace; }

        // The pose: how each bone has turned from the one it hangs on
        engine::Quaternion getTurn(int bone) const;
        // Of the middle of the back, in hip heights
        engine::Vector3 getPlace() const { return mPlace; }
        // Standing still or stepping, and how big the steps are next to those in the movement
        float getStride() const { return mStride; }

        // A paw's part in the act
        [[nodiscard]] bool isPawActing(int leg) const;
        PawPlace getActPaw(int leg, float seconds) const;
        // A paw on its way through the air in a step, at a part of it from 0 to 1
        float getAlong(int leg, float part) const;
        float getLift(int leg, float part) const; // In hip heights
        float getHighest(int leg) const;
        // How far ahead of where it stands the middle of a paw's time on the ground is, in hip heights
        float getMiddle(int leg) const;
        float getHeel(int leg, bool isUp, float part) const;

    private:
        struct Source
        {
            int bone = -1;
            int other = -1; // Across from it
            int leg = -1;
        };

        void pickGait(const Steps& steps);
        void advance(float dt);
        // A leg that's taken off its stride, or put back on it, is suddenly somewhere else in its step
        void findBreaks(const Steps& steps, float dt);
        float findStepPart(int leg, bool isUp, float part) const;
        engine::Vector3 findBase(std::size_t bone, const Steps& steps) const;
        engine::Vector3 findAct(std::size_t bone, float seconds) const;
        engine::Vector3 mixAct(std::size_t bone, float share) const;
        int findPaw(int leg) const { return mPaws[(std::size_t)leg].bone; }

        const Moves* mpMoves = nullptr;
        std::vector<Source> mSources; // For each of the creature's bones
        std::vector<Source> mPaws;
        std::vector<float> mParts; // Where each leg was in its step, from 0 to 1
        std::vector<bool> mIsBroken; // And whether it just jumped from there
        std::vector<float> mStepping; // How much each leg is stepping rather than standing
        std::vector<engine::Vector3> mBends;
        std::vector<engine::Vector3> mLeft; // Of the gait before, which fades away
        std::vector<engine::Vector3> mLeftSpeeds;
        engine::Vector3 mPlace{};
        engine::Vector3 mBasePlace{};
        engine::Vector3 mLeftPlace{};
        std::vector<engine::Vector3> mBases; // Before acting
        std::vector<engine::Vector3> mBaseSpeeds;
        int mIdle = -1;
        int mGait = -1;
        float mPace = 1.0f;
        float mBeat = 0.3f;
        float mHeight = 1.0f;
        float mStride = 1.0f;
        float mIdleSeconds = 0.0f;
        float mLively = 0.0f;

        int mAct = -1;
        bool mIsMirrored = false;
        bool mIsLettingGo = false;
        bool mIsFading = false;
        bool mIsTimed = false; // By someone else this frame
        float mSeconds = 0.0f;
        float mBefore = 0.0f;
        float mWeight = 0.0f;
    };
}
