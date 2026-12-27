#pragma once

#include <cstdint>

namespace engine::aseprite
{
    // How its files number the parts that a frame is made of
    constexpr int OLD_PALETTE = 0x0004;
    constexpr int OLDEST_PALETTE = 0x0011;
    constexpr int LAYER = 0x2004;
    constexpr int CEL = 0x2005;
    constexpr int CEL_EXTRA = 0x2006;
    constexpr int COLOR_PROFILE = 0x2007;
    constexpr int OTHER_FILES = 0x2008;
    constexpr int TAGS = 0x2018;
    constexpr int PALETTE = 0x2019;
    constexpr int NOTE = 0x2020;
    constexpr int TILE_SET = 0x2023;

    constexpr int FILE = 0xA5E0;
    constexpr int FRAME = 0xF1FA;

    // And the ways that a layer's part of a frame can be there
    constexpr int PLAIN = 0;
    constexpr int LINKED = 1;
    constexpr int PACKED = 2;
    constexpr int TILES = 3;

    // Of the whole file
    constexpr std::uint32_t HAS_STRENGTHS = 1;
    constexpr std::uint32_t HAS_IDS = 4;
}
