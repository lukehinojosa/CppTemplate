#pragma once

#include <array>
#include <cstddef>

#include "Stereo.h"

namespace synth
{
    constexpr std::size_t STIR_BANDS = 8;
    constexpr std::size_t STIR_PACES = 4;

    // How much each band from deep to crisp moves, in decibels: first its quickest flutters, last its slow swells
    using Stir = std::array<std::array<float, STIR_BANDS>, STIR_PACES>;

    Stir stirOf(const Stereo& sound);

    // Deepens or evens out the movement a sound already has until it stirs that much. Most is how many times over, at most.
    Stereo& stirLike(Stereo& sound, const Stir& wanted, float most);
}
