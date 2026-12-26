#pragma once

#include <string>

#include <engine/Bindings.h>
#include <engine/Saves.h>
#include <engine/SoundBank.h>
#include <engine/Translations.h>
#include <engine/Tools.h>
#include <ui/Theme.h>

#include "Progress.h"

// What every scene shares, for as long as the game runs
struct Session
{
    Session(engine::AudioManager& audio, engine::Bindings& controls) : bindings(controls), sounds(audio) {}

    engine::Bindings& bindings; // The game's own
    engine::SoundBank sounds;
    engine::Translations words; // From config/languages
    ui::Theme theme; // From config/platformer_theme.yaml
    engine::Saves saves = makeSaves();

    int slot = 0; // The save being played
    Progress progress;
    double seconds = 0.0; // Played, in that save

    // To the slot they're playing, such as on reaching a lantern
    void save()
    {
        const std::string level = std::string("@levels.") + LEVELS[(std::size_t)progress.level];
        if (!saves.save(slot, progress, level, seconds))
        {
            engine::logWarning("Couldn't save the game");
        }
    }
};
