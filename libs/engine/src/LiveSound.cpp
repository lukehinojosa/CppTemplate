#include "engine/LiveSound.h"

#include <array>
#include <cstddef>
#include <utility>

#include <raylib.h>

#include "core/Assert.h"

namespace engine
{
    namespace
    {
        std::array<LiveSound::Fill, LiveSound::MAX_PLAYING> sFills;
        std::array<AudioStream, LiveSound::MAX_PLAYING> sStreams;

        // raylib's callback doesn't say which stream it's for, so each slot has a callback of its own
        template <std::size_t Slot> void fillSlot(void* pBuffer, unsigned int frames)
        {
            if (CORE_ASSERT(sFills[Slot] != nullptr))
            {
                sFills[Slot]((float*)pBuffer, frames);
            }
        }

        template <std::size_t... Slots> constexpr std::array<AudioCallback, sizeof...(Slots)> makeCallbacks(std::index_sequence<Slots...>)
        {
            return { &fillSlot<Slots>... };
        }

        constexpr std::array<AudioCallback, LiveSound::MAX_PLAYING> CALLBACKS =
            makeCallbacks(std::make_index_sequence<LiveSound::MAX_PLAYING>{});
    }

    LiveSound::~LiveSound()
    {
        stop();
    }

    bool LiveSound::start(Fill fill, int sampleRate, int bufferFrames, int channels)
    {
        CORE_ASSERT(mSlot < (int)sFills.size());
        if (!CORE_ASSERT(sampleRate > 0) || !CORE_ASSERT(bufferFrames > 0 && (channels == 1 || channels == 2)))
        {
            return false;
        }

        stop();
        if (!fill || !IsAudioDeviceReady())
        {
            return false;
        }
        for (std::size_t slot = 0; slot < sFills.size(); slot++)
        {
            if (sFills[slot])
            {
                continue;
            }
            SetAudioStreamBufferSizeDefault(bufferFrames);
            const AudioStream stream = LoadAudioStream((unsigned int)sampleRate, 32, (unsigned int)channels);
            SetAudioStreamBufferSizeDefault(0);
            if (!IsAudioStreamValid(stream))
            {
                return false;
            }
            sStreams[slot] = stream;
            sFills[slot] = std::move(fill);
            mSlot = (int)slot;
            SetAudioStreamCallback(stream, CALLBACKS[slot]);
            PlayAudioStream(stream);
            return true;
        }
        TraceLog(LOG_WARNING, "AUDIO: too many live sounds at once");
        return false;
    }

    void LiveSound::stop()
    {
        if (!CORE_ASSERT(mSlot < (int)sFills.size()))
        {
            return;
        }
        if (mSlot < 0)
        {
            return;
        }
        if (IsAudioDeviceReady())
        {
            // Once the stream is gone the audio thread can't still be using the function
            UnloadAudioStream(sStreams[(std::size_t)mSlot]);
        }
        sFills[(std::size_t)mSlot] = nullptr;
        sStreams[(std::size_t)mSlot] = {};
        mSlot = -1;
    }

    void LiveSound::setVolume(float volume)
    {
        if (!CORE_ASSERT(volume >= 0.0f))
        {
            return;
        }
        if (mSlot >= 0 && IsAudioDeviceReady())
        {
            SetAudioStreamVolume(sStreams[(std::size_t)mSlot], volume);
        }
    }
}
