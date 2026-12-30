#include "synth/Foley.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <numbers>
#include <vector>

#include "core/Assert.h"

namespace synth
{
    namespace
    {
        constexpr float TAU = 2.0f * std::numbers::pi_v<float>;

        struct Mode
        {
            float pitch; // Times the lowest
            float level;
            float ring; // Seconds
        };

        std::vector<Mode> modesOf(Material material)
        {
            switch (material)
            {
            case Material::WOOD:
                return { { 1.0f, 1.0f, 0.07f }, { 2.57f, 0.55f, 0.045f }, { 4.95f, 0.3f, 0.028f }, { 7.6f, 0.18f, 0.018f } };
            case Material::CLAY:
                return { { 1.0f, 1.0f, 0.22f },  { 1.58f, 0.6f, 0.17f },  { 2.24f, 0.45f, 0.13f },
                         { 2.92f, 0.32f, 0.1f }, { 3.83f, 0.25f, 0.07f }, { 5.9f, 0.18f, 0.04f } };
            case Material::STONE:
                return { { 1.0f, 1.0f, 0.03f },
                         { 1.93f, 0.8f, 0.026f },
                         { 3.31f, 0.65f, 0.018f },
                         { 5.12f, 0.5f, 0.012f },
                         { 7.9f, 0.4f, 0.008f } };
            case Material::METAL:
                return { { 1.0f, 0.8f, 1.1f },    { 1.47f, 0.7f, 0.9f },   { 2.09f, 0.65f, 0.75f }, { 2.56f, 0.5f, 0.6f },
                         { 3.39f, 0.45f, 0.45f }, { 4.08f, 0.35f, 0.35f }, { 5.43f, 0.3f, 0.25f },  { 8.2f, 0.2f, 0.14f } };
            case Material::GLASS:
                return { { 1.0f, 1.0f, 1.2f }, { 2.76f, 0.5f, 0.6f }, { 5.4f, 0.28f, 0.3f }, { 8.93f, 0.14f, 0.14f } };
            case Material::PIPE:
                break;
            }
            return { { 1.0f, 1.0f, 0.5f }, { 2.0f, 0.4f, 0.35f }, { 3.02f, 0.5f, 0.3f }, { 5.05f, 0.3f, 0.18f }, { 7.1f, 0.16f, 0.1f } };
        }

        // Keeps what's near a pitch that moves from sample to sample
        class Formant
        {
        public:
            float next(float in, float frequency, float narrow)
            {
                const float g = std::tan(TAU * 0.5f * std::clamp(frequency, 30.0f, (float)RATE * 0.45f) / (float)RATE);
                const float k = 1.0f / narrow;
                const float middle = (mFirst + g * (in - mSecond)) / (1.0f + g * (g + k));
                const float low = mSecond + g * middle;
                mFirst = 2.0f * middle - mFirst;
                mSecond = 2.0f * low - mSecond;
                return middle * k;
            }

        private:
            float mFirst = 0.0f;
            float mSecond = 0.0f;
        };

        void addGrain(std::vector<float>& samples, std::size_t from, float pitch, float ring, float rise, float level)
        {
            CORE_ASSERT(pitch > 0.0f);
            CORE_ASSERT(ring > 0.0f);
            const std::size_t length = std::min((std::size_t)(ring * 6.0f * (float)RATE), samples.size() - from);
            float phase = 0.0f;
            for (std::size_t i = 0; i < length; i++)
            {
                const float t = (float)i / (float)RATE;
                const float age = t / ring;
                phase += TAU * pitch * (1.0f + rise * age * 0.4f) / (float)RATE;
                samples[from + i] += std::sin(phase) * std::exp(-age) * std::min(t / 0.0003f, 1.0f) * level;
            }
        }
    }

    float chance(std::uint32_t seed, int place)
    {
        std::uint32_t mixed = seed * 2654435761u + (std::uint32_t)place * 2246822519u;
        mixed ^= mixed >> 15u;
        mixed *= 3266489917u;
        mixed ^= mixed >> 13u;
        mixed *= 668265263u;
        mixed ^= mixed >> 16u;
        return (float)(mixed >> 8u) / 16777216.0f;
    }

    Curve wander(std::uint32_t seed, float perSecond, float low, float high)
    {
        CORE_ASSERT(perSecond > 0.0f);
        CORE_ASSERT(low <= high);
        return [seed, perSecond, low, high](float t)
        {
            const float place = t * perSecond;
            const float whole = std::floor(place);
            const float part = place - whole;
            const float eased = part * part * (3.0f - 2.0f * part);
            return low + (high - low) * std::lerp(chance(seed, (int)whole), chance(seed, (int)whole + 1), eased);
        };
    }

    Sound pink(float seconds, std::uint32_t seed)
    {
        CORE_ASSERT(seconds > 0.0f);
        Sound sound = noise(seconds, seed);
        CORE_ASSERT(!sound.samples.empty());
        float slow = 0.0f;
        float middle = 0.0f;
        float quick = 0.0f;
        for (float& sample : sound.samples)
        {
            slow = 0.99765f * slow + sample * 0.099f;
            middle = 0.963f * middle + sample * 0.2965f;
            quick = 0.57f * quick + sample * 1.0527f;
            sample = (slow + middle + quick + sample * 0.1848f) * 0.2f;
        }
        return sound;
    }

    Sound& toFull(Sound& sound)
    {
        float peak = 0.0f;
        for (const float sample : sound.samples)
        {
            peak = std::max(peak, std::abs(sample));
        }
        CORE_ASSERT(std::isfinite(peak));
        CORE_ASSERT(peak >= 0.0f);
        return peak > 1e-9f ? sound.gain(1.0f / peak) : sound;
    }

