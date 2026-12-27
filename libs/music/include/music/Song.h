#pragma once

#include <cstddef>
#include <string>
#include <vector>

#include <core/Data.h>
#include <core/Result.h>

namespace music
{
    constexpr int BEAT = 480; // Ticks in a beat, which is how times in a song are counted

    // How a song is counted
    struct Meter
    {
        int beats = 4; // In a bar
        int split = 2; // What each beat falls into: 2, or 3 as in a jig

        int getBar() const { return beats * BEAT; }
        // The shortest that's usually written, such as a sixteenth
        int getStep() const { return BEAT / (split * 2); }

        static constexpr int MOST_BEATS = 12;

        bool operator==(const Meter&) const = default;
    };

    // Every second note of a pair coming later than halfway, as in jazz
    struct Swing
    {
        float amount = 0.0f; // From 0 to 1, where the first of the two is twice as long
        int step = BEAT / 2; // Of the notes that do

        // Where a note that's written there is played
        int move(int tick) const;

        bool operator==(const Swing&) const = default;
    };

    struct Note
    {
        int start = 0; // In its pattern, on the beat
        int length = BEAT / 2;
        int key = 60; // Of a piano, with 60 in the middle, or which drum
        float loud = 0.8f; // From 0 to 1
        int late = 0; // By how much it was really played after that, or before it below 0
        int instrument = 0;

        int getEnd() const { return start + length; }
        bool operator==(const Note&) const = default;
    };

    struct Instrument
    {
        std::string name{};
        std::string sound = "piano"; // One from listSounds(), or a sound of the project such as "assets/sounds/bark.wav"
        float volume = 0.8f;
        float side = 0.0f; // From -1 at the left to 1 at the right
        float room = 0.2f; // How much it echoes, from 0 to 1
        float bright = 0.0f; // These from -1 to 1, with 0 as the sound is by itself
        float soft = 0.0f; // How slowly it begins
        float ring = 0.0f; // How long it goes on after it's let go
        int home = 60; // The key that plays a sound of the project as it is
        float from = 0.0f; // How exciting it has to be for this to be heard, from 0 to 1
        bool isOff = false;

        bool operator==(const Instrument&) const = default;
    };

    // Some bars of notes, to be used as often as wanted
    struct Pattern
    {
        std::string name{};
        int bars = 1;
        float tight = 1.0f; // 0 plays it just as it was played in, and 1 on the beat
        std::vector<Note> notes{};

        bool operator==(const Pattern&) const = default;
    };

    // Where a pattern is played. It goes round when it's shorter than that.
    struct Block
    {
        int pattern = 0;
        int bar = 0;
        int bars = 1;
        int row = 0; // Only to look at

        int getEnd() const { return bar + bars; }
        bool operator==(const Block&) const = default;
    };

    enum class Next
    {
        ROUND, // Again and again, until the game asks for another
        ON, // To the part named, or the one after it
        STOP
    };

    // Some of the song that a game can ask for by name, such as "Fight"
    struct Part
    {
        std::string name{};
        int bar = 0;
        int bars = 4;
        Next next = Next::ROUND;
        std::string to{};

        int getEnd() const { return bar + bars; }
        bool operator==(const Part&) const = default;
    };

    // The notes that go well together
    struct Scale
    {
        int root = 0; // Steps above C
        std::string kind = "major"; // From listScales(), or empty for all of them

        bool operator==(const Scale&) const = default;
    };

    // A tune that's played note by note, so it can follow a game. Its file is text.
    struct Song
    {
        float tempo = 110.0f; // Beats a minute
        Meter meter{};
        Swing swing{};
        Scale scale{};
        float volume = 1.0f;
        std::vector<Instrument> instruments{};
        std::vector<Pattern> patterns{};
        std::vector<Block> blocks{};
        std::vector<Part> parts{};

        static constexpr const char* ENDING = ".song";
        static constexpr float SLOWEST = 30.0f;
        static constexpr float FASTEST = 300.0f;
        static constexpr int MOST_BARS = 999;

        static core::Result<Song> readFrom(const core::Data& data);
        static core::Result<Song> read(const std::string& text);
        core::Data write() const;

        // By name, or its number from 1, or -1
        int findInstrument(const std::string& name) const;
        int findPattern(const std::string& name) const;
        int findPart(const std::string& name) const;
        // Up to the end of the last block or part
        int countBars() const;
        double getSecondsPerTick() const { return 60.0 / (double)tempo / BEAT; }

        void sortNotes(int pattern);
        // With all that's played by it, and the others keep theirs
        void removeInstrument(int instrument);
        // From everywhere it's played as well
        void removePattern(int pattern);

        bool operator==(const Song&) const = default;
    };

    // Such as "C#4", with C4 in the middle of a piano
    std::string getKeyName(int key);
    // From such a name or a number, or -1
    int findKey(const std::string& name);
}
