#include "engine/Audio.h"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <random>
#include <span>
#include <unordered_map>
#include <utility>

#include <raylib.h>

#include "AudioLibrary.h"
#include "LiveReload.h"
#include "core/Assert.h"
#include "engine/FileChoices.h"

namespace engine
{
    namespace
    {
        const int kMusicBufferFrames = 16384; // Enough music queued to play through a slow frame
        constexpr int FIELD_RATE = 48000; // For placed sounds
        constexpr int FIELD_FRAMES = 1024; // Short, so they start at once
        const int kStreamBuffers = 2; // How many of those raylib queues for a stream
    }

    namespace
    {
        // One wave's height, from -1 to 1, this far through its cycle
        float waveformValue(Waveform shape, float cycle)
        {
            CORE_ASSERT(cycle >= 0.0f);
            CORE_ASSERT(cycle <= 1.0f);
            switch (shape)
            {
            case Waveform::SINE:
                return std::sin(cycle * 2.0f * PI);
            case Waveform::SQUARE:
                return cycle < 0.5f ? 1.0f : -1.0f;
            case Waveform::TRIANGLE:
                return 4.0f * std::abs(cycle - 0.5f) - 1.0f;
            case Waveform::NOISE:
                break;
            }
            return 0.0f;
        }

        // For raylib to read from; the samples stay where they are
        Wave toWave(const SoundData& sound)
        {
            CORE_ASSERT(sound.sampleRate > 0);
            CORE_ASSERT(sound.channels > 0);
            Wave wave{};
            wave.frameCount = (unsigned int)sound.countFrames();
            wave.sampleRate = (unsigned int)sound.sampleRate;
            wave.sampleSize = 16;
            wave.channels = (unsigned int)sound.channels;
            wave.data = const_cast<std::int16_t*>(sound.samples.data());
            return wave;
        }

        // As loud as was chosen when it was brought into the project
        Wave loadLoudEnough(const std::string& path)
        {
            constexpr int LOUDEST = std::numeric_limits<std::int16_t>::max();
            Wave wave = LoadWave(path.c_str());
            const float loudness = wave.data != nullptr ? FileChoices::read(path).loudness : 1.0f;
            CORE_ASSERT(loudness >= 0.0f);
            if (loudness == 1.0f)
            {
                return wave;
            }
            WaveFormat(&wave, (int)wave.sampleRate, 16, (int)wave.channels);
            CORE_ASSERT(wave.data != nullptr);
            for (std::int16_t& sample : std::span((std::int16_t*)wave.data, (std::size_t)wave.frameCount * wave.channels))
            {
                sample = (std::int16_t)std::clamp((int)std::lround((float)sample * loudness), -LOUDEST, LOUDEST);
            }
            return wave;
        }

        // For a SoundField, which wants one channel for a sound in one place, and what sets the sides apart for a wide one
        std::shared_ptr<const SoundField::Samples> toSamples(const Wave& wave)
        {
            std::shared_ptr<SoundField::Samples> pSamples = std::make_shared<SoundField::Samples>();
            float* pValues = LoadWaveSamples(wave);
            if (pValues == nullptr || !CORE_ASSERT(wave.channels > 0 && wave.sampleRate > 0))
            {
                return pSamples;
            }
            pSamples->sampleRate = (int)wave.sampleRate;
            pSamples->values.resize(wave.frameCount);
            for (std::size_t frame = 0; frame < pSamples->values.size(); frame++)
            {
                float sum = 0.0f;
                for (std::size_t channel = 0; channel < wave.channels; channel++)
                {
                    sum += pValues[frame * wave.channels + channel];
                }
                pSamples->values[frame] = sum / (float)wave.channels;
            }
            if (wave.channels == 2)
            {
                pSamples->side.resize(wave.frameCount);
                for (std::size_t frame = 0; frame < pSamples->side.size(); frame++)
                {
                    pSamples->side[frame] = (pValues[frame * 2] - pValues[frame * 2 + 1]) * 0.5f;
                }
                const bool isSame = std::all_of(pSamples->side.begin(), pSamples->side.end(), [](float value) { return value == 0.0f; });
                isSame ? pSamples->side = {} : pSamples->side;
            }
            UnloadWaveSamples(pValues);
            return pSamples;
        }
    }

