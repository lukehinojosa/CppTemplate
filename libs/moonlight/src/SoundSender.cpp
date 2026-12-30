#include "SoundSender.h"

#include <array>
#include <chrono>
#include <utility>

#include <opus.h>

#include "core/Assert.h"
#include "moonlight/Host.h"

namespace moonlight
{
    namespace
    {
        constexpr std::chrono::milliseconds NAP(10); // Between looks at what the phone sends
        constexpr std::size_t MOST_WAITING = (std::size_t)Host::SOUND_RATE / 5 * Host::SOUND_CHANNELS; // Any more would only be late
        constexpr int BITS_PER_SECOND = 128000; // Which sounds like the original with two channels
        constexpr std::size_t MOST_BYTES = 1275; // Of a packet of Opus
    }

    void SoundSender::Closer::operator()(OpusEncoder* pEncoder) const
    {
        opus_encoder_destroy(pEncoder);
    }

    SoundSender::SoundSender() = default;

    SoundSender::~SoundSender()
    {
        close();
    }

    bool SoundSender::open(std::uint16_t port, net::Reach reach, PhonePort::Target target)
    {
        close();
        if (!mPort.open(port, reach, std::move(target)))
        {
            return false;
        }
        {
            const std::lock_guard<std::mutex> lock(mMutex);
            mIsStopping = false;
        }
        mThread = std::thread([this]() { run(); });
        CORE_ASSERT(isOpen());
        CORE_ASSERT(getPort() != 0);
        return true;
    }

    void SoundSender::close()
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
        mpEncoder.reset();
        mHeard.clear();
        CORE_ASSERT(!isOpen());
        CORE_ASSERT(!mPort.isOpen());
    }

    void SoundSender::setShape(SoundPackets::Shape shape)
    {
        const std::lock_guard<std::mutex> lock(mMutex);
        mShape = std::move(shape);
        mWaiting.clear();
    }

    void SoundSender::give(std::span<const float> sound)
    {
        CORE_ASSERT(sound.size() % (std::size_t)Host::SOUND_CHANNELS == 0);
        {
            const std::lock_guard<std::mutex> lock(mMutex);
            if (mIsStopping)
            {
                return;
            }
            if (mWaiting.size() + sound.size() > MOST_WAITING)
            {
                mWaiting.clear();
            }
            mWaiting.insert(mWaiting.end(), sound.begin(), sound.end());
        }
        mWake.notify_all();
        CORE_ASSERT(MOST_WAITING % (std::size_t)Host::SOUND_CHANNELS == 0);
    }

    void SoundSender::run()
    {
        bool isStopping = false;
        CORE_ASSERT(mPort.isOpen());
        CORE_ASSERT(mpEncoder == nullptr);
        // Bounded: until it's stopped
        while (!isStopping)
        {
            std::optional<SoundPackets::Shape> shape;
            std::vector<float> sound;
            {
                std::unique_lock<std::mutex> lock(mMutex);
                mWake.wait_for(lock, NAP, [this]() { return mIsStopping || !mWaiting.empty(); });
                isStopping = mIsStopping;
                sound.swap(mWaiting);
                shape.swap(mShape);
            }
            if (shape.has_value())
            {
                begin(std::move(*shape));
            }
            mPort.listen();
            if (mPort.isFound() && mpEncoder != nullptr)
            {
                mHeard.insert(mHeard.end(), sound.begin(), sound.end());
                send();
            }
        }
    }

    void SoundSender::begin(SoundPackets::Shape shape)
    {
        int error = OPUS_OK;
        mHeard.clear();
        mpEncoder.reset(opus_encoder_create(Host::SOUND_RATE, Host::SOUND_CHANNELS, OPUS_APPLICATION_RESTRICTED_LOWDELAY, &error));
        // All as large, or the extra packets couldn't make up for lost ones
        const bool isReady = mpEncoder != nullptr && error == OPUS_OK && opus_encoder_ctl(mpEncoder.get(), OPUS_SET_BITRATE(BITS_PER_SECOND)) == OPUS_OK && opus_encoder_ctl(mpEncoder.get(), OPUS_SET_VBR(0)) == OPUS_OK;
        if (!CORE_ASSERT(isReady))
        {
            mpEncoder.reset();
        }
        mPackets.start(std::move(shape));
        CORE_ASSERT(mHeard.empty());
    }

    void SoundSender::send()
    {
        const int frames = Host::SOUND_RATE / 1000 * mPackets.getShape().milliseconds;
        const std::size_t each = (std::size_t)frames * Host::SOUND_CHANNELS;
        std::array<unsigned char, MOST_BYTES> room{};
        std::size_t used = 0;
        CORE_ASSERT(mpEncoder != nullptr);
        CORE_ASSERT(each > 0);
        for (; used + each <= mHeard.size(); used += each)
        {
            const int size = opus_encode_float(mpEncoder.get(), mHeard.data() + used, frames, room.data(), (opus_int32)room.size());
            if (!CORE_ASSERT(size > 0))
            {
                continue;
            }
            for (const Bytes& packet : mPackets.pack(ByteView(room.data(), (std::size_t)size)))
            {
                if (!mPort.send(packet))
                {
                    break; // It's gone by the time there's room again
                }
            }
        }
        mHeard.erase(mHeard.begin(), mHeard.begin() + (std::ptrdiff_t)used);
    }
}
