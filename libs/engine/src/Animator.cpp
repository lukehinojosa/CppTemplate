#include "engine/Animator.h"

#include <algorithm>
#include <cmath>

#include "core/Assert.h"
#include "core/Snapshot.h"
#include "engine/Tools.h"

namespace engine
{
    namespace
    {
        constexpr float JUST_BEFORE = -1e-4f; // So an event right at the start counts
        constexpr float MOVE_CATCH_UP = 12.0f; // Each second, of what's left
        constexpr float SLOWEST = 0.4f; // How much the steps slow down or speed up for a speed no animation has
        constexpr float FASTEST = 2.5f;
        constexpr float EASING = 0.012f; // The share of a limb's length over which it comes to full stretch
        constexpr float MOMENT = 1.0f / 60.0f;
    }

    Animator::Animator(const Skeleton& skeleton) : mpSkeleton(&skeleton)
    {
        refit();
        place();
    }

    void Animator::refit()
    {
        if (mpSkeleton == nullptr || mSkeletonId == mpSkeleton->getId())
        {
            return;
        }
        const std::size_t bones = (std::size_t)mpSkeleton->getBoneCount();
        mSkeletonId = mpSkeleton->getId();
        mPose.resize(bones);
        mOther.resize(bones);
        mInModel.resize(bones);
        mMoves.resize(bones);
        mIsUnder.resize(bones);
        mGiven.resize(bones);
        mpSkeleton->getRestPose(mPose);
        mpSkeleton->getRestPose(mGiven);
        mBefore = mPose;
        mSwitch.reserve(bones);
        mFadeSeconds = 0.0f;
        mEvents.clear();
        findClips();
        for (AnimationLayer& layer : mLayers)
        {
            layer.refit(*mpSkeleton);
        }
        CORE_ASSERT(mMoves.size() == bones);
    }

    void Animator::start(const std::string& name, Playback playback, float fadeSeconds)
    {
        CORE_ASSERT(fadeSeconds >= 0.0f);
        mIsFollowing = false;
        mIsSwitching = fadeSeconds > 0.0f;
        mFadeSeconds = fadeSeconds;
        mFade = 0.0f;
        mName = name;
        mPlayback = playback;
        mSeconds = 0.0f;
        mStep = 0.0f;
        mIsFinished = false;
        mIsFresh = true;
        mHasStarted = true;
        CORE_ASSERT(mBefore.size() == mInModel.size());
    }

    void Animator::follow(std::span<const BonePlace> inModel, float switchSeconds)
    {
        if (!CORE_ASSERT(mpSkeleton != nullptr) || !CORE_ASSERT(switchSeconds >= 0.0f))
        {
            return;
        }
        refit();
        if (!CORE_ASSERT(inModel.size() == mGiven.size()))
        {
            return; // Made for other bones
        }
        mpSkeleton->countFromParents(inModel, mGiven);
        if (mIsFollowing)
        {
            return;
        }
        start({}, Playback::LOOP, switchSeconds);
        mIsFollowing = true;
        mSet = {};
        mClips.clear();
        place();
    }

    void Animator::play(const std::string& name, Playback playback, float fadeSeconds)
    {
        if (!CORE_ASSERT(mpSkeleton != nullptr) || !CORE_ASSERT(fadeSeconds >= 0.0f))
        {
            return;
        }
        refit();
        if (!mClips.empty() && name == mName && !mIsFinished)
        {
            mPlayback = playback;
            return;
        }
        if (mpSkeleton->findAnimation(name) < 0)
        {
            if (name != mMissing)
            {
                logWarning("ANIMATOR: the model has no animation called %s", name.c_str());
                mMissing = name;
            }
            return;
        }
        start(name, playback, fadeSeconds);
        mSet = {};
        findClips();
        place();
    }

    void Animator::play(const MoveSet& moves, float fadeSeconds)
    {
        if (!CORE_ASSERT(mpSkeleton != nullptr) || !CORE_ASSERT(!moves.name.empty() && !moves.parts.empty()))
        {
            return;
        }
        refit();
        if (moves.name == mName && !mSet.parts.empty())
        {
            return;
        }
        start(moves.name, Playback::LOOP, fadeSeconds);
        mSet = moves;
        mMove = mWantedMove;
        findClips();
        weighClips(0.0f);
        place();
    }

