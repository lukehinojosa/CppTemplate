#pragma once

#include <array>

#include <engine/Audio.h>

// What there is to hear, by name
constexpr std::array<const char*, 4> SOUND_NAMES = { "Clap", "Drum", "Bell", "Voice" };
constexpr const char* TUNE = "Tune"; // Goes round and round

void addSounds(engine::AudioManager& audio);
