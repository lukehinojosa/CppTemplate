#pragma once

#include <atomic>
#include <condition_variable>
#include <mutex>
#include <optional>
#include <thread>
#include <vector>

#include "PhonePort.h"
#include "VideoPackets.h"

namespace moonlight
{
    // Sends a phone each picture as soon as it's there, on a thread of its own. Where to is found out by what the phone sends
    // here first.
    class VideoSender
    {
    public:
        VideoSender() = default;
        ~VideoSender();
        VideoSender(const VideoSender&) = delete;
        VideoSender& operator=(const VideoSender&) = delete;

        [[nodiscard]] bool open(std::uint16_t port, net::Reach reach, PhonePort::Target target);
        void close();
        [[nodiscard]] bool isOpen() const { return mThread.joinable(); }
        std::uint16_t getPort() const { return mPort.getNumber(); }

        void setShape(const VideoPackets::Shape& shape);
        // Whether it's known where to send to
        [[nodiscard]] bool isFound() const { return mPort.isFound(); }
        // From any thread. Nothing happens while it isn't open.
        void give(Bytes picture, bool isWhole);
        // Whether pictures had to be left out, so that only a whole one can be shown next. It's only said once.
        [[nodiscard]] bool takeGap() { return mHasGap.exchange(false); }

    private:
        struct Picture
        {
            Bytes bytes;
            bool isWhole = false;
        };

        void run();
        void send(const Picture& picture);

        PhonePort mPort; // For the thread only, as are these
        VideoPackets mPackets;

        std::mutex mMutex; // For the rest
        std::condition_variable mWake;
        std::vector<Picture> mWaiting;
        std::optional<VideoPackets::Shape> mShape; // Until the thread has it
        bool mIsStopping = false;
        std::atomic<bool> mHasGap = false;
        std::thread mThread;
    };
}
