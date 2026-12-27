#include "engine/SoundBank.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <utility>

#include <raylib.h>

#include <core/Config.h>

#include "core/Assert.h"
#include "engine/Loader.h"

namespace engine
{
    namespace
    {
        constexpr double REPEAT_GAP = 0.04; // Seconds before the same sound can start again, so a pile-up doesn't get loud
        constexpr std::array<const char*, SOUND_GROUPS> GROUP_NAMES = { "effects", "voices", "surroundings", "menus" };

        SoundGroup findGroup(const std::string& name)
        {
            const auto it = std::find(GROUP_NAMES.begin(), GROUP_NAMES.end(), name);
            if (it == GROUP_NAMES.end())
            {
                TraceLog(LOG_WARNING, "SOUND: there's no group of sounds called %s", name.c_str());
                return SoundGroup::EFFECTS;
            }
            CORE_ASSERT(!name.empty());
            return (SoundGroup)(it - GROUP_NAMES.begin());
        }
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
            setting.fullWithin = std::max(config.get(key + "full_within", setting.fullWithin), 0.1f);
            setting.silentPast = std::max(config.get(key + "silent_past", setting.silentPast), setting.fullWithin + 0.1f);
            setting.group = findGroup(config.get(key + "group", std::string(GROUP_NAMES[0])));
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

    std::string SoundBank::findTrack(const std::string& name, const std::string& assets)
    {
        CORE_ASSERT(!name.empty());
        std::string path = assets;
        path += "/music/";
        path += name;
        for (const char* pType : { ".song", ".qoa", ".ogg", ".mp3", ".wav" })
        {
            if (FileExists((path + pType).c_str()))
            {
                return path + pType;
            }
        }
        TraceLog(LOG_WARNING, "SOUND: couldn't find the music %s", name.c_str());
        return {};
    }

    void SoundBank::load(const core::Config& config, const std::string& assets)
    {
        Loader loader;
        load(config, assets, loader);
        loader.finishAll();
    }

    void SoundBank::load(const core::Config& config, const std::string& assets, Loader& loader)
    {
        CORE_ASSERT(!assets.empty());
        readSettings(config);
        if (!mAudio.isReady())
        {
            return;
        }
        for (const std::pair<const std::string, KnownSound>& entry : mSounds)
        {
            if (!mAudio.hasSound(entry.first))
            {
                loader.loadSound(mAudio, entry.first, assets + "/sounds/" + entry.first + ".wav");
            }
        }
        for (const std::pair<const std::string, MusicSetting>& entry : mMusic)
        {
            const std::string path = findTrack(entry.first, assets);
            if (!path.empty())
            {
                loader.loadMusic(mAudio, entry.first, path, entry.second.loopFrom);
            }
        }
    }

    SoundBank::KnownSound* SoundBank::findReady(const std::string& name)
    {
        const auto it = mSounds.find(name);
        if (it == mSounds.end() || mAudio.getLevel(it->second.setting.group) <= 0.0f)
        {
            return nullptr;
        }
        const double now = GetTime();
        if (it->second.lastPlayed >= 0.0 && now - it->second.lastPlayed < REPEAT_GAP)
        {
            return nullptr;
        }
        it->second.lastPlayed = now;
        return &it->second;
    }

    float SoundBank::pickPitch(const SoundSetting& setting)
    {
        CORE_ASSERT(setting.vary >= 0.0f && setting.vary < 1.0f);
        return 1.0f + setting.vary * (float)GetRandomValue(-100, 100) / 100.0f;
    }

    const SoundBank::SoundSetting* SoundBank::find(const std::string& name) const
    {
        const auto it = mSounds.find(name);
        return it != mSounds.end() ? &it->second.setting : nullptr;
    }

    void SoundBank::play(const std::string& name)
    {
        if (const KnownSound* pSound = findReady(name))
        {
            const SoundSetting& setting = pSound->setting;
            CORE_ASSERT(setting.volume >= 0.0f);
            mAudio.playSound(name, mVolume * setting.volume * mAudio.getLevel(setting.group), pickPitch(setting));
            mFade.duck(setting.duck);
        }
    }

    SoundHandle SoundBank::playAt(const std::string& name, Vector3 position)
    {
        const KnownSound* pSound = findReady(name);
        if (pSound == nullptr)
        {
            return {};
        }
        const SoundSetting& setting = pSound->setting;
        mFade.duck(setting.duck);
        return mAudio.playSoundAt(name, { position, setting.volume, pickPitch(setting), setting.fullWithin, setting.silentPast, Playback::ONCE, setting.group });
    }

    SoundHandle SoundBank::startAt(const std::string& name, Vector3 position)
    {
        const auto it = mSounds.find(name);
        if (it == mSounds.end())
        {
            return {};
        }
        const SoundSetting& setting = it->second.setting;
        CORE_ASSERT(setting.silentPast > setting.fullWithin);
        return mAudio.playSoundAt(name, { position, setting.volume, 1.0f, setting.fullWithin, setting.silentPast, Playback::LOOP, setting.group });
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

    void SoundBank::update(float dt)
    {
        if (!CORE_ASSERT(dt >= 0.0f) || !CORE_ASSERT(mDuckedMusic >= 0.0f))
        {
            return;
        }

        mAudio.getField().setLevel(mVolume);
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
            mAudio.setMusicVolume(it->second.volume * mFade.getLevel() * mAudio.getMusicLevel());
        }
    }
}
