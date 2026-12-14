#pragma once

#include <cstdint>
#include <functional>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

#include "core/Result.h"

namespace synth
{
    constexpr int RATE = 48000; // Samples a second while building; finishing brings it down

    // A value that can change over a sound, such as its pitch or loudness: a plain number, or a function of the seconds
    // since it began
    class Curve
    {
    public:
        Curve(float value) : mFunction([value](float) { return value; }) {}

        template <typename F, typename = std::enable_if_t<!std::is_arithmetic_v<std::decay_t<F>> && std::is_invocable_r_v<float, F, float>>>
        Curve(F function) : mFunction(std::move(function)) {}

        float operator()(float t) const { return mFunction(t); }

    private:
        std::function<float(float)> mFunction;
    };

    // Dies away, faster for a shorter time. The attack is how long it takes to start, which keeps it from clicking.
    Curve decay(float time, float attack = 0.003f);

    // Rises to its loudest partway through, then falls; peak is where, from 0 to 1
    Curve swell(float seconds, float peak);

    // A pitch moving evenly from one frequency to another over the whole length
    Curve glide(float seconds, float start, float end);

    // The same but quickly at first and then settling, as drums and impacts do
    Curve fall(float start, float end, float time);

    // A sound being built. Every step changes it in place and returns it, so steps can be chained.
    class Sound
    {
    public:
        Sound() = default;
        explicit Sound(float seconds) : samples((std::size_t)(seconds * (float)RATE)) {}

        Sound& shape(const Curve& level);
        Sound& gain(float level);

        // Mixes another sound in, starting partway through, and grows to fit it
        Sound& add(const Sound& other, float at = 0.0f, float level = 1.0f);

        // Cuts off what lies beyond, or adds silence
        Sound& fit(float seconds);

        Sound& lowpass(float cutoff);
        Sound& highpass(float cutoff);
        Sound& band(float low, float high);

        // Keeps only what's near a pitch that moves, which turns noise into a whoosh
        Sound& sweep(const Curve& centre);

        // A lowpass that moves and rings a little at its cutoff, as a synth bass does. Resonance is from 0 to 1.
        Sound& sweepLow(const Curve& cutoff, float resonance);

        // Pushes it into distortion, for punch
        Sound& drive(float amount);

        float seconds() const { return (float)samples.size() / (float)RATE; }

        std::vector<float> samples;
    };

    Sound sine(float seconds, const Curve& frequency);
    Sound triangle(float seconds, const Curve& frequency);
    Sound pulse(float seconds, const Curve& frequency, float duty = 0.5f);

    // One sine bending another, which makes bells and brass. A higher amount is brighter.
    Sound fm(float seconds, const Curve& frequency, float ratio, const Curve& amount);

    // The same seed always gives the same noise
    Sound noise(float seconds, std::uint32_t seed);

    // Between -1 and 1, moving the seed on
    float nextNoise(std::uint32_t& seed);

    // Ready-made pieces that most sound effects start from
    Sound impact(float seconds, float top, float bottom, float body, float crack, float crackLow, float crackHigh, std::uint32_t seed);
    Sound whoosh(float seconds, float start, float end, float peak, std::uint32_t seed);
    Sound bell(float frequency, float seconds = 0.5f, float ratio = 2.0f, float bright = 1.2f);
    Sound brass(float frequency, float seconds);
    Sound bass(float frequency, float seconds);

    // A piano key's number from a name such as "C4", "F#5" or "Bb3", where A4 is 69. Fails for anything else.
    core::Result<int> pitchOf(const std::string& name);
    float frequencyOf(float pitch);
    // For a name written in the code: a wrong one fails a check and gives A4's
    float noteFrequency(const std::string& name);

    struct Note
    {
        float start;
        float length;
        int pitch; // Below 0 for a rest
    };

    // Notes one after another, such as "C5:3 -:1 E5:4/3": a name or "-" for a rest, then how many beats it lasts.
    // Fails, saying why, when it can't be read.
    core::Result<std::vector<Note>> readNotes(const std::string& text);

    // A short tune of brass over a bass line, both in readNotes' form; beat is in seconds. A line that can't be read is left
    // out and fails a check.
    Sound jingle(float beat, const std::string& lead, const std::string& low = "", float tail = 0.5f);
}