    void Animator::findClips()
    {
        mClips.clear();
        if (!mHasStarted || mIsFollowing)
        {
            return;
        }
        for (const MoveSet::Part& part : mSet.parts)
        {
            const int animation = mpSkeleton->findAnimation(part.animation);
            if (animation < 0)
            {
                logWarning("ANIMATOR: the model has no animation called %s", part.animation.c_str());
                continue;
            }
            mClips.push_back({ animation, part.speed, 0.0f });
        }
        const int animation = mSet.parts.empty() ? mpSkeleton->findAnimation(mName) : -1;
        if (animation >= 0)
        {
            mClips.push_back({ animation, {}, 1.0f });
        }
        weighClips(0.0f);
        CORE_ASSERT(mClips.size() <= std::max(mSet.parts.size(), std::size_t{ 1 }));
    }

    void Animator::weighClips(float dt)
    {
        CORE_ASSERT(dt >= 0.0f);
        if (mSet.parts.empty())
        {
            return;
        }
        mMove = lerp(mMove, mWantedMove, 1.0f - std::exp(-MOVE_CATCH_UP * dt));
        float total = 0.0f;
        for (Clip& clip : mClips)
        {
            // Each gives way to every other by how far the speed has gone from its own towards the other's
            clip.weight = 1.0f;
            for (const Clip& other : mClips)
            {
                const Vector2 between = other.speed - clip.speed;
                const float size = dot(between, between);
                if (size > 0.0f)
                {
                    clip.weight = std::min(clip.weight, std::clamp(1.0f - dot(mMove - clip.speed, between) / size, 0.0f, 1.0f));
                }
            }
            total += clip.weight;
        }
        CORE_ASSERT(total > 0.0f || mClips.empty());
        for (Clip& clip : mClips)
        {
            clip.weight = total > 0.0f ? clip.weight / total : 1.0f / (float)mClips.size();
        }
    }

    void Animator::playOver(const std::string& name, const LayerSettings& settings, int layer)
    {
        if (!CORE_ASSERT(mpSkeleton != nullptr) || !CORE_ASSERT(layer >= 0 && layer < MOST_LAYERS))
        {
            return;
        }
        refit();
        AnimationLayer& chosen = mLayers[(std::size_t)layer];
        if (chosen.isPlaying() && chosen.getName() == name)
        {
            return;
        }
        if (mpSkeleton->findAnimation(name) < 0 || (!settings.fromBone.empty() && mpSkeleton->findBone(settings.fromBone) < 0))
        {
            logWarning("ANIMATOR: the model can't play %s from the bone %s", name.c_str(), settings.fromBone.c_str());
            return;
        }
        chosen.play(*mpSkeleton, name, settings);
    }

    void Animator::stopOver(int layer, float fadeSeconds)
    {
        if (CORE_ASSERT(layer >= 0 && layer < MOST_LAYERS))
        {
            mLayers[(std::size_t)layer].stop(fadeSeconds);
        }
    }

    bool Animator::isPlayingOver(int layer) const
    {
        return CORE_ASSERT(layer >= 0 && layer < MOST_LAYERS) && mLayers[(std::size_t)layer].isPlaying();
    }

    void Animator::setLayerStrength(int layer, float strength)
    {
        if (CORE_ASSERT(layer >= 0 && layer < MOST_LAYERS) && CORE_ASSERT(strength >= 0.0f && strength <= 1.0f))
        {
            mLayers[(std::size_t)layer].setStrength(strength);
        }
    }

    bool Animator::hasHappened(std::string_view event) const
    {
        return std::find(mEvents.begin(), mEvents.end(), event) != mEvents.end();
    }

    void Animator::update(double dt)
    {
        if (!CORE_ASSERT(std::isfinite(dt) && dt >= 0.0) || mpSkeleton == nullptr)
        {
            return;
        }
        refit();
        mEvents.clear();
        mFade += (float)dt;
        std::copy(mPose.begin(), mPose.end(), mBefore.begin());
        mBeforeSeconds = (float)dt;
        if (!mClips.empty())
        {
            advance((float)dt);
        }
        for (AnimationLayer& layer : mLayers)
        {
            layer.update(*mpSkeleton, (float)dt, mEvents);
        }
        place();
    }

