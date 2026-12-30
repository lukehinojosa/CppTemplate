#include "synth/Stereo.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <numbers>

#include "core/Assert.h"
#include "synth/Finish.h"

namespace synth
{
    namespace
    {
        constexpr std::size_t LINES = 8;

        // Smears a sound in time without changing its tone
        class Smear
        {
        public:
            Smear(std::size_t length, float amount) : mKept(std::max<std::size_t>(length, 1)), mAmount(amount) {}

            float next(float in)
            {
                const float old = mKept[mAt];
                const float kept = in - mAmount * old;
                mKept[mAt] = kept;
                mAt = (mAt + 1) % mKept.size();
                return old + mAmount * kept;
            }

        private:
            std::vector<float> mKept;
            float mAmount;
            std::size_t mAt = 0;
        };

        // Eight echoes that keep feeding each other, a little duller each time round
        class Echoes
        {
        public:
            explicit Echoes(const Room& room)
            {
                CORE_ASSERT(room.seconds > 0.0f);
                CORE_ASSERT(room.bright > 0.0f);
                constexpr std::array<int, LINES> LENGTHS = { 1153, 1327, 1559, 1801, 2053, 2311, 2593, 2903 };
                const float scale = 0.3f + 1.5f * std::clamp(room.size, 0.0f, 1.0f);
                for (std::size_t i = 0; i < LINES; i++)
                {
                    const std::size_t length = (std::size_t)((float)LENGTHS[i] * scale) | 1u;
                    mLines[i].resize(length);
                    mKeep[i] = std::pow(10.0f, -3.0f * (float)length / ((float)RATE * room.seconds));
                }
                mFollow = 1.0f - std::exp(-2.0f * std::numbers::pi_v<float> * room.bright / (float)RATE);
            }

            void next(float& left, float& right)
            {
                std::array<float, LINES> out{};
                float sum = 0.0f;
                for (std::size_t i = 0; i < LINES; i++)
                {
                    mDull[i] += (mLines[i][mAt[i]] - mDull[i]) * mFollow;
                    out[i] = mDull[i] * mKeep[i];
                    sum += out[i];
                }
                for (std::size_t i = 0; i < LINES; i++)
                {
                    mLines[i][mAt[i]] = (i % 2 == 0 ? left : right) + out[i] - sum * 2.0f / (float)LINES;
                    mAt[i] = (mAt[i] + 1) % mLines[i].size();
                }
                left = out[0] - out[2] + out[4] - out[6];
                right = out[1] - out[3] + out[5] - out[7];
            }

        private:
            std::array<std::vector<float>, LINES> mLines;
            std::array<float, LINES> mKeep{};
            std::array<float, LINES> mDull{};
            std::array<std::size_t, LINES> mAt{};
            float mFollow = 1.0f;
        };

        void foldEnds(std::vector<float>& samples, std::size_t overlap)
        {
            if (!CORE_ASSERT(overlap > 0) || !CORE_ASSERT(samples.size() > overlap * 2))
            {
                return;
            }
            const std::size_t kept = samples.size() - overlap;
            for (std::size_t i = 0; i < overlap; i++)
            {
                const float t = (float)i / (float)overlap;
                samples[i] = samples[i] * std::sqrt(t) + samples[kept + i] * std::sqrt(1.0f - t);
            }
            samples.resize(kept);
        }
    }

    Stereo& Stereo::add(const Sound& other, float at, float level, float pan)
    {
        CORE_ASSERT(pan >= -1.0f && pan <= 1.0f);
        CORE_ASSERT(at >= 0.0f);
        const float turn = (pan + 1.0f) * std::numbers::pi_v<float> * 0.25f;
        const float centre = std::numbers::sqrt2_v<float>;
        left.add(other, at, pan == 0.0f ? level : level * std::cos(turn) * centre);
        right.add(other, at, pan == 0.0f ? level : level * std::sin(turn) * centre);
        return *this;
    }

    Stereo& Stereo::add(const Stereo& other, float at, float level)
    {
        left.add(other.left, at, level);
        right.add(other.right, at, level);
        return *this;
    }

    Stereo& Stereo::shape(const Curve& level)
    {
        left.shape(level);
        right.shape(level);
        return *this;
    }

