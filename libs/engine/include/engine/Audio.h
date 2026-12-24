#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "LiveSound.h"
#include "Playback.h"
#include "SoundField.h"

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

    // A whole sound in memory, with the channels taking turns
    struct SoundData
    {
        std::vector<std::int16_t> samples;
        int sampleRate = 0;
        int channels = 1;

        [[nodiscard]] bool isEmpty() const { return samples.empty(); }
        std::size_t countFrames() const { return samples.size() / (std::size_t)channels; }
    };

    // Builds a short sound effect, so a game can make noise without shipping files
    SoundData makeTone(const ToneSettings& settings);

    // The same from samples a game made itself, from -1 to 1 with the channels taking turns, such as one of synth's sounds
    SoundData makeSound(const std::vector<float>& samples, int sampleRate, int channels = 1);

    // From a .wav, .qoa, .ogg or .mp3, on any thread. Empty when it can't be read.
    SoundData readSound(const std::string& path);

    // Copies frames from next onward into out, going back to loopStart at the end, and returns where to carry on from.
    // With a loopStart past the end it plays once, leaving whatever is left of out alone.
    unsigned int readLooped(const short* pSamples, unsigned int frames, unsigned int channels, unsigned int loopStart, unsigned int next, std::vector<short>& out);

    // Owns sounds and music by name. Every call is a safe no-op when no audio device could be opened.
    class AudioManager
    {
    public:
        AudioManager();
        ~AudioManager();

        AudioManager(const AudioManager&) = delete;
        AudioManager& operator=(const AudioManager&) = delete;

        [[nodiscard]] bool init();
        void shutdown();
        [[nodiscard]] bool isReady() const { return mReady; }
        // Leaves the device open at the end, for the next game in the same program, as opening it takes about a second
        void setKeepsDevice(bool keepsDevice) { mKeepsDevice = keepsDevice; }

        // Each sound gets `voices` copies sharing one buffer, so rapid repeats overlap instead of cutting off
        [[nodiscard]] bool loadSound(const std::string& name, const std::string& path, int voices = 4);
        [[nodiscard]] bool addSound(const std::string& name, const SoundData& sound, int voices = 4);
        void playSound(const std::string& name, float volume = 1.0f, float pitch = 1.0f);
        void stopSound(const std::string& name);
        [[nodiscard]] bool hasSound(const std::string& name) const;

        // The same sounds, coming from somewhere in the world. Use the handle to move or stop one that's still going; it
        // does nothing once the sound has ended. One that's only played once isn't started when it's too far to hear.
        SoundHandle playSoundAt(const std::string& name, const PlacedSound& sound);
        SoundField& getField() { return mField; }
        // Where the player's ears are. Game does this every frame, from the camera or their head in VR.
        void setListener(Vector3 position, Vector3 forward, Vector3 up) { mField.setListener(position, forward, up); }

        // With loopFrom, in seconds, everything before it plays only once. Music is decoded here, so load it up front.
        [[nodiscard]] bool loadMusic(const std::string& name, const std::string& path, float loopFrom = 0.0f);
        [[nodiscard]] bool addMusic(const std::string& name, SoundData music, float loopFrom = 0.0f);
        void playMusic(const std::string& name, Playback playback = Playback::LOOP);
        void stopMusic();
        void setMusicVolume(float volume);
        // Loads a file again when it's edited while the game runs, as anything loaded from a path does anyway
        void reloadSoundWhenEdited(const std::string& name, const std::string& path, int voices = 4);
        void reloadMusicWhenEdited(const std::string& name, const std::string& path, float loopFrom = 0.0f);
        const std::string& getCurrentMusic() const { return mCurrentMusic; }

        // Seconds into the current music, or below 0 when there is none or it has an intro
        float getMusicSeconds() const;

        void setMasterVolume(float volume);
        float getMasterVolume() const { return mMasterVolume; }
        // The player's own levels from 0 to 1, which a SoundBank mixes in. Game sets them from the settings.
        void setMusicLevel(float level);
        void setLevel(SoundGroup group, float level);
        float getMusicLevel() const { return mMusicLevel; }
        float getLevel(SoundGroup group) const { return mLevels[(std::size_t)group]; }

        // Keeps music streaming and works out echoes; Game calls this every frame
        void update(float dt);
        void unloadAll();

    private:
        // Kept out of sight, as they hold raylib's own types
        struct SoundSet;
        struct LoadedMusic;
        struct Library;

        void unloadSound(const std::string& name);
        [[nodiscard]] bool addSoundSet(const std::string& name, SoundSet& set, int voices);
        void unloadMusic(const std::string& name);
        [[nodiscard]] bool fillStream(LoadedMusic& music); // False once a track that doesn't loop has played out

        std::unique_ptr<Library> mpLibrary;
        SoundField mField;
        LiveSound mFieldSound; // Plays what the field mixes, from the first placed sound on
        std::vector<short> mMusicSamples; // What's next for the stream, kept so queueing it doesn't allocate
        std::string mCurrentMusic;
        float mMusicVolume = 1.0f;
        float mMasterVolume = 1.0f;
        float mMusicLevel = 1.0f;
        std::array<float, SOUND_GROUPS> mLevels = { 1.0f, 1.0f, 1.0f, 1.0f };
        bool mReady = false;
        bool mKeepsDevice = false;
    };
}
