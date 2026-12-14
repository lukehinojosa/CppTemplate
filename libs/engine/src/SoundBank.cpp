#include "engine/SoundBank.h"

#include <algorithm>
#include <cmath>
#include <utility>

#include <raylib.h>

#include <core/Config.h>

#include "core/Assert.h"

namespace engine
{
    namespace
    {
        constexpr double REPEAT_GAP = 0.04; // Seconds before the same sound can start again, so a pile-up doesn't get loud
    }

    void SoundBank::readSettings(const core::Config& config)
    {
        CORE_ASSERT(mVolume >= 0.0f);
        mVolume = std::clamp(config.get("volume", 1.0f), 0.0f, 2.0f);
        mDuckedMusic = std::clamp(config.get("ducked_music", 0.35f), 0.0f, 1.0f);
        for (const std::string& name : config.getKeys("sounds"))
        {
            const std::string key = "sounds." + name + ".";
            SoundSetting setting;
            setting.volume = std::clamp(config.get(key + "volume", setting.volume), 0.0f, 2.0f);
            setting.vary = std::clamp(config.get(key + "vary", setting.vary), 0.0f, 0.5f);
            setting.duck = std::max(config.get(key + "duck", setting.duck), 0.0f);
            CORE_ASSERT(setting.vary < 1.0f);
            mSounds[name].setting = setting;
        }
        for (const std::string& name : config.getKeys("music"))
        {
            const std::string key = "music." + name + ".";
            MusicSetting setting;
            setting.volume = std::clamp(config.get(key + "volume", setting.volume), 0.0f, 2.0f);
            setting.loopFrom = std::max(config.get(key + "loop_from", setting.loopFrom), 0.0f);
            mMusic[name] = setting;
        }
    }

    bool SoundBank::loadTrack(const std::string& name, const std::string& assets, float loopFrom)
    {
        if (!CORE_ASSERT(!name.empty()) || !CORE_ASSERT(loopFrom >= 0.0f))
        {
            return false;
        }
        for (const char* type : { ".qoa", ".ogg", ".mp3", ".wav" })
        {
            std::string path = assets;
            path += "/music/";
            path += name;
            path += type;
            if (FileExists(path.c_str()))
            {
                return mAudio.loadMusic(name, path, loopFrom);
            }
        }
        return false;
    }

    void SoundBank::load(const core::Config& config, const std::string& assets)
    {
        if (!CORE_ASSERT(!assets.empty()))
        {
            return;
        }

        readSettings(config);
        if (!mAudio.isReady())
        {
            return;
        }
        for (const std::pair<const std::string, KnownSound>& entry : mSounds)
        {
            const std::string path = assets + "/sounds/" + entry.first + ".wav";
            if (!mAudio.hasSound(entry.first) && !mAudio.loadSound(entry.first, path))
            {
                TraceLog(LOG_WARNING, "SOUND: couldn't load %s", path.c_str());
            }
        }
        for (const std::pair<const std::string, MusicSetting>& entry : mMusic)
        {
            if (!loadTrack(entry.first, assets, entry.second.loopFrom))
            {
                TraceLog(LOG_WARNING, "SOUND: couldn't load the music %s", entry.first.c_str());
            }
        }
    }

    void SoundBank::play(const std::string& name)
    {
        const auto it = mSounds.find(name);
        if (it == mSounds.end() || mEffectsLevel <= 0.0f)
        {
            return;
        }

        KnownSound& sound = it->second;
        const double now = GetTime();
        if (sound.lastPlayed >= 0.0 && now - sound.lastPlayed < REPEAT_GAP)
        {
            return;
        }
        sound.lastPlayed = now;

        const SoundSetting& setting = sound.setting;
        CORE_ASSERT(setting.vary >= 0.0f && setting.vary < 1.0f);
        CORE_ASSERT(setting.volume >= 0.0f);
        const float pitch = 1.0f + setting.vary * (float)GetRandomValue(-100, 100) / 100.0f;
        mAudio.playSound(name, mVolume * setting.volume * mEffectsLevel, pitch);
        mFade.duck(setting.duck);
    }

    void SoundBank::playMusic(const std::string& name, TrackChange change)
    {
        if (!CORE_ASSERT(!name.empty()))
        {
            return;
        }

        mTrack = name;
        const std::string& current = mAudio.getCurrentMusic();
        if (current == name)
        {
            mFade.startTrack(); // It may have been on its way out
        }
        else if (change == TrackChange::CUT || current.empty())
        {
            mAudio.playMusic(name);
            mFade.startTrack();
        }
        else
        {
            mFade.leaveTrack();
        }
    }

    void SoundBank::stopMusic()
    {
        mTrack.clear();
        mFade.leaveTrack();
    }

    void SoundBank::setLevels(float music, float effects)
    {
        if (!CORE_ASSERT(std::isfinite(music)) || !CORE_ASSERT(std::isfinite(effects)))
        {
            return;
        }
        mMusicLevel = std::clamp(music, 0.0f, 1.0f);
        mEffectsLevel = std::clamp(effects, 0.0f, 1.0f);
    }

    void SoundBank::update(float dt)
    {
        if (!CORE_ASSERT(dt >= 0.0f) || !CORE_ASSERT(mDuckedMusic >= 0.0f))
        {
            return;
        }

        mFade.update(dt, mDuckedMusic);
        if (mFade.isTrackOver())
        {
            mAudio.stopMusic();
            mAudio.playMusic(mTrack);
            mFade.startTrack();
        }
        const auto it = mMusic.find(mAudio.getCurrentMusic());
        if (it != mMusic.end())
        {
            mAudio.setMusicVolume(it->second.volume * mFade.getLevel() * mMusicLevel);
        }
    }
}