    SoundData makeTone(const ToneSettings& settings)
    {
        CORE_ASSERT(settings.seconds >= 0.0f);
        const int sampleRate = std::max(settings.sampleRate, 1);
        const unsigned int frameCount = (unsigned int)std::max(0.0f, settings.seconds * (float)sampleRate);
        SoundData sound{ std::vector<std::int16_t>(frameCount), sampleRate, 1 };
        std::minstd_rand random(1234);
        std::uniform_real_distribution<float> noise(-1.0f, 1.0f);
        const float attackFrames = std::min(0.005f * (float)sampleRate, (float)frameCount * 0.5f);
        const float volume = std::clamp(settings.volume, 0.0f, 1.0f);

        double phase = 0.0;
        for (unsigned int i = 0; i < frameCount; i++)
        {
            const float t = (float)i / (float)frameCount;
            const float frequency = settings.startFrequency + (settings.endFrequency - settings.startFrequency) * t;
            phase += (double)frequency / (double)sampleRate;
            const float cycle = (float)(phase - std::floor(phase));
            const float value = settings.shape == Waveform::NOISE ? noise(random) : waveformValue(settings.shape, cycle);
            // A quick fade in and a fade out to the end, so the tone doesn't click
            const float envelope = std::min((float)i / std::max(attackFrames, 1.0f), 1.0f) * (1.0f - t);
            sound.samples[i] = (std::int16_t)(value * envelope * volume * 32767.0f);
        }
        return sound;
    }

    SoundData makeSound(const std::vector<float>& samples, int sampleRate, int channels)
    {
        if (samples.empty() || !CORE_ASSERT(channels > 0) || !CORE_ASSERT(sampleRate > 0))
        {
            return {};
        }
        SoundData sound{ std::vector<std::int16_t>(samples.size()), sampleRate, channels };
        std::transform(samples.begin(), samples.end(), sound.samples.begin(),
                       [](float sample) { return (std::int16_t)std::lround(std::clamp(sample, -1.0f, 1.0f) * 32767.0f); });
        return sound;
    }

    SoundData readSound(const std::string& path)
    {
        Wave wave = loadLoudEnough(path);
        if (wave.data == nullptr || wave.channels == 0)
        {
            UnloadWave(wave);
            return {};
        }
        WaveFormat(&wave, (int)wave.sampleRate, 16, (int)wave.channels);
        const std::int16_t* pSamples = (const std::int16_t*)wave.data;
        CORE_ASSERT(pSamples != nullptr);
        SoundData sound{ std::vector<std::int16_t>(pSamples, pSamples + (std::size_t)wave.frameCount * wave.channels), (int)wave.sampleRate,
                         (int)wave.channels };
        UnloadWave(wave);
        return sound;
    }

    AudioManager::AudioManager() : mpLibrary(std::make_unique<Library>())
    {
    }

    AudioManager::~AudioManager()
    {
        shutdown();
    }

    bool AudioManager::init()
    {
        CORE_ASSERT(mpLibrary->sounds.empty());
        CORE_ASSERT(mpLibrary->music.empty());
        if (mReady)
        {
            return true;
        }
        if (!IsAudioDeviceReady())
        {
            InitAudioDevice();
        }
        mReady = IsAudioDeviceReady();
        if (mReady)
        {
            SetMasterVolume(mMasterVolume);
        }
        else
        {
            TraceLog(LOG_WARNING, "AUDIO: no audio device, sound is off");
        }
        return mReady;
    }

