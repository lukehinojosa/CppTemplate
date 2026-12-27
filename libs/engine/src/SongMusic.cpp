#include <algorithm>
#include <cmath>
#include <map>
#include <utility>

#include <raylib.h>

#include "AudioLibrary.h"
#include "core/Assert.h"
#include "engine/Audio.h"
#include "engine/Storage.h"

// Songs that are played note by note, among the other music
namespace engine
{
    music::Recordings makeRecordings(const SoundData& sound)
    {
        if (sound.isEmpty() || !CORE_ASSERT(sound.sampleRate > 0) || !CORE_ASSERT(sound.channels > 0))
        {
            return nullptr;
        }
        const std::size_t channels = (std::size_t)sound.channels;
        const std::size_t frames = sound.countFrames();
        std::vector<float> mono(frames);
        for (std::size_t i = 0; i < frames; i++)
        {
            float sum = 0.0f;
            for (std::size_t channel = 0; channel < channels; channel++)
            {
                sum += (float)sound.samples[i * channels + channel] / 32768.0f;
            }
            mono[i] = sum / (float)channels;
        }
        const double step = (double)sound.sampleRate / music::RATE;
        music::Recording recording;
        recording.samples.resize((std::size_t)((double)frames / step));
        for (std::size_t i = 0; i < recording.samples.size(); i++)
        {
            const double at = (double)i * step;
            const std::size_t before = std::min((std::size_t)at, frames - 1);
            const std::size_t after = std::min(before + 1, frames - 1);
            recording.samples[i] = std::lerp(mono[before], mono[after], (float)(at - (double)before));
        }
        return std::make_shared<const std::vector<music::Recording>>(1, std::move(recording));
    }

    std::shared_ptr<const music::Score> readSong(const std::string& path)
    {
        const core::Result<music::Song> song = music::Song::read(readText(path));
        if (!song.isOk())
        {
            TraceLog(LOG_WARNING, "SOUND: couldn't read the song %s: %s", path.c_str(), song.getError().c_str());
            return nullptr;
        }
        CORE_ASSERT(!path.empty());
        std::map<std::string, music::Recordings> read; // As several instruments can play the same one
        return music::prepare(song.getValue(), [&read](const std::string& sound) {
            if (!read.contains(sound))
            {
                read[sound] = makeRecordings(readSound(sound));
            }
            return read[sound];
        });
    }

    std::vector<std::string> listSongParts(const std::string& path)
    {
        std::vector<std::string> names;
        if (!path.ends_with(music::Song::ENDING))
        {
            return names;
        }
        const core::Result<music::Song> song = music::Song::read(readText(path));
        for (std::size_t i = 0; song.isOk() && i < song.getValue().parts.size(); i++)
        {
            names.push_back(song.getValue().parts[i].name);
        }
        CORE_ASSERT(song.isOk() || names.empty());
        return names;
    }

    AudioManager::LoadedMusic* AudioManager::findMusic(const std::string& name) const
    {
        const auto it = mpLibrary->music.find(name);
        CORE_ASSERT(mpLibrary != nullptr);
        return it != mpLibrary->music.end() ? &it->second : nullptr;
    }

    bool AudioManager::hasMusic(const std::string& name) const
    {
        return findMusic(name) != nullptr;
    }

    bool AudioManager::addSong(const std::string& name, std::shared_ptr<const music::Score> song)
    {
        if (!CORE_ASSERT(!name.empty()) || !mReady || song == nullptr)
        {
            return false;
        }
        LoadedMusic* pBefore = findMusic(name);
        if (pBefore != nullptr && pBefore->player != nullptr)
        {
            pBefore->score = song;
            pBefore->player->setScore(std::move(song));
            return true;
        }
        unloadMusic(name);
        mpLibrary->musicFiles.erase(name);
        LoadedMusic& added = mpLibrary->music[name];
        added.score = song;
        added.player = std::make_shared<music::Player>();
        added.player->setScore(std::move(song));
        added.live = std::make_unique<LiveSound>();
        CORE_ASSERT(added.data.isEmpty());
        return true;
    }

    void AudioManager::startSong(LoadedMusic& music, Playback playback)
    {
        constexpr int BUFFER = 1024; // Frames
        if (!CORE_ASSERT(music.player != nullptr) || !CORE_ASSERT(music.live != nullptr))
        {
            return;
        }
        // A new one, as the last may still be ringing
        music.player = std::make_shared<music::Player>();
        music.player->setScore(music.score);
        music.player->setIntensity(mMusicIntensity);
        music.player->setRound(playback == Playback::LOOP);
        music.player->play();
        music.ringing = 0.0f;
        music.hasBegun = false;
        const std::shared_ptr<music::Player> player = music.player;
        const bool isHeard = music.live->start([player](float* pOut, unsigned int frames) { player->fill(std::span<float>(pOut, (std::size_t)frames * 2)); }, music::RATE, BUFFER, 2);
        isHeard ? music.live->setVolume(mMusicVolume) : TraceLog(LOG_WARNING, "SOUND: couldn't start a song");
    }

    bool AudioManager::isSongOver(LoadedMusic& music, float dt) const
    {
        constexpr float LONGEST = 8.0f; // Seconds that anything rings
        constexpr float QUIET = 0.001f;
        CORE_ASSERT(dt >= 0.0f);
        if (music.player == nullptr)
        {
            return false;
        }
        const bool isGoing = music.player->getPlace().isPlaying;
        music.hasBegun = music.hasBegun || isGoing;
        music.ringing = music.hasBegun && !isGoing ? music.ringing + dt : 0.0f;
        return music.ringing > LONGEST || (music.ringing > 0.2f && music.player->getLoudness() < QUIET);
    }

    void AudioManager::setMusicIntensity(float intensity)
    {
        if (!CORE_ASSERT(std::isfinite(intensity)))
        {
            return;
        }
        mMusicIntensity = std::clamp(intensity, 0.0f, 1.0f);
        const LoadedMusic* pMusic = findMusic(mCurrentMusic);
        pMusic != nullptr && pMusic->player != nullptr ? pMusic->player->setIntensity(mMusicIntensity) : void();
    }

    bool AudioManager::goToPart(const std::string& part, music::When when)
    {
        const LoadedMusic* pMusic = findMusic(mCurrentMusic);
        if (pMusic == nullptr || pMusic->player == nullptr)
        {
            return false;
        }
        const std::vector<music::Part>& parts = pMusic->score->parts;
        const auto it = std::find_if(parts.begin(), parts.end(), [&part](const music::Part& each) { return each.name == part; });
        if (it == parts.end())
        {
            return false;
        }
        const int number = (int)(it - parts.begin());
        CORE_ASSERT(number >= 0);
        pMusic->player->go(number, when);
        return true;
    }

    std::string AudioManager::getMusicPart() const
    {
        const LoadedMusic* pMusic = findMusic(mCurrentMusic);
        const int part = getMusicPlace().part;
        CORE_ASSERT(part < 0 || pMusic != nullptr);
        return part >= 0 && part < (int)pMusic->score->parts.size() ? pMusic->score->parts[(std::size_t)part].name : std::string();
    }

    music::Place AudioManager::getMusicPlace() const
    {
        const LoadedMusic* pMusic = findMusic(mCurrentMusic);
        CORE_ASSERT(mpLibrary != nullptr);
        return pMusic != nullptr && pMusic->player != nullptr ? pMusic->player->getPlace() : music::Place{};
    }
}
