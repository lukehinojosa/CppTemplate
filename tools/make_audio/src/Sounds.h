#pragma once

#include <functional>
#include <string>
#include <vector>

#include <synth/Finish.h>
#include <synth/Piece.h>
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

// Music, or the sound of a place, made up from what its instruments are like
struct PieceRecipe
{
    synth::Piece piece;
    float loudness = -20.0f;
    bool isExample = false; // Only made when asked for by name
};

// Add the game's own to these lists
const std::vector<SoundRecipe>& getSoundRecipes();
const std::vector<SongRecipe>& getSongRecipes();
const std::vector<PieceRecipe>& getPieceRecipes();
