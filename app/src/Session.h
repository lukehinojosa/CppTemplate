#pragma once

#include <engine/Bindings.h>
#include <engine/SoundBank.h>
#include <ui/Theme.h>

// What the scenes share for as long as the game runs, across every visit to every scene. Game owns it and hands a
// reference to each scene that needs it when adding the scene.
struct Session
{
    explicit Session(engine::AudioManager& audio) : sounds(audio) {}

    engine::SoundBank sounds; // Mixed by config/sounds.yaml
    engine::Bindings bindings; // Changed by controls in config/game.yaml

    ui::Theme theme; // How menus look, from config/theme.yaml

    int gamesStarted = 0;
    int boxesDropped = 0;
};