    void Animator::advance(float dt)
    {
        CORE_ASSERT(!mClips.empty());
        CORE_ASSERT(dt >= 0.0f);
        if (!mSet.parts.empty())
        {
            weighClips(dt);
            advanceSteps(dt);
            mSeconds += dt * mSpeed;
            mIsFresh = false;
            return;
        }
        const float before = mIsFresh ? JUST_BEFORE : mSeconds;
        mSeconds += dt * mSpeed;
        const float length = mpSkeleton->getSeconds(mClips.front().animation);
        const float after = mPlayback == Playback::ONCE ? std::clamp(mSeconds, 0.0f, length) : mSeconds;
        if (dt > 0.0f && !mIsFinished)
        {
            findEvents(*mpSkeleton, mClips.front().animation, before, after, mEvents);
            mIsFresh = false;
        }
        wrapTime();
    }

    void Animator::advanceSteps(float dt)
    {
        float share = 0.0f;
        float length = 0.0f;
        Vector2 speed{};
        const Clip* pMost = nullptr;
        for (const Clip& clip : mClips)
        {
            speed += clip.speed * clip.weight;
            if (dot(clip.speed, clip.speed) > 0.0f)
            {
                share += clip.weight;
                length += mpSkeleton->getSeconds(clip.animation) * clip.weight;
                pMost = pMost == nullptr || clip.weight > pMost->weight ? &clip : pMost;
            }
        }
        if (share <= 0.0f || length <= 0.0f || pMost == nullptr)
        {
            mStep = 0.0f; // Standing still, so it sets off on the same foot each time
            return;
        }
        const float made = engine::length(speed);
        const float rate = made > 0.01f ? std::clamp(engine::length(mMove) / made, SLOWEST, FASTEST) : 1.0f;
        const float before = mIsFresh ? JUST_BEFORE : mStep;
        mStep += dt * mSpeed * rate * share / length;
        CORE_ASSERT(std::isfinite(mStep));
        // Only the main one's, or each step would be heard twice
        const float seconds = mpSkeleton->getSeconds(pMost->animation);
        if (share > 0.2f && dt > 0.0f)
        {
            findEvents(*mpSkeleton, pMost->animation, before * seconds, mStep * seconds, mEvents);
        }
        mStep -= std::floor(mStep);
        CORE_ASSERT(mStep >= 0.0f && mStep <= 1.0f);
    }

    void Animator::setTime(float seconds)
    {
        if (!CORE_ASSERT(std::isfinite(seconds)) || mClips.empty())
        {
            return;
        }
        mSeconds = seconds;
        mIsFinished = false;
        mIsFresh = false;
        if (mSet.parts.empty())
        {
            wrapTime();
        }
        place();
    }

    void Animator::wrapTime()
    {
        const float length = mpSkeleton->getSeconds(mClips.front().animation);
        CORE_ASSERT(length >= 0.0f);
        if (mPlayback == Playback::ONCE)
        {
            // Played backwards, it ends at its start
            mIsFinished = mSpeed >= 0.0f ? mSeconds >= length : mSeconds <= 0.0f;
            mSeconds = std::clamp(mSeconds, 0.0f, length);
            return;
        }
        mSeconds = length > 0.0f ? std::fmod(mSeconds, length) : 0.0f;
        if (mSeconds < 0.0f)
        {
            mSeconds += length;
        }
        CORE_ASSERT(mSeconds >= 0.0f && mSeconds <= length);
    }

    void Animator::blendClips()
    {
        float sofar = 0.0f;
        CORE_ASSERT(mOther.size() == mPose.size());
        for (const Clip& clip : mClips)
        {
            if (clip.weight <= 0.001f)
            {
                continue;
            }
            const float length = mpSkeleton->getSeconds(clip.animation);
            const bool isMoving = dot(clip.speed, clip.speed) > 0.0f;
            const float seconds = isMoving ? mStep * length : mSet.parts.empty() || length <= 0.0f ? mSeconds : std::fmod(std::abs(mSeconds), length);
            mpSkeleton->getPose(clip.animation, seconds, sofar > 0.0f ? mOther : mPose);
            sofar += clip.weight;
            for (std::size_t i = 0; i < mPose.size() && sofar > clip.weight; i++)
            {
                mPose[i] = mix(mPose[i], mOther[i], std::clamp(clip.weight / sofar, 0.0f, 1.0f));
            }
        }
        CORE_ASSERT(sofar > 0.0f);
    }

