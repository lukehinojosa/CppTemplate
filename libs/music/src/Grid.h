#pragma once

#include <span>
#include <vector>

#include "music/Song.h"

namespace music
{
    // Presses that belong together, such as a chord
    struct Onset
    {
        double at = 0.0; // In ticks
        float sure = 1.0f; // More when it's from several bars that are alike
    };

    struct GridWish
    {
        Meter meter{};
        Swing swing{};
        float busy = 0.5f;
        float spread = 0.03f * 2.0f * BEAT; // How far off presses usually are, in ticks
    };

    struct Fit
    {
        std::vector<int> places{}; // One for each, on the beat
        double cost = 0.0; // Lower is more likely
    };

    // The likeliest place for each, in order and never two in the same place
    Fit fitToGrid(std::span<const Onset> onsets, const GridWish& wish);
}
