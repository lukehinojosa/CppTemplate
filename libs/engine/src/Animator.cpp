#include "engine/Animator.h"

#include <algorithm>
#include <cmath>

#include "core/Assert.h"
#include "engine/Tools.h"

namespace engine
{
    Animator::Animator(const Skeleton& skeleton) : mpSkeleton(&skeleton)
    {
        const std::size_t bones = (std::size_t)skeleton.getBoneCount();
        mPose.resize(bones);
        mInModel.resize(bones);
        mMoves.resize(bones);
        skeleton.getRestPose(mPose);
        mFadingFrom = mPose;
        place();
    }

    void Animator::play(const std::string& name, Playback playback, float fadeSeconds)
    {
        if (!CORE_ASSERT(mpSkeleton != nullptr) || !CORE_ASSERT(fadeSeconds >= 0.0f))
        {
            return;
        }
        if (mAnimation >= 0 && name == mName && !mIsFinished)
        {
            mPlayback = playback;
            return;
        }
        const int animation = mpSkeleton->findAnimation(name);
        if (animation < 0)
        {
            if (name != mMissing)
            {
                logWarning("ANIMATOR: the model has no animation called %s", name.c_str());
                mMissing = name;
            }
            return;
        }
        mFadingFrom = mPose;
        mFadeSeconds = fadeSeconds;
        mFade = 0.0f;
        mName = name;
        mAnimation = animation;
        mPlayback = playback;
        mSeconds = 0.0f;
        mIsFinished = false;
        place();
    }

    void Animator::update(double dt)
    {
        if (!CORE_ASSERT(std::isfinite(dt) && dt >= 0.0) || mAnimation < 0)
        {
            return;
        }
        mSeconds += (float)dt * mSpeed;
        mFade += (float)dt;
        wrapTime();
        place();
    }

    void Animator::setTime(float seconds)
    {
        if (!CORE_ASSERT(std::isfinite(seconds)) || mAnimation < 0)
        {
            return;
        }
        mSeconds = seconds;
        mIsFinished = false;
        wrapTime();
        place();
    }

    void Animator::wrapTime()
    {
        const float length = mpSkeleton->getSeconds(mAnimation);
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

    void Animator::place()
    {
        CORE_ASSERT(mpSkeleton != nullptr);
        CORE_ASSERT(mPose.size() == mFadingFrom.size());
        if (mAnimation >= 0)
        {
            mpSkeleton->getPose(mAnimation, mSeconds, mPose);
            if (mFade < mFadeSeconds)
            {
                const float amount = mFade / mFadeSeconds;
                for (std::size_t i = 0; i < mPose.size(); i++)
                {
                    mPose[i] = mix(mFadingFrom[i], mPose[i], amount);
                }
            }
        }
        mInModel = mPose;
        mpSkeleton->placeInModel(mInModel);
        mpSkeleton->getMoves(mInModel, mMoves);
    }

    Matrix Animator::getBone(int bone) const
    {
        if (!CORE_ASSERT(bone >= 0 && bone < (int)mInModel.size()))
        {
            return makeIdentity();
        }
        return toMatrix(mInModel[(std::size_t)bone]);
    }
}
