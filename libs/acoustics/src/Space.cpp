#include "acoustics/Space.h"

#include <algorithm>
#include <chrono>
#include <utility>

#include "core/Assert.h"
#include "core/Platform.h"

namespace acoustics
{
    namespace
    {
        using Clock = std::chrono::steady_clock;
        constexpr float STILL_WITHIN = 0.1f; // Metres, as nobody holds their head quite still
        constexpr float SETTLES = 2.5f; // Times the smoothing, for echoes to come to rest before it slows down
        constexpr float RAY_BLEND = 0.1f; // One slow picture says little
        constexpr int RAY_STEP = 64; // So the number isn't always changing
        constexpr int RAYS_AT_A_TIME = 16; // A frame, without threads

        float countMilliseconds(Clock::time_point since)
        {
            return std::chrono::duration<float, std::milli>(Clock::now() - since).count();
        }
    }

    Space::~Space()
    {
        {
            const std::lock_guard<std::mutex> lock(mMutex);
            mIsStopping = true;
        }
        mWake.notify_all();
        if (mThread.joinable())
        {
            mThread.join();
        }
    }

    void Space::clear()
    {
        finish();
        mScene.clear();
        mReader.forget();
        mHeard = {};
        mRoom = {};
        CORE_ASSERT(!isInUse());
    }

    const Heard* Space::find(unsigned int id) const
    {
        const auto it = std::find_if(mHeard.begin(), mHeard.end(), [id](const Heard& heard) { return id != 0 && heard.id == id; });
        return it != mHeard.end() ? &*it : nullptr;
    }

    void Space::read(const Job& job)
    {
        CORE_ASSERT(job.dt >= 0.0f);
        mReader.smoothing = job.smoothing;
        mReader.read(job.picture, job.dt);
        mReader.findStraightWays(job.scene, job.picture.request);
    }

    void Space::runWorker()
    {
        // Bounded: until the space is gone, which stops it
        while (!mIsStopping)
        {
            {
                std::unique_lock<std::mutex> lock(mMutex);
                mWake.wait(lock, [this]() { return mIsStopping || mState.load() == State::WORKING; });
            }
            if (mIsStopping)
            {
                return;
            }
            const Clock::time_point since = Clock::now();
            if (!mJob.isTraced)
            {
                traceColumns(mJob.scene, mJob.picture, 0, mJob.picture.request.rays);
            }
            read(mJob);
            mJob.milliseconds = countMilliseconds(since);
            CORE_ASSERT(mJob.milliseconds >= 0.0f);
            const std::lock_guard<std::mutex> lock(mMutex);
            mState = State::DONE;
            mWake.notify_all();
        }
    }

    void Space::start()
    {
        CORE_ASSERT(mState.load() == State::IDLE);
        mJob.scene = mScene;
        mJob.smoothing = std::max(settings.smoothing, 0.0f) * settings.picturesPerSecond / getPicturesPerSecond();
        mJob.dt = mSinceLast;
        mJob.milliseconds = 0.0f;
        mSinceLast = 0.0f;
        mTracedTo = 0;
        if constexpr (core::HAS_THREADS)
        {
            if (!mThread.joinable())
            {
                mThread = std::thread([this]() { runWorker(); });
            }
        }
        {
            const std::lock_guard<std::mutex> lock(mMutex);
            mState = State::WORKING;
        }
        mWake.notify_all();
    }

    // For where there are no threads
    void Space::traceSome()
    {
        CORE_ASSERT(mState.load() == State::WORKING);
        const Clock::time_point since = Clock::now();
        const int rays = mJob.picture.request.rays;
        const int end = mJob.isTraced ? rays : std::min(mTracedTo + RAYS_AT_A_TIME, rays);
        if (!mJob.isTraced)
        {
            traceColumns(mJob.scene, mJob.picture, mTracedTo, end);
        }
        mTracedTo = end;
        if (end == rays)
        {
            read(mJob);
            mState = State::DONE;
        }
        mJob.milliseconds += countMilliseconds(since);
        CORE_ASSERT(mTracedTo <= rays);
    }

    void Space::collect()
    {
        if (mState.load() != State::DONE)
        {
            return;
        }
        const std::span<const Heard> heard = mReader.getHeard();
        CORE_ASSERT(heard.size() == mHeard.size());
        std::copy(heard.begin(), heard.end(), mHeard.begin());
        mRoom = mReader.getRoom();
        mMilliseconds = mJob.milliseconds;
        if (!mJob.isTraced)
        {
            mRays = mJob.picture.request.rays;
            const float each = mMilliseconds / (float)mRays;
            mEachRay = mEachRay > 0.0f ? mEachRay + (each - mEachRay) * RAY_BLEND : each;
        }
        mPictures++;
        mState = State::IDLE;
    }

