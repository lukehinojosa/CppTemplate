#pragma once

#include <array>
#include <atomic>
#include <functional>
#include <memory>
#include <span>
#include <vector>

#include <acoustics/Heard.h>

#include "Math.h"
#include "Playback.h"

namespace engine
{
    // What a sound is, so players can turn each up or down on its own. Music is apart from these.
    enum class SoundGroup
    {
        EFFECTS,
        VOICES,
        SURROUNDINGS, // Wind, rivers, crowds
        MENUS,
        COUNT
    };
    inline constexpr std::size_t SOUND_GROUPS = (std::size_t)SoundGroup::COUNT;

    // A sound somewhere in the world
    struct PlacedSound
    {
        Vector3 position{};
        float volume = 1.0f;
        float pitch = 1.0f;
        float fullWithin = 1.5f; // Metres where it's as loud as it gets; it halves each time the distance doubles after that
        float silentPast = 40.0f;
        Playback playback = Playback::ONCE;
        SoundGroup group = SoundGroup::EFFECTS;
        bool isWide = false; // Keeps the left and right it was recorded with, such as rain all around, rather than being one spot
    };

    class LiveSamples;

    // One sound that's playing, for SoundField. The game's thread says how it should sound and the audio thread plays it,
    // and neither waits for the other.
    struct SoundVoice
    {
        static constexpr float LONGEST_ECHO = 1.0f; // Seconds that an echo can come after the sound itself
        static constexpr float LONGEST_TRAVEL = 3.0f; // That the sound itself can take to arrive, from a kilometre away

        // From -1 to 1
        struct Samples
        {
            std::vector<float> values; // Both channels together, when there were two
            std::vector<float> side{}; // How much more of it is on the left, for one recorded in stereo
            int sampleRate = 44100;
        };

        enum class State
        {
            FREE,
            WAITING, // To find out how it echoes
            PLAYING,
            STOPPING, // Fades out first, so it doesn't click
            DONE // Waiting for the game's side to take it back
        };

        // What one ear hears, one way
        struct Ear
        {
            std::atomic<float> volume = 0.0f;
            std::atomic<float> delay = 0.0f; // Seconds
            std::atomic<float> brightness = 20000.0f; // Hertz it's dulled above
            // The audio thread's own
            float volumeNow = 0.0f;
            float delayNow = 0.0f;
            float dulled = 0.0f;

            void set(float newVolume, float newDelay, float newBrightness);
        };

        // One echo, off one thing
        struct Echo
        {
            std::atomic<unsigned int> id = 0; // Which it is, as others take its place. 0 is none.
            std::array<Ear, 2> ears;
            float first = 0.0f; // Seconds it came after the sound at first, for the game's side
            unsigned int idNow = 0; // The audio thread's own
        };

        // A piece of time being mixed
        struct Piece
        {
            double start = 0.0; // In samples
            double step = 1.0;
            double second = 48000.0; // Samples that a second of delay is
            float follow = 1.0f; // How much of the way delays get to where they should be
            unsigned int frames = 0;
            int sampleRate = 48000;
            bool isSilent = false; // Fading out
        };

        // Adds this much to both channels, taking turns, and to what echoes about
        void mix(float* pOut, float* pLate, unsigned int frames, int sampleRate);

        std::atomic<State> state = State::FREE;
        std::atomic<float> pitch = 1.0f;
        std::atomic<float> longest = 0.0f; // Seconds that its last echo comes after it
        std::atomic<float> travel = 0.0f; // Seconds everything takes to arrive
        std::atomic<unsigned int> jumps = 0; // Goes up when it or the listener is suddenly elsewhere
        std::array<Ear, 2> ears;
        std::array<Echo, acoustics::MOST_MIRRORS> echoes;
        Ear late; // Everything too muddled to tell apart

        // The game's own
        std::shared_ptr<const Samples> pSamples;
        std::shared_ptr<LiveSamples> pLive; // Or these, for one made as it plays
        PlacedSound sound;
        acoustics::Bands left = { 1.0f, 1.0f, 1.0f }; // Of it after walls, eased so it isn't sudden
        float away = 0.0f; // Metres, the straight way
        float route = 0.0f; // And the way it really comes
        float firstRoute = 0.0f; // What that was when it began, or last jumped
        float lateAfter = 0.0f; // Metres after it that the lingering echo starts
        float sinceLate = 0.0f; // Metres moved since that was found
        bool hasOwnLate = false; // Rather than the usual one
        Vector3 heardFrom{}; // Where the listener and it were when last looked at
        Vector3 before{};
        Vector3 aside{}; // From where it is to where it seems to be, such as a doorway
        float muffled = 0.0f;
        float waited = 0.0f;
        unsigned int id = 0;
        bool hasHeard = false;

        // The audio thread's own
        double place = 0.0; // In samples
        float travelNow = 0.0f;
        float pitchNow = 1.0f; // Follows slowly, as what's on its way was sent at the old one
        unsigned int jumpsNow = 0;
        bool isNew = false;

    private:
        void begin();
        // Moves time on, and says which of the samples arrive in it
        Piece advance(unsigned int frames, int sampleRate);
        void land();
        // Sided is 1 for the left of a wide sound, -1 for its right, and 0 for what isn't wide
        void mixEar(Ear& ear, const Piece& piece, float* pOut, std::size_t stride, float sided = 0.0f) const;
        void mixLate(const Piece& piece, float* pOut);
        void mixEcho(Echo& echo, const Piece& piece, float* pOut) const;
    };

    // Samples made as they play, such as by a NoiseMaker, for SoundField::start(). They're kept for a few seconds, so
    // echoes and sound that takes time to arrive can still find them. Its function runs on the audio thread.
    class LiveSamples
    {
    public:
        using Fill = std::function<void(float* pOut, unsigned int frames)>; // One channel

        static constexpr float KEPT = 4.2f; // Seconds, past the longest that a sound and its echoes take

        LiveSamples(Fill fill, int sampleRate);

        // Makes them up to a place, which is counted in samples since it began
        void makeUpTo(double place);
        // When that place starts again further back, by this many
        void moveBack(double by);
        // Before it starts again from silence
        void restart();
        const SoundVoice::Samples& getSamples() const { return mSamples; }

    private:
        Fill mFill;
        SoundVoice::Samples mSamples;
        long long mMade = 0;
    };
}
