#include "engine/LooseGrains.h"

#include <algorithm>
#include <cmath>

#include <core/Assert.h>
#include <cyclone/shapeQueries.h>

#include "GrainNumbers.h"
#include "engine/Conversions.h"
#include "engine/Parallel.h"

namespace engine
{
    namespace
    {
        constexpr int PARTS = 2; // Of a step, as what's thrown goes far in a whole one
        constexpr int AT_ONCE = 400; // Grains, at least, for another thread to be worth it
        constexpr float SAND = 1600.0f; // Kilograms a cubic metre
        constexpr float NOTICED = 0.02f; // Metres a second, that something has to be pushed for it to wake
        constexpr float SINKS = 0.13f; // Metres a second
        constexpr float FASTEST = 40.0f;
        constexpr float NO_WATER = -1.0e6f;
        constexpr float PULL = 9.81f;
        constexpr float BALL = 0.2387f; // A ball's radius cubed, next to what's in it
    }

    void LooseGrains::clear()
    {
        mGrains.clear();
        mHandfuls.clear();
        mVersion++;
        CORE_ASSERT(mGrains.empty());
    }

    void LooseGrains::putBack(const Kept& kept)
    {
        mGrains = kept.grains;
        mHandfuls = kept.handfuls;
        mSandVersion = -1;
        mVersion++;
        CORE_ASSERT(mGrains.size() <= MOST);
    }

    std::size_t LooseGrains::count(State state) const
    {
        CORE_ASSERT(state != State::GONE); // Those are taken out at once
        return (std::size_t)std::count_if(mGrains.begin(), mGrains.end(), [state](const Grain& grain) { return grain.state == state; });
    }

    double LooseGrains::getCubicMetres(const LooseSand& sand) const
    {
        std::int64_t amount = 0;
        std::for_each(mGrains.begin(), mGrains.end(), [&amount](const Grain& grain) { amount += grain.amount; });
        CORE_ASSERT(amount >= 0);
        return (double)amount * sand.getSmallest();
    }

    const LooseGrains::Handful* LooseGrains::findHandful(int number) const
    {
        const std::vector<Handful>::const_iterator it = std::find_if(mHandfuls.begin(), mHandfuls.end(), [number](const Handful& handful) { return handful.number == number; });
        CORE_ASSERT(number >= 0);
        return it != mHandfuls.end() ? &*it : nullptr;
    }

    // Each one is a little further along three numbers that never fall into step, which leaves no gaps and no clumps
    Vector3 LooseGrains::findInBall(std::size_t which, std::size_t count)
    {
        CORE_ASSERT(which < count);
        const float share = ((float)which + 0.5f) / (float)count;
        const float up = 1.0f - 2.0f * (float)std::fmod((double)which * 0.7548776662466927, 1.0);
        const float turn = 6.2831853f * (float)std::fmod((double)which * 0.5698402909980532, 1.0);
        const float aside = std::sqrt(std::max(1.0f - up * up, 0.0f));
        const Vector3 way = { std::cos(turn) * aside, up, std::sin(turn) * aside };
        return way * (std::cbrt(share) * findLumps(way));
    }

    float LooseGrains::findLumps(Vector3 way)
    {
        return 1.0f + 0.05f * std::sin(way.x * 5.1f + 1.3f) * std::sin(way.y * 4.3f + 0.4f) + 0.05f * std::sin(way.z * 6.7f + way.x * 3.1f);
    }

    // What lies still longest goes back into the sand below it
    void LooseGrains::makeRoom(LooseSand& sand, std::size_t count)
    {
        CORE_ASSERT(count <= MOST);
        std::size_t over = mGrains.size() + count > MOST ? mGrains.size() + count - MOST : 0;
        for (const State state : { State::LYING, State::FREE })
        {
            for (Grain& grain : mGrains)
            {
                if (over > 0 && grain.state == state)
                {
                    grain.state = State::GONE;
                    over--;
                }
            }
        }
        settle(sand);
        CORE_ASSERT(mGrains.size() <= MOST);
    }

