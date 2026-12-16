#include "Sounds.h"

#include <algorithm>
#include <cmath>
#include <utility>

#include <engine/Tools.h>
#include <synth/Finish.h>
#include <synth/Sound.h>

#include "core/Assert.h"

using synth::Sound;

namespace
{
    constexpr float LOOP_BLEND = 0.25f; // Seconds the end of a loop fades into its start

    // Mixes the end into the start, so it can go round without a click
    Sound makeLoop(Sound sound)
    {
        const std::size_t blend = (std::size_t)(LOOP_BLEND * (float)synth::RATE);
        if (!CORE_ASSERT(sound.samples.size() > blend * 2))
        {
            return sound;
        }
        const std::size_t length = sound.samples.size() - blend;
        for (std::size_t i = 0; i < blend; i++)
        {
            const float share = (float)i / (float)blend;
            sound.samples[i] = sound.samples[i] * std::sqrt(share) + sound.samples[length + i] * std::sqrt(1.0f - share);
        }
        sound.samples.resize(length);
        CORE_ASSERT(!sound.samples.empty());
        return sound;
    }

    Sound makeFire()
    {
        constexpr float SECONDS = 5.0f;
        constexpr int CRACKLES = 46;
        Sound fire = synth::noise(SECONDS, 3).band(60.0f, 420.0f).gain(0.5f);
        fire.add(synth::noise(SECONDS, 4).band(500.0f, 2200.0f).gain(0.07f));
        std::uint32_t seed = 12;
        for (int i = 0; i < CRACKLES; i++)
        {
            const float at = (synth::nextNoise(seed) * 0.5f + 0.5f) * (SECONDS - 0.1f);
            const float level = 0.15f + std::abs(synth::nextNoise(seed)) * 0.5f;
            const float pitch = 1400.0f + std::abs(synth::nextNoise(seed)) * 2600.0f;
            fire.add(synth::noise(0.03f, (std::uint32_t)i + 20).band(pitch * 0.6f, pitch).shape(synth::decay(0.006f, 0.0005f)), at, level);
        }
        CORE_ASSERT(!fire.samples.empty());
        return makeLoop(fire.fit(SECONDS));
    }

    Sound makeLift()
    {
        constexpr float SECONDS = 2.0f;
        Sound lift = synth::triangle(SECONDS, 82.0f).gain(0.4f);
        lift.add(synth::triangle(SECONDS, 123.5f).gain(0.2f));
        lift.add(synth::noise(SECONDS, 8).band(200.0f, 900.0f).gain(0.12f));
        return makeLoop(lift);
    }

    void add(engine::AudioManager& audio, const char* pName, Sound sound, synth::Style style, float loudness)
    {
        const std::vector<float> samples = synth::finish(std::move(sound), style, loudness);
        CORE_ASSERT(!samples.empty());
        if (!audio.addSound(pName, engine::makeSound(samples, synth::SOUND_RATE)))
        {
            engine::logWarning("Couldn't add the sound %s", pName);
        }
    }
}

void addSounds(engine::AudioManager& audio)
{
    static_assert(synth::SOUND_RATE > 0);
    if (!audio.isReady())
    {
        return;
    }
    add(audio, "fire", makeFire(), synth::Style::CLEAN, -22.0f);
    add(audio, "lift", makeLift(), synth::Style::CLEAN, -24.0f);
    add(audio, "step", synth::impact(0.12f, 190.0f, 90.0f, 0.5f, 0.35f, 300.0f, 1800.0f, 5), synth::Style::CLEAN, -28.0f);
    add(audio, "jump", synth::whoosh(0.22f, 320.0f, 900.0f, 0.3f, 6), synth::Style::CLEAN, -26.0f);
    add(audio, "land", synth::impact(0.2f, 150.0f, 60.0f, 0.8f, 0.4f, 200.0f, 1400.0f, 7), synth::Style::CLEAN, -21.0f);
    add(audio, "throw", synth::whoosh(0.28f, 500.0f, 1500.0f, 0.35f, 9), synth::Style::CLEAN, -24.0f);
    add(audio, "knock", synth::impact(0.16f, 330.0f, 170.0f, 0.7f, 0.5f, 500.0f, 2600.0f, 10), synth::Style::CLEAN, -20.0f);
    add(audio, "door", synth::whoosh(0.6f, 140.0f, 420.0f, 0.5f, 11), synth::Style::CLEAN, -23.0f);
    add(audio, "spring", synth::fm(0.45f, synth::glide(0.45f, 170.0f, 520.0f), 1.5f, synth::decay(0.2f)).shape(synth::decay(0.18f)), synth::Style::SYNTH, -21.0f);
    Sound coin = synth::bell(1046.5f, 0.35f);
    coin.add(synth::bell(1568.0f, 0.5f), 0.07f);
    add(audio, "coin", coin, synth::Style::SYNTH, -21.0f);
    Sound boom = synth::impact(1.4f, 130.0f, 32.0f, 1.0f, 0.8f, 60.0f, 1500.0f, 13);
    boom.add(synth::noise(1.6f, 14).lowpass(420.0f).shape(synth::decay(0.45f, 0.01f)), 0.02f, 0.9f);
    add(audio, "boom", boom, synth::Style::SAMPLE, -14.0f);
}
