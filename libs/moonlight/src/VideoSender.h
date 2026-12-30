#pragma once

#include <atomic>
#include <condition_variable>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

#include <asio.hpp>
#include <net/TcpSocket.h>

#include "VideoPackets.h"

namespace moonlight
{
    // Sends a phone each picture as soon as it's there, on a thread of its own. Where to is found out by what the phone sends
    // here first.
    class VideoSender
    {
    public:
        struct Target
        {
            std::string address; // Which has to match, unless it says the secret
            std::string secret;
        };

        VideoSender() = default;
        ~VideoSender();
        VideoSender(const VideoSender&) = delete;
        VideoSender& operator=(const VideoSender&) = delete;

        // The ports asked for, or others that are free. False when there are none.
        [[nodiscard]] bool open(std::uint16_t videoPort, std::uint16_t soundPort, net::Reach reach, Target target);
        void close();
        [[nodiscard]] bool isOpen() const { return mThread.joinable(); }
        std::uint16_t getVideoPort() const { return mVideoPort; }
        std::uint16_t getSoundPort() const { return mSoundPort; }

        void setShape(const VideoPackets::Shape& shape);
        // Whether it's known where to send to
        [[nodiscard]] bool isFound() const { return mIsFound; }
        // From any thread. Nothing happens while it isn't open.
        void give(Bytes picture, bool isWhole);
        // Whether pictures had to be left out, so that only a whole one can be shown next. It's only said once.
        [[nodiscard]] bool takeGap() { return mHasGap.exchange(false); }

    private:
        using Socket = asio::ip::udp::socket;

        struct Picture
        {
            Bytes bytes;
            bool isWhole = false;
        };

        void run();
        // Whoever pings from the phone is where to send to
        void listen(Socket& socket, bool isVideo);
        void send(const Picture& picture);
        [[nodiscard]] bool sendOne(ByteView packet);

        asio::io_context mContext;
        Socket mVideo{ mContext };
        Socket mSound{ mContext };
        std::uint16_t mVideoPort = 0;
        std::uint16_t mSoundPort = 0;
        Target mTarget;
        asio::ip::udp::endpoint mPlace; // Of the phone, for the thread only
        VideoPackets mPackets; // For the thread only

        std::mutex mMutex; // For the rest
        std::condition_variable mWake;
        std::vector<Picture> mWaiting;
        std::optional<VideoPackets::Shape> mShape; // Until the thread has it
        bool mIsStopping = false;
        std::atomic<bool> mIsFound = false;
        std::atomic<bool> mHasGap = false;
        std::thread mThread;
    };
}
