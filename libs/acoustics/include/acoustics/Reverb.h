#pragma once

#include <array>
#include <cstddef>
#include <vector>

#include "Around.h"
#include "Material.h"

namespace acoustics
{
    // The part of an echo that has bounced about too much to tell apart, as a ring of delays that feed each other. One
    // does for every sound in a place. mix() is for the audio thread.
    class Reverb
    {
    public:
        // Makes room for itself, so before it's first mixed
        void start(int sampleRate);
        [[nodiscard]] bool isStarted() const { return mSampleRate > 0; }
        // Until it's a millionth as strong, for each band. On the same thread as mix().
        void setSeconds(const Bands& seconds);
        // How loud each ear hears what comes from each way. All 1 is as much from everywhere.
        using Sides = std::array<Around, 2>;
        // Takes effect over the next mix(), so it doesn't click. On the same thread.
        void setSides(const Sides& sides) { mSides = sides; }
        // Adds to both channels of the output, taking turns from the left. Each ear gets as much energy as went in, shared
        // between the ways.
        void mix(const float* pIn, float* pOut, unsigned int frames);

    private:
        static constexpr std::size_t LINES = 16; // A power of 2
        static constexpr std::size_t SPREADERS = 3;

        using Gains = std::array<float, LINES>;

        // Splits a sound into bands and adds them back up
        struct Tone
        {
            float low = 0.0f;
            float rest = 0.0f;
            float run(float value, const Bands& gains, float lowShare, float restShare);
        };

        // Part of the room they share, gone round and round
        struct Loop
        {
            std::size_t start = 0;
            std::size_t size = 1;
            std::size_t at = 0;
            void step() { at = at + 1 < size ? at + 1 : 0; }
            std::size_t getPlace() const { return start + at; }
        };

        struct Line
        {
            Loop loop;
            Bands gains{};
            Tone tone;
        };

        Gains makeGains(std::size_t ear) const;
        // Turns a click into a burst
        float spread(float value);

        std::vector<float> mRoom;
        Sides mSides{};
        std::array<Gains, 2> mGains{}; // Each ear's, for each line as it last was
        std::array<Line, LINES> mLines{};
        std::array<Loop, SPREADERS> mSpreaders{};
        Tone mEntry;
        Bands mEntryGains{};
        float mLowShare = 0.0f;
        float mRestShare = 0.0f;
        int mSampleRate = 0;
    };
}
