#include "engine/SoundVoice.h"

#include <algorithm>
#include <cmath>
#include <numbers>

#include "core/Assert.h"

namespace engine
{
    namespace
    {
        constexpr float ALL_OF_IT = 19800.0f; // Hertz above which there's nothing worth dulling
        constexpr float ACROSS_HEAD = 0.00066f;
        constexpr float SILENT = 1e-6f;
        constexpr float GLIDE = 0.1f; // Seconds that moving is spread over, so its pitch doesn't flutter with the frames
        constexpr float PITCH_GLIDE = 0.5f;
        constexpr float MOST_PITCH = 4.0f; // That delays keep up with

        // Between the samples either side. Before the start, and past the end of one that doesn't loop, is silence.
        float readAt(const std::vector<float>& values, double place, bool isLooping)
        {
            if (place <= -1.0)
            {
                return 0.0f;
            }
            const long long size = (long long)values.size();
            long long first = (long long)place;
            const float between = (float)(place - (double)first);
            if (place < 0.0)
            {
                return values[0] * (float)(place + 1.0);
            }
            if (first >= size)
            {
                if (!isLooping)
                {
                    return 0.0f;
                }
                first %= size;
            }
            const float from = values[(std::size_t)first];
            const float to = first + 1 < size ? values[(std::size_t)first + 1] : isLooping ? values[0] : 0.0f;
            return from + (to - from) * between;
        }
    }

    LiveSamples::LiveSamples(Fill fill, int sampleRate) : mFill(std::move(fill))
    {
        CORE_ASSERT(sampleRate > 0);
        CORE_ASSERT(mFill != nullptr);
        mSamples.sampleRate = sampleRate;
        mSamples.values.resize((std::size_t)((float)sampleRate * KEPT));
    }

    void LiveSamples::makeUpTo(double place)
    {
        constexpr long long AHEAD = 3; // Past the place, for what's read between samples
        const long long size = (long long)mSamples.values.size();
        const long long wanted = (long long)std::floor(place) + AHEAD;
        CORE_ASSERT(size > 0);
        // Whatever is further back than it keeps would only be written over again
        mMade = std::max(mMade, wanted - size);
        for (int pieces = 0; mMade < wanted && pieces < 64; pieces++)
        {
            const long long at = mMade % size;
            const long long count = std::min({ wanted - mMade, size - at, 2048LL });
            mFill(mSamples.values.data() + at, (unsigned int)count);
            mMade += count;
        }
        CORE_ASSERT(mMade >= wanted || size < 2048);
    }

    void LiveSamples::moveBack(double by)
    {
        const long long size = (long long)mSamples.values.size();
        const long long back = std::llround(by);
        CORE_ASSERT(back % size == 0);
        mMade -= back;
    }

    void LiveSamples::restart()
    {
        std::fill(mSamples.values.begin(), mSamples.values.end(), 0.0f);
        mMade = 0;
        CORE_ASSERT(!mSamples.values.empty());
    }

    void SoundVoice::Ear::set(float newVolume, float newDelay, float newBrightness)
    {
        CORE_ASSERT(std::isfinite(newVolume) && newVolume >= 0.0f);
        CORE_ASSERT(newDelay >= 0.0f && newDelay <= LONGEST_ECHO + 0.01f);
        volume.store(newVolume, std::memory_order_relaxed);
        delay.store(newDelay, std::memory_order_relaxed);
        brightness.store(newBrightness, std::memory_order_relaxed);
    }

