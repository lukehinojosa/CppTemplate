#include "engine/SoundBank.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <initializer_list>
#include <utility>

#include <raylib.h>

#include <core/Config.h>

#include "core/Assert.h"

namespace engine
{
    namespace
    {
        constexpr int MOST_TAKES = 32;
        constexpr int MOST_NAMES = 8; // That lead from one same_as to the next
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

        // The first of these kinds of file there is, or empty
        std::string findFile(const std::string& path, std::initializer_list<const char*> endings)
        {
            CORE_ASSERT(!path.empty());
            CORE_ASSERT(endings.size() > 0);
            for (const char* pEnding : endings)
            {
                if (FileExists((path + pEnding).c_str()))
                {
                    return path + pEnding;
                }
            }
            TraceLog(LOG_WARNING, "SOUND: couldn't find %s", path.c_str());
            return {};
        }
    }

    void SoundBank::setSound(const std::string& name, const SoundSetting& setting)
    {
        if (!CORE_ASSERT(!name.empty()) || !CORE_ASSERT(setting.takes >= 1 && setting.takes <= MOST_TAKES))
        {
            return;
        }
        addSound(name, setting);
        nameFiles();
    }

    void SoundBank::addSound(const std::string& name, const SoundSetting& setting)
    {
        CORE_ASSERT(!name.empty());
        const bool isNew = !mSounds.contains(name);
        KnownSound& sound = mSounds[name];
        sound.setting = setting;
        sound.isWanted = isNew ? !setting.isReadLater : sound.isWanted;
        CORE_ASSERT(setting.takes >= 1 && setting.takes <= MOST_TAKES);
    }

    void SoundBank::nameFiles()
    {
        for (std::pair<const std::string, KnownSound>& entry : mSounds)
        {
            const SoundSetting* pFrom = &entry.second.setting;
            std::string file = entry.first;
            int takes = pFrom->takes;
            for (int i = 0; i < MOST_NAMES && pFrom != nullptr && !pFrom->sameAs.empty(); i++)
            {
                file = pFrom->sameAs;
                pFrom = find(file); // None when it's only the name of a file
                takes = takes == 1 && pFrom != nullptr ? pFrom->takes : takes;
            }
            CORE_ASSERT(!file.empty());
            CORE_ASSERT(takes >= 1);
            entry.second.files.clear();
            for (int take = 1; take <= takes; take++)
            {
                entry.second.files.push_back(takes == 1 ? file : file + "_" + std::to_string(take));
            }
            entry.second.lastTake = 0;
        }
    }

    void SoundBank::readSoundSetting(const core::Config& config, const std::string& name)
    {
        const std::string key = "sounds." + name + ".";
        SoundSetting setting;
        setting.volume = std::clamp(config.get(key + "volume", setting.volume), 0.0f, 2.0f);
        setting.vary = std::clamp(config.get(key + "vary", setting.vary), 0.0f, 0.5f);
        setting.duck = std::max(config.get(key + "duck", setting.duck), 0.0f);
        setting.fullWithin = std::max(config.get(key + "full_within", config.get("full_within", setting.fullWithin)), 0.1f);
        setting.silentPast = std::max(config.get(key + "silent_past", config.get("silent_past", setting.silentPast)), setting.fullWithin + 0.1f);
        setting.group = findGroup(config.get(key + "group", std::string(GROUP_NAMES[0])));
        setting.pitch = std::clamp(config.get(key + "pitch", setting.pitch), 0.05f, 8.0f);
        setting.chance = std::clamp(config.get(key + "chance", setting.chance), 0.0f, 1.0f);
        setting.takes = std::clamp(config.get(key + "takes", setting.takes), 1, MOST_TAKES);
        setting.sameAs = config.get(key + "same_as", std::string());
        setting.isWide = config.get(key + "wide", setting.isWide);
        setting.isReadLater = config.get(key + "read_later", setting.isReadLater);
        CORE_ASSERT(setting.vary < 1.0f);
        CORE_ASSERT(setting.silentPast > setting.fullWithin);
        addSound(name, setting);
    }

