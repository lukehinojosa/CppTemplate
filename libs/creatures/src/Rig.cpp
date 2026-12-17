#include "creatures/Rig.h"

#include <algorithm>
#include <cmath>

#include <engine/Tools.h>

#include "core/Assert.h"

using engine::BonePlace;
using engine::Vector3;

namespace creatures
{
    namespace
    {
        constexpr float THICKNESS = 0.15f; // Of each length, as bones don't say how thick they are
    }

    Rig::Rig(const engine::Skeleton& skeleton, const RigNames& names) : mpSkeleton(&skeleton), mScale(names.scale)
    {
        CORE_ASSERT(names.scale > 0.0f);
        CORE_ASSERT(names.spine.size() >= 2);
        mDesign.name = "rig";
        mDesign.style = names.style;
        mPlaces.resize((std::size_t)skeleton.getBoneCount());
        mIsMoved.resize(mPlaces.size());
        mIsWhole = addSpine(names);
        for (const RigNames::Limb& limb : names.limbs)
        {
            mIsWhole = addLimb(limb) && mIsWhole;
        }
        const core::Result<bool> checked = mDesign.check();
        if (!checked)
        {
            engine::logWarning("RIG: this can't be a creature, as %s", checked.getError().c_str());
            mIsWhole = false;
        }
    }

    bool Rig::addSpine(const RigNames& names)
    {
        for (const std::string& name : names.spine)
        {
            const int bone = mpSkeleton->findBone(name);
            if (bone < 0)
            {
                engine::logWarning("RIG: the model has no bone called %s", name.c_str());
                return false;
            }
            const Vector3 place = mpSkeleton->getRestInModel(bone).position * mScale;
            const float length = mDesign.spine.empty() ? 0.0f : distance(mDesign.spine.back().place, place);
            mDesign.spine.push_back({ place, std::max(length * THICKNESS * 2.0f, 0.001f) });
            mBones.push_back(bone);
        }
        // The last point is only the end of the length before it
        mBones.pop_back();
        CORE_ASSERT(mDesign.spine.size() == names.spine.size());
        CORE_ASSERT(mBones.size() + 1 == mDesign.spine.size());
        return true;
    }

    bool Rig::addLimb(const RigNames::Limb& names)
    {
        const int first = mpSkeleton->findBone(names.first);
        int bone = mpSkeleton->findBone(names.last);
        std::vector<int> chain;
        for (int i = 0; i < mpSkeleton->getBoneCount() && bone >= 0; i++)
        {
            chain.insert(chain.begin(), bone);
            bone = bone == first ? -1 : mpSkeleton->getParent(bone);
        }
        if (chain.size() < 2 || chain.front() != first || mDesign.spine.empty())
        {
            engine::logWarning("RIG: there's no limb from %s to %s", names.first.c_str(), names.last.c_str());
            return false;
        }
        LimbDesign limb;
        limb.name = names.first;
        limb.kind = names.kind;
        limb.hip = names.hip;
        limb.foot = names.foot * mScale;
        limb.isMirrored = false;
        for (const int joint : chain)
        {
            const Vector3 place = mpSkeleton->getRestInModel(joint).position * mScale;
            limb.radii.push_back(std::max((limb.joints.empty() ? 0.0f : distance(limb.joints.back(), place)) * THICKNESS, 0.001f));
            limb.joints.push_back(place);
        }
        limb.radii.front() = limb.radii[1];
        for (std::size_t i = 0; i < mDesign.spine.size(); i++)
        {
            const float best = distance(mDesign.spine[(std::size_t)limb.spinePoint].place, limb.joints.front());
            limb.spinePoint = distance(mDesign.spine[i].place, limb.joints.front()) < best ? (int)i : limb.spinePoint;
        }
        mBones.insert(mBones.end(), chain.begin(), chain.begin() + (std::ptrdiff_t)limb.countBones());
        mDesign.limbs.push_back(limb);
        CORE_ASSERT(limb.joints.size() == limb.radii.size());
        CORE_ASSERT(mBones.size() <= mPlaces.size());
        return true;
    }

    engine::Matrix Rig::getTransform(const Creature& creature) const
    {
        return engine::makeScale({ mScale, mScale, mScale }) * creature.getTransform();
    }

    void Rig::apply(const Creature& creature, engine::Animator& animator, float switchSeconds)
    {
        const std::span<const BonePlace> places = creature.getPlaces();
        if (!CORE_ASSERT(mIsWhole) || !CORE_ASSERT(places.size() == mBones.size() && animator.getSkeleton() == mpSkeleton))
        {
            return;
        }
        std::fill(mIsMoved.begin(), mIsMoved.end(), false);
        for (std::size_t i = 0; i < places.size(); i++)
        {
            const std::size_t bone = (std::size_t)mBones[i];
            const BonePlace& rest = mpSkeleton->getRestInModel(mBones[i]);
            mPlaces[bone] = { places[i].position / mScale, engine::normalize(places[i].turn * rest.turn), rest.scale };
            mIsMoved[bone] = true;
        }
        // The rest stay where they are on the bone they hang on
        for (std::size_t i = 0; i < mPlaces.size(); i++)
        {
            const int parent = mpSkeleton->getParent((int)i);
            const BonePlace& rest = mpSkeleton->getRestInModel((int)i);
            if (mIsMoved[i])
            {
                continue;
            }
            if (parent < 0)
            {
                // Above everything that moves, so it goes with the first of them
                const std::size_t first = (std::size_t)mBones.front();
                const engine::Quaternion turned = engine::normalize(mPlaces[first].turn * inverse(mpSkeleton->getRestInModel((int)first).turn));
                mPlaces[i] = { mPlaces[first].position + rotate(rest.position - mpSkeleton->getRestInModel((int)first).position, turned), engine::normalize(turned * rest.turn), rest.scale };
                continue;
            }
            const BonePlace& above = mPlaces[(std::size_t)parent];
            const BonePlace& aboveRest = mpSkeleton->getRestInModel(parent);
            const engine::Quaternion turned = engine::normalize(above.turn * inverse(aboveRest.turn));
            mPlaces[i] = { above.position + rotate(rest.position - aboveRest.position, turned), engine::normalize(turned * rest.turn), rest.scale };
        }
        animator.follow(mPlaces, switchSeconds);
        CORE_ASSERT(animator.isFollowing());
    }
}