    void AudioManager::shutdown()
    {
        if (!mReady)
        {
            return;
        }
        mFieldSound.stop();
        mField.stopAll();
        unloadAll();
        if (!mKeepsDevice)
        {
            CloseAudioDevice();
        }
        mReady = false;
    }

    void AudioManager::unloadSound(const std::string& name)
    {
        if (!CORE_ASSERT(mReady))
        {
            return;
        }

        const auto it = mpLibrary->sounds.find(name);
        if (it == mpLibrary->sounds.end())
        {
            return;
        }
        for (Sound& alias : it->second.aliases)
        {
            UnloadSoundAlias(alias);
        }
        UnloadSound(it->second.source);
        mpLibrary->sounds.erase(it);
    }

    bool AudioManager::addSoundSet(const std::string& name, SoundSet& set, int voices)
    {
        if (set.source.frameCount == 0 || !CORE_ASSERT(voices > 0) || !CORE_ASSERT(!name.empty()))
        {
            return false;
        }
        unloadSound(name);
        mpLibrary->soundFiles.erase(name);
        for (int i = 1; i < voices; i++)
        {
            set.aliases.push_back(LoadSoundAlias(set.source));
        }
        mpLibrary->sounds.emplace(name, std::move(set));
        return true;
    }

    bool AudioManager::loadSound(const std::string& name, const std::string& path, int voices)
    {
        if (!mReady)
        {
            return false;
        }
        const Wave wave = loadLoudEnough(path);
        if (wave.data == nullptr)
        {
            return false;
        }
        SoundSet set;
        set.source = LoadSoundFromWave(wave);
        set.pSamples = toSamples(wave);
        UnloadWave(wave);
        const bool isAdded = addSoundSet(name, set, voices);
        reloadSoundWhenEdited(name, path, voices);
        return isAdded;
    }

    void AudioManager::reloadSoundWhenEdited(const std::string& name, const std::string& path, int voices)
    {
        CORE_ASSERT(!name.empty());
        if (!live::isOn() || !hasSound(name))
        {
            return;
        }
        mpLibrary->soundFiles[name] = live::Watch(path, [this, name, path, voices]
        {
            if (loadSound(name, path, voices))
            {
                TraceLog(LOG_INFO, "LIVE: loaded %s again", path.c_str());
            }
        });
        CORE_ASSERT(mpLibrary->soundFiles.contains(name));
    }

    void AudioManager::reloadMusicWhenEdited(const std::string& name, const std::string& path, float loopFrom)
    {
        CORE_ASSERT(!name.empty());
        if (!live::isOn() || !mpLibrary->music.contains(name))
        {
            return;
        }
        mpLibrary->musicFiles[name] = live::Watch(path, [this, name, path, loopFrom]
        {
            if (path.ends_with(music::Song::ENDING))
            {
                (void)addSong(name, readSong(path)); // It plays on, with what has changed
                return;
            }
            const bool wasPlaying = mCurrentMusic == name;
            const Playback playback = wasPlaying && !mpLibrary->music[name].looping ? Playback::ONCE : Playback::LOOP;
            if (!loadMusic(name, path, loopFrom))
            {
                return;
            }
            TraceLog(LOG_INFO, "LIVE: loaded %s again", path.c_str());
            if (wasPlaying)
            {
                playMusic(name, playback);
            }
        });
        CORE_ASSERT(mpLibrary->musicFiles.contains(name));
    }

    bool AudioManager::addSound(const std::string& name, const SoundData& sound, int voices)
    {
        if (!mReady || sound.isEmpty())
        {
            return false;
        }
        SoundSet set;
        set.source = LoadSoundFromWave(toWave(sound));
        set.pSamples = toSamples(toWave(sound));
        return addSoundSet(name, set, voices);
    }

    bool AudioManager::hasSound(const std::string& name) const
    {
        return mpLibrary->sounds.contains(name);
    }

