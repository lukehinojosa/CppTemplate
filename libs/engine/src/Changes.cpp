#include "Changes.h"

#include <algorithm>
#include <cmath>

#include "RayScene.h"
#include "core/Assert.h"

namespace engine
{
    namespace
    {
        constexpr float JUMP_TURN = 0.9f; // About 25 degrees
        constexpr float FAR_ENOUGH = 0.05f; // Metres, or how much something has turned
        constexpr float DIFFERENT = 0.15f; // Of the brighter one. A flickering flame shouldn't keep everything in a hurry.
        constexpr float FAINT = 0.02f; // Differences that nobody would see
        constexpr float SUN_TURN = 0.9994f; // About two degrees, in one frame
        constexpr float STILL = 1e-5f;

        Vector3 getPlace(const graphics::RaySolid& solid)
        {
            CORE_ASSERT(std::isfinite(solid.place[3]));
            return { solid.place[3], solid.place[7], solid.place[11] };
        }

        bool isOtherLight(Vector3 a, Vector3 b)
        {
            const float most = std::max({ a.x, a.y, a.z, b.x, b.y, b.z });
            const float apart = std::max({ std::abs(a.x - b.x), std::abs(a.y - b.y), std::abs(a.z - b.z) });
            CORE_ASSERT(std::isfinite(most) && std::isfinite(apart));
            return apart > std::max(most * DIFFERENT, FAINT);
        }

        // Between two frames
        bool isStill(const Changes::Around& a, const Changes::Around& b)
        {
            const float apart = distance(a.sunDirection, b.sunDirection) + distance(a.sun, b.sun) + distance(a.above, b.above) + distance(a.level, b.level) +
                                distance(a.below, b.below);
            CORE_ASSERT(std::isfinite(apart));
            return apart < STILL;
        }

        bool isSameKind(const graphics::RaySolid& a, const graphics::RaySolid& b)
        {
            return a.shape == b.shape && a.marks == b.marks;
        }

        bool hasChanged(const graphics::RaySolid& before, const graphics::RaySolid& now)
        {
            CORE_ASSERT(isSameKind(before, now));
            const bool isRestless = (now.marks & RayScene::IS_RESTLESS) != 0;
            const bool isElsewhere = !isRestless && !std::equal(before.place.begin(), before.place.end(), now.place.begin(),
                                                                [](float a, float b) { return std::abs(a - b) <= FAR_ENOUGH; });
            const bool isColored = !std::equal(before.color.begin(), before.color.end(), now.color.begin(), [](float a, float b) { return std::abs(a - b) <= DIFFERENT; });
            CORE_ASSERT(before.glow[0] >= 0.0f && now.glow[0] >= 0.0f);
            return isElsewhere || isColored || isOtherLight({ before.glow[0], before.glow[1], before.glow[2] }, { now.glow[0], now.glow[1], now.glow[2] });
        }

        // Such as a torch in a hand
        bool hasMoved(const Light& before, const Light& now)
        {
            const float far = std::max(now.range * 0.02f, FAR_ENOUGH);
            CORE_ASSERT(std::isfinite(far) && far > 0.0f);
            return distance(before.position, now.position) > far || (now.kind != LightKind::POINT && distance(before.direction, now.direction) > FAR_ENOUGH);
        }

        // Whether it lights other places all at once, or with another light
        bool isAnother(const Light& before, const Light& now)
        {
            CORE_ASSERT(before.intensity >= 0.0f && now.intensity >= 0.0f);
            const bool hasJumped = distance(before.position, now.position) > now.range * 0.25f ||
                                   (now.kind != LightKind::POINT && dot(normalize(before.direction), normalize(now.direction)) < JUMP_TURN);
            return before.kind != now.kind || hasJumped || isOtherLight(toLight(before.color, before.intensity), toLight(now.color, now.intensity));
        }
    }

    void Changes::add(Places& places, Vector3 place, float reach)
    {
        CORE_ASSERT(reach > 0.0f);
        const auto isInside = [place, reach](const Vector4& other) { return distance(place, { other.x, other.y, other.z }) + reach <= other.w * 1.2f; };
        if (std::any_of(places.begin(), places.end(), isInside))
        {
            return;
        }
        if (!places.isFull())
        {
            (void)places.push({ place.x, place.y, place.z, reach }); // There's room
            return;
        }
        // One around both, as anything is better than leaving it out
        Vector4& last = places[places.size() - 1];
        const Vector3 other = { last.x, last.y, last.z };
        const float across = std::max(distance(place, other) + reach + last.w, 0.0f) * 0.5f;
        const Vector3 middle = (place + other) * 0.5f;
        last = { middle.x, middle.y, middle.z, across + std::abs(last.w - reach) * 0.5f };
        CORE_ASSERT(last.w >= reach);
    }

