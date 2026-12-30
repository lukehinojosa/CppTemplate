#include "VideoSender.h"

#include <array>
#include <chrono>
#include <optional>
#include <utility>

#include "Crypto.h"
#include "core/Assert.h"

namespace moonlight
{
    using asio::ip::udp;

    namespace
    {
        constexpr std::size_t MOST_WAITING = 6; // Pictures, before the network is taken to be too slow
        constexpr std::size_t AT_ONCE = 64; // Packets, as more of them would get lost on the way
        constexpr std::chrono::milliseconds BETWEEN(1);
        constexpr std::chrono::milliseconds NAP(10); // Between looks at what the phone sends
        constexpr int ROOM = 4 * 1024 * 1024; // Bytes on their way out
        constexpr int MOST_PINGS = 64; // At once
        constexpr int TRIES = 20;
        constexpr std::size_t OLD_PING = 4; // Bytes, without a secret

        [[nodiscard]] bool openAt(udp::socket& socket, std::uint16_t port, net::Reach reach)
        {
            const asio::ip::address_v4 own = reach == net::Reach::NETWORK ? asio::ip::address_v4::any() : asio::ip::address_v4::loopback();
            asio::error_code error;
            for (const std::uint16_t place : { port, (std::uint16_t)0 })
            {
                if (place != 0 || error)
                {
                    socket.close(error);
                    socket.open(udp::v4(), error);
                    socket.bind(udp::endpoint(own, place), error);
                }
            }
            if (!error)
            {
                socket.non_blocking(true, error);
            }
            asio::error_code ignored;
            socket.set_option(asio::socket_base::send_buffer_size(ROOM), ignored); // It works with less
            CORE_ASSERT(port != 0);
            return !error;
        }

        std::uint16_t findPort(const udp::socket& socket)
        {
            asio::error_code error;
            const udp::endpoint place = socket.local_endpoint(error);
            CORE_ASSERT(socket.is_open());
            return error ? (std::uint16_t)0 : place.port();
        }
    }

    VideoSender::~VideoSender()
    {
        close();
    }

    bool VideoSender::open(std::uint16_t videoPort, std::uint16_t soundPort, net::Reach reach, Target target)
    {
        close();
        CORE_ASSERT(!target.address.empty());
        CORE_ASSERT(!target.secret.empty());
        if (!openAt(mVideo, videoPort, reach) || !openAt(mSound, soundPort, reach))
        {
            close();
            return false;
        }
        mVideoPort = findPort(mVideo);
        mSoundPort = findPort(mSound);
        mTarget = std::move(target);
        mIsStopping = false;
        mThread = std::thread([this]() { run(); });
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
        asio::error_code error;
        mVideo.close(error);
        mSound.close(error);
        mPlace = {};
        mIsFound = false;
        mHasGap = false;
        CORE_ASSERT(!isOpen());
        CORE_ASSERT(!mVideo.is_open());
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
        CORE_ASSERT(mVideo.is_open() && mSound.is_open());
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
            listen(mVideo, true);
            listen(mSound, false);
            for (const Picture& picture : pictures)
            {
                send(picture);
            }
        }
    }

    void VideoSender::listen(Socket& socket, bool isVideo)
    {
        std::array<char, 256> room{};
        udp::endpoint from;
        asio::error_code error;
        for (int i = 0; i < MOST_PINGS; i++)
        {
            const std::size_t size = socket.receive_from(asio::buffer(room), from, 0, error);
            if (error == asio::error::would_block || error == asio::error::try_again)
            {
                return;
            }
            const bool isOld = size == OLD_PING && from.address().to_string() == mTarget.address;
            const bool isPhone = isOld || std::string_view(room.data(), size).starts_with(mTarget.secret);
            if (!error && isVideo && isPhone)
            {
                mPlace = from;
                mIsFound = true;
            }
            CORE_ASSERT(size <= room.size());
        }
    }

    bool VideoSender::sendOne(ByteView packet)
    {
        asio::error_code error = asio::error::would_block;
        CORE_ASSERT(!packet.empty());
        for (int i = 0; i < TRIES && (error == asio::error::would_block || error == asio::error::try_again); i++)
        {
            if (i > 0)
            {
                std::this_thread::sleep_for(BETWEEN);
            }
            mVideo.send_to(asio::buffer(packet.data(), packet.size()), mPlace, 0, error);
        }
        return !error;
    }

    void VideoSender::send(const Picture& picture)
    {
        CORE_ASSERT(!picture.bytes.empty());
        if (!mIsFound || !mPackets.pack(picture.bytes, picture.isWhole))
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
            if (!sendOne(mPackets.get(i)))
            {
                mHasGap = true;
                return;
            }
        }
        CORE_ASSERT(mPackets.getCount() > 0);
    }
}
