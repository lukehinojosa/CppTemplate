#include "objects/Music.h"

#include <algorithm>

#include <core/Assert.h>
#include <engine/Audio.h>
#include <engine/FileChoices.h>
#include <engine/Loader.h>
#include <engine/SoundBank.h>
#include <engine/Tools.h>

#include "objects/World.h"

namespace objects
{
    bool Music::isSetting() const
    {
        return getWorld().getServices().pSounds != nullptr && file.find('.') == std::string::npos;
    }

    bool Music::isPlaying() const
    {
        const engine::AudioManager* pAudio = getWorld().getServices().pAudio;
        return pAudio != nullptr && !mHeard.empty() && pAudio->getCurrentMusic() == mHeard;
    }

    void Music::visit(Properties& values)
    {
        const bool isSong = file.ends_with(music::Song::ENDING);
        CORE_ASSERT(volume >= 0.0f);
        values("file", file, { .help = "From the Music Maker, or any sound file. Or the name of a track in the game's settings.", .files = engine::MUSIC_ENDINGS });
        values("volume", volume, { .least = 0.0, .most = 4.0 });
        values("intensity", intensity, { .help = "From calm to exciting, which decides the instruments that are heard", .least = 0.0, .most = 1.0, .isUsed = isSong });
        values("part", part, { .help = "The part of the song to be in, such as Fight. Empty lets it go by itself.", .suggest = [this]() { return engine::listSongParts(file); }, .isUsed = isSong });
        values("when", when, { .help = "How soon it goes to another part", .choices = { "beat", "bar", "end" }, .isUsed = isSong });
        values("playsAtStart", playsAtStart);
        values("loops", loops, { .help = "Off, it's played once" });
    }

    void Music::connect(Events& events)
    {
        events.can("play", [this]() { play(); }, "From its beginning");
        events.can("stop", [this]() { stop(); });
        events.can<std::string>("go", [this](const std::string& name) { go(name); }, { .help = "To a part of the song, by its name" });
        events.can<float>("setIntensity", [this](float value) { intensity = std::clamp(value, 0.0f, 1.0f); }, { .help = "From calm at 0 to exciting at 1", .least = 0.0, .most = 1.0 });
        events.tells<Beat>("On each beat of a song");
        events.tells<PartBegan>("When a song goes into another part");
        CORE_ASSERT(intensity >= 0.0f && intensity <= 1.0f);
    }

    void Music::onPrepare(engine::Loader& loader)
    {
        engine::AudioManager* pAudio = getWorld().getServices().pAudio;
        if (pAudio != nullptr && !file.empty() && !isSetting() && !pAudio->hasMusic(file))
        {
            loader.loadMusic(*pAudio, file, file);
        }
    }

    void Music::onStart()
    {
        playsAtStart ? play() : void();
    }

    void Music::onChanged()
    {
        CORE_ASSERT(volume >= 0.0f);
        if (isPlaying() && mHeard != file)
        {
            stop();
            play();
        }
    }

    void Music::setVolume() const
    {
        engine::AudioManager* pAudio = getWorld().getServices().pAudio;
        CORE_ASSERT(pAudio != nullptr);
        pAudio->setMusicVolume(std::max(volume, 0.0f) * pAudio->getMusicLevel());
    }

    void Music::play()
    {
        const Services& services = getWorld().getServices();
        if (services.pAudio == nullptr || file.empty())
        {
            return;
        }
        mAsked.clear();
        mPart.clear();
        mBeats = 0;
        mHeard = file;
        services.pAudio->setMusicIntensity(intensity);
        if (isSetting())
        {
            services.pSounds->playMusic(file);
            return;
        }
        if (!services.pAudio->hasMusic(file) && !services.pAudio->loadMusic(file, file))
        {
            engine::logWarning("OBJECTS: %s couldn't load the music %s", getName().c_str(), file.c_str());
            return;
        }
        services.pAudio->playMusic(file, loops ? engine::Playback::LOOP : engine::Playback::ONCE);
        setVolume();
        CORE_ASSERT(!file.empty());
    }

    void Music::stop()
    {
        const Services& services = getWorld().getServices();
        const bool isFromSettings = services.pSounds != nullptr && mHeard.find('.') == std::string::npos;
        if (isFromSettings && services.pSounds->isOnTrack(mHeard))
        {
            services.pSounds->stopMusic(); // Even while it rests between two times round
        }
        else if (!isFromSettings && isPlaying())
        {
            CORE_ASSERT(services.pAudio != nullptr);
            services.pAudio->stopMusic();
        }
        mHeard.clear();
    }

    void Music::go(const std::string& name)
    {
        CORE_ASSERT(when <= music::When::END);
        part = name;
    }

    void Music::onUpdate(float /*dt*/)
    {
        if (!isPlaying())
        {
            return;
        }
        engine::AudioManager& audio = *getWorld().getServices().pAudio;
        isSetting() ? void() : setVolume();
        audio.setMusicIntensity(intensity);
        if (part != mAsked)
        {
            mAsked = part;
            const bool isThere = part.empty() || audio.goToPart(part, when);
            isThere ? void() : engine::logWarning("OBJECTS: %s has no part called %s", file.c_str(), part.c_str());
        }
        const music::Place place = audio.getMusicPlace();
        CORE_ASSERT(place.part >= -1);
        const bool isNewBeat = place.beats > mBeats; // Only one is told of when a slow frame missed some
        mBeats = place.beats;
        if (isNewBeat)
        {
            tell(Beat{ .isFirst = place.isBar });
        }
        const std::string now = audio.getMusicPart();
        if (now != mPart && !now.empty())
        {
            mPart = now;
            tell(PartBegan{ .part = now });
        }
    }
}