    // Those before and after whatever came or went are where they were in the list
    void Changes::lookAtSolids(std::span<const graphics::RaySolid> solids)
    {
        const std::size_t shorter = std::min(mSolids.size(), solids.size());
        std::size_t same = shorter; // From the start
        if (mSolids.size() != solids.size())
        {
            same = (std::size_t)(std::mismatch(mSolids.begin(), mSolids.begin() + (std::ptrdiff_t)shorter, solids.begin(), isSameKind).first - mSolids.begin());
        }
        std::size_t after = 0; // From the end
        while (after < shorter - same && isSameKind(mSolids[mSolids.size() - 1 - after], solids[solids.size() - 1 - after])) // Bounded: to the start of the shorter list
        {
            after++;
        }
        CORE_ASSERT(same + after <= shorter);
        for (std::size_t i = same; i < mSolids.size() - after; i++)
        {
            add(mMoved, getPlace(mSolids[i]), REACH);
        }
        std::for_each(solids.begin() + (std::ptrdiff_t)same, solids.end() - (std::ptrdiff_t)after, [this](const graphics::RaySolid& solid) { add(mMoved, getPlace(solid), REACH); });
        std::vector<graphics::RaySolid> now(solids.begin(), solids.end());
        for (std::size_t i = 0; i < now.size(); i++)
        {
            const bool isBefore = i < same;
            if (!isBefore && i < now.size() - after)
            {
                continue;
            }
            const graphics::RaySolid& before = mSolids[isBefore ? i : mSolids.size() - (now.size() - i)];
            if (!isSameKind(before, now[i]) || hasChanged(before, now[i]))
            {
                add(mMoved, getPlace(before), REACH);
                add(mMoved, getPlace(now[i]), REACH);
                continue;
            }
            now[i] = before; // So that small steps add up
        }
        mSolids = std::move(now);
        CORE_ASSERT(mSolids.size() == solids.size());
    }

    void Changes::lookAtLights(std::span<const Light> lights)
    {
        const auto tellOf = [](Places& places, const Light& light) { light.intensity > 0.0f ? add(places, light.position, std::max(light.range, 0.1f)) : void(); };
        const auto tell = [this, tellOf](const Light& light) { tellOf(mLit, light); };
        const std::size_t shorter = std::min(mLights.size(), lights.size());
        for (std::size_t i = 0; i < shorter; i++)
        {
            const bool isLit = isAnother(mLights[i], lights[i]);
            if (isLit || hasMoved(mLights[i], lights[i]))
            {
                tellOf(isLit ? mLit : mMoved, mLights[i]);
                tellOf(isLit ? mLit : mMoved, lights[i]);
                mLights[i] = lights[i];
            }
        }
        std::for_each(mLights.begin() + (std::ptrdiff_t)shorter, mLights.end(), tell);
        std::for_each(lights.begin() + (std::ptrdiff_t)shorter, lights.end(), tell);
        mLights.resize(shorter);
        mLights.insert(mLights.end(), lights.begin() + (std::ptrdiff_t)shorter, lights.end());
        CORE_ASSERT(mLights.size() == lights.size());
    }

    void Changes::look(std::span<const graphics::RaySolid> solids, std::span<const Light> lights, const Around& around)
    {
        mMoved.clear();
        mLit.clear();
        const bool isAroundStill = isStill(mAround, around);
        const bool hasSun = std::max({ around.sun.x, around.sun.y, around.sun.z, mAround.sun.x, mAround.sun.y, mAround.sun.z }) > FAINT;
        const bool hasTurned = hasSun && dot(around.sunDirection, mAround.sunDirection) < SUN_TURN;
        if (!mHasBefore || hasTurned || isOtherLight(mAround.sun, around.sun) || isOtherLight(mAround.above, around.above) ||
            isOtherLight(mAround.level, around.level) || isOtherLight(mAround.below, around.below))
        {
            add(mLit, {}, EVERYWHERE);
        }
        mAround = around;
        if (!mHasBefore)
        {
            mSolids.assign(solids.begin(), solids.end());
            mLights.assign(lights.begin(), lights.end());
            mHasBefore = true;
            mIsCalm = false;
            return;
        }
        lookAtSolids(solids);
        lookAtLights(lights);
        mIsCalm = isAroundStill && mMoved.empty() && mLit.empty();
        CORE_ASSERT(mMoved.size() <= MOST && mLit.size() <= MOST);
        CORE_ASSERT(mSolids.size() == solids.size());
    }

    void Changes::moveOrigin(Vector3 by)
    {
        CORE_ASSERT(std::isfinite(length(by)));
        for (graphics::RaySolid& solid : mSolids)
        {
            solid.place[3] -= by.x;
            solid.place[7] -= by.y;
            solid.place[11] -= by.z;
        }
        std::for_each(mLights.begin(), mLights.end(), [by](Light& light) { light.position -= by; });
        CORE_ASSERT(mHasBefore || mSolids.empty());
    }

    void Changes::forget()
    {
        mSolids.clear();
        mLights.clear();
        mMoved.clear();
        mLit.clear();
        mHasBefore = false;
        CORE_ASSERT(getMoved().empty() && getLit().empty());
    }
}
