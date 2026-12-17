#pragma once

#include <span>
#include <string>
#include <vector>

#include <engine/Animator.h>
#include <engine/Skeleton.h>

#include "Creature.h"
#include "Design.h"

namespace creatures
{
    // Which bones of a model from Blender are which parts of a creature
    struct RigNames
    {
        struct Limb
        {
            std::string first; // The bone at the hip
            std::string last; // The bone at the tip, such as a foot
            LimbKind kind = LimbKind::LEG;
            HipKind hip = HipKind::BALL;
            engine::Vector2 foot{}; // How long and how wide, for a leg that ends in one
        };

        std::vector<std::string> spine; // From the tail end to the head end, at least two
        std::vector<Limb> limbs; // One for each, left and right
        Style style;
        float scale = 1.0f; // What the model is drawn at, and so how big the creature is
    };

    // Moves a model from Blender as a creature: first a design with its bones where the model has them, and then, every frame,
    // the creature's pose put on the model. The model's own animations still work, and an Animator goes smoothly between.
    class Rig
    {
    public:
        Rig() = default;
        // The skeleton has to outlive this
        Rig(const engine::Skeleton& skeleton, const RigNames& names);

        [[nodiscard]] bool isWhole() const { return mIsWhole; } // Every bone was found
        const Design& getDesign() const { return mDesign; }

        // After the creature's update() and before the animator's. Draw the model with getTransform().
        void apply(const Creature& creature, engine::Animator& animator, float switchSeconds = engine::Animator::USUAL_FADE);
        engine::Matrix getTransform(const Creature& creature) const;

    private:
        [[nodiscard]] bool addSpine(const RigNames& names);
        [[nodiscard]] bool addLimb(const RigNames::Limb& limb);

        const engine::Skeleton* mpSkeleton = nullptr;
        Design mDesign;
        std::vector<int> mBones; // For each of the creature's bones, the model's
        std::vector<engine::BonePlace> mPlaces;
        std::vector<bool> mIsMoved;
        float mScale = 1.0f;
        bool mIsWhole = false;
    };
}