    void Animator::switchOver()
    {
        // Where the new one is heading, so that it takes over the old one's speed as well as its place
        const float seconds = mSeconds;
        const float step = mStep;
        CORE_ASSERT(mFadeSeconds > 0.0f);
        CORE_ASSERT(mOther.size() == mPose.size());
        mSwitch.start(mPose, mBefore, mBeforeSeconds, mFadeSeconds);
        pose();
        mSwitch.aim(mPose);
        mSeconds += mIsFollowing ? 0.0f : MOMENT * mSpeed;
        mStep += mSet.parts.empty() || mClips.empty() ? 0.0f : MOMENT * mSpeed / std::max(mpSkeleton->getSeconds(mClips.back().animation), MOMENT);
        pose();
        mSwitch.aimNext(mPose, MOMENT);
        mSeconds = seconds;
        mStep = step;
        mIsSwitching = false;
    }

    void Animator::pose()
    {
        if (mIsFollowing)
        {
            std::copy(mGiven.begin(), mGiven.end(), mPose.begin());
        }
        else if (!mClips.empty())
        {
            blendClips();
        }
        CORE_ASSERT(mGiven.size() == mPose.size());
    }

    void Animator::place()
    {
        CORE_ASSERT(mpSkeleton != nullptr);
        CORE_ASSERT(mPose.size() == mBefore.size());
        if (mIsSwitching)
        {
            switchOver();
        }
        pose();
        if (mFade < mFadeSeconds)
        {
            mSwitch.apply(mFade, mPose);
        }
        mInModel = mPose;
        for (const AnimationLayer& layer : mLayers)
        {
            layer.apply(mInModel);
        }
        mpSkeleton->placeInModel(mInModel);
        mpSkeleton->getMoves(mInModel, mMoves);
    }

    Matrix Animator::getBone(int bone) const
    {
        return toMatrix(getBonePlace(bone));
    }

    BonePlace Animator::getBonePlace(int bone) const
    {
        return CORE_ASSERT(isBone(bone)) ? mInModel[(std::size_t)bone] : BonePlace{};
    }

    void Animator::finishPlaces()
    {
        if (CORE_ASSERT(mpSkeleton != nullptr))
        {
            mpSkeleton->getMoves(mInModel, mMoves);
        }
    }

    void Animator::spin(int bone, Quaternion turn)
    {
        CORE_ASSERT(isBone(bone));
        CORE_ASSERT(mIsUnder.size() == mInModel.size());
        const Vector3 middle = mInModel[(std::size_t)bone].position;
        std::fill(mIsUnder.begin(), mIsUnder.end(), false);
        for (std::size_t i = (std::size_t)bone; i < mInModel.size(); i++)
        {
            const int parent = mpSkeleton->getParent((int)i);
            mIsUnder[i] = (int)i == bone || (parent >= 0 && mIsUnder[(std::size_t)parent]);
            if (mIsUnder[i])
            {
                BonePlace& place = mInModel[i];
                place.position = middle + rotate(place.position - middle, turn);
                place.turn = normalize(turn * place.turn);
            }
        }
    }

    void Animator::turnBone(int bone, Quaternion turn)
    {
        if (CORE_ASSERT(isBone(bone)))
        {
            spin(bone, turn);
            mpSkeleton->getMoves(mInModel, mMoves);
        }
    }

    void Animator::moveBone(int bone, Vector3 offset)
    {
        if (!CORE_ASSERT(isBone(bone)) || !CORE_ASSERT(std::isfinite(length(offset))))
        {
            return;
        }
        std::fill(mIsUnder.begin(), mIsUnder.end(), false);
        for (std::size_t i = (std::size_t)bone; i < mInModel.size(); i++)
        {
            const int parent = mpSkeleton->getParent((int)i);
            mIsUnder[i] = (int)i == bone || (parent >= 0 && mIsUnder[(std::size_t)parent]);
            mInModel[i].position += mIsUnder[i] ? offset : Vector3{};
        }
        mpSkeleton->getMoves(mInModel, mMoves);
    }

