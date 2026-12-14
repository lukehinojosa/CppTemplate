#pragma once

#include <cstddef>
#include <string>
#include <vector>

#include "core/Result.h"

#include "Sound.h"

namespace synth
{
    constexpr int SONG_RATE = 32000; // Samples a second in a finished song

    // The notes of a chord
    struct Chord
    {
        int root = 0; // Steps above C
        std::vector<int> shape; // Steps above the root

        // From a name such as "C", "Am", "Bb7" or "F#m7"
        static core::Result<Chord> parse(const std::string& name);
        void transpose(int steps) { root = (root + steps % 12 + 12) % 12; }

        // Every note of the chord from one piano key up to, but not including, another
        std::vector<int> pitches(int low, int high) const;
    };

    enum class Vibrato
    {
        ON,
        OFF
    };

    // The band: each plays one note, given a piano key's number and how long it's held
    Sound pulseNote(float pitch, float seconds, float duty, float hold = 0.55f, Vibrato vibrato = Vibrato::ON);
    Sound bassNote(float pitch, float seconds);
    Sound growlNote(float pitch, float seconds);
    Sound hornNote(float pitch, float seconds);
    Sound choirNote(float pitch, float seconds);

    // K kick, S snare, s soft snare, T big drum, h hat, H open hat, C cymbal
    Sound drum(char kind, std::uint32_t seed);

    // Times and lengths in a song are in sixteenths of a bar
    constexpr int BAR = 16;

    struct Hit
    {
        float start = 0.0f;
        float length = 0.0f;
        int over = 0; // Steps above the chord's root, for a bass
    };

    enum class Backing
    {
        NONE,
        RUN, // Quick notes up and down the chord
        RIPPLE // The same but softer, side to side, with an echo of the tune
    };

    // How the band plays a part of a song
    struct PartStyle
    {
        float lead = 1.0f; // How loud the tune is
        float duty = 0.25f; // The tune's tone: thin at 0.125, full at 0.5
        bool harmony = false; // A second voice under the tune
        float brass = 0.0f; // Horns doubling the tune
        std::vector<Hit> horns; // Horns playing the whole chord
        float choir = 0.0f; // Voices holding the chord
        Backing backing = Backing::NONE;
        std::vector<Hit> bass;
        std::vector<Hit> growl; // A louder synth bass
        std::vector<std::string> drums; // One 16 letter pattern a bar, in turn, with . where nothing plays
        bool fill = true; // A drum roll at the end of the part
        int cymbalEvery = 0; // In bars; 0 only crashes at the start of the part
        float volume = 1.0f;
        float endVolume = 1.0f; // The volume moves evenly to this over the part
    };

    struct Bar
    {
        std::string chord;
        std::string tune; // As in readNotes, filling 16
    };

    struct Part
    {
        PartStyle style;
        std::vector<Bar> bars;
        int transpose = 0;
    };

    struct SongSettings
    {
        float tempo = 120.0f; // Beats a minute, with four to a bar
        int introBars = 0; // Played once, then the song loops from after them
        float hall = 0.0f; // How much of a concert hall's echo to add, around 0.3 for a large one
        bool crisp = false; // Clear highs, rather than soft like an old sound chip
        float loudness = -24.0f;
    };

    // Where a song with these settings loops from, in samples at SONG_RATE
    std::size_t getLoopStart(const SongSettings& settings);

    struct Song
    {
        std::vector<float> left;
        std::vector<float> right;
        std::size_t loopStart = 0;

        float loopSeconds() const { return (float)((double)loopStart / SONG_RATE); }
    };

    // Plays a whole song. What rings past the end carries on from where it loops, so there's no gap. Fails,
    // saying why, for a bar that can't be read or doesn't add up.
    core::Result<Song> compose(const std::vector<Part>& parts, const SongSettings& settings);

    struct SongReport
    {
        float seconds = 0.0f;
        float loudness = 0.0f;
        float peak = 0.0f;
        float seam = 0.0f; // How far the sound jumps where it loops
        float usualStep = 0.0f; // The most it moves between samples elsewhere, leaving out the odd spike
        std::string faults;
    };

    SongReport check(const Song& song, float wantedLoudness);
}
