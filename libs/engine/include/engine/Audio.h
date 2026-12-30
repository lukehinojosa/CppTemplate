#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include <music/Player.h>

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

    // The same as samples that a song's instrument can play
    music::Recordings makeRecordings(const SoundData& sound);

    // From a .song, with the sounds its instruments play, on any thread. Null when it can't be read, which is logged.
    std::shared_ptr<const music::Score> readSong(const std::string& path);
    // The names of its parts, which a game can ask for. None when it isn't a song.
    std::vector<std::string> listSongParts(const std::string& path);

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
        void unloadSound(const std::string& name);

        // The same sounds, coming from somewhere in the world. Use the handle to move or stop one that's still going; it
        // does nothing once the sound has ended. One that's only played once isn't started when it's too far to hear.
        SoundHandle playSoundAt(const std::string& name, const PlacedSound& sound);
        SoundField& getField() { return mField; }
        // Where the player's ears are. Game does this every frame, from the camera or their head in VR.
        void setListener(Vector3 position, Vector3 forward, Vector3 up) { mField.setListener(position, forward, up); }

        // With loopFrom, in seconds, everything before it plays only once. Music is decoded here, so load it up front.
        [[nodiscard]] bool loadMusic(const std::string& name, const std::string& path, float loopFrom = 0.0f);
        [[nodiscard]] bool addMusic(const std::string& name, SoundData music, float loopFrom = 0.0f);
        // A song that's played note by note, such as one from readSong(). It goes on from where it is when it's added again.
        [[nodiscard]] bool addSong(const std::string& name, std::shared_ptr<const music::Score> song);
        [[nodiscard]] bool hasMusic(const std::string& name) const;
        void unloadMusic(const std::string& name);
        // For a song that was only read when it was wanted: it goes once something else is heard and wanted
        void unloadWhenUnheard(const std::string& name);
        void unloadUnheardMusic(const std::string& wanted);
        void playMusic(const std::string& name, Playback playback = Playback::LOOP);
        void stopMusic();
        void setMusicVolume(float volume);
        // Loads a file again when it's edited while the game runs, as anything loaded from a path does anyway
        void reloadSoundWhenEdited(const std::string& name, const std::string& path, int voices = 4);
        void reloadMusicWhenEdited(const std::string& name, const std::string& path, float loopFrom = 0.0f);
        const std::string& getCurrentMusic() const { return mCurrentMusic; }

        // How exciting it is, from 0 to 1, which decides the instruments that are heard. It's for any song from now on.
        void setMusicIntensity(float intensity);
        float getMusicIntensity() const { return mMusicIntensity; }
        // Takes a song on to one of its parts, such as "Fight". False when it has none by that name, or isn't a song.
        [[nodiscard]] bool goToPart(const std::string& part, music::When when = music::When::BAR);
        // The name of the one it's in, or empty
        std::string getMusicPart() const;
        // Where a song has come to, to move things to its beat. Nothing for other music.
        music::Place getMusicPlace() const;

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

        // Has the field heard from now on, or false when it can't be
        [[nodiscard]] bool openField();
        [[nodiscard]] bool addSoundSet(const std::string& name, SoundSet& set, int voices);
        LoadedMusic* findMusic(const std::string& name) const;
        void startSong(LoadedMusic& music, Playback playback);
        // Whether the last note of a song that has ended has rung out
        [[nodiscard]] bool isSongOver(LoadedMusic& music, float dt) const;
        [[nodiscard]] bool fillStream(LoadedMusic& music); // False once a track that doesn't loop has played out

        std::unique_ptr<Library> mpLibrary;
        SoundField mField;
        LiveSound mFieldSound; // Plays what the field mixes, from the first placed sound on
        bool mIsFieldShut = false; // It couldn't be, so it isn't tried again
        std::vector<short> mMusicSamples; // What's next for the stream, kept so queueing it doesn't allocate
        std::string mCurrentMusic;
        std::vector<std::string> mBriefMusic; // What unloadWhenUnheard() was called for
        float mMusicVolume = 1.0f;
        float mMusicIntensity = 0.0f;
        float mMasterVolume = 1.0f;
        float mMusicLevel = 1.0f;
        std::array<float, SOUND_GROUPS> mLevels = { 1.0f, 1.0f, 1.0f, 1.0f };
        bool mReady = false;
        bool mKeepsDevice = false;
    };
}
