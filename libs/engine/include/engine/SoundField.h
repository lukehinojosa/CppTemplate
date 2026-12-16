#pragma once

#include <array>
#include <atomic>
#include <memory>
#include <vector>

#include "Math.h"
#include "Playback.h"

namespace engine
{
    // A sound somewhere in the world
    struct PlacedSound
    {
        Vector3 position{};
        float volume = 1.0f;
        float pitch = 1.0f;
        float fullWithin = 1.5f; // Metres where it's as loud as it gets; it halves each time the distance doubles after that
        float silentPast = 40.0f;
        Playback playback = Playback::ONCE;
    };

    struct SoundHandle
    {
        unsigned int id = 0; // 0 is none
    };

    // Mixes sounds so each comes from where it is: later, quieter and duller in the ear that's further from it. Games
    // use it through AudioManager or SoundBank. mix() is for the audio thread and everything else for the game's; they
    // never wait for each other.
    class SoundField
    {
    public:
        static constexpr std::size_t MOST_VOICES = 32; // At once; any more don't play

        // One channel, from -1 to 1
        struct Samples
        {
            std::vector<float> values;
            int sampleRate = 44100;
        };

        // Keeps the samples until it's done with them
        SoundHandle start(std::shared_ptr<const Samples> pSamples, const PlacedSound& sound);
        // A handle whose sound has ended is harmless in all of these
        void stop(SoundHandle handle);
        void stopAll();
        void move(SoundHandle handle, Vector3 position);
        void setVolume(SoundHandle handle, float volume);
        void setPitch(SoundHandle handle, float pitch);
        // For something in the way, from 0 to 1
        void setMuffled(SoundHandle handle, float amount);
        [[nodiscard]] bool isPlaying(SoundHandle handle) const;
        std::size_t countPlaying() const;

        // Where the ears are
        void setListener(Vector3 position, Vector3 forward, Vector3 up);
        // Over every sound at once, such as from a menu
        void setLevel(float level) { mLevel = level; }
        // Once a frame, after moving things
        void update();

        // Fills in both channels, taking turns from the left
        void mix(float* pOut, unsigned int frames, int sampleRate);

    private:
        enum class State
        {
            FREE,
            PLAYING,
            STOPPING, // Fades out first, so it doesn't click
            DONE // Waiting for the game's side to take it back
        };

        // What one ear hears
        struct Ear
        {
            std::atomic<float> volume = 0.0f;
            std::atomic<float> delay = 0.0f; // Seconds
            std::atomic<float> brightness = 1.0f; // Hertz it's dulled above
            // The audio thread's own
            float volumeNow = 0.0f;
            float delayNow = 0.0f;
            float dulled = 0.0f;
        };

        struct Voice
        {
            std::atomic<State> state = State::FREE;
            std::atomic<float> pitch = 1.0f;
            std::array<Ear, 2> ears;
            std::shared_ptr<const Samples> pSamples;
            PlacedSound sound;
            float muffled = 0.0f;
            unsigned int id = 0;
            // The audio thread's own
            double place = 0.0; // In samples
            bool isNew = false;
        };

        Voice* find(SoundHandle handle);
        const Voice* find(SoundHandle handle) const;
        void aim(Voice& voice) const;
        static void mixVoice(Voice& voice, float* pOut, unsigned int frames, int sampleRate);

        std::array<Voice, MOST_VOICES> mVoices;
        Vector3 mEars{};
        Vector3 mForward = { 0.0f, 0.0f, -1.0f };
        Vector3 mRight = { 1.0f, 0.0f, 0.0f };
        float mLevel = 1.0f;
        unsigned int mNextId = 1;
    };
}
