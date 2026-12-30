#include "SystemVideo.h"

#include <utility>

#include <core/Assert.h>

namespace editor
{
    namespace
    {
        constexpr std::size_t MOST_WAITING = 2;
    }

    bool SystemVideo::isPossible()
    {
        return hasSystemCoder();
    }

    SystemVideo::SystemVideo(const engine::graphics::VideoShape& shape, Maker maker)
    {
        CORE_ASSERT(shape.width > 0 && shape.height > 0);
        CORE_ASSERT(shape.rate > 0 && shape.bitsPerSecond > 0);
        mThread = std::thread([this, shape, maker]() { run(shape, maker); });
    }

    SystemVideo::~SystemVideo()
    {
        {
            const std::lock_guard<std::mutex> lock(mMutex);
            mIsStopping = true;
        }
        mWake.notify_all();
        mThread.join();
    }

    bool SystemVideo::hasFailed() const
    {
        const std::lock_guard<std::mutex> lock(mMutex);
        return mHasFailed;
    }

    bool SystemVideo::isFull() const
    {
        const std::lock_guard<std::mutex> lock(mMutex);
        return mWaiting.size() >= MOST_WAITING;
    }

    void SystemVideo::give(Bytes& planes, bool isWhole)
    {
        CORE_ASSERT(!planes.empty());
        {
            const std::lock_guard<std::mutex> lock(mMutex);
            CORE_ASSERT(mWaiting.size() < MOST_WAITING);
            mWaiting.push_back({ std::move(planes), {}, isWhole });
        }
        planes.clear();
        mWake.notify_all();
    }

    bool SystemVideo::take(Bytes& bytes, bool& isWhole)
    {
        const std::lock_guard<std::mutex> lock(mMutex);
        if (mDone.empty())
        {
            return false;
        }
        bytes.swap(mDone.front().bytes);
        isWhole = mDone.front().isWhole;
        mDone.erase(mDone.begin());
        return true;
    }

    void SystemVideo::run(engine::graphics::VideoShape shape, Maker maker)
    {
        const std::unique_ptr<SystemCoder> pCoder = makeSystemCoder(shape, maker);
        std::unique_lock<std::mutex> lock(mMutex);
        mHasFailed = pCoder == nullptr;
        // Bounded: ends when this is let go of
        while (!mIsStopping && !mHasFailed)
        {
            mWake.wait(lock, [this]() { return mIsStopping || !mWaiting.empty(); });
            if (mIsStopping)
            {
                return;
            }
            Job job = std::move(mWaiting.front());
            mWaiting.erase(mWaiting.begin());
            lock.unlock();
            if (!pCoder->encode(job.planes, job.isWhole, job.bytes))
            {
                job.bytes.clear();
            }
            lock.lock();
            mDone.push_back(std::move(job));
            CORE_ASSERT(mDone.size() <= MOST_WAITING * 2);
        }
        CORE_ASSERT(mIsStopping || mHasFailed);
    }
}
