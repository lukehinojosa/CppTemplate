#include "objects/Solid.h"

#include <algorithm>
#include <utility>

#include <core/Assert.h>
#include <core/Snapshot.h>

#include "objects/UsualEvents.h"

namespace objects
{
    void Solid::noteWater(float share, float speed)
    {
        CORE_ASSERT(share >= 0.0f && speed >= 0.0f);
        mNoted = std::clamp(share, mNoted, 1.0f); // The most, where two of them meet
        mSpeedIn = std::max(speed, mSpeedIn);
    }

    void Solid::settleWater(float dt)
    {
        constexpr float WETS = 0.005f; // Any less is only a film
        constexpr float DRIES_IN = 0.4f; // Seconds
        CORE_ASSERT(dt > 0.0f);
        const float speed = std::exchange(mSpeedIn, 0.0f);
        mUnderWater = std::exchange(mNoted, 0.0f);
        mDryFor = mUnderWater > WETS ? 0.0f : mDryFor + dt;
        const bool wasInWater = mIsInWater;
        mIsInWater = mUnderWater > WETS || (wasInWater && mDryFor < DRIES_IN);
        if (mIsInWater && !wasInWater)
        {
            tell(EnteredWater{ .speed = speed });
        }
        else if (wasInWater && !mIsInWater)
        {
            tell(LeftWater{});
        }
        CORE_ASSERT(mDryFor >= 0.0f);
    }

    void Solid::keepWater(core::Snapshot& snapshot)
    {
        snapshot(mUnderWater, mDryFor, mIsInWater);
        CORE_ASSERT(mUnderWater >= 0.0f);
    }
}
