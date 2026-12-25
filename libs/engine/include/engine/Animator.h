#pragma once

#include <array>
#include <span>
#include <string>
#include <string_view>
#include <vector>

#include "AnimationLayer.h"
#include "Math.h"
#include "Playback.h"
#include "PoseSwitch.h"
#include "Skeleton.h"

namespace core
{
    class Snapshot;
}

namespace engine
{
    // Animations for moving at different speeds, such as standing, walking and running, each with how fast it was made
    // to go in metres a second. Sideways and forward both count, so there can be ones for stepping back or aside too.
    struct MoveSet
    {
        struct Part
        {
            std::string animation;
            Vector2 speed{}; // Right is +x and forward +y. At 0 it's for standing still, and takes its own time.

            void keep(core::Snapshot& snapshot);
        };

        std::string name;
        std::vector<Part> parts;

        void keep(core::Snapshot& snapshot);
    };

    // Plays an animated Model's animations by name, going smoothly from one into the next. Each character has its own, and
    // they can all share one Model, which has to outlive them.
    class Animator
    {
    public:
        static constexpr float USUAL_FADE = 0.2f;
        static constexpr int MOST_LAYERS = 4;

        Animator() = default;
        explicit Animator(const Skeleton& skeleton);

        // Nothing changes while the same one is still playing, so it can be called every frame. One that has finished
        // starts again.
        void play(const std::string& name, Playback playback = Playback::LOOP, float fadeSeconds = USUAL_FADE);
        // A blend of those nearest to how fast it's moving, with their steps kept together. Walks and runs should start
        // on the same foot. Say how fast with setMove().
        void play(const MoveSet& moves, float fadeSeconds = USUAL_FADE);
        void setMove(Vector2 speed) { mWantedMove = speed; }
        void setMove(float speed) { mWantedMove = { 0.0f, speed }; }

        // A pose the game works out for itself, such as a creature's, in place of an animation. Give where every bone is in
        // the model each frame before update(), until playing something else.
        void follow(std::span<const BonePlace> inModel, float switchSeconds = USUAL_FADE);
        [[nodiscard]] bool isFollowing() const { return mIsFollowing; }

        // One over the top of that, such as a wave while walking. Higher layers go over lower ones.
        void playOver(const std::string& name, const LayerSettings& settings = {}, int layer = 0);
        void stopOver(int layer = 0, float fadeSeconds = USUAL_FADE);
        [[nodiscard]] bool isPlayingOver(int layer = 0) const;
        void setLayerStrength(int layer, float strength);

        // Once a frame, from onUpdate()
        void update(double dt);
        // All of it but its events, to be put back as it was
        void keep(core::Snapshot& snapshot);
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
        // Whether the last update went past an event by this name, such as "footstep". See Skeleton::addEvent.
        [[nodiscard]] bool hasHappened(std::string_view event) const;
        std::span<const std::string_view> getEvents() const { return { mEvents.data(), mEvents.size() }; }

        // Where a bone is in the model, to draw something held in a hand: put this before the model's own transform.
        // Skeleton::findBone gives its number.
        Matrix getBone(int bone) const;
        BonePlace getBonePlace(int bone) const;

        // These change the pose after update() has made it, and so are called every frame. Places and directions are in
        // the model. Moving or turning a bone takes what hangs on it along.
        void moveBone(int bone, Vector3 offset);
        void turnBone(int bone, Quaternion turn);
        // Bends the two bones above this one, such as a leg's, so that it gets there or as near as it can. It keeps the
        // way it was turned. The bend goes the way it already does, or towards this when the limb is straight.
        void reach(int bone, Vector3 place, float strength = 1.0f, Vector3 bendTowards = {});
        // Turns a bone to face a place, such as a head, by no more than an angle in radians. Forward is for the model at
        // rest.
        void lookAt(int bone, Vector3 place, float most, float strength = 1.0f, Vector3 forward = { 0.0f, 0.0f, 1.0f });

        const Skeleton* getSkeleton() const { return mpSkeleton; }
        // For the engine's own files: how each bone moves the model
        std::span<const Matrix> getMoves() const { return mMoves; }
        // Every bone's place in the model. After changing any, finish.
        std::span<const BonePlace> getPlaces() const { return mInModel; }
        std::span<BonePlace> changePlaces() { return mInModel; }
        void finishPlaces();

    private:
        // One of the animations being blended
        struct Clip
        {
            int animation = -1;
            Vector2 speed{};
            float weight = 1.0f;
        };

        void start(const std::string& name, Playback playback, float fadeSeconds);
        void refit();
        void findClips();
        void weighClips(float dt);
        // Moves everything along, noting the events on the way
        void advance(float dt);
        void advanceSteps(float dt);
        void wrapTime();
        void place();
        void pose();
        void switchOver();
        void blendClips();
        void spin(int bone, Quaternion turn);
        [[nodiscard]] bool isBone(int bone) const { return bone >= 0 && bone < (int)mInModel.size(); }

        const Skeleton* mpSkeleton = nullptr;
        int mSkeletonId = 0;
        std::string mName;
        std::string mMissing; // So each name that isn't there is only reported once
        Playback mPlayback = Playback::LOOP;
        float mSpeed = 1.0f;
        float mSeconds = 0.0f;
        float mFade = 0.0f;
        float mFadeSeconds = 0.0f;
        bool mIsFinished = false;
        bool mHasStarted = false; // Anything has been played
        bool mIsFresh = false; // It hasn't moved on from its start
        bool mIsFollowing = false;
        bool mIsSwitching = false; // Something new has started since the last pose

        MoveSet mSet; // Without parts for a single animation
        std::vector<Clip> mClips;
        Vector2 mWantedMove{};
        Vector2 mMove{}; // Catches up with that smoothly
        float mStep = 0.0f; // How far through their steps the moving ones are, from 0 to 1
        std::array<AnimationLayer, MOST_LAYERS> mLayers;
        AnimationEvents mEvents;

        // One for each bone
        std::vector<BonePlace> mPose;
        std::vector<BonePlace> mOther; // While blending
        std::vector<BonePlace> mBefore; // In the last update
        std::vector<BonePlace> mGiven; // What to follow
        PoseSwitch mSwitch;
        float mBeforeSeconds = 0.0f;
        std::vector<BonePlace> mInModel;
        std::vector<Matrix> mMoves;
        std::vector<bool> mIsUnder; // While turning a bone
    };
}