    void SoundBank::readSettings(const core::Config& config)
    {
        CORE_ASSERT(mVolume >= 0.0f);
        mVolume = std::clamp(config.get("volume", 1.0f), 0.0f, 2.0f);
        mDuckedMusic = std::clamp(config.get("ducked_music", 0.35f), 0.0f, 1.0f);
        mReadsMusicLater = config.get("read_music_later", false);
        mCurve = std::clamp(config.get("curve", 1.0f), 0.5f, 4.0f);
        const float across = config.get("across", -1.0f);
        if (across >= 0.0f) // Without the setting it's up to the game
        {
            mAudio.getField().setFlat(across, mCurve);
        }
        for (const std::string& name : config.getKeys("sounds"))
        {
            readSoundSetting(config, name);
        }
        nameFiles(); // Once they're all known, as one can use the files of another further down
        for (const std::string& name : config.getKeys("music"))
        {
            const std::string key = "music." + name + ".";
            MusicSetting setting;
            setting.volume = std::clamp(config.get(key + "volume", setting.volume), 0.0f, 2.0f);
            setting.loopFrom = std::max(config.get(key + "loop_from", setting.loopFrom), 0.0f);
            setting.rest = std::max(config.get(key + "rest", setting.rest), 0.0f);
            CORE_ASSERT(setting.volume >= 0.0f);
            mMusic[name] = setting;
        }
    }

    std::string SoundBank::findSoundFile(const std::string& name, const std::string& assets)
    {
        CORE_ASSERT(!name.empty());
        return findFile(assets + "/sounds/" + name, { ".wav", ".qoa", ".ogg", ".mp3" });
    }