    void SoundVoice::mixEar(Ear& ear, const Piece& piece, float* pOut, std::size_t stride, float sided) const
    {
        const float volume = piece.isSilent ? 0.0f : ear.volume.load(std::memory_order_relaxed);
        const float delay = lerp(ear.delayNow, ear.delay.load(std::memory_order_relaxed), piece.follow);
        CORE_ASSERT(pOut != nullptr);
        CORE_ASSERT(piece.frames > 0);
        if (volume < SILENT && ear.volumeNow < SILENT)
        {
            ear.volumeNow = 0.0f;
            ear.delayNow = ear.delay.load(std::memory_order_relaxed);
            return;
        }
        const float brightness = ear.brightness.load(std::memory_order_relaxed);
        const float follow =
            brightness >= ALL_OF_IT ? 1.0f : 1.0f - std::exp(-2.0f * std::numbers::pi_v<float> * brightness / (float)piece.sampleRate);
        const bool isLooping = sound.playback == Playback::LOOP;
        // Eased over the whole piece, so nothing clicks as things move
        const double frames = (double)piece.frames;
        const double step = piece.step - (double)(delay - ear.delayNow) * piece.second / frames;
        const float louder = (volume - ear.volumeNow) / (float)piece.frames;
        double at = piece.start - (double)ear.delayNow * piece.second;
        const std::vector<float>& values = pSamples->values;
        const double size = (double)values.size();
        at = isLooping && at >= size ? std::fmod(at, size) : at;
        const double end = at + step * frames;
        float dulled = ear.dulled;
        if (sided == 0.0f && std::min(at, end) >= 0.0 && std::max(at, end) < size - 1.0)
        {
            const float* pValues = values.data(); // Every sample needed is there, so there's no need to look each time
            for (unsigned int f = 0; f < piece.frames; f++)
            {
                const double spot = at + step * (double)f;
                const int first = (int)spot;
                const float from = pValues[first];
                dulled += (from + (pValues[first + 1] - from) * (float)(spot - (double)first) - dulled) * follow;
                pOut[(std::size_t)f * stride] += dulled * (ear.volumeNow + louder * (float)(f + 1));
            }
        }
        else
        {
            for (unsigned int f = 0; f < piece.frames; f++)
            {
                const double spot = at + step * (double)f;
                const float extra = sided == 0.0f ? 0.0f : sided * readAt(pSamples->side, spot, isLooping);
                dulled += (readAt(values, spot, isLooping) + extra - dulled) * follow;
                pOut[(std::size_t)f * stride] += dulled * (ear.volumeNow + louder * (float)(f + 1));
            }
        }
        ear.dulled = dulled;
        ear.volumeNow = volume;
        ear.delayNow = delay;
        ear.dulled = std::abs(ear.dulled) < 1e-15f ? 0.0f : ear.dulled; // Numbers that fade to almost none are slow on some chips
    }

    void SoundVoice::mixEcho(Echo& echo, const Piece& piece, float* pOut) const
    {
        const unsigned int wanted = echo.id.load(std::memory_order_acquire);
        Piece mine = piece;
        if (wanted != echo.idNow)
        {
            // The one before fades out where it was, and the new one starts after it
            const bool isHeard = echo.idNow != 0 && std::max(echo.ears[0].volumeNow, echo.ears[1].volumeNow) >= SILENT;
            mine.isSilent = mine.isSilent || isHeard;
            for (Ear& ear : echo.ears)
            {
                ear.delayNow = isHeard ? ear.delayNow : ear.delay.load(std::memory_order_relaxed);
                ear.dulled = isHeard ? ear.dulled : 0.0f;
            }
            echo.idNow = isHeard ? echo.idNow : wanted;
            CORE_ASSERT(isHeard || echo.idNow == wanted);
        }
        if (echo.idNow == 0)
        {
            return;
        }
        CORE_ASSERT(mine.frames == piece.frames);
        for (std::size_t i = 0; i < echo.ears.size(); i++)
        {
            mixEar(echo.ears[i], mine, pOut + i, 2);
        }
    }

    // It's everything at once, so sliding it along would put all of it out of tune. It fades out and in again instead.
    void SoundVoice::mixLate(const Piece& piece, float* pOut)
    {
        const float wanted = late.delay.load(std::memory_order_relaxed);
        Piece mine = piece;
        mine.follow = 1.0f;
        CORE_ASSERT(wanted >= 0.0f);
        if (wanted == late.delayNow)
        {
            mixEar(late, mine, pOut, 1);
            return;
        }
        const float held = late.delayNow;
        mine.isSilent = true;
        mine.follow = 0.0f;
        mixEar(late, mine, pOut, 1);
        CORE_ASSERT(late.volumeNow < SILENT);
        CORE_ASSERT(late.delayNow == held || late.delayNow == wanted);
        late.delayNow = wanted;
    }

    void SoundVoice::begin()
    {
        const bool isStopping = state.load(std::memory_order_relaxed) == State::STOPPING;
        travelNow = travel.load(std::memory_order_relaxed);
        pitchNow = pitch.load(std::memory_order_relaxed);
        jumpsNow = jumps.load(std::memory_order_relaxed);
        for (Ear* pEar : { &ears[0], &ears[1], &late })
        {
            pEar->volumeNow = isStopping ? 0.0f : pEar->volume.load(std::memory_order_relaxed);
            pEar->delayNow = pEar->delay.load(std::memory_order_relaxed);
            pEar->dulled = 0.0f;
        }
        for (Echo& echo : echoes)
        {
            echo.idNow = 0;
        }
        isNew = false;
        CORE_ASSERT(travelNow >= 0.0f && travelNow <= LONGEST_TRAVEL);
        CORE_ASSERT(pitchNow > 0.0f);
    }

