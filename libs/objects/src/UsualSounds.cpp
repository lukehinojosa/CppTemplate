#include <algorithm>
#include <functional>

#include <core/Assert.h>
#include <core/Snapshot.h>
#include <engine/Audio.h>
#include <engine/FileChoices.h>
#include <engine/Loader.h>
#include <engine/Tools.h>

#include "objects/Cue.h"
#include "objects/Effect.h"
#include "objects/Sound.h"
#include "objects/World.h"

// The usual components that are heard, or seen for a moment
namespace objects
{
    const engine::SoundBank::SoundSetting* Sound::findSetting() const
    {
        const engine::SoundBank* pSounds = getWorld().getServices().pSounds;
        return pSounds != nullptr ? pSounds->find(file) : nullptr;
    }

    void Sound::visit(Properties& values)
    {
        const bool isFile = file.find('.') != std::string::npos || file.empty();
        values("file", file, { .help = "Or the name of a sound in the game's settings, which go for it then", .files = engine::SOUND_ENDINGS });
        values("volume", volume, { .least = 0.0, .most = 4.0 });
        values("pitch", pitch, { .help = "Times as high, and as quick", .least = 0.05, .most = 8.0, .isUsed = isFile });
        values("when", when, { .help = "A move or a mark in one that it goes off with, such as jump, land or footstep", .suggest = [this]() { return hasObject() ? listCues(getObject()) : std::vector<std::string>(); } });
        values("playsAtStart", playsAtStart, { .isUsed = when.empty() });
        values("loops", loops);
        values("fullWithin", fullWithin, { .help = "How near it's as loud as it gets", .unit = "m", .least = 0.01, .most = 1000.0, .isUsed = isFile });
        values("silentPast", silentPast, { .help = "How far off it can't be heard", .unit = "m", .least = 0.1, .most = 100000.0, .isUsed = isFile });
    }

    void Sound::connect(Events& events)
    {
        events.can("play", [this]() { play(); }, "From its beginning");
        events.can("stop", [this]() { stop(); });
        if (hasObject())
        {
            hearCue(events, getObject(), when, [this]() { play(); }, loops ? std::function<void()>([this]() { stop(); }) : nullptr);
        }
    }

    void Sound::onPrepare(engine::Loader& loader)
    {
        engine::AudioManager* pAudio = getWorld().getServices().pAudio;
        const engine::SoundBank::SoundSetting* pSetting = findSetting();
        if (pSetting != nullptr && pSetting->isReadLater)
        {
            getWorld().getServices().pSounds->readSound(file, loader);
        }
        else if (pAudio != nullptr && !file.empty() && pSetting == nullptr && !pAudio->hasSound(file))
        {
            loader.loadSound(*pAudio, file, file);
        }
    }

    void Sound::onStart()
    {
        if (playsAtStart && when.empty())
        {
            play();
        }
    }

    void Sound::onChanged()
    {
        getWorld().noteConnected(*this); // As it may go off with something else
        if (isPlaying() || mIsWaiting)
        {
            play(); // Again, as it should be now
        }
    }

    bool Sound::isPlaying() const
    {
        engine::AudioManager* pAudio = getWorld().getServices().pAudio;
        return pAudio != nullptr && pAudio->getField().isPlaying(mPlaying);
    }

    void Sound::play()
    {
        stop();
        engine::AudioManager* pAudio = getWorld().getServices().pAudio;
        if (pAudio == nullptr || file.empty())
        {
            return;
        }
        const engine::Vector3 position = getObject().getWorldPosition();
        if (const engine::SoundBank::SoundSetting* pSetting = findSetting())
        {
            engine::SoundBank& sounds = *getWorld().getServices().pSounds;
            if (pSetting->isReadLater && pAudio->isReady() && !sounds.isReady(file))
            {
                waitFor(sounds);
                return;
            }
            mPlaying = loops ? sounds.startAt(file, position) : sounds.playAt(file, position);
            mUsualVolume = pSetting->volume;
            pAudio->getField().setVolume(mPlaying, mUsualVolume * volume);
            return;
        }
        if (!pAudio->hasSound(file) && !pAudio->loadSound(file, file))
        {
            engine::logWarning("OBJECTS: %s couldn't load the sound %s", getName().c_str(), file.c_str());
            return;
        }
        engine::PlacedSound sound;
        sound.position = position;
        sound.volume = volume;
        sound.pitch = pitch;
        sound.fullWithin = fullWithin;
        sound.silentPast = std::max(silentPast, fullWithin);
        sound.playback = loops ? engine::Playback::LOOP : engine::Playback::ONCE;
        mPlaying = pAudio->playSoundAt(file, sound);
        mUsualVolume = 1.0f;
        CORE_ASSERT(sound.silentPast >= sound.fullWithin);
    }

