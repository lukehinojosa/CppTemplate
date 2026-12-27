#pragma once

#include <cstddef>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

#include <raylib.h>

#include "LiveReload.h"
#include "engine/Audio.h"

// What an AudioManager owns, in raylib's own types
namespace engine
{
    struct AudioManager::SoundSet
    {
        Sound source{};
        std::vector<Sound> aliases;
        std::shared_ptr<const SoundField::Samples> pSamples;
        std::size_t next = 0;
    };

    // Decoded up front, since raylib's own streaming decodes while the mixer waits, which crackles
    struct AudioManager::LoadedMusic
    {
        SoundData data;
        AudioStream stream{};
        unsigned int loopStart = 0; // In frames
        unsigned int next = 0;
        bool looping = true;
        int buffersPastEnd = 0; // Queued since a track that doesn't loop ran out
        // Instead of all those, for a song
        std::shared_ptr<const music::Score> score;
        std::shared_ptr<music::Player> player; // Shared with the thread that makes the sound
        std::unique_ptr<LiveSound> live;
        float ringing = 0.0f; // Seconds since it ended
        bool hasBegun = false;
    };

    struct AudioManager::Library
    {
        std::unordered_map<std::string, SoundSet> sounds;
        std::unordered_map<std::string, LoadedMusic> music;
        std::unordered_map<std::string, live::Watch> soundFiles;
        std::unordered_map<std::string, live::Watch> musicFiles;
    };
}
