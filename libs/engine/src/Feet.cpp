#include "engine/Feet.h"

#include <algorithm>
#include <cmath>

#include <cyclone/cyclone.h>

#include "core/Assert.h"
#include "core/Snapshot.h"
#include "engine/Animator.h"
#include "engine/Conversions.h"
#include "engine/Tools.h"

namespace engine
{
    namespace
    {
        constexpr float FOOT_CATCH_UP = 18.0f; // Each second, of what's left
        constexpr float HIP_CATCH_UP = 10.0f;
        constexpr float EASE_SECONDS = 0.15f;
        constexpr float LET_GO_CATCH_UP = 14.0f;

        Vector3 getUp(const Matrix& transform)
        {
            return { transform.m4, transform.m5, transform.m6 };
        }

        // A direction in the world as one in the model
        Vector3 toModel(Vector3 way, const Matrix& transform)
        {
            const Vector3 right = { transform.m0, transform.m1, transform.m2 };
            const Vector3 back = { transform.m8, transform.m9, transform.m10 };
            return normalize(Vector3{ dot(way, normalize(right)), dot(way, normalize(getUp(transform))), dot(way, normalize(back)) });
        }
    }

    Feet::Feet(const Skeleton& skeleton, const std::vector<std::string>& ankles, const FootSettings& settings) : mSettings(settings)
    {
        CORE_ASSERT(settings.reach > 0.0f);
        CORE_ASSERT(settings.liftToFree > 0.0f);
        for (const std::string& name : ankles)
        {
            mFeet.push_back({ name, -1, 0.0f, 0.0f, { 0.0f, 1.0f, 0.0f } });
        }
        mAnimated.resize(mFeet.size());
        findBones(skeleton);
    }

    void Feet::findBones(const Skeleton& skeleton)
    {
        mSkeletonId = skeleton.getId();
        mHips = -1;
        for (Foot& foot : mFeet)
        {
            foot.bone = skeleton.findBone(foot.name);
            const int knee = foot.bone >= 0 ? skeleton.getParent(foot.bone) : -1;
            const int thigh = knee >= 0 ? skeleton.getParent(knee) : -1;
            if (thigh < 0)
            {
                logWarning("FEET: there's no bone called %s with two more above it", foot.name.c_str());
                foot.bone = -1;
                continue;
            }
            foot.restHeight = skeleton.getRestInModel(foot.bone).position.y;
            mHips = skeleton.getParent(thigh) >= 0 ? skeleton.getParent(thigh) : thigh;
        }
        CORE_ASSERT(mHips < skeleton.getBoneCount());
        CORE_ASSERT(mAnimated.size() == mFeet.size());
    }

    void Feet::update(Animator& animator, const Matrix& transform, const cyclone::World& world, const cyclone::QueryFilter& filter, float dt)
    {
        const auto cast = [&world, &filter](Vector3 from, Vector3 to) -> RayHit
        {
            const float size = distance(from, to);
            const cyclone::WorldHit hit = world.castRay(toCyclone(from), toCyclone((to - from) / size), (cyclone::real)size, filter);
            CORE_ASSERT(size > 0.0f);
            return { hit.isHit(), (float)hit.distance, toEngine(hit.point), toEngine(hit.normal) };
        };
        update(animator, transform, std::cref(cast), dt);
    }

    void Feet::update(Animator& animator, const Matrix& transform, const FindGround& findGround, float dt)
    {
        const float scale = length(getUp(transform));
        if (!CORE_ASSERT(dt >= 0.0f) || !CORE_ASSERT(scale > 0.0f) || animator.getSkeleton() == nullptr)
        {
            return;
        }
        if (mSkeletonId != animator.getSkeleton()->getId())
        {
            findBones(*animator.getSkeleton());
        }
        mStrength = std::clamp(mStrength + (mIsOn ? dt : -dt) / EASE_SECONDS, 0.0f, 1.0f);
        if (mStrength <= 0.0f || mHips < 0)
        {
            return;
        }
        float lowest = mSettings.reach;
        for (std::size_t i = 0; i < mFeet.size(); i++)
        {
            if (mFeet[i].bone >= 0)
            {
                mAnimated[i] = animator.getBonePlace(mFeet[i].bone).position;
                feel(mFeet[i], animator, transform, findGround, dt);
                hold(mFeet[i], mAnimated[i], transform, dt);
                lowest = std::min(lowest, mFeet[i].height);
            }
        }
        // Both feet can only be higher for a moment, on the way up a step
        mDrop = lerp(mDrop, lowest, 1.0f - std::exp(-HIP_CATCH_UP * dt));
        animator.moveBone(mHips, { 0.0f, mDrop * mStrength / scale, 0.0f });
        for (std::size_t i = 0; i < mFeet.size(); i++)
        {
            if (mFeet[i].bone >= 0)
            {
                plant(mFeet[i], animator, mAnimated[i], transform);
            }
        }
    }