    void AudioManager::playSound(const std::string& name, float volume, float pitch)
    {
        if (!CORE_ASSERT(volume >= 0.0f) || !CORE_ASSERT(pitch > 0.0f))
        {
            return;
        }

        auto it = mpLibrary->sounds.find(name);
        if (!mReady || it == mpLibrary->sounds.end())
        {
            return;
        }

        // Round robin over the source and its aliases
        SoundSet& set = it->second;
        std::size_t voiceCount = set.aliases.size() + 1;
        Sound& voice = set.next == 0 ? set.source : set.aliases[set.next - 1];
        set.next = (set.next + 1) % voiceCount;

        SetSoundVolume(voice, volume);
        SetSoundPitch(voice, pitch);
        PlaySound(voice);
    }

    SoundHandle AudioManager::playSoundAt(const std::string& name, const PlacedSound& sound)
    {
        const auto it = mpLibrary->sounds.find(name);
        if (!mReady || it == mpLibrary->sounds.end() || !CORE_ASSERT(it->second.pSamples != nullptr) || it->second.pSamples->values.empty())
        {
            return {};
        }
        if (!openField())
        {
            return {};
        }
        CORE_ASSERT(mFieldSound.isPlaying());
        return mField.start(it->second.pSamples, sound);
    }

    bool AudioManager::openField()
    {
        if (!mFieldSound.isPlaying() && !mIsFieldShut)
        {
            mField.prepare(FIELD_RATE);
            const auto fill = [this](float* pOut, unsigned int frames) { mField.mix(pOut, frames, FIELD_RATE); };
            mIsFieldShut = !mFieldSound.start(fill, FIELD_RATE, FIELD_FRAMES, 2);
        }
        CORE_ASSERT(!mIsFieldShut || !mFieldSound.isPlaying());
        return mFieldSound.isPlaying();
    }

    void AudioManager::stopSound(const std::string& name)
    {
        if (!CORE_ASSERT(!name.empty()))
        {
            return;
        }
        auto it = mpLibrary->sounds.find(name);
        if (!mReady || it == mpLibrary->sounds.end())
        {
            return;
        }
        StopSound(it->second.source);
        for (Sound& alias : it->second.aliases)
        {
            StopSound(alias);
        }
    }

    unsigned int readLooped(const short* pSamples, unsigned int frames, unsigned int channels, unsigned int loopStart, unsigned int next,
                            std::vector<short>& out)
    {
        if (!CORE_ASSERT(pSamples != nullptr) || !CORE_ASSERT(channels > 0))
        {
            return next;
        }
        std::size_t filled = 0;
        // Bounded: every pass copies at least one frame into out
        while (filled < out.size() && (next < frames || loopStart < frames))
        {
            if (next >= frames)
            {
                next = loopStart;
            }
            const std::size_t count = std::min((std::size_t)(frames - next) * channels, out.size() - filled);
            std::copy_n(pSamples + (std::size_t)next * channels, count, out.begin() + (std::ptrdiff_t)filled);
            filled += count;
            next += (unsigned int)(count / channels);
        }
        return next;
    }

    bool AudioManager::loadMusic(const std::string& name, const std::string& path, float loopFrom)
    {
        const bool isSong = path.ends_with(music::Song::ENDING);
        const bool isAdded = mReady && (isSong ? addSong(name, readSong(path)) : addMusic(name, readSound(path), loopFrom));
        reloadMusicWhenEdited(name, path, loopFrom);
        return isAdded;
    }

