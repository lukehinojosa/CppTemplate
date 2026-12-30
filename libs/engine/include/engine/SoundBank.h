#pragma once

#include <array>
#include <map>
#include <string>
#include <vector>

#include "Audio.h"
#include "Loader.h"
#include "MusicFade.h"

namespace core
{
    class Config;
}

namespace engine
{
    // Sounds and music played by name, mixed by a settings file rather than in code: volumes, a little variety in
    // pitch, and music that drops under jingles and fades between tracks.
    enum class TrackChange
    {
        FADE, // The old one fades out first
        CUT
    };

    // How one track is played, where fading from one loop to the next isn't enough
    struct MusicStart
    {
        float level = 1.0f; // On top of the volume in the settings
        float fadeIn = 0.0f; // Seconds
        float fadeOut = 1.0f; // Seconds, for whatever is playing now
        Playback playback = Playback::LOOP;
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
            float pitch = 1.0f; // Times as high, and as quick
            float chance = 1.0f; // Of being heard at all each time it's played
            int takes = 1; // Versions to pick from, saved as name_1, name_2 and so on when there's more than one
            std::string sameAs{}; // Another sound whose files it uses
            bool isWide = false; // As in PlacedSound
            bool isReadLater = false; // Left out of memory until readSound() is called
        };

        struct MusicSetting
        {
            float volume = 1.0f;
            float loopFrom = 0.0f; // Seconds in; what comes before plays only once
            float rest = 0.0f; // Seconds of quiet before it plays again. With none it loops without a gap.
        };

        explicit SoundBank(AudioManager& audio) : mAudio(audio) {}

        // Loads every sound and track the settings list, from sounds/<name> and music/<name> in the folder.
        // app/config/sounds.yaml shows the layout. Files that can't be read are logged and skipped.
        void load(const core::Config& config, const std::string& assets = "assets");
        // The same in the background
        void load(const core::Config& config, const std::string& assets, Loader& loader);

        // Only the volumes and other settings, to hear an edit without loading the files again
        void readSettings(const core::Config& config);

        // The same without a settings file, for a sound already in the AudioManager
        void setSound(const std::string& name, const SoundSetting& setting);
        void setMusic(const std::string& name, MusicSetting setting) { mMusic[name] = setting; }

        // Null when there's none by that name
        const SoundSetting* find(const std::string& name) const;
        // Whether it could be heard from there just now, to save making one that couldn't
        [[nodiscard]] bool isInEarshot(const std::string& name, Vector3 position) const;

        // Fade is from 0 to 1 and pitch is times over, both on top of what's in the settings
        void play(const std::string& name, float fade = 1.0f, float pitch = 1.0f);
        // From somewhere in the world
        SoundHandle playAt(const std::string& name, Vector3 position, float fade = 1.0f, float pitch = 1.0f);
        // The same, over and over until it's stopped, such as a fire. Move it with AudioManager::getField().
        SoundHandle startAt(const std::string& name, Vector3 position, float fade = 1.0f, float pitch = 1.0f);
        // For one that's still playing, such as the hum of a machine that slows down
        void setFade(SoundHandle handle, float fade);
        void setPitch(SoundHandle handle, float pitch);

        // For long sounds with read_later. They're read in the background, and can be played once they're ready.
        void readSound(const std::string& name);
        // The same with a scene's own files, so it's ready once the scene is
        void readSound(const std::string& name, Loader& loader);
        [[nodiscard]] bool isReady(const std::string& name) const;
        // Its files stay for as long as another sound uses them too
        void forgetSound(const std::string& name);

        // Fades to a looping track, or cuts straight to it. Asking for the one already playing lets it carry on.
        void playMusic(const std::string& name, TrackChange change = TrackChange::FADE);
        void playMusic(const std::string& name, const MusicStart& start);
        void stopMusic(float seconds = 1.0f);
        // What should be playing. Empty once a track that plays once has ended, or something else is played straight from
        // the AudioManager.
        const std::string& getTrack() const { return mTrack; }
        // Whether that's this one and nothing else has taken over, even while it's on its way or resting
        [[nodiscard]] bool isOnTrack(const std::string& name) const { return !name.empty() && mTrack == name && !isTakenOver(); }

        // Every frame, to ease the music up and down
        void update(float dt);

    private:
        struct KnownSound
        {
            SoundSetting setting;
            std::vector<std::string> files; // One for each take, by the names they have in the AudioManager
            double lastPlayed = -1.0;
            std::size_t lastTake = 0;
            bool isWanted = true; // Not when it's to be read later and hasn't been asked for, or is forgotten
        };

        // What a sound that's playing began with
        struct Playing
        {
            SoundHandle handle;
            float volume = 1.0f;
            float pitch = 1.0f;
        };

        void addSound(const std::string& name, const SoundSetting& setting);
        // Works out which files each uses, by way of any others it's the same as
        void nameFiles();
        void readSoundSetting(const core::Config& config, const std::string& name);
        // Those that aren't there yet or already asked for
        void readFiles(const KnownSound& sound, Loader& loader, std::vector<std::string>& asked);
        void dropUnwanted(const std::string& file);
        // The sound, unless it played only just now or isn't to be heard this time
        KnownSound* findReady(const std::string& name);
        static float pickPitch(const SoundSetting& setting);
        // Never the same one twice in a row, when there are more
        static const std::string& pickTake(KnownSound& sound);
        SoundHandle start(KnownSound& sound, Vector3 position, float fade, float pitch, Playback playback);
        const Playing* findPlaying(SoundHandle handle) const;
        float bend(float fade) const;

        // Empty when there's no file by that name
        static std::string findSoundFile(const std::string& name, const std::string& assets);
        static std::string findTrack(const std::string& name, const std::string& assets);

        void startMusic(const std::string& name);
        void readMusic(const std::string& name);
        // Starts what has been read by now, and lets go of songs that are over
        void updateReading();
        // Seconds a song waits before it plays again, as it's to be played now
        float findRest(const std::string& name) const;
        // Whether something else is playing though it was this one's turn
        [[nodiscard]] bool isTakenOver() const;
        // Notices when a track is over, and starts it again once it has rested
        void updateEnding(float dt);
        void setMusicVolume(const std::string& name);

        AudioManager& mAudio;
        std::map<std::string, KnownSound> mSounds;
        std::map<std::string, MusicSetting> mMusic;
        std::array<Playing, SoundField::MOST_VOICES> mPlaying{};
        MusicFade mFade;
        std::string mTrack; // What should be playing, once any fade is done
        MusicStart mStart; // How that should be played
        float mPlayingLevel = 1.0f; // The one heard now may be on its way out
        bool mIsStarted = false;
        float mResting = 0.0f; // Seconds left until the track plays again
        std::string mAssets = "assets";
        bool mReadsMusicLater = false; // Rather than keeping every song in memory
        Loader mReader;
        std::string mReading; // The song wanted as soon as it's been read
        std::vector<std::string> mSongsOnTheirWay;
        std::vector<std::string> mOnTheirWay; // Files of sounds that mReader is reading
        std::vector<std::string> mPrepared; // And those that a scene's Loader was given
        float mVolume = 1.0f;
        float mCurve = 1.0f; // Bends every fade, so halfway sounds halfway
        float mDuckedMusic = 0.35f; // How loud music stays under a jingle
    };
}
