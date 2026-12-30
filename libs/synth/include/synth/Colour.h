#pragma once

#include <array>
#include <cstddef>
#include <vector>

#include "Stereo.h"

namespace synth
{
    // How a sound's power is spread from deep to crisp, as each narrow slice's share in decibels
    constexpr std::size_t COLOUR_SLICES = 40;
    using Colour = std::array<float, COLOUR_SLICES>;

    // Leans on each slice until the sound has these colours, spread evenly from its start to its end, and leaves how loud
    // each moment is alone. Most is how many decibels a slice may be raised.
    Stereo& colourLike(Stereo& sound, const std::vector<Colour>& wanted, float most);
}
