#include "Microphone.h"

#include <algorithm>
#include <array>
#include <atomic>
#include <cmath>
#include <utility>

// The same choices that raylib builds it with, as the two share it
#define MA_NO_JACK
#define MA_NO_WAV
#define MA_NO_FLAC
#define MA_NO_MP3
#define MA_NO_RESOURCE_MANAGER
#define MA_NO_NODE_GRAPH
#define MA_NO_ENGINE
#define MA_NO_GENERATION
#include <miniaudio.h>

#include <core/Assert.h>

namespace editor
{
    struct Microphone::Heard
    {
        static constexpr std::size_t ROOM = std::size_t{ 1 } << 19; // About ten seconds, for when the editor is busy

        std::array<float, ROOM> samples{};
        std::atomic<std::size_t> written{ 0 };
        std::atomic<std::size_t> read{ 0 };
    };

    struct Microphone::Device
    {
        ma_device device{};
        bool isOpen = false;

        Device() = default;
        ~Device()
        {
            isOpen ? ma_device_uninit(&device) : void();
        }
        Device(const Device&) = delete;
        Device& operator=(const Device&) = delete;
    };

    static void hear(ma_device* pDevice, void*, const void* pIn, ma_uint32 frames)
    {
        Microphone::Heard* pHeard = (Microphone::Heard*)pDevice->pUserData;
        const float* pSamples = (const float*)pIn;
        std::size_t written = pHeard->written.load();
        const std::size_t room = Microphone::Heard::ROOM - (written - pHeard->read.load());
        CORE_ASSERT(room <= Microphone::Heard::ROOM);
        for (std::size_t i = 0; pSamples != nullptr && i < std::min<std::size_t>(frames, room); i++)
        {
            pHeard->samples[written % Microphone::Heard::ROOM] = pSamples[i];
            written++;
        }
        pHeard->written.store(written);
    }

    Microphone::Microphone() = default;
    Microphone::~Microphone() = default;

    core::Result<bool> Microphone::start(int rate)
    {
        using Started = core::Result<bool>;
        if (isRecording() || !CORE_ASSERT(rate > 0))
        {
            return Started::failure("it's recording already");
        }
        mpWaiting = std::make_unique<Heard>();
        std::unique_ptr<Device> pDevice = std::make_unique<Device>();
        ma_device_config config = ma_device_config_init(ma_device_type_capture);
        config.capture.format = ma_format_f32;
        config.capture.channels = 1;
        config.sampleRate = (ma_uint32)rate;
        config.dataCallback = hear;
        config.pUserData = mpWaiting.get();
        pDevice->isOpen = ma_device_init(nullptr, &config, &pDevice->device) == MA_SUCCESS;
        if (!pDevice->isOpen || ma_device_start(&pDevice->device) != MA_SUCCESS)
        {
            return Started::failure("there's no microphone that can be used, or this computer's privacy settings keep programs from it");
        }
        mName = pDevice->device.capture.name;
        mHeard.clear();
        mLevel = 0.0f;
        mMost = (std::size_t)(MOST_SECONDS * (float)rate);
        mpDevice = std::move(pDevice);
        CORE_ASSERT(isRecording());
        return true;
    }

    void Microphone::update()
    {
        if (mpWaiting == nullptr)
        {
            return;
        }
        constexpr float FALLS = 0.9f;
        const std::size_t written = mpWaiting->written.load();
        mLevel *= FALLS;
        for (std::size_t at = mpWaiting->read.load(); at < written; at++)
        {
            const float sample = mpWaiting->samples[at % Heard::ROOM];
            mLevel = std::max(mLevel, std::abs(sample));
            mHeard.size() < mMost ? mHeard.push_back(sample) : void();
        }
        mpWaiting->read.store(written);
        CORE_ASSERT(mHeard.size() <= mMost);
    }

    std::vector<float> Microphone::stop()
    {
        mpDevice.reset(); // Which waits for the audio thread
        update();
        mpWaiting.reset();
        mLevel = 0.0f;
        CORE_ASSERT(!isRecording());
        return std::exchange(mHeard, {});
    }
}
