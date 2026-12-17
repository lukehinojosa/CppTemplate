#include <algorithm>
#include <cmath>

#include "core/Assert.h"
#include "creatures/Creature.h"

using engine::Quaternion;
using engine::Vector3;

// How a Creature keeps every part of itself out of what's around it
namespace creatures
{
    namespace
    {
        constexpr float MARGIN = 0.07f; // Hip heights from something where it starts to give way
        constexpr float GIVING_WAY = 7.0f; // In each beat that suits its size
        constexpr float COMING_BACK = 3.0f;
        constexpr float MOST_SWIVEL = 1.3f; // Radians
        constexpr float MOST_BELLY = 0.4f; // Of the hip height

        void give(Glide& glide, Vector3 wanted, float beat, float dt)
        {
            CORE_ASSERT(std::isfinite(dot(wanted, wanted)));
            CORE_ASSERT(beat > 0.0f);
            const bool isComingBack = dot(wanted, wanted) < dot(glide.now, glide.now);
            glide.update(wanted, (isComingBack ? COMING_BACK : GIVING_WAY) / beat, dt);
        }
    }

    void Creature::feelAround()
    {
        const bool isBothering = mCare == Care::FULL && !mDesign.style.isLong;
        const bool isAlways = mCare == Care::FULL && mDesign.style.isClinging; // It's always up against something
        const float reach = mBodyLength * 0.5f + mHeight * 1.5f;
        CORE_ASSERT(mpGround != nullptr);
        CORE_ASSERT(reach > 0.0f);
        mIsNear = isAlways || (isBothering && mWhiskers.update(*mpGround, mSpine[mSpine.size() / 2].now.position, mPlace.getUp(), reach));
    }

    Vector3 Creature::keepOut(Feeler& feeler, Vector3 core, Vector3 middle, float radius) const
    {
        // Gently at first, so that nothing jumps aside
        const float margin = MARGIN * mHeight;
        Vector3 moved{};
        CORE_ASSERT(radius > 0.0f);
        for (int i = 0; i < 2; i++)
        {
            Touch touch;
            if (!feeler.findTouch(*mpGround, core, middle + moved, radius + margin, touch))
            {
                break;
            }
            const float depth = touch.depth;
            moved += touch.normal * (depth < margin * 2.0f ? depth * depth / (margin * 4.0f) : depth - margin);
        }
        CORE_ASSERT(std::isfinite(dot(moved, moved)));
        return moved;
    }

    void Creature::clearBelly(float dt)
    {
        float needed = 0.0f;
        const Vector3 up = mPlace.getUp();
        const Vector3 core = mSpine[mSpine.size() / 2].now.position + up * (mHeight * 0.1f);
        for (std::size_t i = 0; i < mSpine.size() && mIsNear; i++)
        {
            const float radius = mDesign.spine[i].radius * std::min(mDesign.spine[i].flatness, 1.0f);
            needed = std::max(needed, dot(keepOut(mFeelers[mJoints.size() + i], core, mSpine[i].now.position, radius), up));
        }
        // It's asked for on top of how far up it already is
        give(mBelly, { 0.0f, std::min(needed, MOST_BELLY * mHeight), 0.0f }, mBeat, dt);
        for (SpineState& point : mSpine)
        {
            point.now.position += up * mBelly.now.y;
        }
        CORE_ASSERT(needed >= 0.0f);
        CORE_ASSERT(std::isfinite(mBelly.now.y));
    }

    void Creature::clearSides(const Foot& foot, engine::RayHit& hit) const
    {
        const LimbDesign& design = mLimbs[(std::size_t)foot.limb].design;
        const float radius = std::max(design.radii.back(), design.foot.y * 0.5f) * 1.3f;
        const Vector3 up = mPlace.getUp();
        const Vector3 above = hit.point + up * (radius * 1.5f);
        Touch touch;
        Feeler once;
        engine::RayHit better;
        CORE_ASSERT(hit.isHit);
        CORE_ASSERT(radius > 0.0f);
        if (once.findTouch(*mpGround, above + up * (mHeight * 0.2f), above, radius, touch) && std::abs(dot(touch.normal, up)) < 0.5f
            && probe(hit.point + flatten(touch.normal, up) * touch.depth, up, foot, better))
        {
            hit = better;
        }
        // Room for the leg too, as a rock may lean over its paw
        const float wide = *std::max_element(design.radii.end() - std::min<std::ptrdiff_t>(3, std::ssize(design.radii)), design.radii.end()) * 1.5f;
        const Vector3 core = mSpine[(std::size_t)design.spinePoint].base.position + up * (mHeight * 0.5f);
        Feeler other;
        if (other.findTouch(*mpGround, core, hit.point + up * (mHeight * 0.45f), wide, touch) && std::abs(dot(touch.normal, up)) < 0.5f
            && probe(hit.point + flatten(touch.normal, up) * touch.depth, up, foot, better))
        {
            hit = better;
        }
    }

