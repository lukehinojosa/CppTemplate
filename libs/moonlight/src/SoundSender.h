#pragma once

#include <condition_variable>
#include <memory>
#include <mutex>
#include <optional>
#include <span>
#include <thread>
#include <vector>

#include "PhonePort.h"
#include "SoundPackets.h"

struct OpusEncoder;

namespace moonlight
{
    // Sends a phone what's heard here, as Opus and on a thread of its own, so that no picture holds it up
    class SoundSender
    {
    public:
        SoundSender();
        ~SoundSender();
        SoundSender(const SoundSender&) = delete;
        SoundSender& operator=(const SoundSender&) = delete;

        [[nodiscard]] bool open(std::uint16_t port, net::Reach reach, PhonePort::Target target);
        void close();
        [[nodiscard]] bool isOpen() const { return mThread.joinable(); }
        std::uint16_t getPort() const { return mPort.getNumber(); }

        // Nothing is sent before this
        void setShape(SoundPackets::Shape shape);
        // From any thread. See Host::sendSound().
        void give(std::span<const float> sound);

    private:
        struct Closer
        {
            void operator()(OpusEncoder* pEncoder) const;
        };

        void run();
        void begin(SoundPackets::Shape shape);
        // As much as makes whole packets, keeping the rest
        void send();

        PhonePort mPort; // For the thread only, as are these
        SoundPackets mPackets;
        std::unique_ptr<OpusEncoder, Closer> mpEncoder;
        std::vector<float> mHeard;

        std::mutex mMutex; // For the rest
        std::condition_variable mWake;
        std::vector<float> mWaiting;
        std::optional<SoundPackets::Shape> mShape; // Until the thread has it
        bool mIsStopping = true;
        std::thread mThread;
    };
}