    Sound ringThrough(const Sound& touch, float pitch, Material material, float ring)
    {
        CORE_ASSERT(pitch > 0.0f);
        CORE_ASSERT(ring > 0.0f);
        Sound sound = touch;
        std::fill(sound.samples.begin(), sound.samples.end(), 0.0f);
        for (const Mode& mode : modesOf(material))
        {
            const float frequency = pitch * mode.pitch;
            if (frequency > (float)RATE * 0.45f)
            {
                continue;
            }
            const float keep = std::exp(-1.0f / (mode.ring * ring * (float)RATE));
            const float turn = 2.0f * keep * std::cos(TAU * frequency / (float)RATE);
            const float level = mode.level * std::sin(TAU * frequency / (float)RATE);
            float last = 0.0f;
            float before = 0.0f;
            for (std::size_t i = 0; i < touch.samples.size(); i++)
            {
                const float now = touch.samples[i] * level + turn * last - keep * keep * before;
                before = last;
                last = now;
                sound.samples[i] += now;
            }
        }
        return toFull(sound);
    }

    Sound strike(float seconds, float pitch, Material material, float hard, std::uint32_t seed, float ring)
    {
        CORE_ASSERT(seconds > 0.0f);
        CORE_ASSERT(hard >= 0.0f && hard <= 1.0f);
        const float contact = 0.0006f + 0.006f * (1.0f - hard);
        Sound touch = noise(seconds, seed).shape([contact](float t) { return t < contact ? std::sin(TAU * 0.5f * t / contact) : 0.0f; });
        touch.lowpass(900.0f + 13000.0f * hard * hard);
        const float bent = pitch * (0.97f + 0.06f * chance(seed, 7));
        Sound sound = ringThrough(touch, bent, material, ring);
        sound.add(touch, 0.0f, 0.15f + 0.5f * hard);
        return toFull(sound);
    }

    Sound scatter(float seconds, const Scatter& settings, std::uint32_t seed)
    {
        CORE_ASSERT(seconds > 0.0f);
        CORE_ASSERT(settings.low > 0.0f && settings.low <= settings.high);
        Sound sound(seconds);
        const float step = 0.005f;
        int place = 0;
        for (int i = 0; (float)i * step < seconds; i++)
        {
            const float at = (float)i * step;
            const float expected = std::clamp(settings.often(at) * step, 0.0f, 60.0f);
            const int count = (int)expected + (chance(seed, place) < expected - std::floor(expected) ? 1 : 0);
            place++;
            for (int grain = 0; grain < count; grain++)
            {
                const std::size_t from = (std::size_t)((at + step * chance(seed + 1, place)) * (float)RATE);
                const float pitch = settings.low * std::pow(settings.high / settings.low, chance(seed + 2, place));
                const float size = chance(seed + 3, place);
                if (from < sound.samples.size())
                {
                    addGrain(sound.samples, from, pitch, settings.ring * (0.4f + 1.2f * chance(seed + 4, place)), settings.rise,
                             0.1f + 0.9f * size * size * size);
                }
                place++;
            }
        }
        return toFull(sound);
    }

    Sound call(float seconds, const Throat& throat, std::uint32_t seed)
    {
        CORE_ASSERT(seconds > 0.0f);
        CORE_ASSERT(throat.size > 0.0f);
        constexpr std::array<float, 4> SHUT = { 280.0f, 900.0f, 2200.0f, 3300.0f };
        constexpr std::array<float, 4> WIDE = { 800.0f, 1350.0f, 2800.0f, 4100.0f };
        constexpr std::array<float, 4> LEVELS = { 1.0f, 0.75f, 0.5f, 0.32f };
        const Curve shake = wander(seed + 11, 38.0f, -1.0f, 1.0f);
        const Curve drift = wander(seed + 12, 5.0f, -1.0f, 1.0f);
        const Curve gurgle = wander(seed + 13, 70.0f, 0.0f, 1.0f);
        std::array<Formant, 4> formants;
        std::uint32_t hiss = seed + 14;
        Sound sound(seconds);
        float phase = 0.0f;
        for (std::size_t i = 0; i < sound.samples.size(); i++)
        {
            const float t = (float)i / (float)RATE;
            const float open = std::clamp(throat.open(t), 0.0f, 1.0f);
            const float pitch = throat.pitch(t) * (1.0f + throat.rough * (0.09f * shake(t) + 0.04f * drift(t)));
            phase = std::fmod(phase + pitch / (float)RATE, 1024.0f);
            const float puff = std::exp((3.0f + 12.0f * open) * (std::cos(TAU * phase) - 1.0f));
            const float half = 0.5f + 0.5f * std::cos(TAU * phase * 0.5f);
            const float growl = 1.0f - throat.growl * (0.55f * half + 0.45f * gurgle(t));
            const float air = nextNoise(hiss) * throat.breath * (0.3f + 0.7f * puff);
            const float source = (puff - 0.25f) * growl * (1.0f - throat.breath * 0.6f) + air;
            float voiced = source * 0.12f;
            for (std::size_t f = 0; f < formants.size(); f++)
            {
                voiced += formants[f].next(source, std::lerp(SHUT[f], WIDE[f], open) / throat.size, 5.0f + (float)f * 1.5f) * LEVELS[f];
            }
            sound.samples[i] = voiced * throat.level(t);
        }
        sound.highpass(40.0f);
        return toFull(sound);
    }
}
