#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <span>

#include "Patch.h"
#include "music/Sounds.h"

namespace music
{
    // How a note starts
    struct VoiceStart
    {
        const Patch* pPatch = nullptr;
        const Recording* pRecording = nullptr; // For one that plays those
        const void* pOwner = nullptr; // What the recording is in, which has to stay until this ends
        int instrument = 0;
        int key = 60;
        float loud = 0.8f;
        float bright = 0.0f;
        float soft = 0.0f;
        float ring = 0.0f;
        bool isHeld = true; // Whether it stops when it's let go, which drums don't
        int life = -1; // Samples until that happens by itself, or below 0 for never
    };

    // One note being played. It's used by the thread that makes sound, so nothing here may allocate or wait.
    class Voice
    {
    public:
        static constexpr std::size_t MOST = 64; // Samples made at once

        void start(const VoiceStart& start);
        void letGo();
        void stopSoon(); // In a few thousandths of a second
        void stopNow() { mIsOn = false; }

        // Adds up to MOST samples of both sides
        void make(std::span<float> left, std::span<float> right);

        [[nodiscard]] bool isOn() const { return mIsOn; }
        [[nodiscard]] bool isLetGo() const { return mIsLetGo; }
        const VoiceStart& getStart() const { return mStart; }
        std::uint32_t getAge() const { return mAge; }
        float getLevel() const { return mLevel; }

    private:
        static constexpr std::size_t PLAYERS = 6;
        static constexpr std::size_t TONES = 16;
        static constexpr std::size_t LINE = 2048;

        struct Tone
        {
            float real = 0.0f;
            float side = 0.0f;
            float turnReal = 1.0f;
            float turnSide = 0.0f;
        };

        struct Filter
        {
            float first = 0.0f;
            float second = 0.0f;
        };

        void startWaves();
        void startString(float hertz);
        void startBars(float hertz);
        void makeWaves(std::span<float> left, std::span<float> right);
        void makeString(std::span<float> left);
        void makeBars(std::span<float> left);
        void makeRecording(std::span<float> left);
        void letThrough(std::span<float> samples, Filter& filter, float cutoff) const;
        float nextNoise();
        // How loud it is at the end of so many more samples
        float stepLevel(std::size_t count);

        VoiceStart mStart;
        Patch mPatch; // With what the instrument changes
        bool mIsOn = false;
        bool mIsLetGo = false;
        std::uint32_t mAge = 0; // In samples
        float mLevel = 0.0f;
        float mHeard = 0.0f; // The same with its trembling
        bool mIsRising = false;
        float mHertz = 440.0f;
        std::uint32_t mNoise = 1;

        std::array<float, PLAYERS> mPhases{};
        std::array<float, PLAYERS> mTunings{};
        float mUnder = 0.0f;
        float mBend = 0.0f;
        std::array<Filter, 2> mFilters{};

        std::array<Tone, TONES> mTones{};
        std::size_t mToneCount = 0;

        std::array<float, LINE> mLine{};
        std::size_t mLineLength = 0;
        std::size_t mLineAt = 0;
        float mLineKeep = 0.0f;
        float mLineTune = 0.0f;
        float mLineTuned = 0.0f;
        float mLineBefore = 0.0f;
        float mLineIn = 0.0f;

        double mReadAt = 0.0;
        double mReadStep = 1.0;
    };
}
