#include "engine/SoundField.h"

#include <algorithm>
#include <cmath>
#include <numbers>
#include <utility>

#include "core/Assert.h"

namespace engine
{
    namespace
    {
        constexpr float ACROSS_HEAD = 0.00066f; // Seconds sound takes from one ear to the other
        constexpr float FAR_EAR_VOLUME = 0.45f; // Of the near ear's, for a sound right at one side
        constexpr float BRIGHT = 20000.0f; // Hertz: all there is to hear
        constexpr float FAR_EAR_BRIGHTNESS = 2800.0f;
        constexpr float BEHIND_BRIGHTNESS = 7000.0f;
        constexpr float MUFFLED_BRIGHTNESS = 550.0f;
        constexpr float MUFFLED_VOLUME = 0.45f;
        constexpr float INSIDE_HEAD = 0.3f; // Metres where it stops having a side
        constexpr float LOUDEST = 0.8f; // Above this the mix is eased down rather than cut off

        // Brightness is heard by how many times over it is, so it's mixed that way too
        float mixBrightness(float from, float to, float amount)
        {
            CORE_ASSERT(from > 0.0f && to > 0.0f);
            return from * std::pow(to / from, amount);
        }

        // How loud it still is this far away
        float findVolume(float distance, float fullWithin, float silentPast)
        {
            CORE_ASSERT(fullWithin > 0.0f);
            CORE_ASSERT(distance >= 0.0f);
            if (distance <= fullWithin)
            {
                return 1.0f;
            }
            if (distance >= silentPast)
            {
                return 0.0f;
            }
            const float left = (silentPast - distance) / (silentPast - fullWithin);
            return fullWithin / distance * std::min(left * 2.0f, 1.0f);
        }

        // Between the samples either side. Before the start, and past the end of one that doesn't loop, is silence.
        float readAt(const std::vector<float>& values, double place, bool isLooping)
        {
            const double whole = std::floor(place);
            const float between = (float)(place - whole);
            const long long size = (long long)values.size();
            const auto get = [&values, size, isLooping](long long index)
            {
                if (index < 0 || (index >= size && !isLooping))
                {
                    return 0.0f;
                }
                return values[(std::size_t)(index % size)];
            };
            const long long first = (long long)whole;
            return lerp(get(first), get(first + 1), between);
        }

        float ease(float value)
        {
            const float size = std::abs(value);
            if (size <= LOUDEST)
            {
                return value;
            }
            constexpr float ROOM = 1.0f - LOUDEST;
            return std::copysign(LOUDEST + ROOM * std::tanh((size - LOUDEST) / ROOM), value);
        }
    }

    const SoundField::Voice* SoundField::find(SoundHandle handle) const
    {
        for (const Voice& voice : mVoices)
        {
            if (handle.id != 0 && voice.id == handle.id)
            {
                return &voice;
            }
        }
        return nullptr;
    }

    SoundField::Voice* SoundField::find(SoundHandle handle)
    {
        return const_cast<Voice*>(std::as_const(*this).find(handle));
    }

    SoundHandle SoundField::start(std::shared_ptr<const Samples> pSamples, const PlacedSound& sound)
    {
        if (!CORE_ASSERT(pSamples != nullptr && !pSamples->values.empty() && pSamples->sampleRate > 0) || !CORE_ASSERT(sound.pitch > 0.0f))
        {
            return {};
        }
        const bool isHeard = sound.playback == Playback::LOOP || distance(sound.position, mEars) < sound.silentPast;
        for (Voice& voice : mVoices)
        {
            if (!isHeard || voice.state.load(std::memory_order_acquire) != State::FREE)
            {
                continue;
            }
            voice.pSamples = std::move(pSamples);
            voice.sound = sound;
            voice.muffled = 0.0f;
            voice.id = mNextId;
            voice.place = 0.0;
            voice.isNew = true;
            aim(voice);
            mNextId++;
            voice.state.store(State::PLAYING, std::memory_order_release);
            return { voice.id };
        }
        return {};
    }

    void SoundField::stop(SoundHandle handle)
    {
        if (Voice* pVoice = find(handle))
        {
            State expected = State::PLAYING;
            pVoice->state.compare_exchange_strong(expected, State::STOPPING);
            pVoice->id = 0;
        }
    }

    void SoundField::stopAll()
    {
        for (const Voice& voice : mVoices)
        {
            stop({ voice.id });
        }
    }

    void SoundField::move(SoundHandle handle, Vector3 position)
    {
        Voice* pVoice = find(handle);
        if (pVoice != nullptr && CORE_ASSERT(std::isfinite(position.x + position.y + position.z)))
        {
            pVoice->sound.position = position;
        }
    }

    void SoundField::setVolume(SoundHandle handle, float volume)
    {
        Voice* pVoice = find(handle);
        if (pVoice != nullptr && CORE_ASSERT(volume >= 0.0f))
        {
            pVoice->sound.volume = volume;
        }
    }

    void SoundField::setPitch(SoundHandle handle, float pitch)
    {
        Voice* pVoice = find(handle);
        if (pVoice != nullptr && CORE_ASSERT(pitch > 0.0f))
        {
            pVoice->sound.pitch = pitch;
        }
    }

    void SoundField::setMuffled(SoundHandle handle, float amount)
    {
        if (Voice* pVoice = find(handle))
        {
            pVoice->muffled = std::clamp(amount, 0.0f, 1.0f);
        }
    }

    bool SoundField::isPlaying(SoundHandle handle) const
    {
        const Voice* pVoice = find(handle);
        return pVoice != nullptr && pVoice->state.load(std::memory_order_acquire) == State::PLAYING;
    }

