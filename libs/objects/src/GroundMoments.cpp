#include "objects/GroundMoments.h"

#include <algorithm>
#include <utility>

#include <core/Assert.h>

using engine::GroundArea;
using engine::PaintedGround;

namespace objects
{
    bool GroundMoments::keep(const PaintedGround& painted, int version, const GroundArea& changed)
    {
        if (mVersions.empty())
        {
            mNow = painted;
            mVersions.push_back(version);
            return true;
        }
        if (std::find(mVersions.begin(), mVersions.end(), version) != mVersions.end())
        {
            return false; // It's about to go to that one
        }
        while (mVersions.size() > mAt + 1) // Bounded: takes one away each time
        {
            mSpots -= mBetween.back().getCount();
            mBetween.pop_back();
            mVersions.pop_back();
        }
        const bool isResized = painted.getAcross() != mNow.getAcross();
        mBetween.push_back(mNow.copy(isResized ? mNow.getArea() : changed));
        mNow.paste(painted.copy(isResized ? painted.getArea() : changed));
        mVersions.push_back(version);
        mAt++;
        mSpots += mBetween.back().getCount();
        forget();
        CORE_ASSERT(mNow == painted);
        CORE_ASSERT(mVersions.size() == mBetween.size() + 1);
        return true;
    }

    const PaintedGround* GroundMoments::goTo(int version)
    {
        const std::deque<int>::const_iterator it = std::find(mVersions.begin(), mVersions.end(), version);
        if (it == mVersions.end() || *it == mVersions[mAt])
        {
            return nullptr;
        }
        const std::size_t wanted = (std::size_t)(it - mVersions.begin());
        while (mAt > wanted) // Bounded: one nearer each time
        {
            swap(--mAt);
        }
        while (mAt < wanted) // Bounded: one nearer each time
        {
            swap(mAt++);
        }
        CORE_ASSERT(mVersions[mAt] == version);
        return &mNow;
    }

    void GroundMoments::clear()
    {
        mVersions.clear();
        mBetween.clear();
        mAt = 0;
        mSpots = 0;
    }

    void GroundMoments::swap(std::size_t which)
    {
        CORE_ASSERT(which < mBetween.size());
        PaintedGround::Patch& patch = mBetween[which];
        PaintedGround::Patch other = mNow.copy(patch.across == mNow.getAcross() ? patch.area : mNow.getArea());
        mNow.paste(patch);
        mSpots = mSpots - patch.getCount() + other.getCount();
        patch = std::move(other);
        CORE_ASSERT(mSpots >= patch.getCount());
    }

    void GroundMoments::forget()
    {
        while (mSpots > MOST_SPOTS && mAt > 1) // Bounded: takes one away each time
        {
            mSpots -= mBetween.front().getCount();
            mBetween.pop_front();
            mVersions.pop_front();
            mAt--;
        }
        CORE_ASSERT(mAt < mVersions.size());
    }
}
