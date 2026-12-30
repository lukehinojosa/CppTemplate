#include "VideoSender.h"

#include <chrono>
#include <utility>

#include "core/Assert.h"

namespace moonlight
{
    namespace
    {
        constexpr std::size_t MOST_WAITING = 6; // Pictures, before the network is taken to be too slow
        constexpr std::size_t AT_ONCE = 64; // Packets, as more of them would get lost on the way
        constexpr std::chrono::milliseconds BETWEEN(1);
        constexpr std::chrono::milliseconds NAP(10); // Between looks at what the phone sends
    }

    VideoSender::~VideoSender()
    {
        close();
    }

    bool VideoSender::open(std::uint16_t port, net::Reach reach, PhonePort::Target target)
    {
        close();
        if (!mPort.open(port, reach, std::move(target)))
        {
            return false;
        }
        mIsStopping = false;
        mThread = std::thread([this]() { run(); });
        CORE_ASSERT(isOpen());
        CORE_ASSERT(getPort() != 0);
        return true;
    }

    void VideoSender::close()
    {
        {
            const std::lock_guard<std::mutex> lock(mMutex);
            mIsStopping = true;
            mWaiting.clear();
            mShape.reset();
        }
        mWake.notify_all();
        if (mThread.joinable())
        {
            mThread.join();
        }
        mPort.close();
        mHasGap = false;
        CORE_ASSERT(!isOpen());
        CORE_ASSERT(!mPort.isOpen());
    }

    void VideoSender::setShape(const VideoPackets::Shape& shape)
    {
        const std::lock_guard<std::mutex> lock(mMutex);
        mShape = shape;
        mWaiting.clear();
    }

    void VideoSender::give(Bytes picture, bool isWhole)
    {
        {
            const std::lock_guard<std::mutex> lock(mMutex);
            if (mIsStopping || picture.empty())
            {
                return;
            }
            if (mWaiting.size() >= MOST_WAITING)
            {
                mWaiting.clear();
                mHasGap = true;
            }
            mWaiting.push_back({ std::move(picture), isWhole });
            CORE_ASSERT(mWaiting.size() <= MOST_WAITING);
        }
        mWake.notify_all();
    }

    void VideoSender::run()
    {
        bool isStopping = false;
        CORE_ASSERT(mPort.isOpen());
        // Bounded: until it's stopped
        while (!isStopping)
        {
            std::vector<Picture> pictures;
            {
                std::unique_lock<std::mutex> lock(mMutex);
                mWake.wait_for(lock, NAP, [this]() { return mIsStopping || !mWaiting.empty(); });
                isStopping = mIsStopping;
                pictures.swap(mWaiting);
                if (mShape.has_value())
                {
                    mPackets.start(*mShape);
                    mShape.reset();
                }
            }
            mPort.listen();
            for (const Picture& picture : pictures)
            {
                send(picture);
            }
        }
    }

    void VideoSender::send(const Picture& picture)
    {
        CORE_ASSERT(!picture.bytes.empty());
        if (!mPort.isFound() || !mPackets.pack(picture.bytes, picture.isWhole))
        {
            mHasGap = true;
            return;
        }
        for (std::size_t i = 0; i < mPackets.getCount(); i++)
        {
            if (i > 0 && i % AT_ONCE == 0)
            {
                std::this_thread::sleep_for(BETWEEN);
            }
            if (!mPort.send(mPackets.get(i)))
            {
                mHasGap = true;
                return;
            }
        }
        CORE_ASSERT(mPackets.getCount() > 0);
    }
}