    Stereo& Stereo::gain(float level)
    {
        left.gain(level);
        right.gain(level);
        return *this;
    }

    Stereo& Stereo::fit(float seconds)
    {
        left.fit(seconds);
        right.fit(seconds);
        return *this;
    }

    Stereo& Stereo::lowpass(float cutoff)
    {
        left.lowpass(cutoff);
        right.lowpass(cutoff);
        return *this;
    }

    Stereo& Stereo::highpass(float cutoff)
    {
        left.highpass(cutoff);
        right.highpass(cutoff);
        return *this;
    }

    bool Stereo::isSameBothSides() const
    {
        return left.samples == right.samples;
    }

    Stereo inRoom(const Stereo& dry, const Room& room)
    {
        CORE_ASSERT(room.wet >= 0.0f);
        CORE_ASSERT(room.seconds > 0.0f);
        Stereo result = dry;
        result.fit(dry.seconds() + room.seconds);
        Echoes echoes(room);
        std::array<Smear, 4> smears = { Smear(241, 0.6f), Smear(263, 0.6f), Smear(557, 0.55f), Smear(601, 0.55f) };
        for (std::size_t i = 0; i < result.left.samples.size(); i++)
        {
            float left = smears[2].next(smears[0].next(result.left.samples[i]));
            float right = smears[3].next(smears[1].next(result.right.samples[i]));
            echoes.next(left, right);
            result.left.samples[i] += left * room.wet;
            result.right.samples[i] += right * room.wet;
        }
        return result;
    }

    Stereo widen(const Sound& sound, float width)
    {
        CORE_ASSERT(width >= 0.0f);
        CORE_ASSERT(!sound.samples.empty());
        Stereo result = sound;
        std::array<Smear, 4> smears = { Smear(113, 0.7f), Smear(337, 0.7f), Smear(701, 0.6f), Smear(1213, 0.5f) };
        for (std::size_t i = 0; i < sound.samples.size(); i++)
        {
            float side = sound.samples[i];
            for (Smear& smear : smears)
            {
                side = smear.next(side);
            }
            result.left.samples[i] += side * width;
            result.right.samples[i] -= side * width;
        }
        return result;
    }

    float loudnessOf(const Stereo& sound)
    {
        CORE_ASSERT(!sound.left.samples.empty());
        CORE_ASSERT(!sound.right.samples.empty());
        const float left = std::pow(10.0f, loudness(sound.left.samples, RATE) / 10.0f);
        const float right = std::pow(10.0f, loudness(sound.right.samples, RATE) / 10.0f);
        return 10.0f * std::log10(std::max((left + right) * 0.5f, 1e-12f));
    }

    Finished finishWide(Stereo sound, float wanted, Ending ending)
    {
        Finished result;
        if (!CORE_ASSERT(sound.seconds() > 0.0f) || !CORE_ASSERT(std::isfinite(wanted)))
        {
            return result;
        }
        sound.fit(sound.seconds());
        sound.highpass(25.0f);
        if (ending == Ending::LOOP)
        {
            foldEnds(sound.left.samples, (std::size_t)(LOOP_OVERLAP * (float)RATE));
            foldEnds(sound.right.samples, (std::size_t)(LOOP_OVERLAP * (float)RATE));
        }
        else
        {
            const float length = sound.seconds();
            const float tail = std::min(length * 0.2f, 0.25f);
            sound.shape([length, tail](float t) { return std::clamp((length - t) / tail, 0.0f, 1.0f) * std::min(t / 0.001f, 1.0f); });
        }
        // Rounding off peaks makes it quieter, so it takes a few goes to settle
        for (int pass = 0; pass < 4; pass++)
        {
            sound.gain(std::pow(10.0f, (wanted - loudnessOf(sound)) / 20.0f));
            limit(sound.left.samples);
            limit(sound.right.samples);
        }
        result.channels = sound.isSameBothSides() ? 1 : 2;
        for (std::size_t i = 0; i < sound.left.samples.size(); i++)
        {
            result.samples.push_back(sound.left.samples[i]);
            if (result.channels == 2)
            {
                result.samples.push_back(sound.right.samples[i]);
            }
        }
        return result;
    }
}
