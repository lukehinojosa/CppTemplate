#pragma once

#include <functional>
#include <span>
#include <string>
#include <string_view>

#include <music/Song.h>

namespace editor
{
    // A song that's ready-made, to begin with
    struct StarterSong
    {
        std::string_view name; // In commands, such as "battle"
        const char* pLabel;
        const char* pHelp;
        const char* pParts; // What a game can ask it for
        std::function<music::Song()> make;
    };

    std::span<const StarterSong> listStarterSongs();
    // Null when there's none by that name
    const StarterSong* findStarterSong(const std::string& name);
}
