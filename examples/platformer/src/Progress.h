#pragma once

#include <array>
#include <cstddef>
#include <vector>

#include <core/Data.h>
#include <engine/Saves.h>

// In order, by the names of their files. Each is a scene of its own by the same name.
constexpr std::array<const char*, 2> LEVELS = { "meadow", "climb" };

// How far they've got in one level
struct LevelProgress
{
    std::vector<bool> gems; // Which have been found
    int lantern = -1; // The last one lit, where they start again
    bool isFinished = false;

    int countGems() const;

    template<typename Visitor> void visit(Visitor& v)
    {
        v("gems", gems);
        v("lantern", lantern);
        v("finished", isFinished);
    }
};

// Everything that's saved
struct Progress
{
    int level = 0; // They're in now
    int falls = 0; // How often they've had to start again from a lantern
    std::vector<LevelProgress> levels = std::vector<LevelProgress>(LEVELS.size());

    int countGems() const;
    // Whatever a save says, there's one for each level there is now
    void repair();
    LevelProgress& getCurrent() { return levels[(std::size_t)level]; }

    template<typename Visitor> void visit(Visitor& v)
    {
        v("level", level);
        v("falls", falls);
        v("levels", levels);
    }
};

// Knows how to read saves from every version of the game
engine::Saves makeSaves();
