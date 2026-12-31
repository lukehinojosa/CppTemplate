#pragma once

#include <array>
#include <atomic>
#include <cstdint>
#include <memory>

#include "Math.h"
#include "NoiseMaker.h"
#include "SoundField.h"

namespace engine
{
    class WaterSurface;

    // The sound of something that goes into water, made up of all the bubbles it leaves: so fast in metres a second, and so
    // many metres across. Another seed is another splash like it.
    SoundField::Samples makeSplashSound(float speed, float across, std::uint32_t seed);
    // Of a step in water, from only wet ground at 0 to knee deep at 1
    SoundField::Samples makeWadingSound(float deep, std::uint32_t seed);

    // How loud the sea is far out for its waves' usual height, how high it is right now and the wind, all in metres and seconds
    float findSeaLoudness(float waveHeight, float swell, float wind);

    // The low hum there is under water, all around the ears
    class DeepNoise
    {
    public:
        void start(SoundField& field);
        void stop();
        [[nodiscard]] bool isStarted() const { return mpField != nullptr; }
        // Once a frame. It's as loud as the ears are under, by the field.
        void update(float loudness);

    private:
        SoundField* mpField = nullptr;
        std::shared_ptr<NoiseMaker> mpMaker;
        std::shared_ptr<LiveSamples> mpLive;
        SoundHandle mHandle;
    };

    // Water that comes down in one place, such as under a waterfall
    struct FallingNoise
    {
        Vector3 at{}; // In the world
        float speed = 0.0f; // Metres a second that it lands with
        float amount = 0.0f; // Cubic metres a second
    };

    // The noise of waves that break and of foam that fizzes, from wherever they are around the ears
    class WaterNoise
    {
    public:
        static constexpr std::size_t WAYS = 5; // That it can come from at once, besides from far out at sea

        struct Listening
        {
            Vector3 ears{};
            Vector3 middle{}; // Of the water, in the world
            float seconds = 0.0f; // Since the last time, or 0 while it stands still, which is silent
            float loudness = 1.0f;
            float wind = 0.0f; // Metres a second, which has more of the sea break far out
            FallingNoise falling{};
        };

        void start(SoundField& field);
        void stop();
        // Once a frame
        void update(const WaterSurface& surface, const Listening& listening);

        // Water at one place, for whoever has no surface: how much of it is foam, how fast it goes, and how many square metres
        void add(Vector3 from, float foam, float speed, float area);
        void addFalling(const FallingNoise& falling, Vector3 ears);
        // Once all of it was added, with how loud the sea is far out and which way that is
        void finish(const Listening& listening, float sea, Vector3 toSea);
        // Has what was finished be heard, which is part of update()
        void play(const Listening& listening);
        // How loud it is at the ears, as samples would be on average
        float getLoudness() const;
        // Where most of what comes one way comes from, from the ears
        Vector3 getFrom(std::size_t way) const { return mWays[way].at; }
        float getLoudnessFrom(std::size_t way) const;

    private:
        struct Way
        {
            std::shared_ptr<NoiseMaker> pMaker;
            std::shared_ptr<LiveSamples> pLive;
            std::shared_ptr<std::atomic<unsigned int>> pUntold; // Samples made since it was last told how to sound
            SoundHandle handle;
            Vector3 sum{};
            float breaks = 0.0f; // As it's being added up
            float fizzes = 0.0f;
            Vector3 at{}; // From the ears
            float breaking = 0.0f; // As it's heard now
            float fizzing = 0.0f;
        };

        // Goes on by some rows of the water around the ears, and tells whether that was all of it
        [[nodiscard]] bool look(const WaterSurface& surface, const Listening& listening);
        void playWay(Way& way, const NoiseShape& shape, Vector3 from, const Listening& listening);

        SoundField* mpField = nullptr;
        std::array<Way, WAYS + 1> mWays; // The last is the sea far out
        Vector3 mLookedFrom{}; // Where the ears were when this round began
        int mRow = 0;
        float mGain = 0.0f;
        float mSwell = 0.0f; // Metres, quick to rise and slow to fall, as a wave that breaks hisses on
    };
}
