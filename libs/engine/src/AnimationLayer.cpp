#include "engine/AnimationLayer.h"

#include <algorithm>
#include <cmath>

#include "core/Assert.h"
#include "core/Snapshot.h"

namespace engine
{
    namespace
    {
        // How a bone has changed since the start, so that can be done to another place it's in
        BonePlace subtract(const BonePlace& place, const BonePlace& start)
        {
            const auto divide = [](float a, float b) { return std::abs(b) > 1e-6f ? a / b : 1.0f; };
            return { place.position - start.position, normalize(inverse(start.turn) * place.turn),
                     { divide(place.scale.x, start.scale.x), divide(place.scale.y, start.scale.y), divide(place.scale.z, start.scale.z) } };
        }

        BonePlace add(const BonePlace& place, const BonePlace& change)
        {
            return { place.position + change.position, normalize(place.turn * change.turn), multiply(place.scale, change.scale) };
        }
    }

    void findEvents(const Skeleton& skeleton, int animation, float before, float after, AnimationEvents& events)
    {
        const float length = skeleton.getSeconds(animation);
        CORE_ASSERT(std::isfinite(before) && std::isfinite(after));
        for (const AnimationEvent& event : skeleton.getEvents(animation))
        {
            // Counts how many times each moment has gone past that point, round and round
            const bool hasPassed = length > 0.0f ? std::floor((after - event.seconds) / length) != std::floor((before - event.seconds) / length)
                                                 : before < event.seconds && after >= event.seconds;
            if (hasPassed && !events.isFull())
            {
                const bool isAdded = events.push(event.name);
                CORE_ASSERT(isAdded);
            }
        }
    }

    void AnimationLayer::play(const Skeleton& skeleton, const std::string& name, const LayerSettings& settings)
    {
        CORE_ASSERT(settings.fadeSeconds >= 0.0f);
        CORE_ASSERT(settings.strength >= 0.0f && settings.strength <= 1.0f);
        const bool wasShown = mAnimation >= 0 && mAmount > 0.0f;
        const bool isAlike = wasShown && mSettings.kind == settings.kind && mSettings.fromBone == settings.fromBone;
        mName = name;
        mSettings = settings;
        mFadeSeconds = settings.fadeSeconds;
        mSeconds = 0.0f;
        mIsWanted = true;
        mChange = isAlike && mFadeSeconds > 0.0f ? 0.0f : 1.0f;
        mAmount = isAlike ? mAmount : 0.0f;
        mFrom = mPose;
        refit(skeleton);
    }

    void AnimationLayer::refit(const Skeleton& skeleton)
    {
        if (mName.empty())
        {
            return;
        }
        const std::size_t bones = (std::size_t)skeleton.getBoneCount();
        mAnimation = skeleton.findAnimation(mName);
        mHasBone.assign(bones, mSettings.fromBone.empty());
        mPose.resize(bones);
        mStart.resize(bones);
        mFrom.resize(bones);
        const int from = skeleton.findBone(mSettings.fromBone);
        for (std::size_t i = 0; i < bones; i++)
        {
            const int parent = skeleton.getParent((int)i);
            mHasBone[i] = mHasBone[i] || (int)i == from || (parent >= 0 && mHasBone[(std::size_t)parent]);
        }
        if (mAnimation >= 0)
        {
            CORE_ASSERT(from >= 0 || mSettings.fromBone.empty());
            skeleton.getPose(mAnimation, 0.0f, mStart);
            sample(skeleton);
        }
        CORE_ASSERT(mHasBone.size() == bones);
    }

    void AnimationLayer::stop(float fadeSeconds)
    {
        CORE_ASSERT(fadeSeconds >= 0.0f);
        mFadeSeconds = fadeSeconds;
        mIsWanted = false;
    }

    void AnimationLayer::update(const Skeleton& skeleton, float dt, AnimationEvents& events)
    {
        CORE_ASSERT(dt >= 0.0f);
        if (mAnimation < 0)
        {
            return;
        }
        const float length = skeleton.getSeconds(mAnimation);
        const float before = mSeconds > 0.0f ? mSeconds : -1e-4f; // So one right at the start counts
        mSeconds += dt * mSettings.speed;
        if (mSettings.playback == Playback::ONCE && mSeconds >= length)
        {
            mSeconds = length;
            mIsWanted = false;
        }
        findEvents(skeleton, mAnimation, before, mSeconds, events);
        mSeconds = mSettings.playback == Playback::LOOP && length > 0.0f ? std::fmod(mSeconds, length) : mSeconds;
        const float change = mFadeSeconds > 0.0f ? dt / mFadeSeconds : 1.0f;
        mAmount = std::clamp(mAmount + (mIsWanted ? change : -change), 0.0f, 1.0f);
        mChange = std::min(mChange + change, 1.0f);
        if (mAmount <= 0.0f && !mIsWanted)
        {
            mAnimation = -1;
            mName.clear();
            return;
        }
        sample(skeleton);
        CORE_ASSERT(mAmount >= 0.0f && mAmount <= 1.0f);
    }

    void AnimationLayer::sample(const Skeleton& skeleton)
    {
        CORE_ASSERT(mAnimation >= 0);
        CORE_ASSERT(mPose.size() == mStart.size() && mPose.size() == mFrom.size());
        skeleton.getPose(mAnimation, mSeconds, mPose);
        for (std::size_t i = 0; i < mPose.size(); i++)
        {
            mPose[i] = mSettings.kind == LayerKind::ADD ? subtract(mPose[i], mStart[i]) : mPose[i];
            mPose[i] = mChange < 1.0f ? mix(mFrom[i], mPose[i], mChange) : mPose[i];
        }
    }

    void AnimationLayer::apply(std::span<BonePlace> pose) const
    {
        if (mAnimation < 0 || mAmount <= 0.0f || !CORE_ASSERT(pose.size() == mPose.size()))
        {
            return;
        }
        // Starts and stops gently
        const float amount = std::clamp(mAmount * mAmount * (3.0f - 2.0f * mAmount) * mSettings.strength, 0.0f, 1.0f);
        CORE_ASSERT(mHasBone.size() == mPose.size());
        for (std::size_t i = 0; i < pose.size(); i++)
        {
            if (mHasBone[i])
            {
                const BonePlace wanted = mSettings.kind == LayerKind::ADD ? add(pose[i], mPose[i]) : mPose[i];
                pose[i] = mix(pose[i], wanted, amount);
            }
        }
    }

    void AnimationLayer::keep(core::Snapshot& snapshot)
    {
        snapshot(mName, mSettings.fromBone, mSettings.kind, mSettings.playback, mSettings.fadeSeconds, mSettings.strength, mSettings.speed);
        snapshot(mAnimation, mIsWanted, mSeconds, mAmount, mFadeSeconds, mChange, mHasBone, mPose, mStart, mFrom);
        CORE_ASSERT(mSeconds >= 0.0f);
    }
}