    // One that loops starts late, but anything else would come at the wrong moment
    void Sound::waitFor(engine::SoundBank& sounds)
    {
        CORE_ASSERT(!file.empty());
        sounds.readSound(file);
        mIsWaiting = loops;
        if (!loops)
        {
            engine::logWarning("OBJECTS: %s isn't heard this time, as %s is still being read", getName().c_str(), file.c_str());
        }
    }

    void Sound::stop()
    {
        mIsWaiting = false;
        engine::AudioManager* pAudio = getWorld().getServices().pAudio;
        if (pAudio != nullptr && mPlaying.id != 0)
        {
            pAudio->getField().stop(mPlaying);
        }
        mPlaying = {};
    }

    void Sound::onUpdate(float /*dt*/)
    {
        engine::AudioManager* pAudio = getWorld().getServices().pAudio;
        if (mIsWaiting && getWorld().getServices().pSounds->isReady(file))
        {
            play();
        }
        if (pAudio != nullptr && mPlaying.id != 0)
        {
            CORE_ASSERT(volume >= 0.0f);
            pAudio->getField().move(mPlaying, getObject().getWorldPosition());
            pAudio->getField().setVolume(mPlaying, mUsualVolume * volume);
        }
    }

    void Effect::visit(Properties& values)
    {
        values("effect", effect, { .help = "From the Effect Editor. Or dust, smoke, fire, sparks, explosion, pickup, or the name of one in the game's settings.", .files = engine::EffectDesign::ENDING, .suggest = []() { return engine::listUsualEffects(); } });
        values("scale", scale, { .help = "Of its size and speed", .least = 0.01, .most = 100.0 });
        values("when", when, { .help = "A move or a mark in one that it goes off with, such as land or footstep", .suggest = [this]() { return hasObject() ? listCues(getObject()) : std::vector<std::string>(); } });
        values("playsAtStart", playsAtStart, { .help = "And goes on until it's stopped. Off, a script has to start it.", .isUsed = when.empty() });
    }

    void Effect::connect(Events& events)
    {
        events.can("start", [this]() { start(); }, "Until it's stopped");
        events.can("stop", [this]() { stop(); });
        events.can("play", [this]() { play(); }, "Once");
        if (hasObject())
        {
            hearCue(events, getObject(), when, [this]() { play(); }, nullptr);
        }
    }

    void Effect::onStart()
    {
        engine::Effects* pEffects = getWorld().getServices().pEffects;
        CORE_ASSERT(scale > 0.0f);
        pEffects != nullptr && !effect.empty() ? (void)pEffects->prepare(effect) : void(); // So that it's there the moment it's needed
        if (playsAtStart && when.empty())
        {
            start();
        }
    }

    void Effect::onChanged()
    {
        getWorld().noteConnected(*this);
        if (mGoing.id != 0)
        {
            start();
        }
    }

    void Effect::start()
    {
        stop();
        if (engine::Effects* pEffects = getWorld().getServices().pEffects)
        {
            mGoing = pEffects->startTurned(effect, getObject().getWorldPosition(), getObject().getWorldTurn(), scale);
        }
    }

    void Effect::stop()
    {
        engine::Effects* pEffects = getWorld().getServices().pEffects;
        if (pEffects != nullptr && mGoing.id != 0)
        {
            pEffects->stop(mGoing);
        }
        mGoing = {};
    }

    void Effect::play()
    {
        if (engine::Effects* pEffects = getWorld().getServices().pEffects)
        {
            CORE_ASSERT(scale > 0.0f);
            mPlayed = pEffects->playTurned(effect, getObject().getWorldPosition(), getObject().getWorldTurn(), scale);
        }
    }

    void Effect::onKeep(core::Snapshot& snapshot)
    {
        snapshot(mGoing, mPlayed);
    }

    void Effect::onUpdate(float /*dt*/)
    {
        engine::Effects* pEffects = getWorld().getServices().pEffects;
        if (pEffects == nullptr)
        {
            return;
        }
        for (const engine::EffectHandle handle : { mGoing, mPlayed })
        {
            handle.id != 0 ? pEffects->moveTurned(handle, getObject().getWorldPosition(), getObject().getWorldTurn()) : void();
        }
        mPlayed = mPlayed.id != 0 && pEffects->isOver(mPlayed) ? engine::EffectHandle{} : mPlayed;
        CORE_ASSERT(mGoing.id == 0 || mGoing.id != mPlayed.id);
    }
}
