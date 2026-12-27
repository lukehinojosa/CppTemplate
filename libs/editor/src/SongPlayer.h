#pragma once

#include <map>
#include <memory>
#include <string>
#include <vector>

#include <engine/Audio.h>
#include <engine/LiveSound.h>
#include <music/Player.h>

namespace editor
{
    // Plays the song that's worked on, just as a game would, and what's played by hand with it
    class SongPlayer
    {
    public:
        SongPlayer() = default;
        ~SongPlayer() { close(); }
        SongPlayer(const SongPlayer&) = delete;
        SongPlayer& operator=(const SongPlayer&) = delete;

        // The sounds of the project that instruments play are in there
        void setFolder(const std::string& folder);
        // Has it ready to be heard. False when there's nothing to hear it with.
        [[nodiscard]] bool open();
        void close();
        [[nodiscard]] bool isOpen() const { return mSound.isPlaying() || mIsPretending; }

        // The whole song, or only one of its patterns from 0 on
        void setSong(const music::Song& song, int pattern = -1);
        music::Player& get() { return *mpPlayer; }
        const music::Player& get() const { return *mpPlayer; }

        // Without a speaker it all goes on the same, for tests that nobody is to hear
        void setSpeaker(bool hasSpeaker) { mHasSpeaker = hasSpeaker; }
        void update(float dt);

        music::Recordings load(const std::string& path);
        // Those that were edited since are read again
        void forget() { mRead.clear(); }

    private:
        std::shared_ptr<music::Player> mpPlayer = std::make_shared<music::Player>();
        std::map<std::string, music::Recordings> mRead;
        std::string mFolder;
        engine::AudioManager mAudio;
        bool mHasSpeaker = true;
        bool mIsPretending = false;
        std::vector<float> mUnheard;
        engine::LiveSound mSound; // Last, so that it stops before the rest goes
    };
}
