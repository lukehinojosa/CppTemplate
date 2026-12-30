#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <vector>

#include "Stereo.h"

// Instruments made of many quiet voices that move against each other, so no two notes or hits are the same. They take a
// moment to make, so they're for sounds and songs made ahead rather than for playing live.
namespace synth
{
    enum class Playing
    {
        STRUCK, // Notes that die away by themselves
        HELD,
        HIT, // A drum
        AIR // Hiss, wind and hum behind it all
    };

    // How a layer drifts slowly and trembles quickly: how deeply in decibels, and how many times a second
    struct Movement
    {
        float drift = 0.0f;
        float driftRate = 0.3f;
        float tremble = 0.0f;
        float trembleRate = 5.0f;
    };

    // How a line goes from note to note, without saying which notes they are
    struct LineShape
    {
        float leap = 4.0f; // Keys between one note and the next, when it moves
        float turns = 0.5f; // How often it goes back the other way, from 0 to 1
        float stays = 0.2f; // How often it plays the same note again
        int kinds = 6; // How many different notes it uses
        float round = 0.0f; // Seconds before it comes round again
        float alike = 0.0f; // How alike it is then, from 0 to 1
    };

    // How a drop of water rings as it lands
    struct Drip
    {
        float low = 0.0f; // The lowest and highest pitch, in hertz
        float high = 0.0f;
        float share = 0.0f; // How much of it rings and doesn't splash, from 0 to 1
        float fade = 0.1f; // In seconds
        float often = 0.0f; // How many of them ring, from 0 to 1
        float tail = 0.0f; // How much of it is a soft tail behind the splash, from 0 to 1
        float tailFade = 0.1f;
    };

    // How notes slide in from one nearby
    struct Slide
    {
        float often = 0.0f; // From 0 to 1
        float keys = 1.5f;
        float seconds = 0.15f;
    };

    constexpr std::array<int, 11> OVERTONES = { 2, 3, 4, 5, 6, 7, 8, 9, 10, 12, 16 };

    // One instrument in a piece. What only some kinds have is left as it is for the rest.
    struct Layer
    {
        Playing playing = Playing::STRUCK;
        std::vector<float> level; // As the piece goes on, in decibels under its loudest moment. With none it stays at its share.
        std::vector<float> rate; // How many times it starts each second, as the piece goes on. With none it goes by the gap.
        float low = 60.0f; // The keys it plays between, or for drums and air its range in hertz
        float high = 72.0f;
        float together = 1.0f; // Notes started at once
        float voices = 1.0f; // Notes ringing at once
        float gap = 0.5f; // Seconds between starts, most often
        float steady = 0.0f; // How much of the time it keeps to that, from 0 to 1
        float rise = 0.01f;
        float fade = 0.3f;
        float length = 1.0f;
        float width = 0.0f;
        float wobble = 0.0f; // How far its pitch strays, in keys
        std::array<float, OVERTONES.size()> rich = { -8.0f, -13.0f, -17.0f, -20.0f, -23.0f, -26.0f, -29.0f, -32.0f, -34.0f, -38.0f, -46.0f }; // How loud each overtone is beside the note, in decibels
        Movement moves;
        Movement shimmer; // The same inside a single note
        float dull = 1.0f; // How long its overtones last beside the note itself
        float bloom = 0.0f; // How far into a note they're loudest, from 0 to 1
        float knock = -60.0f; // How loud the knock that starts a note is beside it, in decibels
        float knockTime = 0.01f;
        Slide slide;
        LineShape pattern;
        int home = 0; // The key a drone rests on, or 0 for anything else
        float share = 0.0f; // How much of the piece it is, in decibels
        float gust = 0.0f; // How far a hiss moves up and down, in octaves
        float gustRate = 0.2f;
        bool isScattered = false; // Every hit is at another pitch, as drops of water are
        Drip drip;
        float drop = 0.0f; // Seconds a drum takes to fall in pitch
        std::vector<float> pulse; // How it rises and falls between one beat and the next, in decibels, if it does
        float beat = 0.5f; // Seconds between those
        std::vector<float> fades; // Seconds each slice of a drum takes to die, or 0 where that isn't known
        float pitch = 100.0f; // The middle of a drum, in hertz
        float tone = 0.0f; // How much a drum rings, from 0 to 1
        float tight = 0.0f; // How much of a drum is in one place at a time, as a note is
        float accent = 0.0f; // How uneven its hits are, in decibels
        int along = -1; // Another drum it plays with
        std::vector<float> colour; // Its share of each narrow slice from low to high, in decibels, or evenly with none
    };

    // A long rush of air that slides from one pitch to another
    struct Sweep
    {
        float at; // Seconds
        float seconds;
        float from; // Hertz
        float to;
        float level; // In decibels, as a layer's
    };

    // One note of a layer, sounding the way that layer does
    struct LayerNote
    {
        float key = 60.0f; // As on a piano, where A4 is 69
        float held = 1.0f; // Seconds, for those that don't die away by themselves
        float rise = 0.01f;
        float release = 0.3f;
        float force = 1.0f; // A softer one is duller too
        float from = 0.0f; // Keys away it slides in from
    };

    // How many of a layer's colours there's room for above its low
    std::size_t countColours(const Layer& layer);

    // Kind is the same for every note of one instrument, and gives it a body of its own. The seed is each note's.
    Stereo playTone(const Layer& layer, const LayerNote& tone, std::uint32_t kind, std::uint32_t seed);
    Stereo playHit(const Layer& layer, std::uint32_t seed);
    Stereo playSweep(const Sweep& sweep, float width, std::uint32_t seed);
    Stereo playAir(const Layer& layer, float seconds, std::uint32_t seed);
}
