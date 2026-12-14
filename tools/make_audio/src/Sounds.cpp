#include "Sounds.h"

#include "core/Assert.h"

using namespace synth;

namespace
{
    Sound makeSelect()
    {
        return bell(noteFrequency("E5"), 0.2f, 1.5f).gain(0.7f).add(bell(noteFrequency("B5"), 0.25f, 1.5f), 0.05f);
    }

    Sound makeBack()
    {
        return bell(noteFrequency("B4"), 0.18f, 1.5f).gain(0.7f).add(bell(noteFrequency("E4"), 0.25f, 1.5f), 0.06f);
    }

    Sound makeDrop()
    {
        return whoosh(0.22f, 1300.0f, 500.0f, 0.3f, 6);
    }

    Sound makeLand()
    {
        Sound sound = impact(0.3f, 220.0f, 70.0f, 0.07f, 0.03f, 350.0f, 2000.0f, 3);
        return sound.add(noise(0.3f, 4).lowpass(700.0f).shape(decay(0.06f)), 0.0f, 0.35f);
    }

    Sound makeStart()
    {
        return jingle(0.11f, "D4:1 A4:1 D5:1 F#5:3", "D2:3 D3:3", 0.4f);
    }
}

const std::vector<SoundRecipe>& getSoundRecipes()
{
    static const std::vector<SoundRecipe> recipes = {
        { "select", Style::CHIP, -24.0f, makeSelect },
        { "back", Style::CHIP, -25.0f, makeBack },
        { "drop", Style::SYNTH, -27.0f, makeDrop },
        { "land", Style::SAMPLE, -19.0f, makeLand },
        { "start", Style::SYNTH, -20.0f, makeStart },
    };
    CORE_ASSERT(!recipes.empty());
    return recipes;
}
