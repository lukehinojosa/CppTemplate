#pragma once

#include <span>
#include <string>
#include <vector>

#include "Math.h"
#include "Playback.h"
#include "Skeleton.h"

namespace engine
{
    // Plays an animated Model's animations by name, fading from one into the next. Each character has its own, and they
    // can all share one Model, which has to outlive them.
    class Animator
    {
    public:
        static constexpr float USUAL_FADE = 0.2f;

        Animator() = default;
        explicit Animator(const Skeleton& skeleton);

        // Nothing changes while the same one is still playing, so it can be called every frame. One that has finished
        // starts again.
        void play(const std::string& name, Playback playback = Playback::LOOP, float fadeSeconds = USUAL_FADE);
        // Once a frame, from onUpdate()
        void update(double dt);
        // 2 is twice as fast, and 0 holds still
        void setSpeed(float speed) { mSpeed = speed; }
        float getSpeed() const { return mSpeed; }
        // Moves along to a moment in what's playing
        void setTime(float seconds);
        float getTime() const { return mSeconds; }

        // Empty when nothing is
        const std::string& getPlaying() const { return mName; }
        // Only something played ONCE ever finishes
        [[nodiscard]] bool isFinished() const { return mIsFinished; }

        // Where a bone is in the model, to draw something held in a hand: put this before the model's own transform.
        // Skeleton::findBone gives its number.
        Matrix getBone(int bone) const;

        // For the engine's own files: how each bone moves the model
        std::span<const Matrix> getMoves() const { return mMoves; }

    private:
        void wrapTime();
        void place();

        const Skeleton* mpSkeleton = nullptr;
        std::string mName;
        std::string mMissing; // So each name that isn't there is only reported once
        int mAnimation = -1;
        Playback mPlayback = Playback::LOOP;
        float mSpeed = 1.0f;
        float mSeconds = 0.0f;
        float mFade = 0.0f;
        float mFadeSeconds = 0.0f;
        bool mIsFinished = false;

        // One for each bone
        std::vector<BonePlace> mPose;
        std::vector<BonePlace> mFadingFrom; // Held still while the next one takes over
        std::vector<BonePlace> mInModel;
        std::vector<Matrix> mMoves;
    };
}