    void Animator::reach(int bone, Vector3 place, float strength, Vector3 bendTowards)
    {
        const int middle = isBone(bone) ? mpSkeleton->getParent(bone) : -1;
        const int top = middle >= 0 ? mpSkeleton->getParent(middle) : -1;
        if (!CORE_ASSERT(top >= 0) || !CORE_ASSERT(strength >= 0.0f && strength <= 1.0f))
        {
            return; // It hasn't two bones above it
        }
        const BonePlace old = mInModel[(std::size_t)bone];
        const Vector3 start = mInModel[(std::size_t)top].position;
        const Vector3 joint = mInModel[(std::size_t)middle].position;
        const Vector3 aim = lerp(old.position, place, strength);
        const float upper = distance(start, joint);
        const float lower = distance(joint, old.position);
        if (upper <= 0.0f || lower <= 0.0f)
        {
            return;
        }
        const float wanted = std::max(easeReach(distance(start, aim), upper + lower, EASING), std::abs(upper - lower) * 1.001f);
        const Vector3 toStart = (start - joint) / upper;
        const Vector3 toEnd = (old.position - joint) / lower;
        const float now = std::acos(std::clamp(dot(toStart, toEnd), -1.0f, 1.0f));
        const float bent = std::acos(std::clamp((upper * upper + lower * lower - wanted * wanted) / (2.0f * upper * lower), -1.0f, 1.0f));
        Vector3 axis = cross(toStart, toEnd);
        if (length(axis) < 0.05f && length(bendTowards) > 0.0f)
        {
            axis = cross(bendTowards, start - old.position);
        }
        if (length(axis) > 1e-5f)
        {
            spin(middle, fromAxisAngle(normalize(axis), bent - now));
        }
        const Vector3 reached = mInModel[(std::size_t)bone].position - start;
        if (length(reached) > 0.0f && distance(aim, start) > 0.0f)
        {
            spin(top, fromTo(normalize(reached), normalize(aim - start)));
        }
        spin(bone, old.turn * inverse(mInModel[(std::size_t)bone].turn));
        mpSkeleton->getMoves(mInModel, mMoves);
    }

    void Animator::lookAt(int bone, Vector3 place, float most, float strength, Vector3 forward)
    {
        if (!CORE_ASSERT(isBone(bone)) || !CORE_ASSERT(most >= 0.0f && strength >= 0.0f && strength <= 1.0f))
        {
            return;
        }
        const BonePlace& now = mInModel[(std::size_t)bone];
        const Vector3 facing = rotate(normalize(forward), now.turn * inverse(mpSkeleton->getRestInModel(bone).turn));
        const Vector3 way = place - now.position;
        if (length(way) <= 0.0f)
        {
            return;
        }
        const Vector3 wanted = normalize(way);
        const float angle = std::acos(std::clamp(dot(facing, wanted), -1.0f, 1.0f));
        const float share = angle > most ? most / angle : 1.0f;
        turnBone(bone, slerp(identity(), fromTo(facing, wanted), share * strength));
    }

    void MoveSet::Part::keep(core::Snapshot& snapshot)
    {
        snapshot(animation, speed);
    }

    void MoveSet::keep(core::Snapshot& snapshot)
    {
        snapshot(name, parts);
    }

    void Animator::keep(core::Snapshot& snapshot)
    {
        int skeleton = mSkeletonId;
        snapshot(skeleton, mName, mMissing, mPlayback, mSpeed, mSeconds, mFade, mFadeSeconds, mIsFinished, mHasStarted, mIsFresh, mIsFollowing, mIsSwitching);
        snapshot(mSet, mClips, mWantedMove, mMove, mStep, mLayers, mPose, mOther, mBefore, mGiven, mSwitch, mBeforeSeconds, mInModel, mMoves);
        CORE_ASSERT(mPose.size() == mInModel.size());
        if (skeleton != mSkeletonId) // Its model has been read again since, so there can be other bones
        {
            CORE_ASSERT(snapshot.isPuttingBack());
            mSkeletonId = 0;
            refit();
        }
    }
}
