#pragma once

#include <functional>
#include <memory>
#include <string>
#include <vector>

#include "Song.h"
#include "Sounds.h"

namespace music
{
    struct Patch;

    using Recordings = std::shared_ptr<const std::vector<Recording>>;
    // Reads a sound of the project, for the instruments that play one. Null when it can't.
    using SoundLoader = std::function<Recordings(const std::string& path)>;

    // A song made ready to play, with every note in its place. It never changes, so any thread may read it.
    struct Score
    {
        struct Event
        {
            int tick = 0;
            int length = 0;
            int key = 60;
            float loud = 0.8f;
            int instrument = 0;
        };

        struct Track
        {
            const Patch* pPatch = nullptr;
            Recordings recordings = nullptr;
            bool isDrums = false;
            float left = 0.7f;
            float right = 0.7f;
            float room = 0.0f;
            float bright = 0.0f;
            float soft = 0.0f;
            float ring = 0.0f;
            float from = 0.0f;
        };

        std::vector<Event> events{}; // By when they're played
        std::vector<Track> tracks{};
        std::vector<Part> parts{};
        Meter meter{};
        int bars = 1;
        double ticksPerSample = 0.02;
        float volume = 1.0f;

        int getEnd() const { return bars * meter.getBar(); }
    };

    std::shared_ptr<const Score> prepare(const Song& song, const SoundLoader& loadSound = {});
    // The same with nothing but one pattern in it
    std::shared_ptr<const Score> preparePattern(const Song& song, int pattern, const SoundLoader& loadSound = {});

    // When a note is played, counted from the start of its pattern
    int findPlayed(const Song& song, const Pattern& pattern, const Note& note);
}
