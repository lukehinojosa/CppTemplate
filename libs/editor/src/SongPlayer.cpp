#include "SongPlayer.h"

#include <algorithm>
#include <span>

#include <core/Assert.h>

namespace editor
{
    void SongPlayer::setFolder(const std::string& folder)
    {
        if (folder != mFolder)
        {
            forget();
            mFolder = folder;
        }
        CORE_ASSERT(mFolder == folder);
    }

    bool SongPlayer::open()
    {
        constexpr int SOON = 512; // Frames, so that keys are heard as they're pressed
        if (isOpen())
        {
            return true;
        }
        mAudio.setKeepsDevice(true); // The game that plays may be using it
        if (mHasSpeaker && !mAudio.init())
        {
            return false;
        }
        mIsPretending = !mHasSpeaker;
        const std::shared_ptr<music::Player> player = mpPlayer;
        CORE_ASSERT(player != nullptr);
        return mIsPretending || mSound.start([player](float* pOut, unsigned int frames) { player->fill(std::span<float>(pOut, (std::size_t)frames * 2)); }, music::RATE, SOON, 2);
    }

    void SongPlayer::close()
    {
        mSound.stop();
        mIsPretending = false;
        CORE_ASSERT(!isOpen());
    }

    music::Recordings SongPlayer::load(const std::string& path)
    {
        if (!path.empty() && !mRead.contains(path))
        {
            mRead[path] = engine::makeRecordings(engine::readSound(mFolder + "/" + path));
        }
        CORE_ASSERT(path.empty() || mRead.contains(path));
        CORE_ASSERT(mRead.size() < 10000);
        return mRead[path];
    }

    void SongPlayer::setSong(const music::Song& song, int pattern)
    {
        CORE_ASSERT(pattern < (int)song.patterns.size());
        const music::SoundLoader loadSound = [this](const std::string& path) { return load(path); };
        mpPlayer->setScore(pattern >= 0 ? music::preparePattern(song, pattern, loadSound) : music::prepare(song, loadSound));
        CORE_ASSERT(mpPlayer->hasScore());
    }

    void SongPlayer::update(float dt)
    {
        constexpr float LONGEST = 0.5f;
        CORE_ASSERT(dt >= 0.0f);
        if (mIsPretending)
        {
            mUnheard.resize((std::size_t)(std::min(dt, LONGEST) * music::RATE) * 2);
            mpPlayer->fill(mUnheard);
        }
        CORE_ASSERT(mpPlayer != nullptr);
    }
}
