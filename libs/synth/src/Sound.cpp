#include "synth/Sound.h"

#include <algorithm>
#include <cmath>
#include <numbers>
#include <sstream>
#include <stdexcept>

#include "Filters.h"

namespace synth
{
    namespace
    {
        constexpr float PI = std::numbers::pi_v<float>;
        constexpr float TAU = 2.0f * PI;

        float timeOf(std::size_t sample)
        {
            return (float)((double)sample / RATE);
        }

        // Runs a wave through its cycles: the function gets how far through one it is, from 0 to 1
        template <typename Wave>
        Sound cycles(float seconds, const Curve& frequency, Wave wave)
        {
            Sound sound(seconds);
            double phase = 0.0;
            for (std::size_t i = 0; i < sound.samples.size(); i++)
            {
                phase += (double)frequency(timeOf(i)) / RATE;
                phase -= std::floor(phase);
                sound.samples[i] = wave((float)phase);
            }
            return sound;
        }

        // A filter whose cutoff can move while it runs
        struct MovingFilter
        {
            float held1 = 0.0f;
            float held2 = 0.0f;
            float low = 0.0f;
            float band = 0.0f;

            void next(float in, float cutoff, float damping)
            {
                const float g = std::tan(PI * std::clamp(cutoff, 10.0f, (float)RATE * 0.45f) / (float)RATE);
                const float high = (in - (damping + g) * held1 - held2) / (1.0f + damping * g + g * g);
                band = g * high + held1;
                held1 = g * high + band;
                low = g * band + held2;
                held2 = g * band + low;
            }
        };

        // "3", "1.5" or "4/3"
        float readLength(const std::string& text)
        {
            std::size_t used = 0;
            float length = std::stof(text, &used);
            if (used < text.size() && text[used] == '/')
            {
                std::size_t rest = 0;
                const float under = std::stof(text.substr(used + 1), &rest);
                used += 1 + rest;
                length /= under;
            }
            if (used != text.size() || !(length > 0.0f) || !std::isfinite(length))
            {
                throw std::invalid_argument(text);
            }
            return length;
        }
    }

    Curve decay(float time, float attack)
    {
        return [time, attack](float t) { return std::min(t / attack, 1.0f) * std::exp(-t / time); };
    }

    Curve swell(float seconds, float peak)
    {
        return [seconds, peak](float t)
        {
            const float place = std::clamp(t / seconds, 0.0f, 1.0f);
            const float level = place < peak ? std::sin(place / peak * PI / 2.0f) : std::cos((place - peak) / (1.0f - peak) * PI / 2.0f);
            return level * level;
        };
    }

    Curve glide(float seconds, float start, float end)
    {
        return [seconds, start, end](float t) { return start * std::pow(end / start, t / seconds); };
    }

    Curve fall(float start, float end, float time)
    {
        return [start, end, time](float t) { return end + (start - end) * std::exp(-t / time); };
    }

    Sound& Sound::shape(const Curve& level)
    {
        for (std::size_t i = 0; i < samples.size(); i++)
        {
            samples[i] *= level(timeOf(i));
        }
        return *this;
    }

    Sound& Sound::gain(float level)
    {
        for (float& sample : samples)
        {
            sample *= level;
        }
        return *this;
    }

    Sound& Sound::add(const Sound& other, float at, float level)
    {
        const std::size_t start = (std::size_t)(std::max(at, 0.0f) * (float)RATE);
        const std::size_t count = other.samples.size();
        samples.resize(std::max(samples.size(), start + count));
        for (std::size_t i = 0; i < count; i++)
        {
            samples[start + i] += other.samples[i] * level;
        }
        return *this;
    }

    Sound& Sound::fit(float seconds)
    {
        samples.resize((std::size_t)(seconds * (float)RATE));
        return *this;
    }

    Sound& Sound::lowpass(float cutoff)
    {
        filters::run(samples, filters::lowpass(cutoff, RATE));
        return *this;
    }

