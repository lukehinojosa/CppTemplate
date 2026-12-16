#pragma once

namespace engine
{
    class AudioManager;
    class Loader;
}

// The game's sounds and its tune are made rather than loaded, in the background as that takes a moment
void prepareSounds(engine::AudioManager& audio, engine::Loader& loader);
