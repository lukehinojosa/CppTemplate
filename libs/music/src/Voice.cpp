#include "Voice.h"

#include <algorithm>
#include <cmath>
#include <numbers>

#include <core/Assert.h>

namespace music
{
    namespace
    {
        constexpr float TAU = 2.0f * std::numbers::pi_v<float>;
        constexpr float SILENT = 0.0004f;
        constexpr float TRANSPOSED = 12.0f;

        float findHertz(float key)
        {
            return 440.0f * std::exp2((key - 69.0f) / 12.0f);
        }

        // Rounds off the corner of a wave, so it doesn't whistle
        float smooth(float phase, float step)
        {
            if (phase < step)
            {
                const float t = phase / step;
                return t + t - t * t - 1.0f;
            }
            if (phase > 1.0f - step)
            {
                const float t = (phase - 1.0f) / step;
                return t * t + t + t + 1.0f;
            }
            return 0.0f;
        }

        float wrap(float phase)
        {
            return phase - std::floor(phase);
        }
    }

    void Voice::start(const VoiceStart& start)
    {
        if (!CORE_ASSERT(start.pPatch != nullptr) || !CORE_ASSERT(start.key >= 0 && start.key < 128))
        {
            return;
        }
        mStart = start;
        mPatch = *start.pPatch;
        mPatch.cutoff *= std::exp2(start.bright * 2.0f);
        mPatch.bend *= std::exp2(start.bright);
        mPatch.dull = std::clamp(mPatch.dull - start.bright * 0.4f, 0.0f, 1.0f);
        mPatch.attack = mPatch.attack * std::exp2(start.soft * 2.0f) + std::max(start.soft, 0.0f) * 0.35f;
        mPatch.release *= std::exp2(start.ring * 3.0f);
        mPatch.decay *= std::exp2(start.ring * 1.5f);
        mPatch.ring *= std::exp2(start.ring * 1.5f);
        mIsOn = true;
        mIsLetGo = false;
        mIsRising = true;
        mAge = 0;
        mLevel = 0.0f;
        mHeard = 0.0f;
        mNoise = 0x9E3779B9u * (std::uint32_t)(start.key + 7) + (std::uint32_t)(start.instrument + 1);
        mHertz = std::min(findHertz((float)(start.key + mPatch.moved)), (float)RATE * 0.4f);
        mFilters = {};
        switch (mPatch.kind)
        {
        case Patch::Kind::WAVES:
            startWaves();
            break;
        case Patch::Kind::STRING:
            startString(mHertz);
            break;
        case Patch::Kind::BARS:
            startBars(mHertz);
            break;
        case Patch::Kind::RECORDING:
            mIsOn = start.pRecording != nullptr && !start.pRecording->samples.empty();
            mReadAt = 0.0;
            mReadStep = mIsOn && start.pRecording->home >= 0 ? std::exp2((double)(start.key - start.pRecording->home) / TRANSPOSED) : 1.0;
            break;
        }
    }

    void Voice::startWaves()
    {
        const int players = std::clamp(mPatch.players, 1, (int)PLAYERS);
        CORE_ASSERT(players == mPatch.players);
        for (int i = 0; i < players; i++)
        {
            const float away = players > 1 ? (float)i / (float)(players - 1) * 2.0f - 1.0f : 0.0f;
            mTunings[(std::size_t)i] = std::exp2(away * mPatch.detune / 1200.0f);
            mPhases[(std::size_t)i] = players > 1 ? wrap(nextNoise() * 0.5f + 0.5f) : 0.0f;
        }
        mUnder = 0.0f;
        mBend = 0.0f;
        CORE_ASSERT(mHertz > 0.0f);
    }