    Sound& Sound::highpass(float cutoff)
    {
        filters::run(samples, filters::highpass(cutoff, RATE));
        return *this;
    }

    Sound& Sound::band(float low, float high)
    {
        filters::run(samples, filters::band(low, high, RATE));
        return *this;
    }

    Sound& Sound::sweep(const Curve& centre)
    {
        // Two in a row, so what's far from the centre falls away faster
        MovingFilter first;
        MovingFilter second;
        for (std::size_t i = 0; i < samples.size(); i++)
        {
            const float pitch = centre(timeOf(i));
            first.next(samples[i], pitch, 0.8f);
            second.next(first.band * 0.8f, pitch, 0.8f);
            samples[i] = second.band * 0.8f;
        }
        return *this;
    }

    Sound& Sound::sweepLow(const Curve& cutoff, float resonance)
    {
        MovingFilter filter;
        const float damping = 1.4f - 1.2f * std::clamp(resonance, 0.0f, 1.0f);
        for (std::size_t i = 0; i < samples.size(); i++)
        {
            filter.next(samples[i], cutoff(timeOf(i)), damping);
            samples[i] = filter.low;
        }
        return *this;
    }

    Sound& Sound::drive(float amount)
    {
        for (float& sample : samples)
        {
            sample = std::tanh(sample * amount);
        }
        return *this;
    }

    Sound sine(float seconds, const Curve& frequency)
    {
        return cycles(seconds, frequency, [](float phase) { return std::sin(TAU * phase); });
    }

    Sound triangle(float seconds, const Curve& frequency)
    {
        // Begins at its middle rather than its top, so it doesn't start with a jump
        return cycles(seconds, frequency, [](float phase)
        {
            const float place = phase + 0.25f;
            return 1.0f - 4.0f * std::abs(place - std::floor(place) - 0.5f);
        });
    }

    Sound pulse(float seconds, const Curve& frequency, float duty)
    {
        return cycles(seconds, frequency, [duty](float phase) { return (phase < duty ? 1.0f : -1.0f) - (2.0f * duty - 1.0f); });
    }

    Sound fm(float seconds, const Curve& frequency, float ratio, const Curve& amount)
    {
        Sound sound(seconds);
        double phase = 0.0;
        double bender = 0.0;
        for (std::size_t i = 0; i < sound.samples.size(); i++)
        {
            const float t = timeOf(i);
            const double step = (double)frequency(t) / RATE;
            phase += step;
            phase -= std::floor(phase);
            bender += step * ratio;
            bender -= std::floor(bender);
            sound.samples[i] = std::sin(TAU * (float)phase + amount(t) * std::sin(TAU * (float)bender));
        }
        return sound;
    }

    float nextNoise(std::uint32_t& seed)
    {
        seed ^= seed << 13;
        seed ^= seed >> 17;
        seed ^= seed << 5;
        return (float)((double)seed / 2147483648.0 - 1.0);
    }

    Sound noise(float seconds, std::uint32_t seed)
    {
        // Spread out, so neighbouring seeds don't start alike. Zero would stay zero.
        std::uint32_t state = (seed + 1) * 2654435769u;
        state = state == 0 ? 1 : state;
        Sound sound(seconds);
        for (float& sample : sound.samples)
        {
            sample = nextNoise(state);
        }
        return sound;
    }

    Sound impact(float seconds, float top, float bottom, float body, float crack, float crackLow, float crackHigh, std::uint32_t seed)
    {
        Sound sound = sine(seconds, fall(top, bottom, 0.03f)).shape(decay(body));
        sound.add(triangle(seconds, fall(top * 2.2f, bottom * 2.0f, 0.02f)).shape(decay(body * 0.35f)), 0.0f, 0.4f);
        sound.add(noise(seconds, seed).band(crackLow, crackHigh).shape(decay(crack, 0.001f)), 0.0f, 3.2f);
        return sound.drive(1.3f);
    }