    void Creature::clearPaw(Foot& foot, float dt)
    {
        const LimbDesign& design = mLimbs[(std::size_t)foot.limb].design;
        const float radius = std::max(design.radii.back(), design.foot.y * 0.5f);
        const Vector3 up = mPlace.getUp();
        const Vector3 middle = foot.place.position + foot.slip.now + up * (radius * 1.1f);
        Touch touch;
        CORE_ASSERT(radius > 0.0f);
        CORE_ASSERT(std::isfinite(dot(middle, middle)));
        // Seen from above, so that what's under it lifts it
        const bool isIn = mIsNear && foot.isUp && foot.feeler.findTouch(*mpGround, middle + up * (mHeight * 0.5f), middle, radius, touch);
        give(foot.dodge, isIn ? touch.normal * touch.depth : Vector3{}, mBeat, dt);
    }

    void Creature::dodgeLeg(Limb& limb, float dt)
    {
        const std::size_t first = (std::size_t)limb.firstJoint;
        const std::size_t count = limb.shape.getJointCount();
        // A shoulder blade stays where it is, as the shoulder and the elbow are on either side of any line through it
        const std::size_t still = limb.design.hasBlade() ? 1 : 0;
        const Vector3 hip = mJoints[first + still];
        const Vector3 line = mJoints[first + count - 1] - hip;
        float wanted = 0.0f;
        CORE_ASSERT(count >= 2);
        CORE_ASSERT(std::isfinite(limb.swivel.now.x));
        const Vector3 axis = length(line) > 1e-5f ? normalize(line) : mPlace.getUp();
        for (std::size_t i = still + 1; i + 1 < count && mIsNear; i++)
        {
            const Vector3 joint = mJoints[first + i];
            const Vector3 out = flatten(joint - hip, axis);
            const float far = length(out);
            if (far < mHeight * 0.03f)
            {
                continue;
            }
            const Vector3 push = keepOut(mFeelers[first + i], mJoints[first], joint, limb.design.radii[i]);
            const Vector3 round = cross(axis, out / far);
            const float aside = dot(push, round);
            const float back = std::clamp(-dot(push, out / far) / far, 0.0f, 1.6f);
            // Straight back from it, either way round will do, so it stays with the way it was going
            const float way = std::abs(aside) > mHeight * 0.01f ? aside : std::abs(limb.swivel.now.x) > 0.02f ? limb.swivel.now.x : 1.0f;
            const float angle = std::copysign(std::max(std::acos(1.0f - back), std::abs(aside) / far), way);
            wanted = std::abs(angle) > std::abs(wanted) && length(push) > 0.0f ? angle : wanted;
        }
        give(limb.swivel, { std::clamp(wanted, -MOST_SWIVEL, MOST_SWIVEL), 0.0f, 0.0f }, mBeat, dt);
        if (std::abs(limb.swivel.now.x) < 1e-4f)
        {
            return;
        }
        const Quaternion turn = engine::fromAxisAngle(axis, limb.swivel.now.x);
        for (std::size_t i = still; i + 1 < count; i++)
        {
            mJoints[first + i] = hip + rotate(mJoints[first + i] - hip, turn);
            Quaternion& bone = mTurns[(std::size_t)limb.firstBone + i];
            bone = engine::normalize(turn * bone);
        }
    }

    void Creature::dodgeHead(Limb& limb, float dt)
    {
        const std::size_t first = (std::size_t)limb.firstJoint;
        const std::size_t last = limb.design.joints.size() - 1;
        const std::size_t bones = (std::size_t)limb.firstBone;
        const Vector3 base = mJoints[first];
        const Vector3 core = mSpine[mSpine.size() / 2].now.position;
        const Vector3 head = mJoints[first + last];
        CORE_ASSERT(last >= 1);
        CORE_ASSERT(limb.design.radii.size() == last + 1);
        give(limb.dodge, mIsNear ? keepOut(mFeelers[first + last], core, head, limb.design.radii[last]) : Vector3{}, mBeat, dt);
        const Quaternion whole = length(head + limb.dodge.now - base) > 1e-4f && length(head - base) > 1e-4f ? engine::fromTo(head - base, head + limb.dodge.now - base) : engine::identity();
        for (std::size_t i = 0; i < last; i++)
        {
            mJoints[first + i + 1] = base + rotate(mJoints[first + i + 1] - base, whole);
            mTurns[bones + i] = engine::normalize(whole * mTurns[bones + i]);
        }
        if (mSnoutRadius <= 0.0f)
        {
            return;
        }
        // The nose sticks out further, and turning the head is enough for that
        const Vector3 pivot = mJoints[first + last - 1];
        const Vector3 nose = pivot + rotate(mSnout - limb.design.joints[last - 1], mTurns[bones + last - 1]);
        give(limb.snoutDodge, mIsNear ? keepOut(mNose, core, nose, mSnoutRadius) : Vector3{}, mBeat, dt);
        const Quaternion nod = engine::fromTo(nose - pivot, nose + limb.snoutDodge.now - pivot);
        mTurns[bones + last - 1] = engine::normalize(nod * mTurns[bones + last - 1]);
        mJoints[first + last] = pivot + rotate(mJoints[first + last] - pivot, nod);
        CORE_ASSERT(std::isfinite(dot(nose, nose)));
    }
}