    bool AudioManager::addMusic(const std::string& name, SoundData music, float loopFrom)
    {
        if (!CORE_ASSERT(!name.empty()) || !CORE_ASSERT(loopFrom >= 0.0f) || !mReady || music.isEmpty())
        {
            return false;
        }
        LoadedMusic added;
        added.loopStart = (unsigned int)std::lround(std::max(loopFrom, 0.0f) * (float)music.sampleRate);
        if (added.loopStart >= music.countFrames())
        {
            return false;
        }
        unloadMusic(name);
        mpLibrary->musicFiles.erase(name);
        SetAudioStreamBufferSizeDefault(kMusicBufferFrames);
        added.stream = LoadAudioStream((unsigned int)music.sampleRate, 16, (unsigned int)music.channels);
        SetAudioStreamBufferSizeDefault(0);
        mMusicSamples.reserve((std::size_t)kMusicBufferFrames * (std::size_t)music.channels);
        added.data = std::move(music);
        mpLibrary->music[name] = std::move(added);
        return true;
    }

    void AudioManager::unloadMusic(const std::string& name)
    {
        if (!CORE_ASSERT(mReady) || !CORE_ASSERT(!name.empty()))
        {
            return;
        }
        if (mCurrentMusic == name)
        {
            stopMusic();
        }
        auto it = mpLibrary->music.find(name);
        if (it != mpLibrary->music.end())
        {
            it->second.player == nullptr ? UnloadAudioStream(it->second.stream) : it->second.live->stop();
            mpLibrary->music.erase(it);
        }
    }

    void AudioManager::unloadWhenUnheard(const std::string& name)
    {
        CORE_ASSERT(!name.empty());
        if (hasMusic(name) && std::find(mBriefMusic.begin(), mBriefMusic.end(), name) == mBriefMusic.end())
        {
            mBriefMusic.push_back(name);
        }
    }

    void AudioManager::unloadUnheardMusic(const std::string& wanted)
    {
        CORE_ASSERT(mReady || mBriefMusic.empty());
        std::erase_if(mBriefMusic, [this, &wanted](const std::string& name)
        {
            const bool isOver = name != wanted && name != mCurrentMusic;
            isOver ? unloadMusic(name) : void();
            return isOver;
        });
    }

    bool AudioManager::fillStream(LoadedMusic& music)
    {
        if (music.player != nullptr)
        {
            return true; // It makes its own
        }
        if (!CORE_ASSERT(!music.data.isEmpty()) || !CORE_ASSERT(music.data.channels > 0))
        {
            return false;
        }
        const unsigned int frames = (unsigned int)music.data.countFrames();
        const unsigned int channels = (unsigned int)music.data.channels;
        const unsigned int loopStart = music.looping ? music.loopStart : frames;
        for (int buffer = 0; buffer < kStreamBuffers && IsAudioStreamProcessed(music.stream); buffer++)
        {
            if (!music.looping && music.next >= frames)
            {
                ++music.buffersPastEnd;
            }
            mMusicSamples.assign((std::size_t)kMusicBufferFrames * channels, 0);
            music.next = readLooped(music.data.samples.data(), frames, channels, loopStart, music.next, mMusicSamples);
            UpdateAudioStream(music.stream, mMusicSamples.data(), kMusicBufferFrames);
        }
        return music.buffersPastEnd < kStreamBuffers; // By then the last of the music has played
    }

    void AudioManager::playMusic(const std::string& name, Playback playback)
    {
        if (!CORE_ASSERT(!name.empty()) || !CORE_ASSERT(mMusicVolume >= 0.0f))
        {
            return;
        }

        auto it = mpLibrary->music.find(name);
        if (!mReady || it == mpLibrary->music.end())
        {
            return;
        }
        stopMusic();
        mCurrentMusic = name;
        it->second.next = 0;
        it->second.looping = playback == Playback::LOOP;
        it->second.buffersPastEnd = 0;
        if (it->second.player != nullptr)
        {
            startSong(it->second, playback);
            return;
        }
        SetAudioStreamVolume(it->second.stream, mMusicVolume);
        PlayAudioStream(it->second.stream); // Before filling it, as starting forgets whatever was in it
        if (!fillStream(it->second))
        {
            stopMusic();
        }
    }

