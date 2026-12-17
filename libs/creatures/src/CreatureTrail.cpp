#include <algorithm>
#include <cmath>

#include "core/Assert.h"
#include "creatures/Creature.h"

using engine::Vector3;

// How a long Creature's body follows its head
namespace creatures
{
    void Creature::startTrail()
    {
        const Vector3 back = -mPlace.getForward();
        CORE_ASSERT(!mTrail.empty());
        CORE_ASSERT(mSpacing > 0.0f);
        for (std::size_t i = 0; i < mTrail.size(); i++)
        {
            mTrail[mTrail.size() - 1 - i] = { mPlace.position + back * (mSpacing * (float)i), mPlace.getUp() };
        }
        mNewest = mTrail.size() - 1;
        mTrailCount = mTrail.size();
    }

    void Creature::follow(float moved)
    {
        const std::size_t size = mTrail.size();
        CORE_ASSERT(size > 2);
        CORE_ASSERT(mTrailCount >= 2 && mTrailCount <= size);
        for (std::size_t i = 0; i < size; i++)
        {
            const Vector3 newest = mTrail[mNewest].place;
            const Vector3 before = mTrail[(mNewest + size - 1) % size].place;
            const float past = distance(mPlace.position, newest);
            if (moved < 0.0f && mTrailCount > 2 && distance(mPlace.position, before) < mSpacing)
            {
                mNewest = (mNewest + size - 1) % size; // Walking back over it
                mTrailCount--;
                continue;
            }
            if (moved < 0.0f || past < mSpacing)
            {
                return;
            }
            mNewest = (mNewest + 1) % size;
            mTrail[mNewest] = { engine::lerp(newest, mPlace.position, mSpacing / past), mPlace.getUp() };
            mTrailCount = std::min(mTrailCount + 1, size);
        }
    }

    Vector3 Creature::findTrailPoint(float behind, Vector3& up) const
    {
        const std::size_t size = mTrail.size();
        const Trail& newest = mTrail[mNewest];
        const float past = distance(mPlace.position, newest.place);
        CORE_ASSERT(size > 2);
        CORE_ASSERT(std::isfinite(behind));
        up = mPlace.getUp();
        if (behind <= 0.0f)
        {
            return mPlace.position - mPlace.getForward() * behind;
        }
        if (behind < past)
        {
            return engine::lerp(mPlace.position, newest.place, behind / past);
        }
        const float steps = (behind - past) / mSpacing;
        const std::size_t whole = std::min((std::size_t)steps, mTrailCount - 2);
        const Trail& near = mTrail[(mNewest + size - whole) % size];
        const Trail& far = mTrail[(mNewest + size - whole - 1) % size];
        const float share = steps - (float)whole; // Beyond the end it carries on straight
        up = normalize(engine::lerp(near.up, far.up, std::min(share, 1.0f)));
        return engine::lerp(near.place, far.place, share);
    }

    Frame Creature::findOnTrail(float behind) const
    {
        Vector3 up{};
        Vector3 unused{};
        const Vector3 place = findTrailPoint(behind, up);
        const float reach = mSpacing * 3.0f;
        const Vector3 ahead = findTrailPoint(behind - reach, unused) - findTrailPoint(behind + reach, unused);
        CORE_ASSERT(std::isfinite(dot(ahead, ahead)));
        return makeFrame(place, up, length(ahead) > reach * 0.1f ? ahead : mPlace.getForward());
    }
}
