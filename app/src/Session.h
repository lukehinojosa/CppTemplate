#pragma once

#include <engine/Bindings.h>
#include <engine/Settings.h>
#include <engine/SoundBank.h>
#include <ui/Theme.h>

// A setting of this game's own, beside those every game has
constexpr const char* MENU_MOTION = "menu_motion";

// What the scenes share for as long as the game runs, across every visit to every scene. Game owns it and hands a
// reference to each scene that needs it when adding the scene.
struct Session
{
    Session(engine::AudioManager& audio, engine::Settings& playersSettings, engine::Bindings& controls) : settings(playersSettings), bindings(controls), sounds(audio) {}

    engine::Settings& settings; // What the player has chosen, which is saved by itself
    engine::Bindings& bindings; // Which keys and buttons do what, from controls in config/game.yaml
    engine::SoundBank sounds; // Mixed by config/sounds.yaml

    ui::Theme theme; // How menus look, from config/theme.yaml

    int gamesStarted = 0;
    int boxesDropped = 0;
};
