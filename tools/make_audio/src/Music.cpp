#include "Sounds.h"

#include "core/Assert.h"

using namespace synth;

namespace
{
    // Two bars to begin with, then eight that go round
    std::vector<Part> theme()
    {
        PartStyle opening;
        opening.duty = 0.5f;
        opening.lead = 0.7f;
        opening.choir = 0.6f;
        opening.backing = Backing::RIPPLE;
        opening.bass = { { 0.0f, 15.0f } };
        opening.drums = { "................", "T...........s.ss" };
        opening.fill = false;
        opening.volume = 0.6f;
        opening.endVolume = 0.8f;

        PartStyle verse;
        verse.duty = 0.5f;
        verse.lead = 0.9f;
        verse.backing = Backing::RIPPLE;
        verse.bass = { { 0.0f, 5.5f }, { 6.0f, 1.5f, 7 }, { 8.0f, 5.5f, 12 }, { 14.0f, 1.5f, 7 } };
        verse.drums = { "K.h.s.h.K.hKs.H." };
        verse.volume = 0.9f;

        PartStyle chorus;
        chorus.harmony = true;
        chorus.brass = 0.6f;
        chorus.horns = { { 0.0f, 7.0f }, { 8.0f, 7.0f } };
        chorus.backing = Backing::RUN;
        chorus.bass = { { 0.0f, 1.5f }, { 2.0f, 1.5f }, { 4.0f, 1.5f, 12 }, { 6.0f, 1.5f }, { 8.0f, 1.5f }, { 10.0f, 1.5f }, { 12.0f, 1.5f, 12 }, { 14.0f, 1.5f, 7 } };
        chorus.drums = { "K.hKS.h.K.hKS.HK" };
        chorus.endVolume = 1.1f;

        return {
            { opening, {
                { "D", "A4:8 F#4:8" },
                { "Asus4", "E4:6 -:2 A4:4 B4:4" },
            } },
            { verse, {
                { "D", "D5:3 E5:1 F#5:4 E5:2 D5:2 A4:4" },
                { "Bm", "D5:3 E5:1 F#5:4 A5:4 F#5:4" },
                { "G", "B4:3 D5:1 G5:4 F#5:2 E5:2 D5:4" },
                { "A7", "E5:6 C#5:2 A4:4 B4:2 C#5:2" },
            } },
            { chorus, {
                { "G", "D5:2 G5:2 B5:4 A5:2 G5:2 F#5:4" },
                { "A", "E5:2 A5:2 C#6:4 B5:2 A5:2 E5:4" },
                { "F#m", "A5:4 F#5:4 C#5:4 F#5:4" },
                { "Bm", "B5:4/3 A5:4/3 F#5:4/3 D5:4 E5:8" },
            } },
        };
    }
}

const std::vector<SongRecipe>& getSongRecipes()
{
    static const std::vector<SongRecipe> recipes = {
        { "theme", { .tempo = 124.0f, .introBars = 2, .hall = 0.15f }, theme },
    };
    CORE_ASSERT(!recipes.empty());
    return recipes;
}