    SoundVoice::Piece SoundVoice::advance(unsigned int frames, int sampleRate)
    {
        const float seconds = (float)frames / (float)sampleRate;
        const double rate = (double)pSamples->sampleRate;
        const bool isJump = jumps.load(std::memory_order_relaxed) != jumpsNow;
        const float wanted = pitch.load(std::memory_order_relaxed);
        Piece piece;
        piece.frames = frames;
        piece.sampleRate = sampleRate;
        piece.follow = 1.0f - std::exp(-seconds / GLIDE);
        piece.isSilent = isJump || state.load(std::memory_order_relaxed) == State::STOPPING;
        piece.start = place - (double)travelNow * rate * (double)std::min(pitchNow, MOST_PITCH);
        // Coming nearer squeezes the sound together and going away stretches it, which is heard as its pitch
        travelNow = isJump ? travelNow : lerp(travelNow, travel.load(std::memory_order_relaxed), piece.follow);
        pitchNow = lerp(pitchNow, wanted, 1.0f - std::exp(-seconds / PITCH_GLIDE));
        piece.second = rate * (double)std::min(pitchNow, MOST_PITCH);
        place += rate * (double)wanted * (double)seconds;
        piece.step = (place - (double)travelNow * piece.second - piece.start) / (double)frames;
        CORE_ASSERT(std::isfinite(piece.step));
        CORE_ASSERT(piece.follow > 0.0f && piece.follow <= 1.0f);
        return piece;
    }

    // Once everything has gone quiet, starts again from how things are now
    void SoundVoice::land()
    {
        const unsigned int wanted = jumps.load(std::memory_order_relaxed);
        if (wanted == jumpsNow)
        {
            return;
        }
        jumpsNow = wanted;
        travelNow = travel.load(std::memory_order_relaxed);
        late.delayNow = late.delay.load(std::memory_order_relaxed);
        for (Echo& echo : echoes)
        {
            echo.idNow = 0;
        }
        CORE_ASSERT(ears[0].volumeNow < SILENT && ears[1].volumeNow < SILENT);
        CORE_ASSERT(late.volumeNow < SILENT);
    }

    void SoundVoice::mix(float* pOut, float* pLate, unsigned int frames, int sampleRate)
    {
        if (!CORE_ASSERT(pSamples != nullptr) || !CORE_ASSERT(frames > 0 && sampleRate > 0))
        {
            return;
        }
        if (isNew)
        {
            begin();
        }
        const Piece piece = advance(frames, sampleRate);
        if (pLive)
        {
            pLive->makeUpTo(place);
        }
        Piece straight = piece;
        straight.follow = 1.0f; // Which side it's on can't lag behind a turning head
        const float sided = sound.isWide && pSamples->side.size() == pSamples->values.size() ? 1.0f : 0.0f;
        mixEar(ears[0], straight, pOut, 2, sided);
        mixEar(ears[1], straight, pOut + 1, 2, -sided);
        for (Echo& echo : echoes)
        {
            mixEcho(echo, piece, pOut);
        }
        mixLate(piece, pLate);
        if (piece.isSilent)
        {
            land();
        }
        const bool isLooping = sound.playback == Playback::LOOP;
        const double size = (double)pSamples->values.size();
        const double after = (double)(std::max(longest.load(std::memory_order_relaxed), ACROSS_HEAD) + travelNow) * piece.second;
        // Far enough past the first time round that even the last echo never reads silence
        const double kept = std::ceil((double)((LONGEST_ECHO + LONGEST_TRAVEL + 0.01f) * MOST_PITCH) * (double)pSamples->sampleRate / size) * size;
        if (isLooping && place >= kept + size * 2.0)
        {
            const double was = place;
            place = std::fmod(place, size) + kept + size;
            if (pLive)
            {
                pLive->moveBack(was - place);
            }
        }
        if (state.load(std::memory_order_relaxed) == State::STOPPING || (!isLooping && place > size + after))
        {
            state.store(State::DONE, std::memory_order_release);
        }
    }
}
