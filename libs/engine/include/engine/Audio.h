#pragma once

#include <string>
#include <unordered_map>
#include <vector>

#include <raylib.h>

#include "Playback.h"

namespace engine
{
    enum class Waveform
    {
        SINE,
        SQUARE,
        TRIANGLE,
        NOISE
    };

    struct ToneSettings
    {
        Waveform shape = Waveform::SINE;
        float startFrequency = 440.0f; // Hz
        float endFrequency = 440.0f; // Sweeps from start to end over the tone
        float seconds = 0.15f;
        float volume = 0.5f;
        int sampleRate = 44100;
    };

    // Builds a short sound effect in memory, so a game can make noise without shipping files. Free it with UnloadWave.
    Wave makeTone(const ToneSettings& settings);

    // The same from samples a game made itself, from -1 to 1 with the channels taking turns, such as one of synth's sounds
    Wave makeWave(const std::vector<float>& samples, int sampleRate, int channels = 1);

    // Copies frames from next onward into out, going back to loopStart at the end, and returns where to carry on from.
    // With a loopStart past the end it plays once, leaving whatever is left of out alone.
    unsigned int readLooped(const short* pSamples, unsigned int frames, unsigned int channels, unsigned int loopStart, unsigned int next, std::vector<short>& out);

    // Owns sounds and music by name. Every call is a safe no-op when no audio device could be opened.
    class AudioManager
    {
    public:
        AudioManager() = default;
        ~AudioManager();

        AudioManager(const AudioManager&) = delete;
        AudioManager& operator=(const AudioManager&) = delete;

        [[nodiscard]] bool init();
        void shutdown();
        [[nodiscard]] bool isReady() const { return mReady; }

        // Each sound gets `voices` copies sharing one buffer, so rapid repeats overlap instead of cutting off
        [[nodiscard]] bool loadSound(const std::string& name, const std::string& path, int voices = 4);
        [[nodiscard]] bool addSound(const std::string& name, const Wave& wave, int voices = 4);
        void playSound(const std::string& name, float volume = 1.0f, float pitch = 1.0f);
        void stopSound(const std::string& name);
        [[nodiscard]] bool hasSound(const std::string& name) const { return mSounds.contains(name); }

        // With loopFrom, in seconds, everything before it plays only once. Music is decoded here, so load it up front.
        [[nodiscard]] bool loadMusic(const std::string& name, const std::string& path, float loopFrom = 0.0f);
        void playMusic(const std::string& name, Playback playback = Playback::LOOP);
        void stopMusic();
        void setMusicVolume(float volume);
        const std::string& getCurrentMusic() const { return mCurrentMusic; }

        // Seconds into the current music, or below 0 when there is none or it has an intro
        float getMusicSeconds() const;

        void setMasterVolume(float volume);
        float getMasterVolume() const { return mMasterVolume; }

        // Keeps music streaming; Game calls this every frame
        void update();
        void unloadAll();

    private:
        struct SoundSet
        {
            Sound source{};
            std::vector<Sound> aliases;
            size_t next = 0;
        };

        // Decoded up front, since raylib's own streaming decodes while the mixer waits, which crackles
        struct LoadedMusic
        {
            Wave wave{};
            AudioStream stream{};
            unsigned int loopStart = 0; // In frames
            unsigned int next = 0;
            bool looping = true;
            int buffersPastEnd = 0; // Queued since a track that doesn't loop ran out
        };

        void unloadSound(const std::string& name);
        [[nodiscard]] bool addSoundSet(const std::string& name, Sound source, int voices);
        void unloadMusic(const std::string& name);
        [[nodiscard]] bool fillStream(LoadedMusic& music); // False once a track that doesn't loop has played out

        std::unordered_map<std::string, SoundSet> mSounds;
        std::unordered_map<std::string, LoadedMusic> mMusic;
        std::vector<short> mMusicSamples; // What's next for the stream, kept so queueing it doesn't allocate
        std::string mCurrentMusic;
        float mMusicVolume = 1.0f;
        float mMasterVolume = 1.0f;
        bool mReady = false;
    };
}