    void Space::finish()
    {
        if constexpr (core::HAS_THREADS)
        {
            std::unique_lock<std::mutex> lock(mMutex);
            mWake.wait(lock, [this]() { return mState.load() != State::WORKING; });
        }
        else
        {
            for (int i = 0; i <= mJob.picture.request.rays && mState.load() == State::WORKING; i++)
            {
                traceSome();
            }
        }
        collect();
        CORE_ASSERT(mState.load() == State::IDLE);
    }

    float Space::getPicturesPerSecond() const
    {
        const bool isStill = mStillFor > std::max(settings.smoothing * SETTLES, 0.5f);
        CORE_ASSERT(settings.picturesPerSecond > 0.0f);
        return isStill ? std::clamp(settings.picturesWhenStill, 0.1f, std::max(settings.picturesPerSecond, 0.1f)) : settings.picturesPerSecond;
    }

    int Space::pickRays() const
    {
        CORE_ASSERT(settings.rays > 0);
        CORE_ASSERT(settings.busiest >= 0.0f);
        if (!core::HAS_THREADS || settings.busiest <= 0.0f || mEachRay <= 0.0f)
        {
            return settings.rays;
        }
        const float affordable = settings.busiest * 1000.0f / getPicturesPerSecond() / mEachRay;
        const int most = std::max(settings.mostRays, settings.rays);
        return std::clamp((int)std::min(affordable, (float)most) / RAY_STEP * RAY_STEP, settings.rays, most);
    }

    // Notices when anything moves, or makes a new sound
    void Space::watch(float dt)
    {
        constexpr float ENOUGH = STILL_WITHIN * STILL_WITHIN;
        const auto isStill = [this](const Source& source)
        {
            return std::any_of(mStillSources.begin(), mStillSources.end(), [&source](const Source& before)
                               { return before.id == source.id && (before.position - source.position).lengthSquared() < ENOUGH; });
        };
        const bool areStill = std::all_of(mSources.begin(), mSources.end(), isStill);
        CORE_ASSERT(dt >= 0.0f);
        mStillFor += dt;
        if (areStill && (mEars - mStillEars).lengthSquared() < ENOUGH && mScene.countChanges() == mChangesSeen)
        {
            return;
        }
        mStillFor = 0.0f;
        mStillEars = mEars;
        mStillSources = mSources;
        mChangesSeen = mScene.countChanges();
        CORE_ASSERT(mStillSources.size() == mSources.size());
    }

    void Space::update(float dt, Vec3 ears, const Sources& sources)
    {
        if (!CORE_ASSERT(dt >= 0.0f) || !CORE_ASSERT(settings.rays > 0 && settings.bounces > 0 && settings.picturesPerSecond > 0.0f))
        {
            return;
        }
        mSinceLast += dt;
        mEars = ears;
        mSources = sources;
        watch(dt);
        if constexpr (!core::HAS_THREADS)
        {
            if (mState.load() == State::WORKING)
            {
                traceSome();
            }
        }
        collect();
        const bool hasNew = std::any_of(sources.begin(), sources.end(), [this](const Source& source) { return find(source.id) == nullptr; });
        const bool isTime = mSinceLast >= 1.0f / getPicturesPerSecond() && !mIsElsewhere;
        if (mState.load() != State::IDLE || !isInUse() || (!hasNew && !isTime))
        {
            return;
        }
        Request& request = mJob.picture.request;
        request = { ears, sources, pickRays(), settings.bounces, mSeed };
        mSeed++;
        // For the most it may ever pick, as how many depends on how busy the computer is
        const int most = std::max(settings.mostRays, settings.rays);
        mJob.picture.spots.reserve((std::size_t)most * (std::size_t)Picture::countRows(settings.bounces, (int)MOST_SOURCES));
        mReader.makeRoom(most);
        mJob.picture.fit();
        mJob.isTraced = false;
        start();
    }

    bool Space::give(Picture& picture)
    {
        collect();
        if (mState.load() != State::IDLE || !isInUse())
        {
            return false;
        }
        CORE_ASSERT(picture.spots.size() == (std::size_t)picture.getWidth() * (std::size_t)picture.getHeight());
        std::swap(mJob.picture, picture);
        mJob.isTraced = true;
        start();
        return true;
    }
}