    void Voice::startString(float hertz)
    {
        const float dull = mPatch.dull * 0.5f;
        const float period = std::min((float)RATE / hertz, (float)LINE - 2.0f);
        const float length = std::max(period - dull - 0.5f, 2.0f);
        mLineLength = (std::size_t)length;
        const float rest = std::clamp(length - (float)mLineLength + 0.5f, 0.1f, 1.5f);
        mLineTune = (1.0f - rest) / (1.0f + rest);
        mLineTuned = 0.0f;
        mLineBefore = 0.0f;
        mLineIn = 0.0f;
        mLineAt = 0;
        const float rings = std::max(mPatch.ring * std::exp2((60.0f - (float)mStart.key) / 24.0f), 0.05f);
        mLineKeep = std::pow(0.001f, period / (float)RATE / rings);
        // Harder plucks are brighter, and one near an end leaves some tones out
        const float open = std::clamp(0.12f + mStart.loud * 0.75f + mStart.bright * 0.3f, 0.05f, 1.0f);
        float held = 0.0f;
        float mean = 0.0f;
        for (std::size_t i = 0; i < mLineLength; i++)
        {
            held += (nextNoise() - held) * open;
            mLine[i] = held;
            mean += held / (float)mLineLength;
        }
        const std::size_t place = std::max<std::size_t>(mLineLength / 5, 1);
        for (std::size_t i = mLineLength; i-- > 0;)
        {
            const float other = i >= place ? mLine[i - place] : 0.0f;
            mLine[i] = (mLine[i] - mean) * (0.8f / std::sqrt(open)) - other * 0.45f;
        }
        CORE_ASSERT(mLineLength > 1 && mLineLength < LINE);
        CORE_ASSERT(mLineKeep > 0.0f && mLineKeep < 1.0f);
    }

    void Voice::startBars(float hertz)
    {
        const bool isStretched = mPatch.ratios[0] <= 0.0f; // As in a piano, whose high tones are a little sharp
        mToneCount = 0;
        CORE_ASSERT(mPatch.partials > 0 && mPatch.partials <= (int)TONES);
        CORE_ASSERT(isStretched || mPatch.partials <= (int)mPatch.ratios.size());
        const int single = isStretched ? 10 : mPatch.partials;
        const float hard = std::clamp(mStart.loud + mStart.bright * 0.4f, 0.0f, 1.3f);
        for (int i = 0; i < mPatch.partials; i++)
        {
            const int which = i < single ? i : i - single; // The rest are second strings, a little out of tune with the first
            const float n = (float)(which + 1);
            const float ratio = isStretched ? n * std::sqrt(1.0f + 0.0004f * n * n) * (i < single ? 1.0f : 1.0007f) : mPatch.ratios[(std::size_t)i];
            const float at = hertz * ratio;
            if (at > (float)RATE * 0.42f)
            {
                continue;
            }
            float level = isStretched ? std::pow(n, -0.75f - (1.0f - hard) * 1.5f - hertz / 2400.0f) * std::abs(std::sin(n * 0.42f)) * (which < mPatch.partials - single ? 0.75f : 1.3f) * 1.6f : mPatch.levels[(std::size_t)i];
            level *= isStretched || ratio <= 1.01f ? 1.0f : std::exp2((hard - 0.8f) * 2.0f * std::min(ratio, 5.0f) / 3.0f);
            const float rings = mPatch.ring * std::exp2((60.0f - (float)mStart.key) / 16.0f) / (1.0f + mPatch.dull * (ratio - 1.0f) * 0.5f) * (i < single ? 1.0f : 0.45f);
            const float keep = mPatch.ring > 0.0f ? std::pow(0.001f, 1.0f / ((float)RATE * std::max(rings, 0.03f))) : 1.0f;
            const float turn = TAU * at / (float)RATE;
            mTones[mToneCount] = { 0.0f, level, keep * std::cos(turn), keep * std::sin(turn) };
            mToneCount++;
        }
    }

    void Voice::letGo()
    {
        CORE_ASSERT(mStart.pPatch != nullptr || !mIsOn);
        CORE_ASSERT(mLevel >= 0.0f);
        mIsLetGo = mIsLetGo || mStart.isHeld;
        mIsRising = mIsRising && !mIsLetGo;
    }

    void Voice::stopSoon()
    {
        CORE_ASSERT(mPatch.release >= 0.0f);
        CORE_ASSERT(mLevel >= 0.0f);
        mPatch.release = 0.006f;
        mIsLetGo = true;
        mIsRising = false;
    }

    float Voice::nextNoise()
    {
        mNoise ^= mNoise << 13;
        mNoise ^= mNoise >> 17;
        mNoise ^= mNoise << 5;
        return (float)(std::int32_t)mNoise / 2147483648.0f;
    }