    std::size_t SoundField::countPlaying() const
    {
        return (std::size_t)std::count_if(mVoices.begin(), mVoices.end(), [](const Voice& voice)
                                          { return voice.state.load(std::memory_order_acquire) == State::PLAYING; });
    }

    void SoundField::setListener(Vector3 position, Vector3 forward, Vector3 up)
    {
        const Vector3 right = cross(forward, up);
        if (!CORE_ASSERT(std::isfinite(position.x + position.y + position.z)) || !CORE_ASSERT(length(right) > 0.0f))
        {
            return;
        }
        mEars = position;
        mForward = normalize(forward);
        mRight = normalize(right);
    }

    void SoundField::aim(Voice& voice) const
    {
        const Vector3 toSound = voice.sound.position - mEars;
        const float away = length(toSound);
        const Vector3 way = away > 0.0f ? toSound / away : mForward;
        const float placed = std::min(away / INSIDE_HEAD, 1.0f);
        const float side = dot(way, mRight) * placed;
        const float behind = std::max(-dot(way, mForward), 0.0f) * placed;
        const float volume = voice.sound.volume * mLevel * findVolume(away, voice.sound.fullWithin, voice.sound.silentPast) *
                             lerp(1.0f, MUFFLED_VOLUME, voice.muffled);
        CORE_ASSERT(std::isfinite(volume));
        for (std::size_t i = 0; i < voice.ears.size(); i++)
        {
            const float far = std::max(i == 0 ? side : -side, 0.0f); // How far round the head it has to come
            Ear& ear = voice.ears[i];
            float brightness = mixBrightness(BRIGHT, FAR_EAR_BRIGHTNESS, far);
            brightness = std::min(brightness, mixBrightness(BRIGHT, BEHIND_BRIGHTNESS, behind));
            brightness = std::min(brightness, mixBrightness(BRIGHT, MUFFLED_BRIGHTNESS, voice.muffled));
            ear.volume.store(volume * lerp(1.0f, FAR_EAR_VOLUME, far), std::memory_order_relaxed);
            ear.delay.store(ACROSS_HEAD * far, std::memory_order_relaxed);
            ear.brightness.store(brightness, std::memory_order_relaxed);
        }
        voice.pitch.store(voice.sound.pitch, std::memory_order_relaxed);
    }

    void SoundField::update()
    {
        CORE_ASSERT(mLevel >= 0.0f);
        for (Voice& voice : mVoices)
        {
            const State state = voice.state.load(std::memory_order_acquire);
            if (state == State::PLAYING)
            {
                aim(voice);
            }
            else if (state == State::DONE)
            {
                voice.pSamples.reset();
                voice.id = 0;
                voice.state.store(State::FREE, std::memory_order_release);
            }
        }
    }

    void SoundField::mixVoice(Voice& voice, float* pOut, unsigned int frames, int sampleRate)
    {
        CORE_ASSERT(voice.pSamples != nullptr);
        CORE_ASSERT(frames > 0);
        const std::vector<float>& values = voice.pSamples->values;
        const bool isLooping = voice.sound.playback == Playback::LOOP;
        const bool isStopping = voice.state.load(std::memory_order_relaxed) == State::STOPPING;
        const double rate = (double)voice.pSamples->sampleRate;
        const double step = rate / (double)sampleRate * (double)voice.pitch.load(std::memory_order_relaxed);
        const double start = voice.place;
        for (std::size_t i = 0; i < voice.ears.size(); i++)
        {
            Ear& ear = voice.ears[i];
            const float volume = isStopping ? 0.0f : ear.volume.load(std::memory_order_relaxed);
            const float delay = ear.delay.load(std::memory_order_relaxed);
            if (voice.isNew)
            {
                ear.volumeNow = volume;
                ear.delayNow = delay;
                ear.dulled = 0.0f;
            }
            const float brightness = ear.brightness.load(std::memory_order_relaxed);
            const float follow = brightness >= BRIGHT * 0.99f ? 1.0f : 1.0f - std::exp(-2.0f * std::numbers::pi_v<float> * brightness / (float)sampleRate);
            for (unsigned int f = 0; f < frames; f++)
            {
                // Eased over the whole piece, so nothing clicks as things move
                const float t = (float)(f + 1) / (float)frames;
                const double place = start + step * (double)f - (double)lerp(ear.delayNow, delay, t) * rate;
                ear.dulled += (readAt(values, place, isLooping) - ear.dulled) * follow;
                pOut[(std::size_t)f * 2 + i] += ear.dulled * lerp(ear.volumeNow, volume, t);
            }
            ear.volumeNow = volume;
            ear.delayNow = delay;
        }
        voice.isNew = false;
        voice.place = start + step * (double)frames;
        const double size = (double)values.size();
        if (isLooping && voice.place >= size * 2.0)
        {
            voice.place = std::fmod(voice.place, size) + size; // Past the first time round, so the delay never reads silence
        }
        const bool isOver = !isLooping && voice.place > size + (double)ACROSS_HEAD * rate;
        if (isOver || isStopping)
        {
            voice.state.store(State::DONE, std::memory_order_release);
        }
    }

    void SoundField::mix(float* pOut, unsigned int frames, int sampleRate)
    {
        if (!CORE_ASSERT(pOut != nullptr) || !CORE_ASSERT(sampleRate > 0) || frames == 0)
        {
            return;
        }
        const std::size_t count = (std::size_t)frames * 2;
        std::fill_n(pOut, count, 0.0f);
        for (Voice& voice : mVoices)
        {
            const State state = voice.state.load(std::memory_order_acquire);
            if (state == State::PLAYING || state == State::STOPPING)
            {
                mixVoice(voice, pOut, frames, sampleRate);
            }
        }
        std::transform(pOut, pOut + count, pOut, ease);
    }
}
