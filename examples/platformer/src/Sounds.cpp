#include "Sounds.h"

#include <memory>
#include <string>
#include <utility>
#include <vector>

#include <engine/Audio.h>
#include <engine/Loader.h>
#include <engine/Tools.h>
#include <synth/Finish.h>
#include <synth/Sound.h>

#include "core/Assert.h"

using synth::Sound;

namespace
{
    constexpr float BEAT = 0.21f; // Seconds

    Sound makeBlip(float from, float to, float seconds)
    {
        return synth::pulse(seconds, synth::glide(seconds, from, to), 0.25f).shape(synth::decay(seconds * 0.4f));
    }

    Sound makeGem()
    {
        Sound gem = synth::bell(1318.5f, 0.25f);
        gem.add(synth::bell(1975.5f, 0.4f), 0.06f);
        return gem;
    }

    Sound makeLantern()
    {
        Sound lantern = synth::bell(523.3f, 0.6f);
        lantern.add(synth::bell(659.3f, 0.6f), 0.1f);
        lantern.add(synth::bell(784.0f, 0.9f), 0.2f);
        return lantern;
    }

    void playLine(Sound& tune, const std::string& line, float loudness, float duty)
    {
        const core::Result<std::vector<synth::Note>> notes = synth::readNotes(line);
        if (!CORE_ASSERT(notes.isOk()))
        {
            return;
        }
        for (const synth::Note& note : notes.getValue())
        {
            if (note.pitch >= 0)
            {
                const float seconds = note.length * BEAT;
                tune.add(synth::pulse(seconds, synth::frequencyOf((float)note.pitch), duty).shape(synth::decay(seconds * 0.6f, 0.01f)), note.start * BEAT, loudness);
            }
        }
        CORE_ASSERT(!tune.samples.empty());
    }

    Sound makeTune()
    {
        constexpr int BEATS = 64;
        const std::string lead = "E5:2 G5:1 A5:2 G5:1 E5:2 D5:1 E5:1 G5:2 -:2 C5:1 E5:2 D5:2 C5:1 A4:2 C5:1 D5:4 -:3 "
                                 "E5:2 G5:1 A5:2 C6:1 B5:2 A5:1 G5:1 E5:2 -:2 G5:1 A5:2 G5:2 E5:1 D5:2 B4:1 C5:4 -:3";
        const std::string bass = "C3:3 G3:3 C3:2 A2:3 E3:3 A2:2 F2:3 C3:3 F2:2 G2:3 D3:3 G2:2 C3:3 G3:3 C3:2 E3:3 B2:3 E3:2 F2:3 C3:3 G2:2 C3:3 G2:3 C3:2";
        Sound tune((float)BEATS * BEAT);
        playLine(tune, lead, 0.35f, 0.25f);
        playLine(tune, bass, 0.5f, 0.5f);
        for (int i = 0; i < BEATS; i += 2)
        {
            tune.add(synth::noise(0.05f, (std::uint32_t)i + 40).highpass(5000.0f).shape(synth::decay(0.02f)), (float)i * BEAT, i % 4 == 2 ? 0.16f : 0.07f);
        }
        tune.lowpass(5200.0f);
        return tune.fit((float)BEATS * BEAT);
    }

    std::vector<float> finishSound(const std::string& name)
    {
        CORE_ASSERT(!name.empty());
        using synth::Style;
        if (name == "jump")
        {
            return synth::finish(makeBlip(260.0f, 620.0f, 0.2f), Style::CHIP, -25.0f);
        }
        if (name == "land")
        {
            return synth::finish(synth::impact(0.12f, 160.0f, 70.0f, 0.7f, 0.3f, 200.0f, 1200.0f, 7), Style::CHIP, -27.0f);
        }
        if (name == "gem")
        {
            return synth::finish(makeGem(), Style::CHIP, -22.0f);
        }
        if (name == "stomp")
        {
            return synth::finish(makeBlip(420.0f, 110.0f, 0.18f), Style::CHIP, -20.0f);
        }
        if (name == "spring")
        {
            return synth::finish(makeBlip(180.0f, 980.0f, 0.34f), Style::CHIP, -21.0f);
        }
        if (name == "hurt")
        {
            return synth::finish(makeBlip(520.0f, 90.0f, 0.5f), Style::CHIP, -19.0f);
        }
        if (name == "lantern")
        {
            return synth::finish(makeLantern(), Style::SYNTH, -21.0f);
        }
        if (name == "door")
        {
            return synth::finish(synth::jingle(0.11f, "C5:1 E5:1 G5:1 C6:2 A5:1 C6:4", "C3:3 F3:3 C3:4"), Style::SYNTH, -18.0f);
        }
        if (name == "step")
        {
            return synth::finish(synth::impact(0.05f, 240.0f, 120.0f, 0.3f, 0.4f, 600.0f, 2400.0f, 5), Style::CHIP, -34.0f);
        }
        CORE_ASSERT(name == "select");
        return synth::finish(makeBlip(700.0f, 900.0f, 0.06f), Style::CHIP, -28.0f);
    }

    void prepareTune(engine::AudioManager& audio, engine::Loader& loader)
    {
        const std::shared_ptr<engine::SoundData> pTune = std::make_shared<engine::SoundData>();
        const auto make = [pTune]
        {
            *pTune = engine::makeSound(synth::finish(makeTune(), synth::Style::SYNTH, -24.0f), synth::SOUND_RATE);
            return true;
        };
        const auto add = [pTune, &audio]
        {
            if (!audio.addMusic("tune", std::move(*pTune)))
            {
                engine::logWarning("Couldn't add the tune");
            }
            return true;
        };
        loader.run("tune", make, add, 4.0f);
        CORE_ASSERT(!loader.isEmpty());
    }
}

void prepareSounds(engine::AudioManager& audio, engine::Loader& loader)
{
    if (!audio.isReady())
    {
        return;
    }
    for (const char* pName : { "jump", "land", "gem", "stomp", "spring", "hurt", "lantern", "door", "step", "select" })
    {
        const std::string name = pName;
        const std::shared_ptr<engine::SoundData> pSound = std::make_shared<engine::SoundData>();
        const auto make = [pSound, name]
        {
            *pSound = engine::makeSound(finishSound(name), synth::SOUND_RATE);
            return true;
        };
        const auto add = [pSound, name, &audio]
        {
            if (!audio.addSound(name, *pSound))
            {
                engine::logWarning("Couldn't add the sound %s", name.c_str());
            }
            return true;
        };
        loader.run(name, make, add, 0.5f);
    }
    prepareTune(audio, loader);
    CORE_ASSERT(!loader.isEmpty());
}
