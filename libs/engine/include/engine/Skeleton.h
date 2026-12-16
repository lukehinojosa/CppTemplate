#pragma once

#include <cstddef>
#include <span>
#include <string>
#include <string_view>
#include <vector>

#include "Math.h"

namespace engine
{
    // Where a bone is, either in the whole model or counted from the bone it hangs on
    struct BonePlace
    {
        Vector3 position{};
        Quaternion turn = { 0.0f, 0.0f, 0.0f, 1.0f };
        Vector3 scale = { 1.0f, 1.0f, 1.0f };
    };

    // The bones inside a model and the animations that move them. A Model loads its own, and an Animator plays them, so
    // games seldom need this directly. Nothing here needs a window.
    class Skeleton
    {
    public:
        // The parent is a bone added before it, or -1. The place is where it is in the model before anything moves.
        // Gives the bone's number, or -1 if the parent isn't there.
        int addBone(const std::string& name, int parent, const BonePlace& inModel);
        // For each frame in turn, every bone's place in the model. Add the bones first. Gives the animation's number, or
        // -1 if the frames aren't whole.
        int addAnimation(const std::string& name, float framesPerSecond, std::span<const BonePlace> inModel);

        int getBoneCount() const { return (int)mBones.size(); }
        int getParent(int bone) const { return mBones[(std::size_t)bone].parent; }
        int getAnimationCount() const { return (int)mAnimations.size(); }
        const std::string& getAnimationName(int animation) const;
        float getSeconds(int animation) const;
        // -1 when there's none by that name
        int findBone(std::string_view name) const;
        int findAnimation(std::string_view name) const;

        // These all work on one place for each bone. This gives where an animation has them at a moment, each counted
        // from the bone it hangs on.
        void getPose(int animation, float seconds, std::span<BonePlace> pose) const;
        void getRestPose(std::span<BonePlace> pose) const;
        // Changes a pose into where each bone is in the model
        void placeInModel(std::span<BonePlace> pose) const;
        // From those, how each bone moves the parts of the model around it
        void getMoves(std::span<const BonePlace> inModel, std::span<Matrix> moves) const;

    private:
        struct Bone
        {
            std::string name;
            int parent = -1;
            BonePlace rest;
            BonePlace restInModel;
            Matrix undoRest{};
        };

        struct Animation
        {
            std::string name;
            float framesPerSecond = 60.0f;
            std::size_t frames = 0;
            std::vector<BonePlace> places; // A frame at a time
        };

        [[nodiscard]] bool isPose(std::size_t size) const { return size == mBones.size(); }

        std::vector<Bone> mBones;
        std::vector<Animation> mAnimations;
    };

    // Somewhere between the two, from 0 to 1
    BonePlace mix(const BonePlace& from, const BonePlace& to, float amount);
    Matrix toMatrix(const BonePlace& place);
}
