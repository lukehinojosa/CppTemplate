#pragma once

#include <functional>
#include <string>
#include <vector>

#include "Math.h"
#include "Picking.h"

namespace core
{
    class Snapshot;
}

namespace cyclone
{
    class World;
    struct QueryFilter;
}

namespace engine
{
    class Animator;
    class Skeleton;

    struct FootSettings
    {
        float reach = 0.45f; // How far above and below the character ground is looked for, in metres
        float steepest = 40.0f; // The most a foot tilts, in degrees
        float liftToFree = 0.12f; // How far a foot is off the ground in the animation before it no longer tilts to it
        Vector3 kneesTowards = { 0.0f, 0.0f, 1.0f }; // In the model
        // A foot on the ground stays where it came down, until the animation has taken it this far away, in metres. It hides
        // how animations never quite match the speed. 0 lets them slide.
        float holdWithin = 0.2f;
        float holdBelow = 0.03f; // How far off the ground a foot is in the animation before it's let go, in metres
    };

    // Sets a character's feet on the ground there really is, such as stairs, slopes and rocks, instead of the flat one they
    // were animated on. It lowers the hips so the lower foot gets there, and tilts the feet.
    class Feet
    {
    public:
        // Where they are, but not their settings, to be put back as it was
        void keep(core::Snapshot& snapshot);

        // Finds the ground on the way from one place to another, in the world
        using FindGround = std::function<RayHit(Vector3 from, Vector3 to)>;

        Feet() = default;
        // The bones at the ankles, each with a leg of two bones above it
        Feet(const Skeleton& skeleton, const std::vector<std::string>& ankles, const FootSettings& settings = {});

        // Every frame after the animator's update(). The transform is the one the model is drawn with, at the height the
        // character stands at.
        void update(Animator& animator, const Matrix& transform, const FindGround& findGround, float dt);
        void update(Animator& animator, const Matrix& transform, const cyclone::World& world, const cyclone::QueryFilter& filter, float dt);

        // Not while jumping or swimming. It eases in and out.
        void setOn(bool isOn) { mIsOn = isOn; }

    private:
        struct Foot
        {
            std::string name;
            int bone = -1;
            float restHeight = 0.0f; // Of the ankle, in the model
            float height = 0.0f; // Of the ground, above where the character stands
            Vector3 normal = { 0.0f, 1.0f, 0.0f }; // In the model
            Vector3 held{}; // Where it came down, in the world
            Vector3 aside{}; // How far that is from where the animation has it
            bool isHeld = false;

            void keep(core::Snapshot& snapshot);
        };

        void findBones(const Skeleton& skeleton);
        void feel(Foot& foot, const Animator& animator, const Matrix& transform, const FindGround& findGround, float dt) const;
        void hold(Foot& foot, Vector3 animated, const Matrix& transform, float dt) const;
        void plant(const Foot& foot, Animator& animator, Vector3 animated, const Matrix& transform) const;

        FootSettings mSettings;
        std::vector<Foot> mFeet;
        std::vector<Vector3> mAnimated; // Where each foot was before any of this
        int mHips = -1;
        int mSkeletonId = 0;
        float mDrop = 0.0f;
        float mStrength = 0.0f;
        bool mIsOn = true;
    };
}
