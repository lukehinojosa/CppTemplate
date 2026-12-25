#include "objects/Rewinder.h"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <utility>

#include <core/Assert.h>
#include <core/Snapshot.h>
#include <engine/Camera.h>
#include <engine/Effects.h>

#include "objects/World.h"

namespace objects
{
    namespace
    {
        constexpr double MOST_SHARE = 0.1; // Of all the time there is, for keeping moments

        double readClock()
        {
            return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count();
        }

        // Something that's kept besides the objects, or null when there isn't one
        template<typename T> Moment::Shared keepOne(T* pThing, const Moment::Shared& pLast)
        {
            if (pThing == nullptr)
            {
                return nullptr;
            }
            core::Snapshot snapshot;
            snapshot(*pThing);
            const std::span<const std::byte> bytes = snapshot.getFilled();
            const bool isSame = pLast != nullptr && std::equal(bytes.begin(), bytes.end(), pLast->bytes.begin(), pLast->bytes.end());
            return isSame ? pLast : std::make_shared<const Moment::Part>(Moment::Part{ {}, { bytes.begin(), bytes.end() } });
        }

        template<typename T> void putBack(T* pThing, const Moment::Shared& pKept)
        {
            if (pThing != nullptr && pKept != nullptr)
            {
                core::Snapshot snapshot(pKept->bytes);
                snapshot(*pThing);
            }
        }
    }

    bool Rewinder::isOf(const World& world) const
    {
        const World* pGlobal = world.getGlobal();
        CORE_ASSERT(pGlobal != &world);
        return !mMoments.empty() && mpWorld == &world && mStarts == world.getStarts() && mpGlobal == pGlobal && (pGlobal == nullptr || mGlobalStarts == pGlobal->getStarts());
    }

    void Rewinder::clear()
    {
        mMoments.clear();
        mShown = 0;
        mBytes = 0;
        mpWorld = nullptr;
        mpGlobal = nullptr;
        mNext = 0.0;
        CORE_ASSERT(!isBack());
    }

    void Rewinder::keep(World& world, Pace pace)
    {
        if (!world.isPlaying())
        {
            clear();
            return;
        }
        if (!isOf(world))
        {
            clear();
        }
        // Bounded: each time leaves one less
        while (isBack())
        {
            dropNewest();
        }
        const bool isNew = mMoments.empty() || world.getPlayedSeconds() > mMoments.back().level.seconds;
        const double now = readClock();
        if (!isNew || (pace == Pace::LIGHT && now < mNext))
        {
            return;
        }
        add(world);
        mCost = readClock() - now;
        mNext = now + mCost / MOST_SHARE;
        CORE_ASSERT(mCost >= 0.0);
    }

    void Rewinder::keepNow(World& world)
    {
        CORE_ASSERT(!isBack());
        if (!isOf(world) || !world.isPlaying())
        {
            return;
        }
        if (world.getPlayedSeconds() <= mMoments.back().level.seconds)
        {
            dropNewest(); // Which the world has gone on from, though not by a whole step
        }
        add(world);
        CORE_ASSERT(isOf(world));
    }

    void Rewinder::add(World& world)
    {
        const Services& services = world.getServices();
        World* pGlobal = world.getGlobal();
        const Whole* pLast = !mMoments.empty() ? &mMoments.back() : nullptr;
        Whole whole;
        whole.level = world.keepMoment(pLast != nullptr ? &pLast->level : nullptr);
        if (pGlobal != nullptr && pGlobal->isPlaying())
        {
            whole.global = pGlobal->keepMoment(pLast != nullptr && pLast->global.pRest != nullptr ? &pLast->global : nullptr);
        }
        whole.pCamera = keepOne(services.pCamera, pLast != nullptr ? pLast->pCamera : nullptr);
        whole.pEffects = keepOne(services.pEffects, pLast != nullptr ? pLast->pEffects : nullptr);
        whole.number = ++mLastNumber;
        mBytes += countOwn(whole);
        mMoments.push_back(std::move(whole));
        mpWorld = &world;
        mpGlobal = pGlobal;
        mStarts = world.getStarts();
        mGlobalStarts = pGlobal != nullptr ? pGlobal->getStarts() : 0;
        // Bounded: each time leaves one less
        while (mMoments.size() > 1 && (getSecondsBack(0) > MOST_SECONDS || mBytes > MOST_BYTES))
        {
            dropOldest();
        }
        mShown = mMoments.size() - 1;
        CORE_ASSERT(!isBack());
    }