    void Feet::feel(Foot& foot, const Animator& animator, const Matrix& transform, const FindGround& findGround, float dt) const
    {
        const Vector3 up = normalize(getUp(transform));
        const Vector3 stand = { transform.m12, transform.m13, transform.m14 };
        const Vector3 ankle = engine::transform(animator.getBonePlace(foot.bone).position, transform);
        const Vector3 below = ankle - up * dot(ankle - stand, up);
        const RayHit hit = findGround(below + up * mSettings.reach, below - up * mSettings.reach);
        CORE_ASSERT(foot.bone >= 0);
        CORE_ASSERT(std::isfinite(length(below)));
        const float height = hit.isHit ? dot(hit.point - stand, up) : 0.0f;
        const Vector3 normal = hit.isHit ? toModel(hit.normal, transform) : Vector3{ 0.0f, 1.0f, 0.0f };
        const float amount = 1.0f - std::exp(-FOOT_CATCH_UP * dt);
        foot.height = lerp(foot.height, height, amount);
        foot.normal = normalize(lerp(foot.normal, normal, amount));
    }

    void Feet::hold(Foot& foot, Vector3 animated, const Matrix& transform, float dt) const
    {
        const Vector3 up = getUp(transform);
        const float scale = length(up);
        const Vector3 now = engine::transform(animated, transform);
        const float lift = (animated.y - foot.restHeight) * scale;
        CORE_ASSERT(scale > 0.0f);
        CORE_ASSERT(dt >= 0.0f);
        Vector3 aside = foot.held - now;
        aside = aside - up * (dot(aside, up) / (scale * scale));
        if (foot.isHeld && (lift > mSettings.holdBelow || length(aside) > mSettings.holdWithin))
        {
            foot.isHeld = false;
        }
        else if (!foot.isHeld && lift < mSettings.holdBelow * 0.7f && length(foot.aside) < mSettings.holdWithin * 0.5f)
        {
            foot.isHeld = mIsOn;
            foot.held = now + foot.aside;
            aside = foot.aside;
        }
        foot.aside = foot.isHeld ? aside : foot.aside * std::exp(-LET_GO_CATCH_UP * dt);
    }

    void Feet::plant(const Foot& foot, Animator& animator, Vector3 animated, const Matrix& transform) const
    {
        const float scale = length(getUp(transform));
        CORE_ASSERT(foot.bone >= 0);
        CORE_ASSERT(scale > 0.0f);
        const float aside = length(foot.aside);
        const Vector3 held = aside > 1e-5f ? toModel(foot.aside, transform) * (aside * mStrength / scale) : Vector3{};
        animator.reach(foot.bone, animated + held + Vector3{ 0.0f, foot.height * mStrength / scale, 0.0f }, 1.0f, mSettings.kneesTowards);
        const Quaternion tilt = fromTo({ 0.0f, 1.0f, 0.0f }, foot.normal);
        const float angle = std::acos(std::clamp(foot.normal.y, -1.0f, 1.0f));
        const float most = toRadians(mSettings.steepest);
        const float lift = (animated.y - foot.restHeight) * scale;
        const float planted = std::clamp(1.0f - lift / mSettings.liftToFree, 0.0f, 1.0f);
        animator.turnBone(foot.bone, slerp(identity(), tilt, (angle > most ? most / angle : 1.0f) * planted * mStrength));
    }

    void Feet::Foot::keep(core::Snapshot& snapshot)
    {
        snapshot(name, bone, restHeight, height, normal, held, aside, isHeld);
    }

    void Feet::keep(core::Snapshot& snapshot)
    {
        snapshot(mFeet, mAnimated, mHips, mSkeletonId, mDrop, mStrength, mIsOn);
        CORE_ASSERT(mDrop >= 0.0f || mStrength >= 0.0f);
    }
}
