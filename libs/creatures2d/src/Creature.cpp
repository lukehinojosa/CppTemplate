#include "creatures2d/Creature.h"

#include <algorithm>
#include <cmath>
#include <numbers>

#include <core/Assert.h>

namespace creatures2d
{
    using creatures::LimbDesign;
    using creatures::LimbKind;
    using engine::Vector2;
    using engine::Vector3;

    namespace
    {
        constexpr float SPINE_BEND = 0.45f;
        constexpr float NECK_BEND = 0.5f;
        constexpr float TAIL_BEND = 0.3f;
        constexpr float WING_BEND = 0.6f;
        constexpr float FEELER_BEND = 0.2f;
        constexpr float SHORTEST_BONE = 0.4f; // Of its real length, for a bone seen nearly end on
        constexpr float FOOT_WEIGHT = 0.3f; // Of what a ball its size would weigh

        float findMass(float radius)
        {
            return std::max(radius * radius, 0.5f);
        }

        float findBend(const LimbDesign& design)
        {
            CORE_ASSERT(design.joints.size() == design.radii.size());
            CORE_ASSERT(!design.joints.empty());
            switch (design.kind)
            {
            case LimbKind::NECK:
                return NECK_BEND;
            case LimbKind::TAIL:
                return design.isMirrored ? WING_BEND : TAIL_BEND;
            case LimbKind::FEELER:
                return FEELER_BEND;
            default:
                return TAIL_BEND;
            }
        }
    }

    Creature::Creature(const creatures::Design& design, float pixelsPerMetre, Vector2 feet, float gravity, int facing)
        : mDesign(design), mScale(pixelsPerMetre), mGravity(gravity), mIsClinging(design.style.isClinging), mIsSideways(design.style.isSideways)
    {
        CORE_ASSERT(pixelsPerMetre > 0.0f && gravity > 0.0f);
        CORE_ASSERT(!design.spine.empty());
        const std::vector<LimbDesign> limbs = design.getAllLimbs();
        mPoints.reserve(design.spine.size() + limbs.size() * 8, design.spine.size() + limbs.size() * 10);
        mHipHeight = design.getHipHeight() * mScale;
        addSpine(feet);
        mLimbs.reserve(limbs.size());
        for (const LimbDesign& limb : limbs)
        {
            addLimb(limb, feet);
        }
        float steps = 0.0f;
        for (const int leg : mLegs)
        {
            steps += mLimbs[(std::size_t)leg].reach;
        }
        mLongestStep = mLegs.empty() ? mHipHeight : steps / (float)mLegs.size() * 1.1f;
        mSteps = creatures::Steps(design.style, pairLegs(), mHipHeight, mGravity);
        mRootHolds.resize((std::size_t)mSpineCount, 0);
        mRest.reserve(mPoints.points.size());
        for (const Point& point : mPoints.points)
        {
            mRest.push_back(point.at - feet);
        }
        mRestAngle = mSpineCount > 1 ? findAngle({ 1.0f, 0.0f }, mRest[(std::size_t)mSpineCount - 1] - mRest[0]) : 0.0f;
        mLastAngle = mRestAngle;
        if (facing < 0 && !mIsSideways)
        {
            turnRound();
            mTurning = 1.0f;
        }
        solveLimbs();
    }

    Vector2 Creature::flatten(Vector3 place) const
    {
        const float across = mIsSideways ? -place.x : place.z;
        return Vector2{ across, -place.y } * mScale;
    }

    int Creature::findDepth(Vector3 place) const
    {
        const float near = mIsSideways ? place.z : place.x;
        const float least = mDesign.getHipHeight() * 0.05f;
        return near > least ? 1 : near < -least ? -1 : 0;
    }

    void Creature::addSpine(Vector2 origin)
    {
        CORE_ASSERT(!mDesign.spine.empty());
        float widest = 0.0f;
        for (const creatures::SpinePoint& spine : mDesign.spine)
        {
            widest = std::max(widest, spine.radius * mScale);
        }
        const float count = (float)mDesign.spine.size();
        for (std::size_t i = 0; i < mDesign.spine.size(); i++)
        {
            const creatures::SpinePoint& spine = mDesign.spine[i];
            Point point;
            point.at = origin + flatten(spine.place);
            if (mIsSideways && count > 1.0f)
            {
                // Seen from the front its spine would all be in one place, so it's spread across its width instead
                point.at.x = origin.x + ((float)i / (count - 1.0f) - 0.5f) * widest * 1.2f;
            }
            point.radius = std::max(spine.radius * mScale, 1.0f);
            point.mass = findMass(point.radius);
            (void)mPoints.add(point); // Its number is its place in the spine
        }
        mSpineCount = (int)mPoints.points.size();
        for (int i = 1; i < mSpineCount; i++)
        {
            mPoints.link(i - 1, i, 1.0f);
        }
        for (int i = 2; i < mSpineCount; i++)
        {
            mPoints.bend(i - 2, i - 1, i, SPINE_BEND);
        }
        CORE_ASSERT(mSpineCount > 0);
    }

