#pragma once

#include <array>
#include <string>
#include <vector>

#include "Instruments.h"
#include "Stir.h"

namespace synth
{
    // What a piece of music, or the sound of a place, should be like. Only its name, length and layers are needed.
    struct Piece
    {
        std::string name; // Another name gives other chords, tunes and rhythms
        bool isLoop = false;
        bool isPlace = false; // Rather than music: nothing keeps to a key
        float seconds = 60.0f;
        float tempo = 90.0f; // Beats a minute
        int root = 0; // Steps above C
        bool isMinor = true;
        float turn = 4.0f; // Seconds between changes of chord
        int kinds = 7; // How many different notes it uses. With few it hardly changes chord.
        std::vector<Layer> layers; // The loudest first
        std::vector<Sweep> sweeps{};
        // The rest is for shaping the whole of it, and left alone when empty
        std::vector<float> looks{}; // How loud it is as it goes on, in decibels under its loudest
        std::vector<std::array<float, 20>> colours{}; // Each slice's share as it goes on, from deep to crisp, in decibels
        Stir stir = {};
        std::array<float, 8> clear = {}; // How far notes stand out from the haze in each eighth from deep to crisp, in decibels
    };

    // Makes up a piece like that, always the same for the same name, for finishWide with its kind of ending. Fails, saying
    // why, for one that can't be played.
    core::Result<Stereo> composePiece(const Piece& piece);
}
