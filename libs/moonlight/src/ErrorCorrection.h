#pragma once

#include <span>

#include "moonlight/Identity.h"

namespace moonlight
{
    // The most pieces that belong together, of both kinds
    constexpr std::size_t MOST_PIECES = 255;

    // Fills extras with pieces that make up for as many lost ones, whichever those are (Reed-Solomon, the way Moonlight has
    // it). The pieces lie one after the other, and all are as large.
    void makeExtras(ByteView pieces, std::span<std::uint8_t> extras, std::size_t pieceSize);

    // Sound always has as many, and Moonlight goes by other numbers there
    constexpr std::size_t SOUND_PIECES = 4;
    constexpr std::size_t SOUND_EXTRAS = 2;
    Bytes makeSoundExtras(ByteView pieces);
}