    void Creature::addLimb(const LimbDesign& design, Vector2 origin)
    {
        CORE_ASSERT(!design.joints.empty());
        CORE_ASSERT(design.spinePoint >= 0 && design.spinePoint < mSpineCount);
        Limb limb;
        limb.name = design.name;
        limb.kind = design.kind;
        limb.root = design.spinePoint;
        limb.depth = findDepth(design.joints.front());
        limb.color = design.color;
        limb.canGrab = design.canGrab || (mIsClinging && design.kind == LimbKind::LEG);
        if (design.kind == LimbKind::LEG || design.kind == LimbKind::ARM)
        {
            addReacher(limb, design, origin);
        }
        else
        {
            addChain(limb, design, origin);
        }
        if (design.kind == LimbKind::LEG)
        {
            limb.step = (int)mLegs.size();
            mLegs.push_back((int)mLimbs.size());
        }
        mLimbs.push_back(std::move(limb));
    }

    void Creature::addChain(Limb& limb, const LimbDesign& design, Vector2 origin)
    {
        CORE_ASSERT(design.joints.size() == design.radii.size());
        const Vector2 root = mPoints.points[(std::size_t)limb.root].at;
        limb.first = (int)mPoints.points.size();
        limb.joints.push_back(root);
        limb.radii.push_back(std::max(design.radii.front() * mScale, 0.75f));
        Vector2 last = root;
        for (std::size_t i = 0; i < design.joints.size(); i++)
        {
            const Vector2 at = origin + flatten(design.joints[i]);
            if (engine::distance(at, last) < std::max(1.0f, design.radii[i] * mScale))
            {
                continue; // Too near to be a joint of its own at this size, which would let it fold right over
            }
            Point point;
            point.at = at;
            point.radius = std::max(design.radii[i] * mScale, 0.75f);
            point.mass = findMass(point.radius) * 0.6f;
            const int added = mPoints.add(point);
            mPoints.link(added == limb.first ? limb.root : added - 1, added, 1.0f);
            limb.joints.push_back(at);
            limb.radii.push_back(point.radius);
            last = at;
        }
        limb.count = (int)mPoints.points.size() - limb.first;
        const float stiffness = findBend(design) * (design.kind == LimbKind::TAIL ? mDesign.style.tailStiffness : 1.0f);
        const int anchor = limb.root > 0 ? limb.root - 1 : std::min(limb.root + 1, mSpineCount - 1);
        for (int i = 0; i < limb.count; i++)
        {
            const int before = i == 0 ? anchor : i == 1 ? limb.root : limb.first + i - 2;
            const int middle = i == 0 ? limb.root : limb.first + i - 1;
            if (before != middle)
            {
                mPoints.bend(before, middle, limb.first + i, stiffness);
            }
        }
        CORE_ASSERT(limb.joints.size() == limb.radii.size());
    }

    void Creature::addReacher(Limb& limb, const LimbDesign& design, Vector2 origin)
    {
        const Vector2 hip = origin + flatten(design.joints.front());
        limb.hip = hip - mPoints.points[(std::size_t)limb.root].at;
        limb.rest.push_back({});
        limb.radii.push_back(design.radii.front() * mScale);
        for (std::size_t i = 1; i < design.joints.size(); i++)
        {
            const float real = engine::distance(design.joints[i], design.joints[i - 1]) * mScale;
            Vector2 bone = flatten(design.joints[i]) - flatten(design.joints[i - 1]);
            const float seen = engine::length(bone);
            bone = (seen > 1e-4f ? bone / seen : Vector2{ 0.0f, 1.0f }) * std::max(seen, real * SHORTEST_BONE);
            limb.rest.push_back(limb.rest.back() + bone);
            limb.lengths.push_back(engine::length(bone));
            limb.radii.push_back(design.radii[i] * mScale);
            limb.reach += limb.lengths.back();
        }
        limb.height = limb.rest.back().y;
        limb.foot = design.foot.x * mScale;
        limb.joints.resize(limb.rest.size());
        Point tip;
        tip.at = hip + limb.rest.back();
        tip.radius = std::max(design.radii.back() * mScale, 1.0f);
        tip.mass = findMass(tip.radius) * FOOT_WEIGHT;
        limb.first = mPoints.add(tip);
        limb.count = 1;
        mPoints.link(limb.root, limb.first, 1.0f, LinkKind::ROPE);
        mPoints.links.back().length = engine::length(limb.hip) + limb.reach;
        CORE_ASSERT(limb.reach > 0.0f);
        CORE_ASSERT(limb.rest.size() == limb.radii.size());
    }