    std::vector<LooseGrains::Spot> LooseGrains::findBowl(const LooseSand& sand, Vector3 place, float cubicMetres)
    {
        constexpr float WIDE = 1.12f; // Next to the cube root of what it holds
        const float radius = std::max(std::cbrt(cubicMetres) * WIDE, sand.getCell() * 1.5f);
        const GroundPoint low = sand.findPoint(place.x - radius, place.z - radius);
        const GroundPoint high = sand.findPoint(place.x + radius, place.z + radius);
        std::vector<Spot> spots;
        float shares = 0.0f;
        for (int z = low.z; z <= high.z; z++)
        {
            for (int x = low.x; x <= high.x; x++)
            {
                const float away = std::hypot((float)x * sand.getCell() - place.x, (float)z * sand.getCell() - place.z) / radius;
                if (away < 1.0f && sand.isLoose({ x, z }))
                {
                    spots.push_back({ { x, z }, 1.0f - away * away });
                    shares += spots.back().deep;
                }
            }
        }
        CORE_ASSERT(cubicMetres > 0.0f);
        CORE_ASSERT(std::isfinite(shares));
        const float each = shares > 0.0f ? cubicMetres / (shares * sand.getCell() * sand.getCell()) : 0.0f;
        std::for_each(spots.begin(), spots.end(), [each](Spot& spot) { spot.deep *= each; });
        return spots;
    }

    int LooseGrains::scoop(LooseSand& sand, Vector3 place, float cubicMetres)
    {
        const float wanted = std::clamp(cubicMetres, 0.0f, MOST_AT_ONCE);
        const std::vector<Spot> spots = wanted > 0.0f ? findBowl(sand, place, wanted) : std::vector<Spot>();
        double taken = 0.0;
        double damp = 0.0;
        for (const Spot& spot : spots)
        {
            const float wet = sand.getDamp(spot.point);
            const double got = (double)sand.dig(spot.point, spot.deep);
            taken += got;
            damp += got * (double)wet;
        }
        CORE_ASSERT(taken >= 0.0);
        if (taken <= 0.0)
        {
            return 0;
        }
        mLast++;
        mHandfuls.push_back({ place, std::cbrt((float)taken * BALL), (float)(damp / taken), (float)taken, mLast });
        gather(sand, spots, mHandfuls.back());
        mVersion++;
        return mLast;
    }

    // From where it was, which it takes a moment to come up from
    void LooseGrains::gather(LooseSand& sand, std::span<const Spot> spots, const Handful& handful)
    {
        const std::size_t count = std::max((std::size_t)(handful.cubicMetres / (APART * APART * APART)), (std::size_t)1);
        const float cell = sand.getCell();
        std::int64_t amount = std::llround((double)handful.cubicMetres / sand.getSmallest());
        makeRoom(sand, count);
        for (std::size_t i = 0; i < count; i++)
        {
            const GroundPoint point = spots[i * spots.size() / count].point;
            const std::int64_t each = amount / (std::int64_t)(count - i);
            const std::uint32_t mixed = mixNumber(i + (std::size_t)handful.number * 7919);
            const Vector3 at = { ((float)point.x + takeShare(mixed, 0) - 0.5f) * cell, sand.getHeight(point) + takeShare(mixed, 8) * 0.02f, ((float)point.z + takeShare(mixed, 16) - 0.5f) * cell };
            amount -= each;
            mGrains.push_back({ at, findInBall(i, count), 0.0f, (std::uint16_t)std::min<std::int64_t>(each, UINT16_MAX), State::HELD, (std::uint8_t)std::lround(handful.damp * 255.0f), (std::uint8_t)(mixed >> 24u), (std::uint8_t)handful.number });
        }
        CORE_ASSERT(amount == 0);
        CORE_ASSERT(mGrains.size() <= MOST);
    }

    void LooseGrains::carry(int number, Vector3 place)
    {
        CORE_ASSERT(std::isfinite(place.x + place.y + place.z));
        const std::vector<Handful>::iterator it = std::find_if(mHandfuls.begin(), mHandfuls.end(), [number](const Handful& handful) { return handful.number == number; });
        if (it != mHandfuls.end())
        {
            it->place = place;
            mVersion++;
        }
    }

