#pragma once

#include <functional>
#include <string>
#include <vector>

#include <synth/Finish.h>
#include <synth/Song.h>

// A sound effect: how it's made, the texture it's given, and how loud it should end up
struct SoundRecipe
{
    std::string name;
    synth::Style style;
    float loudness;
    std::function<synth::Sound()> make;
};

struct SongRecipe
{
    std::string name;
    synth::SongSettings settings;
    std::function<std::vector<synth::Part>()> write;
};

// Add the game's own to these two lists
const std::vector<SoundRecipe>& getSoundRecipes();
const std::vector<SongRecipe>& getSongRecipes();
