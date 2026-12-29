#pragma once

#include <string>
#include <vector>

#include <engine/Animator.h>
#include <engine/Color.h>

#include "Component.h"
#include "Soak.h"

namespace engine
{
    class Model;
}

namespace objects
{
    // Shows a model from a file. However many objects show the same one, it's only read once.
    class Model : public Component
    {
    public:
        static constexpr const char* TYPE = "Model";

        std::string file; // Such as "assets/barn.glb"
        engine::Color tint = engine::WHITE;
        bool castsShadow = true;
        // One of the file's animations, which it does while the game plays, or none to stay as it was made. Whether it goes round
        // is kept with the file.
        std::string move;
        float moveSpeed = 1.0f;

        // Has it do another of them. One that goes round is done until the next. After one that doesn't it goes back to the usual
        // one, or stays at its end when there's none or it's to be held.
        void play(const std::string& name, bool isHeld = false);
        // The one it's doing, or empty
        const std::string& getPlaying() const { return mAnimator.getPlaying(); }
        // Whether it's at the end of one that doesn't go round
        [[nodiscard]] bool isFinished() const { return mIsDone; }
        // Such as to have it look at something, after its own onUpdate()
        engine::Animator& getAnimator() { return mAnimator; }

        // For a still picture of one, in place of what it does. The game doesn't have to play.
        void showMove(const std::string& name, float seconds);
        // Goes on with what it does, which it sees to itself unless the skeleton isn't its file's
        void animate(const engine::Skeleton& skeleton, float dt);

        void visit(Properties& values) override;
        void connect(Events& events) override;
        void onKeep(core::Snapshot& snapshot) override;
        void onPrepare(engine::Loader& loader) override;
        void onUpdate(float dt) override;
        void onSoak(float height) override;
        void onDraw(const Drawing& drawing) override;
        [[nodiscard]] bool findBox(engine::Box& box) override;
        // Exactly, as it was made, rather than with room for whatever it does
        [[nodiscard]] bool findRestingBox(engine::Box& box) const;
        engine::RayHit castRay(const engine::Ray& ray) override;

        // By name, once its file has been read
        std::vector<std::string> listMoves() const;
        // Those in all of them, or only in one
        std::vector<std::string> listMarks(const std::string& only = {}) const;

    private:
        // As it is now, or null when it has nothing to do
        const engine::Animator* pose(const engine::Skeleton& skeleton);

        engine::Animator mAnimator;
        Soak mSoak;
        std::string mAsked; // What play() was given last
        std::string mShown;
        float mShownSeconds = 0.0f;
        int mPosed = 0; // The skeleton that was posed for a still picture
        bool mIsHeld = false;
        bool mIsDone = false;
        bool mIsGoing = false;
    };
}