    void LooseGrains::letGo(int number, Vector3 speed)
    {
        constexpr float DRY_SPREADS = 0.35f; // Metres a second
        constexpr float DAMP_SPREADS = 0.05f;
        const Handful* pHandful = findHandful(number);
        CORE_ASSERT(std::isfinite(length(speed)));
        if (pHandful == nullptr)
        {
            return;
        }
        const float spreads = DRY_SPREADS + (DAMP_SPREADS - DRY_SPREADS) * pHandful->damp;
        for (std::size_t i = 0; i < mGrains.size(); i++)
        {
            Grain& grain = mGrains[i];
            if (grain.state == State::HELD && grain.handful == (std::uint8_t)number)
            {
                const std::uint32_t mixed = mixNumber(i);
                const Vector3 stray = { takeShare(mixed, 0) - 0.5f, takeShare(mixed, 8) - 0.5f, takeShare(mixed, 16) - 0.5f };
                grain.speed = speed + (grain.speed * 0.4f + stray) * spreads;
                grain.state = State::FREE;
                grain.waited = 0.0f;
            }
        }
        std::erase_if(mHandfuls, [number](const Handful& handful) { return handful.number == number; });
        mVersion++;
        CORE_ASSERT(findHandful(number) == nullptr);
    }

    void LooseGrains::drop(const LooseSand& sand, Vector3 place, float cubicMetres, Vector3 speed, float damp)
    {
        const float wanted = std::clamp(cubicMetres, 0.0f, MOST_AT_ONCE);
        const float radius = std::cbrt(wanted * BALL);
        const std::size_t count = std::min((std::size_t)(wanted / (APART * APART * APART)), MOST - std::min(MOST, mGrains.size()));
        std::int64_t amount = std::llround((double)wanted / sand.getSmallest());
        CORE_ASSERT(std::isfinite(length(place) + length(speed)));
        for (std::size_t i = 0; i < count; i++)
        {
            const std::int64_t each = amount / (std::int64_t)(count - i);
            amount -= each;
            mGrains.push_back({ place + findInBall(i, count) * radius, speed, 0.0f, (std::uint16_t)std::min<std::int64_t>(each, UINT16_MAX), State::FREE, (std::uint8_t)std::lround(std::clamp(damp, 0.0f, 1.0f) * 255.0f), (std::uint8_t)(mixNumber(i) >> 24u) });
        }
        mVersion++;
        CORE_ASSERT(mGrains.size() <= MOST);
    }

    void LooseGrains::hold(float dt)
    {
        for (Handful& handful : mHandfuls)
        {
            handful.held += dt;
            const float share = std::min(dt / std::max(GATHERS - handful.held + dt, dt), 1.0f);
            for (Grain& grain : mGrains)
            {
                if (grain.state == State::HELD && grain.handful == (std::uint8_t)handful.number)
                {
                    grain.place = grain.place + (handful.place + grain.speed * handful.radius - grain.place) * share;
                }
            }
        }
        CORE_ASSERT(dt > 0.0f);
    }

    void LooseGrains::lookAround(const Around& around, float dt)
    {
        constexpr float FALLS = 0.1f; // Metres a step at most, for what has just been let go
        mNear.clear();
        mMiddle = around.middle;
        mLowest = { 1.0e9f, 1.0e9f, 1.0e9f };
        mHighest = mLowest * -1.0f;
        float fastest = 0.0f;
        for (const Grain& grain : mGrains)
        {
            if (grain.state != State::HELD)
            {
                mLowest = { std::min(mLowest.x, grain.place.x), std::min(mLowest.y, grain.place.y), std::min(mLowest.z, grain.place.z) };
                mHighest = { std::max(mHighest.x, grain.place.x), std::max(mHighest.y, grain.place.y), std::max(mHighest.z, grain.place.z) };
                fastest = std::max(fastest, grain.state == State::FREE ? length(grain.speed) : 0.0f);
            }
        }
        const float room = fastest * dt + FALLS;
        for (const cyclone::Collider* pCollider : around.colliders)
        {
            CORE_ASSERT(pCollider != nullptr);
            const float reach = (float)cyclone::ShapeQueries::getReach(*pCollider);
            const Vector3 middle = toEngine(pCollider->getAxis(3));
            const Vector3 at = middle - mMiddle;
            const Vector3 off = { std::max({ mLowest.x - at.x, at.x - mHighest.x, 0.0f }), std::max({ mLowest.y - at.y, at.y - mHighest.y, 0.0f }), std::max({ mLowest.z - at.z, at.z - mHighest.z, 0.0f }) };
            if (reach < 0.0f || length(off) < reach + room) // A plane reaches everywhere
            {
                const cyclone::RigidBody* pBody = pCollider->pBody;
                mNear.push_back({ pCollider, middle, reach, pBody != nullptr ? toEngine(pBody->getLinearVelocity()) : Vector3{}, pBody != nullptr ? toEngine(pBody->getAngularVelocity()) : Vector3{} });
            }
        }
        CORE_ASSERT(mNear.size() <= around.colliders.size());
    }

