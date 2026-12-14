#include "engine/SoundBank.h"

#include <algorithm>

#include <raylib.h>

#ifdef TEMPLATE_HAS_CONFIG
#include <core/Config.h>
#endif

namespace engine
{
    namespace
    {
        constexpr double REPEAT_GAP = 0.04; // Seconds before the same sound can start again, so a pile-up doesn't get loud
    }

#ifdef TEMPLATE_HAS_CONFIG
    void SoundBank::readSettings(const core::Config& config)
    {
        mVolume = std::clamp(config.get("volume", 1.0f), 0.0f, 2.0f);
        mDuckedMusic = std::clamp(config.get("ducked_music", 0.35f), 0.0f, 1.0f);
        for (const std::string& name : config.getKeys("sounds"))
        {
            const std::string key = "sounds." + name + ".";
            SoundSetting setting;
            setting.volume = std::clamp(config.get(key + "volume", setting.volume), 0.0f, 2.0f);
            setting.vary = std::clamp(config.get(key + "vary", setting.vary), 0.0f, 0.5f);
            setting.duck = std::max(config.get(key + "duck", setting.duck), 0.0f);
            mSounds[name] = setting;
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

    void SoundBank::load(const core::Config& config, const std::string& assets)
    {
        readSettings(config);
        if (!mAudio.isReady())
        {
            return;
        }
        for (const auto& [name, setting] : mSounds)
        {
            const std::string path = assets + "/sounds/" + name + ".wav";
            if (!mAudio.hasSound(name) && !mAudio.loadSound(name, path))
            {
                TraceLog(LOG_WARNING, "SOUND: couldn't load %s", path.c_str());
            }
        }
        for (const auto& [name, setting] : mMusic)
        {
            bool loaded = false;
            for (const char* type : { ".qoa", ".ogg", ".mp3", ".wav" })
            {
                const std::string path = assets + "/music/" + name + type;
                if (FileExists(path.c_str()))
                {
                    loaded = mAudio.loadMusic(name, path, setting.loopFrom);
                    break;
                }
            }
            if (!loaded)
            {
                TraceLog(LOG_WARNING, "SOUND: couldn't load the music %s", name.c_str());
            }
        }
    }
#endif

    void SoundBank::play(const std::string& name)
    {
        const auto found = mSounds.find(name);
        if (found == mSounds.end() || mEffectsLevel <= 0.0f)
        {
            return;
        }
        const double now = GetTime();
        const auto last = mLastPlayed.find(name);
        if (last != mLastPlayed.end() && now - last->second < REPEAT_GAP)
        {
            return;
        }
        mLastPlayed[name] = now;
        const SoundSetting& setting = found->second;
        const float pitch = 1.0f + setting.vary * (float)GetRandomValue(-100, 100) / 100.0f;
        mAudio.playSound(name, mVolume * setting.volume * mEffectsLevel, pitch);
        mFade.duck(setting.duck);
    }

    void SoundBank::playMusic(const std::string& name, bool cut)
    {
        mTrack = name;
        const std::string& current = mAudio.getCurrentMusic();
        if (current == name)
        {
            mFade.startTrack(); // It may have been on its way out
        }
        else if (cut || current.empty())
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
        mMusicLevel = std::clamp(music, 0.0f, 1.0f);
        mEffectsLevel = std::clamp(effects, 0.0f, 1.0f);
    }

    void SoundBank::update(float dt)
    {
        mFade.update(dt, mDuckedMusic);
        if (mFade.isTrackOver())
        {
            mAudio.stopMusic();
            mAudio.playMusic(mTrack);
            mFade.startTrack();
        }
        const auto found = mMusic.find(mAudio.getCurrentMusic());
        if (found != mMusic.end())
        {
            mAudio.setMusicVolume(found->second.volume * mFade.getLevel() * mMusicLevel);
        }
    }
}