    std::vector<creatures::Steps::Leg> Creature::pairLegs() const
    {
        std::vector<creatures::Steps::Leg> legs(mLegs.size());
        std::vector<LimbDesign> designs = mDesign.getAllLimbs();
        std::erase_if(designs, [](const LimbDesign& limb) { return limb.kind != LimbKind::LEG; });
        CORE_ASSERT(designs.size() == legs.size());
        std::vector<float> along;
        along.reserve(designs.size());
        for (const LimbDesign& design : designs)
        {
            along.push_back(design.joints.front().z);
        }
        std::vector<float> sorted = along;
        std::sort(sorted.begin(), sorted.end());
        sorted.erase(std::unique(sorted.begin(), sorted.end(), [](float a, float b) { return std::abs(a - b) < 1e-4f; }), sorted.end());
        for (std::size_t i = 0; i < legs.size(); i++)
        {
            const float x = designs[i].joints.front().x;
            legs[i].side = x > 1e-4f ? 1 : x < -1e-4f ? -1 : 0;
            legs[i].pair = (int)(std::lower_bound(sorted.begin(), sorted.end(), along[i] - 1e-4f) - sorted.begin());
        }
        CORE_ASSERT(legs.size() == mLegs.size());
        return legs;
    }

    Abilities Creature::getAbilities() const
    {
        float top = 0.0f;
        float left = 0.0f;
        float right = 0.0f;
        for (std::size_t i = 0; i < mRest.size(); i++)
        {
            const float radius = mPoints.points[i].radius;
            top = std::min(top, mRest[i].y - radius);
            left = std::min(left, mRest[i].x - radius);
            right = std::max(right, mRest[i].x + radius);
        }
        Abilities abilities;
        abilities.canCling = mIsClinging;
        for (const Limb& limb : mLimbs)
        {
            abilities.canHoldPoles = abilities.canHoldPoles || limb.canGrab;
        }
        abilities.height = mIsClinging ? std::min(-top, right - left) : -top;
        abilities.width = right - left;
        abilities.jumpUp = mHipHeight * 2.0f;
        abilities.jumpAcross = mHipHeight * 4.0f;
        CORE_ASSERT(abilities.height > 0.0f);
        CORE_ASSERT(abilities.width > 0.0f);
        return abilities;
    }

    Vector2 Creature::getMiddle() const
    {
        Vector2 sum{};
        for (int i = 0; i < mSpineCount; i++)
        {
            sum += mPoints.points[(std::size_t)i].at;
        }
        return sum / (float)mSpineCount;
    }

    Vector2 Creature::getSpeed() const
    {
        Vector2 sum{};
        for (int i = 0; i < mSpineCount; i++)
        {
            sum += mPoints.points[(std::size_t)i].at - mPoints.points[(std::size_t)i].before;
        }
        return sum / ((float)mSpineCount * mLastStep);
    }

    float Creature::getBodyAngle() const
    {
        if (mSpineCount < 2)
        {
            return mRestAngle;
        }
        return findAngle({ 1.0f, 0.0f }, mPoints.points[(std::size_t)mSpineCount - 1].at - mPoints.points[0].at);
    }

    float Creature::getRestAngle() const
    {
        const float facing = mFacing > 0 ? mRestAngle : std::numbers::pi_v<float> - mRestAngle;
        return wrapAngle(facing + findAngle({ 0.0f, -1.0f }, mUp));
    }

    float Creature::getBodyTurn() const
    {
        const float facing = mFacing > 0 ? mRestAngle : std::numbers::pi_v<float> - mRestAngle;
        return wrapAngle(getBodyAngle() - facing);
    }

    Vector2 Creature::getHip(const Limb& limb) const
    {
        return mPoints.points[(std::size_t)limb.root].at + rotate(mirror(limb.hip), getBodyTurn());
    }

    Vector2 Creature::getRestFoot(const Limb& limb) const
    {
        CORE_ASSERT(!limb.rest.empty());
        return getHip(limb) + rotate(mirror(limb.rest.back()), findAngle({ 0.0f, -1.0f }, mUp));
    }
}