    float Voice::stepLevel(std::size_t count)
    {
        CORE_ASSERT(count > 0 && count <= MOST);
        const float seconds = (float)count / (float)RATE;
        const float tremble = mPatch.trembling * 0.5f * (1.0f - std::cos(TAU * mPatch.vibratoRate * (float)mAge / (float)RATE));
        CORE_ASSERT(tremble >= 0.0f && tremble <= 1.0f);
        if (mIsLetGo)
        {
            mLevel *= std::exp(-seconds * 4.0f / std::max(mPatch.release, 0.002f));
            mIsOn = mIsOn && mLevel > SILENT;
        }
        else if (mIsRising)
        {
            mLevel += seconds / std::max(mPatch.attack, 0.0008f);
            mIsRising = mLevel < 1.0f;
            mLevel = std::min(mLevel, 1.0f);
        }
        else if (mPatch.kind == Patch::Kind::WAVES)
        {
            mLevel += (mPatch.sustain - mLevel) * (1.0f - std::exp(-seconds * 3.0f / std::max(mPatch.decay, 0.005f)));
            mIsOn = mIsOn && (mLevel > SILENT || mPatch.sustain > 0.0f);
        }
        return mLevel * (1.0f - tremble);
    }

    void Voice::letThrough(std::span<float> samples, Filter& filter, float cutoff) const
    {
        const float g = std::tan(TAU * 0.5f * std::clamp(cutoff, 30.0f, (float)RATE * 0.42f) / (float)RATE);
        const float k = 1.42f - 1.25f * std::clamp(mPatch.ringing, 0.0f, 1.0f);
        const float a = 1.0f / (1.0f + g * (g + k));
        for (float& sample : samples)
        {
            const float high = sample - filter.second;
            const float middle = a * (filter.first + g * high);
            const float low = filter.second + g * middle;
            filter.first = 2.0f * middle - filter.first;
            filter.second = 2.0f * low - filter.second;
            sample = low;
        }
        CORE_ASSERT(k > 0.0f);
        CORE_ASSERT(std::isfinite(filter.second));
    }

    void Voice::makeWaves(std::span<float> left, std::span<float> right)
    {
        const float seconds = (float)mAge / (float)RATE;
        const float shaking = std::clamp((seconds - mPatch.vibratoAfter) / 0.3f, 0.0f, 1.0f) * mPatch.vibrato;
        const float hertz = mHertz * std::exp2(shaking * std::sin(TAU * mPatch.vibratoRate * seconds) / 1200.0f);
        const float bend = mPatch.bend * std::exp(-seconds / std::max(mPatch.bendFall, 0.01f)) * (0.35f + mStart.loud * 0.9f);
        const int players = std::clamp(mPatch.players, 1, (int)PLAYERS);
        const float even = 1.0f / std::sqrt((float)players);
        CORE_ASSERT(left.size() == right.size());
        for (int i = 0; i < players; i++)
        {
            const float step = std::min(hertz * mTunings[(std::size_t)i] / (float)RATE, 0.45f);
            const float side = players > 1 ? ((i % 2 == 0 ? 1.0f : -1.0f) * (0.4f + 0.4f * (float)i / (float)players)) : 0.0f;
            const float toLeft = even * std::sqrt((1.0f - side) * 0.5f) * 1.414f;
            const float toRight = even * std::sqrt((1.0f + side) * 0.5f) * 1.414f;
            float phase = mPhases[(std::size_t)i];
            float bender = mBend;
            for (std::size_t at = 0; at < left.size(); at++)
            {
                float sample = 0.0f;
                if (mPatch.saw > 0.0f)
                {
                    sample += mPatch.saw * (2.0f * phase - 1.0f - smooth(phase, step));
                }
                if (mPatch.square > 0.0f)
                {
                    const float fall = wrap(phase + 1.0f - mPatch.duty);
                    sample += mPatch.square * ((phase < mPatch.duty ? 1.0f : -1.0f) + smooth(phase, step) - smooth(fall, step) - (2.0f * mPatch.duty - 1.0f));
                }
                if (mPatch.triangle > 0.0f)
                {
                    sample += mPatch.triangle * (1.0f - 4.0f * std::abs(wrap(phase + 0.25f) - 0.5f));
                }
                if (mPatch.sine > 0.0f)
                {
                    sample += mPatch.sine * std::sin(TAU * phase + (bend > 0.001f ? bend * std::sin(TAU * bender) : 0.0f));
                }
                left[at] += sample * toLeft;
                right[at] += sample * toRight;
                phase = wrap(phase + step);
                bender = wrap(bender + step * mPatch.bendRatio);
            }
            mPhases[(std::size_t)i] = phase;
            mBend = i + 1 == players ? bender : mBend;
        }
        for (std::size_t at = 0; at < left.size() && (mPatch.under > 0.0f || mPatch.breath > 0.0f); at++)
        {
            const float sample = mPatch.under * std::sin(TAU * mUnder) + mPatch.breath * nextNoise();
            mUnder = wrap(mUnder + hertz * 0.5f / (float)RATE);
            left[at] += sample;
            right[at] += sample;
        }
        const float open = std::exp2(mPatch.follow * std::log2(mHertz / 261.6f) + mPatch.open * std::exp(-seconds / std::max(mPatch.openFall, 0.01f)) * (0.4f + mStart.loud * 0.8f) + (mStart.loud - 0.8f) * 1.2f);
        letThrough(left, mFilters[0], mPatch.cutoff * open);
        letThrough(right, mFilters[1], mPatch.cutoff * open);
        CORE_ASSERT(std::isfinite(left[0]));
    }