    std::size_t Rewinder::countOwn(const Whole& whole)
    {
        std::size_t bytes = sizeof(Whole);
        const auto count = [&bytes](const Moment::Shared& pPart)
        {
            CORE_ASSERT(pPart == nullptr || pPart.use_count() > 0);
            bytes += pPart != nullptr && pPart.use_count() == 1 ? sizeof(Moment::Part) + pPart->bytes.capacity() : 0;
        };
        for (const Moment* pMoment : { &whole.level, &whole.global })
        {
            std::for_each(pMoment->objects.begin(), pMoment->objects.end(), count);
            bytes += pMoment->objects.capacity() * sizeof(Moment::Shared);
            count(pMoment->pRest);
        }
        count(whole.pCamera);
        count(whole.pEffects);
        CORE_ASSERT(bytes > 0);
        return bytes;
    }

    void Rewinder::dropNewest()
    {
        CORE_ASSERT(!mMoments.empty());
        mBytes -= std::min(mBytes, countOwn(mMoments.back()));
        mMoments.pop_back();
        mShown = std::min(mShown, mMoments.empty() ? 0 : mMoments.size() - 1);
    }

    void Rewinder::dropOldest()
    {
        CORE_ASSERT(!mMoments.empty());
        mBytes -= std::min(mBytes, countOwn(mMoments.front()));
        mMoments.pop_front();
        mShown = mShown > 0 ? mShown - 1 : 0;
    }

    double Rewinder::getSecondsBack(std::size_t which) const
    {
        if (mMoments.empty() || !CORE_ASSERT(which < mMoments.size()))
        {
            return 0.0;
        }
        const double back = mMoments.back().level.seconds - mMoments[which].level.seconds;
        CORE_ASSERT(back >= 0.0);
        return back;
    }

    std::uint64_t Rewinder::getNumber(std::size_t which) const
    {
        const std::uint64_t number = CORE_ASSERT(which < mMoments.size()) ? mMoments[which].number : 0;
        CORE_ASSERT(number <= mLastNumber);
        return number;
    }

    std::size_t Rewinder::find(double secondsBack) const
    {
        if (mMoments.empty() || !CORE_ASSERT(std::isfinite(secondsBack)))
        {
            return 0;
        }
        const double wanted = mMoments.back().level.seconds - secondsBack;
        const auto isBefore = [](const Whole& whole, double seconds) { return whole.level.seconds < seconds; };
        const std::size_t after = (std::size_t)(std::lower_bound(mMoments.begin(), mMoments.end(), wanted, isBefore) - mMoments.begin());
        if (after == 0 || after == mMoments.size())
        {
            return after == 0 ? 0 : mMoments.size() - 1;
        }
        CORE_ASSERT(mMoments[after - 1].level.seconds <= wanted);
        return wanted - mMoments[after - 1].level.seconds < mMoments[after].level.seconds - wanted ? after - 1 : after;
    }

    void Rewinder::goTo(World& world, std::size_t which)
    {
        if (!CORE_ASSERT(isOf(world)) || !CORE_ASSERT(which < mMoments.size()))
        {
            return;
        }
        const Whole& whole = mMoments[which];
        if (whole.global.pRest != nullptr)
        {
            world.getGlobal()->goTo(whole.global); // First, as what's in the level can point at what's in it
        }
        world.goTo(whole.level);
        putBack(world.getServices().pCamera, whole.pCamera);
        putBack(world.getServices().pEffects, whole.pEffects);
        mShown = which;
    }
}