    std::string SoundBank::findTrack(const std::string& name, const std::string& assets)
    {
        CORE_ASSERT(!name.empty());
        return findFile(assets + "/music/" + name, { ".song", ".qoa", ".ogg", ".mp3", ".wav" });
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
        mAssets = assets;
        readSettings(config);
        if (!mAudio.isReady())
        {
            return;
        }
        mPrepared.clear();
        for (const std::pair<const std::string, KnownSound>& entry : mSounds)
        {
            if (!entry.second.setting.isReadLater)
            {
                readFiles(entry.second, loader, mPrepared);
            }
        }
        for (const std::pair<const std::string, MusicSetting>& entry : mMusic)
        {
            const std::string path = mReadsMusicLater ? std::string() : findTrack(entry.first, assets);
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
        const float chance = it->second.setting.chance;
        if (chance < 1.0f && (float)GetRandomValue(0, 999) >= chance * 1000.0f)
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
        return setting.pitch * (1.0f + setting.vary * (float)GetRandomValue(-100, 100) / 100.0f);
    }

    const std::string& SoundBank::pickTake(KnownSound& sound)
    {
        const int count = (int)sound.files.size();
        CORE_ASSERT(count > 0);
        if (count > 1)
        {
            sound.lastTake = (sound.lastTake + (std::size_t)GetRandomValue(1, count - 1)) % (std::size_t)count;
        }
        CORE_ASSERT(sound.lastTake < sound.files.size());
        return sound.files[sound.lastTake];
    }

    float SoundBank::bend(float fade) const
    {
        CORE_ASSERT(mCurve > 0.0f);
        return std::pow(std::clamp(fade, 0.0f, 1.0f), mCurve);
    }

    const SoundBank::SoundSetting* SoundBank::find(const std::string& name) const
    {
        const auto it = mSounds.find(name);
        return it != mSounds.end() ? &it->second.setting : nullptr;
    }

    void SoundBank::play(const std::string& name, float fade, float pitch)
    {
        if (KnownSound* pSound = findReady(name))
        {
            const SoundSetting& setting = pSound->setting;
            CORE_ASSERT(setting.volume >= 0.0f);
            CORE_ASSERT(pitch > 0.0f);
            const float volume = mVolume * setting.volume * bend(fade) * mAudio.getLevel(setting.group);
            mAudio.playSound(pickTake(*pSound), volume, pickPitch(setting) * pitch);
            mFade.duck(setting.duck);
        }
    }

    bool SoundBank::isInEarshot(const std::string& name, Vector3 position) const
    {
        const SoundSetting* pSetting = find(name);
        CORE_ASSERT(!name.empty());
        return pSetting != nullptr && distance(position, mAudio.getField().getEars()) < pSetting->silentPast;
    }

    SoundHandle SoundBank::start(KnownSound& sound, Vector3 position, float fade, float pitch, Playback playback)
    {
        const SoundSetting& setting = sound.setting;
        CORE_ASSERT(setting.silentPast > setting.fullWithin);
        CORE_ASSERT(pitch > 0.0f);
        const float own = playback == Playback::LOOP ? setting.pitch : pickPitch(setting);
        PlacedSound placed = { position, setting.volume * bend(fade), own * pitch, setting.fullWithin, setting.silentPast, playback, setting.group };
        placed.isWide = setting.isWide;
        const SoundHandle handle = mAudio.playSoundAt(pickTake(sound), placed);
        const auto isOver = [this](const Playing& playing) { return !mAudio.getField().isPlaying(playing.handle); };
        const auto it = std::find_if(mPlaying.begin(), mPlaying.end(), isOver);
        if (handle.id != 0 && it != mPlaying.end())
        {
            *it = { handle, setting.volume, own };
        }
        return handle;
    }

    SoundHandle SoundBank::playAt(const std::string& name, Vector3 position, float fade, float pitch)
    {
        KnownSound* pSound = findReady(name);
        if (pSound == nullptr)
        {
            return {};
        }
        mFade.duck(pSound->setting.duck);
        return start(*pSound, position, fade, pitch, Playback::ONCE);
    }

    SoundHandle SoundBank::startAt(const std::string& name, Vector3 position, float fade, float pitch)
    {
        const auto it = mSounds.find(name);
        return it == mSounds.end() ? SoundHandle{} : start(it->second, position, fade, pitch, Playback::LOOP);
    }

    const SoundBank::Playing* SoundBank::findPlaying(SoundHandle handle) const
    {
        const auto it = std::find_if(mPlaying.begin(), mPlaying.end(), [handle](const Playing& playing) { return handle.id != 0 && playing.handle.id == handle.id; });
        return it == mPlaying.end() ? nullptr : &*it;
    }

    void SoundBank::setFade(SoundHandle handle, float fade)
    {
        if (const Playing* pPlaying = findPlaying(handle))
        {
            CORE_ASSERT(pPlaying->volume >= 0.0f);
            mAudio.getField().setVolume(handle, pPlaying->volume * bend(fade));
        }
    }

    void SoundBank::setPitch(SoundHandle handle, float pitch)
    {
        const Playing* pPlaying = findPlaying(handle);
        if (pPlaying != nullptr && CORE_ASSERT(pitch > 0.0f))
        {
            mAudio.getField().setPitch(handle, pPlaying->pitch * pitch);
        }
    }

    void SoundBank::readSound(const std::string& name)
    {
        const auto it = mSounds.find(name);
        if (it != mSounds.end() && mAudio.isReady())
        {
            it->second.isWanted = true;
            readFiles(it->second, mReader, mOnTheirWay);
        }
    }

    void SoundBank::readSound(const std::string& name, Loader& loader)
    {
        const auto it = mSounds.find(name);
        if (it != mSounds.end() && mAudio.isReady())
        {
            it->second.isWanted = true;
            readFiles(it->second, loader, mPrepared);
        }
    }

    void SoundBank::readFiles(const KnownSound& sound, Loader& loader, std::vector<std::string>& asked)
    {
        CORE_ASSERT(!sound.files.empty());
        CORE_ASSERT(mAudio.isReady());
        for (const std::string& file : sound.files)
        {
            const bool isAsked = std::find(asked.begin(), asked.end(), file) != asked.end();
            const std::string path = isAsked || mAudio.hasSound(file) ? std::string() : findSoundFile(file, mAssets);
            if (!path.empty())
            {
                asked.push_back(file);
                loader.loadSound(mAudio, file, path);
            }
        }
    }

    bool SoundBank::isReady(const std::string& name) const
    {
        const auto it = mSounds.find(name);
        return it != mSounds.end() && std::all_of(it->second.files.begin(), it->second.files.end(), [this](const std::string& file) { return mAudio.hasSound(file); });
    }

    void SoundBank::forgetSound(const std::string& name)
    {
        const auto it = mSounds.find(name);
        if (it == mSounds.end())
        {
            return;
        }
        it->second.isWanted = false;
        CORE_ASSERT(!it->second.files.empty());
        for (const std::string& file : it->second.files)
        {
            dropUnwanted(file);
        }
    }

    void SoundBank::dropUnwanted(const std::string& file)
    {
        CORE_ASSERT(!file.empty());
        const auto usesIt = [&file](const std::pair<const std::string, KnownSound>& entry)
        {
            const std::vector<std::string>& files = entry.second.files;
            return entry.second.isWanted && std::find(files.begin(), files.end(), file) != files.end();
        };
        if (mAudio.hasSound(file) && std::none_of(mSounds.begin(), mSounds.end(), usesIt))
        {
            mAudio.unloadSound(file);
            std::erase(mPrepared, file);
        }
    }

    void SoundBank::playMusic(const std::string& name, TrackChange change)
    {
        MusicStart start;
        start.fadeOut = change == TrackChange::CUT ? 0.0f : 1.0f;
        playMusic(name, start);
    }

    void SoundBank::playMusic(const std::string& name, const MusicStart& start)
    {
        if (!CORE_ASSERT(!name.empty()) || !CORE_ASSERT(start.level >= 0.0f))
        {
            return;
        }

        const std::string& current = mAudio.getCurrentMusic();
        const bool isResting = mTrack == name && mResting > 0.0f && current.empty();
        mTrack = name;
        mStart = start;
        if (isResting)
        {
            return;
        }
        if (current == name)
        {
            mFade.keepTrack(); // It may have been on its way out
            mPlayingLevel = start.level;
            mIsStarted = true;
            mResting = findRest(name); // Forgotten when it was stopped, and never known when another bank started it
        }
        else if (start.fadeOut <= 0.0f || current.empty())
        {
            startMusic(name);
        }
        else
        {
            mIsStarted = false;
            mReading.clear();
            mFade.leaveTrack(start.fadeOut);
        }
    }

    float SoundBank::findRest(const std::string& name) const
    {
        const auto it = mMusic.find(name);
        const float rest = it == mMusic.end() || mStart.playback != Playback::LOOP ? 0.0f : it->second.rest;
        CORE_ASSERT(rest >= 0.0f);
        return rest;
    }

    bool SoundBank::isTakenOver() const
    {
        const std::string& current = mAudio.getCurrentMusic();
        const bool isOwnTurn = mIsStarted || mReading == mTrack; // Otherwise the old one is still fading out
        return !mTrack.empty() && !current.empty() && current != mTrack && isOwnTurn;
    }

    void SoundBank::startMusic(const std::string& name)
    {
        CORE_ASSERT(!name.empty());
        mIsStarted = false;
        mResting = 0.0f;
        mReading.clear();
        if (mReadsMusicLater && !mAudio.hasMusic(name))
        {
            mAudio.stopMusic();
            readMusic(name);
            return;
        }
        const float rest = findRest(name);
        mPlayingLevel = mStart.level;
        mFade.startTrack(mStart.fadeIn);
        setMusicVolume(name); // First, so one that fades in doesn't start out loud
        mAudio.playMusic(name, rest > 0.0f ? Playback::ONCE : mStart.playback);
        mIsStarted = !mAudio.getCurrentMusic().empty();
        mResting = mIsStarted ? rest : 0.0f;
    }

    void SoundBank::readMusic(const std::string& name)
    {
        CORE_ASSERT(mReadsMusicLater);
        mReading = name;
        if (std::find(mSongsOnTheirWay.begin(), mSongsOnTheirWay.end(), name) != mSongsOnTheirWay.end())
        {
            return; // It's on its way
        }
        const auto it = mMusic.find(name);
        const std::string path = mAudio.isReady() && it != mMusic.end() ? findTrack(name, mAssets) : std::string();
        if (path.empty())
        {
            mReading.clear();
            mTrack.clear();
            return;
        }
        mSongsOnTheirWay.push_back(name);
        mReader.loadMusic(mAudio, name, path, it->second.loopFrom);
        CORE_ASSERT(!mReader.isEmpty());
    }

    void SoundBank::updateReading()
    {
        if (mReader.isEmpty())
        {
            mAudio.unloadUnheardMusic(mTrack);
            return;
        }
        mReader.update();
        std::erase_if(mOnTheirWay, [this](const std::string& file)
        {
            const bool isHere = mAudio.hasSound(file);
            isHere ? dropUnwanted(file) : void(); // It may have been forgotten while it was read
            return isHere;
        });
        if (!mReader.isDone())
        {
            return;
        }
        mReader.clear();
        mOnTheirWay.clear();
        for (const std::string& name : mSongsOnTheirWay)
        {
            mAudio.unloadWhenUnheard(name);
        }
        mSongsOnTheirWay.clear();
        const std::string wanted = std::exchange(mReading, std::string());
        CORE_ASSERT(wanted.empty() || mReadsMusicLater);
        if (wanted.empty() || wanted != mTrack)
        {
            return;
        }
        if (!mAudio.hasMusic(wanted))
        {
            mTrack.clear(); // It couldn't be read
        }
        else if (!mIsStarted && mAudio.getCurrentMusic().empty())
        {
            startMusic(wanted);
        }
        CORE_ASSERT(mReader.isEmpty());
    }

    void SoundBank::updateEnding(float dt)
    {
        CORE_ASSERT(dt >= 0.0f);
        CORE_ASSERT(mResting >= 0.0f);
        if (isTakenOver())
        {
            mTrack.clear();
            mReading.clear();
            mIsStarted = false;
            mResting = 0.0f;
            return;
        }
        if (!mIsStarted || mTrack.empty() || !mAudio.getCurrentMusic().empty())
        {
            return;
        }
        if (mResting > 0.0f)
        {
            mResting = std::max(mResting - dt, 0.0f);
            mResting <= 0.0f ? startMusic(mTrack) : void();
            return;
        }
        mTrack.clear();
        mIsStarted = false;
    }

    void SoundBank::stopMusic(float seconds)
    {
        CORE_ASSERT(seconds >= 0.0f);
        mTrack.clear();
        mReading.clear();
        mIsStarted = false;
        mResting = 0.0f;
        mFade.leaveTrack(seconds);
    }

    void SoundBank::setMusicVolume(const std::string& name)
    {
        const auto it = mMusic.find(name);
        if (it != mMusic.end())
        {
            CORE_ASSERT(mPlayingLevel >= 0.0f);
            mAudio.setMusicVolume(it->second.volume * mPlayingLevel * mFade.getLevel() * mAudio.getMusicLevel());
        }
    }

    void SoundBank::update(float dt)
    {
        if (!CORE_ASSERT(dt >= 0.0f) || !CORE_ASSERT(mDuckedMusic >= 0.0f))
        {
            return;
        }

        mAudio.getField().setLevel(mVolume);
        mFade.update(dt, mDuckedMusic);
        updateEnding(dt);
        if (mFade.isTrackOver())
        {
            mAudio.stopMusic();
            mFade.startTrack();
            mTrack.empty() ? void() : startMusic(mTrack);
        }
        updateReading();
        setMusicVolume(mAudio.getCurrentMusic());
    }
}