    void LooseGrains::lookForWater(const Around& around)
    {
        mHasWater = false;
        if (around.findWater == nullptr)
        {
            return;
        }
        mWater.resize((std::size_t)WATER * WATER);
        for (std::size_t i = 0; i < mWater.size(); i++)
        {
            const std::size_t row = i / WATER;
            const float x = (float)(i % WATER) / (float)(WATER - 1);
            const float z = (float)row / (float)(WATER - 1);
            mWater[i] = around.findWater(mLowest.x + (mHighest.x - mLowest.x) * x, mLowest.z + (mHighest.z - mLowest.z) * z);
            mHasWater = mHasWater || mWater[i] > mLowest.y - 1.0f;
        }
        CORE_ASSERT(mHighest.x >= mLowest.x);
    }

    float LooseGrains::readWater(Vector3 place) const
    {
        if (!mHasWater)
        {
            return NO_WATER;
        }
        const auto find = [](float at, float low, float high) { return high > low ? std::clamp((int)std::lround((at - low) / (high - low) * (float)(WATER - 1)), 0, WATER - 1) : 0; };
        const int x = find(place.x, mLowest.x, mHighest.x);
        const int z = find(place.z, mLowest.z, mHighest.z);
        CORE_ASSERT(mWater.size() == (std::size_t)WATER * WATER);
        return mWater[LooseSand::findPlace(x, z, WATER)];
    }

    void LooseGrains::fall(float dt)
    {
        const float slows = std::exp(-9.0f * dt);
        CORE_ASSERT(dt > 0.0f);
        mFree.clear();
        for (std::size_t i = 0; i < mGrains.size(); i++)
        {
            Grain& grain = mGrains[i];
            if (grain.state != State::FREE)
            {
                continue;
            }
            mFree.push_back((std::int32_t)i);
            mBefore[i] = grain.place;
            mTouching[i] = Held::NO;
            grain.speed.y -= PULL * dt;
            if (grain.place.y < readWater(grain.place))
            {
                const Vector3 sinking = { 0.0f, -SINKS, 0.0f };
                grain.speed = sinking + (grain.speed - sinking) * slows;
                grain.damp = 255;
            }
            const float speed = length(grain.speed);
            grain.speed = speed > FASTEST ? grain.speed * (FASTEST / speed) : grain.speed;
            grain.place = grain.place + grain.speed * dt;
        }
    }

    bool LooseGrains::isCalm(const LooseSand& sand) const
    {
        const bool isStill = std::none_of(mGrains.begin(), mGrains.end(), [](const Grain& grain) { return grain.state == State::FREE; });
        const bool isLeftAlone = std::none_of(mNear.begin(), mNear.end(), [](const Near& near) { return near.pCollider->pBody != nullptr && near.pCollider->pBody->isAwake(); });
        CORE_ASSERT(mSteps >= 0);
        return isStill && isLeftAlone && sand.getVersion() == mSandVersion;
    }