    void Voice::makeString(std::span<float> left)
    {
        const float dull = mPatch.dull * 0.5f;
        CORE_ASSERT(mLineLength > 1 && mLineLength < LINE);
        for (float& sample : left)
        {
            const float out = mLine[mLineAt];
            const float duller = out * (1.0f - dull) + mLineBefore * dull;
            mLineBefore = out;
            const float tuned = mLineTune * (duller - mLineTuned) + mLineIn;
            mLineIn = duller;
            mLineTuned = tuned;
            mLine[mLineAt] = tuned * mLineKeep;
            mLineAt = mLineAt + 1 < mLineLength ? mLineAt + 1 : 0;
            sample += out;
        }
        CORE_ASSERT(std::isfinite(mLineTuned));
    }

    void Voice::makeBars(std::span<float> left)
    {
        float most = 0.0f;
        for (std::size_t i = 0; i < mToneCount; i++)
        {
            Tone tone = mTones[i];
            for (float& sample : left)
            {
                const float real = tone.real * tone.turnReal - tone.side * tone.turnSide;
                tone.side = tone.real * tone.turnSide + tone.side * tone.turnReal;
                tone.real = real;
                sample += real;
            }
            mTones[i] = tone;
            most = std::max(most, std::abs(tone.real) + std::abs(tone.side));
        }
        const float knock = mPatch.hammer * mStart.loud * std::exp(-(float)mAge / (0.004f * (float)RATE));
        for (std::size_t at = 0; at < left.size() && knock > 0.001f; at++)
        {
            left[at] += nextNoise() * knock * 0.5f;
        }
        CORE_ASSERT(std::isfinite(most));
        CORE_ASSERT(mToneCount <= TONES);
        mIsOn = mIsOn && most > SILENT;
    }

    void Voice::makeRecording(std::span<float> left)
    {
        const std::vector<float>& samples = mStart.pRecording->samples;
        CORE_ASSERT(mReadStep > 0.0);
        CORE_ASSERT(mReadAt >= 0.0);
        for (float& sample : left)
        {
            const std::size_t at = (std::size_t)mReadAt;
            if (at + 1 >= samples.size())
            {
                mIsOn = false;
                return;
            }
            const float part = (float)(mReadAt - (double)at);
            sample += (samples[at] + (samples[at + 1] - samples[at]) * part) * mStart.pRecording->gain;
            mReadAt += mReadStep;
        }
    }

    void Voice::make(std::span<float> left, std::span<float> right)
    {
        if (!mIsOn || !CORE_ASSERT(left.size() == right.size() && !left.empty()) || !CORE_ASSERT(left.size() <= MOST))
        {
            return;
        }
        std::array<float, MOST> made{};
        std::array<float, MOST> other{};
        const std::span<float> first(made.data(), left.size());
        const bool isWide = mPatch.kind == Patch::Kind::WAVES;
        switch (mPatch.kind)
        {
        case Patch::Kind::WAVES:
            makeWaves(first, std::span<float>(other.data(), left.size()));
            break;
        case Patch::Kind::STRING:
            makeString(first);
            mIsOn = mIsOn && (float)mAge < (float)RATE * mPatch.ring * 4.0f + (float)RATE;
            break;
        case Patch::Kind::BARS:
            makeBars(first);
            break;
        case Patch::Kind::RECORDING:
            makeRecording(first);
            break;
        }
        const float before = mHeard;
        const float after = stepLevel(left.size());
        mHeard = after;
        const float loud = mPatch.gain * mStart.loud * (0.4f + 0.6f * mStart.loud);
        for (std::size_t i = 0; i < left.size(); i++)
        {
            const float level = loud * (before + (after - before) * (float)i / (float)left.size());
            left[i] += made[i] * level;
            right[i] += (isWide ? other[i] : made[i]) * level;
        }
        mAge += (std::uint32_t)left.size();
        if (mStart.life >= 0)
        {
            mStart.life -= std::min((int)left.size(), mStart.life);
            mStart.life == 0 && !mIsLetGo ? letGo() : void();
        }
    }
}
