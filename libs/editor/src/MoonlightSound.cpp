#include "MoonlightSound.h"

#include <algorithm>
#include <atomic>
#include <cmath>
#include <span>
#include <vector>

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
#include <engine/SoundTap.h>

namespace editor
{
    using moonlight::Host;

    namespace
    {
        constexpr std::size_t CHANNELS = (std::size_t)Host::SOUND_CHANNELS;
    }

    // But for what's atomic, only the sound's thread uses it while the tap is on
    struct MoonlightSound::Impl
    {
        engine::SoundTap tap;
        ma_resampler resampler{}; // From this computer's rate
        std::atomic<float> loudness = 0.0f;
        std::atomic<float> peak = 0.0f;
        float before = 0.0f; // How loud the last bit ended
        std::vector<float> loud;
        std::vector<float> turned;

        [[nodiscard]] bool start(Host& host);
        void hear(Host& host, std::span<const float> sound);
    };

    MoonlightSound::MoonlightSound() : mpImpl(std::make_unique<Impl>())
    {
    }

    MoonlightSound::~MoonlightSound()
    {
        letGo();
    }

    bool MoonlightSound::isOn() const
    {
        return mpImpl->tap.isOn();
    }

    float MoonlightSound::takePeak()
    {
        return mpImpl->peak.exchange(0.0f);
    }

    void MoonlightSound::update(Host& host, float loudness)
    {
        CORE_ASSERT(loudness >= 0.0f);
        mpImpl->loudness = loudness;
        // Without speakers there's nothing to hear, and it's looked at again in the next frame
        const bool isThere = isOn() || mpImpl->start(host);
        CORE_ASSERT(isThere == isOn());
    }

    void MoonlightSound::letGo()
    {
        if (!isOn())
        {
            return;
        }
        mpImpl->tap.stop();
        ma_resampler_uninit(&mpImpl->resampler, nullptr);
        mpImpl->before = 0.0f;
        CORE_ASSERT(!isOn());
        CORE_ASSERT(mpImpl->before == 0.0f);
    }

    bool MoonlightSound::Impl::start(Host& host)
    {
        const int rate = engine::SoundTap::findRate();
        if (rate <= 0)
        {
            return false;
        }
        ma_resampler_config config = ma_resampler_config_init(ma_format_f32, (ma_uint32)CHANNELS, (ma_uint32)rate, (ma_uint32)Host::SOUND_RATE, ma_resample_algorithm_linear);
        config.linear.lpfOrder = MA_MAX_FILTER_ORDER; // As good as it gets
        if (!CORE_ASSERT(ma_resampler_init(&config, nullptr, &resampler) == MA_SUCCESS))
        {
            return false;
        }
        const bool isStarted = tap.start([this, &host](std::span<const float> sound) { hear(host, sound); });
        if (!isStarted)
        {
            ma_resampler_uninit(&resampler, nullptr);
        }
        CORE_ASSERT(isStarted == tap.isOn());
        return isStarted;
    }

    void MoonlightSound::Impl::hear(Host& host, std::span<const float> sound)
    {
        const std::size_t frames = sound.size() / CHANNELS;
        const float wanted = loudness;
        float highest = 0.0f;
        CORE_ASSERT(sound.size() % CHANNELS == 0);
        loud.resize(sound.size());
        for (std::size_t i = 0; i < sound.size(); i++)
        {
            const std::size_t frame = i / CHANNELS + 1;
            const float share = (float)frame / (float)frames;
            loud[i] = std::clamp(sound[i] * std::lerp(before, wanted, share), -1.0f, 1.0f);
            highest = std::max(highest, std::abs(loud[i]));
        }
        before = wanted;
        peak = std::max(peak.load(), highest);
        ma_uint64 room = 0;
        if (ma_resampler_get_expected_output_frame_count(&resampler, frames, &room) != MA_SUCCESS)
        {
            return;
        }
        turned.resize((std::size_t)(room + 1) * CHANNELS);
        ma_uint64 given = frames;
        ma_uint64 made = room + 1;
        if (ma_resampler_process_pcm_frames(&resampler, loud.data(), &given, turned.data(), &made) == MA_SUCCESS && made > 0)
        {
            host.sendSound(std::span<const float>(turned.data(), (std::size_t)made * CHANNELS));
        }
        CORE_ASSERT(made <= room + 1);
    }
}
