#include "Sounds.h"

#include <utility>

#include <engine/Tools.h>
#include <synth/Finish.h>
#include <synth/Song.h>
#include <synth/Sound.h>

#include "core/Assert.h"

using synth::Sound;

namespace
{
    Sound makeClap()
    {
        Sound clap = synth::noise(0.12f, 3).band(700.0f, 6000.0f).shape(synth::decay(0.018f, 0.0005f));
        clap.add(synth::noise(0.03f, 4).band(1200.0f, 4000.0f).shape(synth::decay(0.004f, 0.0003f)), 0.0f, 0.8f);
        CORE_ASSERT(!clap.samples.empty());
        return clap;
    }

    Sound makeTune()
    {
        constexpr std::array<float, 16> NOTES = { 523.3f, 659.3f, 784.0f, 1046.5f, 784.0f, 659.3f, 587.3f, 698.5f,
                                                  880.0f, 1174.7f, 880.0f, 698.5f, 493.9f, 587.3f, 784.0f, 987.8f };
        constexpr float BEAT = 0.28f;
        Sound tune((float)NOTES.size() * BEAT);
        for (std::size_t i = 0; i < NOTES.size(); i++)
        {
            tune.add(synth::bell(NOTES[i], 0.26f), (float)i * BEAT);
        }
        CORE_ASSERT(tune.seconds() >= (float)NOTES.size() * BEAT);
        return tune.fit((float)NOTES.size() * BEAT);
    }

    void add(engine::AudioManager& audio, const char* pName, Sound sound, float loudness)
    {
        const std::vector<float> samples = synth::finish(std::move(sound), synth::Style::CLEAN, loudness);
        CORE_ASSERT(!samples.empty());
        if (!audio.addSound(pName, engine::makeSound(samples, synth::SOUND_RATE)))
        {
            engine::logWarning("Couldn't add the sound %s", pName);
        }
    }
}

void addSounds(engine::AudioManager& audio)
{
    if (!audio.isReady())
    {
        return;
    }
    add(audio, SOUND_NAMES[0], makeClap(), -18.0f);
    add(audio, SOUND_NAMES[1], synth::impact(0.5f, 170.0f, 60.0f, 1.0f, 0.4f, 300.0f, 2500.0f, 5), -16.0f);
    add(audio, SOUND_NAMES[2], synth::bell(880.0f, 0.9f), -18.0f);
    add(audio, SOUND_NAMES[3], synth::choirNote(60.0f, 0.8f), -18.0f);
    add(audio, TUNE, makeTune(), -20.0f);
    CORE_ASSERT(audio.hasSound(TUNE));
}