    void LooseGrains::step(LooseSand& sand, const Around& around, float dt)
    {
        CORE_ASSERT(dt > 0.0f);
        mSplash = {};
        if (mGrains.empty())
        {
            return;
        }
        hold(dt);
        lookAround(around, dt);
        mSteps = (mSteps + 1) % 1000000;
        mVersion += mHandfuls.empty() ? 0 : 1;
        if (count(State::HELD) == mGrains.size() || isCalm(sand))
        {
            return;
        }
        lookForWater(around);
        const std::size_t size = mGrains.size();
        mBefore.resize(size);
        mShoves.resize(size);
        mTouching.resize(size);
        mHits.assign(size, {});
        takeCells();
        wake(sand);
        const float part = dt / (float)PARTS;
        for (int i = 0; i < PARTS; i++)
        {
            fall(part);
            const int moving = (int)mFree.size();
            sort();
            parallelFor(moving, [this](int first, int end) { pushApart(first, end); }, AT_ONCE);
            parallelFor(moving, [this, &sand, part](int first, int end) { meet(first, end, sand, part); }, AT_ONCE);
            stack(part);
            noteSplash(sand);
        }
        pushThings(sand, dt);
        settle(sand);
        mSandVersion = sand.getVersion();
        mVersion++;
        CORE_ASSERT(mGrains.size() <= size);
    }

    void LooseGrains::noteSplash(const LooseSand& sand)
    {
        if (!mHasWater)
        {
            return;
        }
        const float before = mSplash.cubicMetres;
        Vector3 place = mSplash.place * before;
        Vector3 speed = mSplash.speed * before;
        for (const std::int32_t which : mFree)
        {
            const std::size_t i = (std::size_t)which;
            const Grain& grain = mGrains[i];
            const float level = grain.state == State::FREE ? readWater(grain.place) : NO_WATER;
            if (grain.place.y < level && mBefore[i].y >= level)
            {
                const float share = (float)((double)grain.amount * sand.getSmallest());
                mSplash.cubicMetres += share;
                place = place + grain.place * share;
                speed = speed + grain.speed * share;
            }
        }
        if (mSplash.cubicMetres > before)
        {
            mSplash.place = place / mSplash.cubicMetres;
            mSplash.speed = speed / mSplash.cubicMetres;
        }
        CORE_ASSERT(mSplash.cubicMetres >= before);
    }

    void LooseGrains::settle(LooseSand& sand)
    {
        for (const Grain& grain : mGrains)
        {
            if (grain.state == State::GONE)
            {
                sand.pour(sand.findPoint(grain.place.x, grain.place.z), (float)((double)grain.amount * sand.getSmallest()), (float)grain.damp / 255.0f);
            }
        }
        std::erase_if(mGrains, [](const Grain& grain) { return grain.state == State::GONE; });
        CORE_ASSERT(mGrains.size() <= MOST);
    }

    void LooseGrains::pushThings(const LooseSand& sand, float dt) const
    {
        const float weighs = (float)sand.getSmallest() * SAND;
        CORE_ASSERT(dt > 0.0f);
        for (std::size_t near = 0; near < mNear.size(); near++)
        {
            cyclone::RigidBody* pBody = mNear[near].pCollider->pBody;
            if (pBody == nullptr || !pBody->hasFiniteMass())
            {
                continue;
            }
            Vector3 push{};
            Vector3 place{};
            float all = 0.0f;
            float weighing = 0.0f;
            for (std::size_t i = 0; i < mHits.size(); i++)
            {
                if (mHits[i].near == (int)near)
                {
                    const float weight = weighs * (float)mGrains[i].amount;
                    const float share = length(mHits[i].push) * weight;
                    push = push + mHits[i].push * weight;
                    place = place + mGrains[i].place * share;
                    all += share;
                    weighing += share > 0.0f ? weight : 0.0f;
                }
            }
            push = push * ((float)pBody->getMass() / ((float)pBody->getMass() + weighing)); // As it's soon as fast as they are
            if (all > 0.0f && (pBody->isAwake() || length(push) > NOTICED * (float)pBody->getMass()))
            {
                pBody->setAwake();
                pBody->addForceAtPoint(toCyclone(push / dt), toCyclone(place / all + mMiddle));
            }
        }
        CORE_ASSERT(mHits.size() == mGrains.size());
    }
}