    Sound whoosh(float seconds, float start, float end, float peak, std::uint32_t seed)
    {
        return noise(seconds, seed).sweep(glide(seconds, start, end)).shape(swell(seconds, peak));
    }

    Sound bell(float frequency, float seconds, float ratio, float bright)
    {
        return fm(seconds, frequency, ratio, [bright](float t) { return bright * std::exp(-t / 0.12f); }).shape(decay(seconds / 4.0f));
    }

    Sound brass(float frequency, float seconds)
    {
        const auto level = [seconds](float t) { return std::min(t / 0.02f, 1.0f) * std::clamp((seconds - t) / 0.06f, 0.0f, 1.0f); };
        const auto wobble = [frequency](float t) { return frequency * (1.0f + 0.004f * std::sin(TAU * 5.5f * t) * std::min(t / 0.3f, 1.0f)); };
        Sound sound = fm(seconds, wobble, 1.0f, [level](float t) { return 1.1f * level(t); });
        return sound.shape([level, seconds](float t) { return level(t) * std::exp(-t / (seconds * 1.4f)); });
    }

    Sound bass(float frequency, float seconds)
    {
        Sound sound = triangle(seconds, frequency).add(fm(seconds, frequency, 2.0f, 0.8f), 0.0f, 0.3f).shape(decay(seconds / 2.0f, 0.006f));
        return sound.shape([seconds](float t) { return std::clamp((seconds - t) / 0.06f, 0.0f, 1.0f); }); // It's still ringing here, so cutting it dead would click
    }

    int pitchOf(const std::string& name)
    {
        // Steps above C for A to G
        constexpr int LETTERS[] = { 9, 11, 0, 2, 4, 5, 7 };
        std::size_t at = 1;
        int shift = 0;
        if (name.size() > 1 && (name[1] == '#' || name[1] == 'b'))
        {
            shift = name[1] == '#' ? 1 : -1;
            at = 2;
        }
        if (name.size() != at + 1 || name[0] < 'A' || name[0] > 'G' || name[at] < '0' || name[at] > '9')
        {
            throw std::invalid_argument("\"" + name + "\" isn't a note such as C4 or F#5");
        }
        return 12 * (name[at] - '0' + 1) + LETTERS[name[0] - 'A'] + shift;
    }

    float frequencyOf(float pitch)
    {
        return 440.0f * std::pow(2.0f, (pitch - 69.0f) / 12.0f);
    }

    float noteFrequency(const std::string& name)
    {
        return frequencyOf((float)pitchOf(name));
    }

    std::vector<Note> readNotes(const std::string& text)
    {
        std::vector<Note> notes;
        std::stringstream words(text);
        std::string word;
        float at = 0.0f;
        while (words >> word)
        {
            const std::size_t colon = word.find(':');
            const std::string name = word.substr(0, colon);
            float length = 0.0f;
            try
            {
                length = colon != std::string::npos ? readLength(word.substr(colon + 1)) : 1.0f;
            }
            catch (const std::logic_error&)
            {
                throw std::invalid_argument("\"" + word + "\" needs a length after its colon, such as 2 or 4/3");
            }
            notes.push_back({ at, length, name == "-" ? -1 : pitchOf(name) });
            at += length;
        }
        return notes;
    }

    Sound jingle(float beat, const std::string& lead, const std::string& low, float tail)
    {
        Sound sound;
        float end = 0.0f;
        for (const bool isLead : { true, false })
        {
            for (const Note& note : readNotes(isLead ? lead : low))
            {
                end = std::max(end, (note.start + note.length) * beat);
                if (note.pitch >= 0)
                {
                    const float frequency = frequencyOf((float)note.pitch);
                    const float seconds = note.length * beat + 0.12f;
                    sound.add(isLead ? brass(frequency, seconds) : bass(frequency, seconds), note.start * beat, isLead ? 0.6f : 0.5f);
                }
            }
        }
        return sound.fit(end + tail);
    }
}