    void AudioManager::stopMusic()
    {
        auto it = mpLibrary->music.find(mCurrentMusic);
        if (mReady && it != mpLibrary->music.end())
        {
            it->second.player == nullptr ? StopAudioStream(it->second.stream) : it->second.live->stop();
        }
        mCurrentMusic.clear();
    }

    void AudioManager::setMusicVolume(float volume)
    {
        if (!CORE_ASSERT(volume >= 0.0f))
        {
            return;
        }
        mMusicVolume = volume;
        auto it = mpLibrary->music.find(mCurrentMusic);
        if (mReady && it != mpLibrary->music.end())
        {
            it->second.player == nullptr ? SetAudioStreamVolume(it->second.stream, volume) : it->second.live->setVolume(volume);
        }
    }

    float AudioManager::getMusicSeconds() const
    {
        auto it = mpLibrary->music.find(mCurrentMusic);
        if (!mReady || it == mpLibrary->music.end() || it->second.loopStart > 0)
        {
            return -1.0f;
        }
        if (it->second.player != nullptr)
        {
            return (float)std::max(it->second.player->getPlace().tick / it->second.score->ticksPerSample / music::RATE, 0.0);
        }
        // raylib's timing works on any stream once it knows the song's length
        Music timing{};
        timing.stream = it->second.stream;
        timing.frameCount = (unsigned int)it->second.data.countFrames();
        CORE_ASSERT(timing.frameCount > 0);
        timing.looping = it->second.looping;
        return GetMusicTimePlayed(timing);
    }

    void AudioManager::setMusicLevel(float level)
    {
        if (CORE_ASSERT(std::isfinite(level)))
        {
            mMusicLevel = std::clamp(level, 0.0f, 1.0f);
        }
    }

    void AudioManager::setLevel(SoundGroup group, float level)
    {
        if (CORE_ASSERT(std::isfinite(level)) && CORE_ASSERT((std::size_t)group < SOUND_GROUPS))
        {
            mLevels[(std::size_t)group] = std::clamp(level, 0.0f, 1.0f);
            mField.setLevels(mLevels);
        }
    }

    void AudioManager::setMasterVolume(float volume)
    {
        if (!CORE_ASSERT(std::isfinite(volume)))
        {
            return;
        }
        mMasterVolume = std::clamp(volume, 0.0f, 1.0f);
        if (mReady)
        {
            SetMasterVolume(mMasterVolume);
        }
    }

    void AudioManager::update(float dt)
    {
        if (!CORE_ASSERT(dt >= 0.0f) || !CORE_ASSERT(mReady || mCurrentMusic.empty()))
        {
            return;
        }
        // Whatever was started in the field itself has to be heard too
        mField.update(dt);
        if (mReady && mField.countPlaying() > 0 && !openField())
        {
            mField.stopAll();
        }
        auto it = mpLibrary->music.find(mCurrentMusic);
        if (mReady && it != mpLibrary->music.end() && (!fillStream(it->second) || isSongOver(it->second, dt)))
        {
            stopMusic();
        }
    }

    void AudioManager::unloadAll()
    {
        if (!CORE_ASSERT(mReady || mpLibrary->sounds.empty()) || !CORE_ASSERT(mReady || mpLibrary->music.empty()))
        {
            return;
        }

        stopMusic();
        for (std::pair<const std::string, SoundSet>& sound : mpLibrary->sounds)
        {
            for (Sound& alias : sound.second.aliases)
            {
                UnloadSoundAlias(alias);
            }
            UnloadSound(sound.second.source);
        }
        mpLibrary->sounds.clear();
        for (std::pair<const std::string, LoadedMusic>& music : mpLibrary->music)
        {
            music.second.player == nullptr ? UnloadAudioStream(music.second.stream) : music.second.live->stop();
        }
        mpLibrary->music.clear();
        mBriefMusic.clear();
        mpLibrary->soundFiles.clear();
        mpLibrary->musicFiles.clear();
        CORE_ASSERT(mCurrentMusic.empty());
    }
}
