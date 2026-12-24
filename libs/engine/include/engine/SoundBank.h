#pragma once

#include <map>
#include <string>

#include "Audio.h"
#include "MusicFade.h"

namespace core
{
    class Config;
}

namespace engine
{
    class Loader;

    // Sounds and music played by name, mixed by a settings file rather than in code: volumes, a little variety in
    // pitch, and music that drops under jingles and fades between tracks.
    enum class TrackChange
    {
        FADE, // The old one fades out first
        CUT
    };

    class SoundBank
    {
    public:
        struct SoundSetting
        {
            float volume = 1.0f;
            float vary = 0.0f; // How far the pitch wanders each time, so repeats don't sound identical
            float duck = 0.0f; // Seconds the music stays quiet under it
            float fullWithin = 1.5f; // For ones played somewhere, as in PlacedSound
            float silentPast = 40.0f;
            SoundGroup group = SoundGroup::EFFECTS; // Which of the player's volumes it goes by
        };

        struct MusicSetting
        {
            float volume = 1.0f;
            float loopFrom = 0.0f; // Seconds in; what comes before plays only once
        };

        explicit SoundBank(AudioManager& audio) : mAudio(audio) {}

        // Loads every sound and track the settings list, from sounds/<name>.wav and music/<name> in the folder.
        // app/config/sounds.yaml shows the layout. Files that can't be read are logged and skipped.
        void load(const core::Config& config, const std::string& assets = "assets");
        // The same in the background
        void load(const core::Config& config, const std::string& assets, Loader& loader);

        // Only the volumes and other settings, to hear an edit without loading the files again
        void readSettings(const core::Config& config);

        // The same without a settings file, for a sound already in the AudioManager
        void setSound(const std::string& name, SoundSetting setting) { mSounds[name].setting = setting; }
        void setMusic(const std::string& name, MusicSetting setting) { mMusic[name] = setting; }

        // Null when there's none by that name
        const SoundSetting* find(const std::string& name) const;

        void play(const std::string& name);
        // From somewhere in the world
        SoundHandle playAt(const std::string& name, Vector3 position);
        // The same, over and over until it's stopped, such as a fire. Move it with AudioManager::getField().
        SoundHandle startAt(const std::string& name, Vector3 position);

        // Fades to a looping track, or cuts straight to it. Asking for the one already playing lets it carry on.
        void playMusic(const std::string& name, TrackChange change = TrackChange::FADE);
        void stopMusic();

        // Every frame, to ease the music up and down
        void update(float dt);

    private:
        struct KnownSound;
        // The sound, unless it played only just now
        KnownSound* findReady(const std::string& name);
        static float pickPitch(const SoundSetting& setting);

        // Empty when there's no file by that name
        static std::string findTrack(const std::string& name, const std::string& assets);

        AudioManager& mAudio;
        struct KnownSound
        {
            SoundSetting setting;
            double lastPlayed = -1.0;
        };

        std::map<std::string, KnownSound> mSounds;
        std::map<std::string, MusicSetting> mMusic;
        MusicFade mFade;
        std::string mTrack; // What should be playing, once any fade is done
        float mVolume = 1.0f;
        float mDuckedMusic = 0.35f; // How loud music stays under a jingle
    };
}
