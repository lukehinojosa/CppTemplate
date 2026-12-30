#include "engine/SoundTap.h"

#include <cmath>
#include <cstddef>
#include <cstdint>
#include <utility>
#include <vector>

#include <raylib.h>

#include "core/Assert.h"

namespace engine
{
    namespace
    {
        constexpr std::size_t CHANNELS = 2; // As raylib always mixes

        SoundTap::Hear sHear; // As raylib's callback doesn't say who it's for

        void pass(void* pBuffer, unsigned int frames)
        {
            if (CORE_ASSERT(sHear != nullptr))
            {
                sHear(std::span<const float>((const float*)pBuffer, frames * CHANNELS));
            }
        }
    }

    SoundTap::~SoundTap()
    {
        stop();
    }

    bool SoundTap::start(Hear hear)
    {
        CORE_ASSERT(hear != nullptr);
        stop();
        if (!IsAudioDeviceReady() || sHear != nullptr)
        {
            return false;
        }
        sHear = std::move(hear);
        AttachAudioMixedProcessor(&pass);
        mIsOn = true;
        CORE_ASSERT(isOn());
        return true;
    }

    void SoundTap::stop()
    {
        if (!mIsOn)
        {
            return;
        }
        if (IsAudioDeviceReady())
        {
            DetachAudioMixedProcessor(&pass);
        }
        sHear = nullptr;
        mIsOn = false;
        CORE_ASSERT(!isOn());
        CORE_ASSERT(sHear == nullptr);
    }

    int SoundTap::findRate()
    {
        constexpr unsigned int SECOND = 48000;
        constexpr float STEP = 25.0f; // That all rates there are can be divided by
        if (!IsAudioDeviceReady())
        {
            return 0;
        }
        // raylib doesn't say, but turns every sound into that rate, so a second of one tells
        std::vector<std::int16_t> quiet(SECOND);
        const Wave wave = { .frameCount = SECOND, .sampleRate = SECOND, .sampleSize = 16, .channels = 1, .data = quiet.data() };
        const Sound sound = LoadSoundFromWave(wave);
        const int rate = (int)(std::round((float)sound.frameCount / STEP) * STEP);
        UnloadSound(sound);
        CORE_ASSERT(rate >= 0);
        CORE_ASSERT(rate < 1000000);
        return rate;
    }
}
