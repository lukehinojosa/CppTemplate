#pragma once

#include <optional>
#include <span>
#include <string>
#include <vector>

#include "Song.h"

namespace music
{
    // One press, just as it was played
    struct Tap
    {
        double at = 0.0; // In seconds
        double length = 0.1;
        int key = 38;
        float loud = 0.8f;
    };

    struct TimingWish
    {
        Meter meter{};
        // Known when it was played along with a click, whose first beat was at 0
        std::optional<float> tempo{};
        // How quick the notes may be thought to be, from 0 to 1. Low ones hear a hurried player as playing plain beats.
        float busy = 0.5f;
        bool canSwing = true;
        Swing swing{}; // Of the song it goes into, when it can't swing in a way of its own
        float speed = 1.0f; // Times the speed that's found without a click, as twice or half as fast is a matter of taste
    };

    // What the player seems to have meant
    struct Meant
    {
        std::vector<Note> notes{}; // On the beat, each with how late it was
        int bars = 1;
        float tempo = 110.0f;
        Swing swing{};
        float lag = 0.0f; // How late the player was as a rule, in seconds, which isn't in the notes
        float spread = 0.0f; // How far off they usually were apart from that, in seconds
        int doubles = 0; // Presses left out, as they were the same one twice
        std::string says{}; // The same in words
    };

    // Lines up what was tapped with the beats. It weighs how far each press is from a place against how likely that place
    // is in such a bar, so a sloppy eighth isn't taken for a sixteenth. Bars that repeat are compared with each other.
    Meant findMeant(std::span<const Tap> taps, const TimingWish& wish);

    // Again from how a pattern's notes were played, for one instrument or for all below 0. Notes that were drawn stay put.
    void lineUpAgain(Song& song, int pattern, int instrument, float busy);

    // The speed that taps are at, in beats a minute, or nothing when they're too few
    std::optional<float> findTempo(std::span<const double> times, const Meter& meter = {});
}
