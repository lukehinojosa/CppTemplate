#pragma once

#include <optional>
#include <span>
#include <string>
#include <vector>

#include "Song.h"

namespace music
{
    struct ScaleKind
    {
        const char* pName; // In files, such as "minor"
        const char* pLabel;
        const char* pHelp; // How it feels
        std::vector<int> steps{}; // Above its root
    };

    std::span<const ScaleKind> listScales();
    // Such as "C minor", or "" for all notes
    std::string getScaleName(const Scale& scale);
    std::optional<Scale> readScale(const std::string& name);

    [[nodiscard]] bool doesFit(const Scale& scale, int key);
    // The nearest that does, up from it when two are as near
    int findFitting(const Scale& scale, int key);
    // So many of its notes higher, or lower below 0
    int climb(const Scale& scale, int key, int notes);

    enum class ChordKind
    {
        THREE, // The usual one
        FOUR, // A fuller one, as in jazz
        TWO // Only the ends, which goes with anything
    };

    // The chord that belongs on a key, made of notes that fit
    std::vector<int> buildChord(const Scale& scale, int key, ChordKind kind);
    // Such as "Am" or "G7", or empty when it has no name
    std::string nameChord(const std::vector<int>& keys);

    // The scale that most of these notes are in
    Scale guessScale(std::span<const Note> notes);
}
