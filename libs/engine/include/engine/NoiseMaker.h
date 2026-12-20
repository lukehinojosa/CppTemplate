#pragma once

#include <array>
#include <atomic>
#include <cstdint>

#include "AirNoise.h"

namespace engine
{
    // What a NoiseMaker should sound like
    struct NoiseShape
    {
        static constexpr std::size_t TONES = 3;

        Octaves octaves{}; // Pressure squared, which comes out as samples whose squares are the same on average
        std::array<AirTone, TONES> tones{};
        float unevenness = 0.3f; // How much each octave swells and fades by itself, from 0 to 1
    };

    // Makes noise of any colour as it plays, with notes in it. One thread says what it's like and another fills
    // in the samples, and neither waits for the other.
    class NoiseMaker
    {
    public:
        explicit NoiseMaker(std::uint32_t seed = 1) : mRandom(seed * 2654435761u + 12345u) {}

        void set(const NoiseShape& shape);
        // One channel. The stride is how far apart its samples are, such as 2 for one ear.
        void fill(float* pOut, unsigned int frames, int sampleRate, std::size_t stride = 1);

    private:
        // Lets through what's near one pitch
        struct Filter
        {
            float tuning = 0.0f;
            float damping = 1.0f;
            float first = 0.0f;
            float second = 0.0f;

            void tune(float hertz, float width, float sampleRate);
            float pass(float in);
            void settle();
        };
        struct Tone
        {
            std::atomic<float> hertz{ 0.0f };
            std::atomic<float> loudness{ 0.0f };
            std::atomic<float> width{ 0.1f };
            float hertzNow = 0.0f;
            float loudnessNow = 0.0f;
            Filter filter;
        };
        struct Octave
        {
            std::atomic<float> loudness{ 0.0f };
            float loudnessNow = 0.0f;
            float swell = 1.0f;
            float swellTo = 1.0f;
            Filter filter;
        };
        static constexpr unsigned int PIECE = 64; // Samples between looking at what's wanted

        float makeNoise(); // From -1 to 1
        void start(int sampleRate);
        void fillPiece(float* pOut, unsigned int frames, std::size_t stride);
        void tuneTone(Tone& tone) const;

        std::array<Octave, OCTAVES> mOctaves;
        std::array<Tone, NoiseShape::TONES> mTones;
        std::atomic<float> mUnevenness{ 0.0f };

        // The filling thread's own
        std::uint32_t mRandom;
        int mSampleRate = 0;
    };
}
