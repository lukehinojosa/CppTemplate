#include "Sounds.h"

#include "core/Assert.h"

using namespace synth;

namespace
{
    // Soft plucked notes over slow strings, with a low drum and a little air
    Piece evening()
    {
        Layer plucked;
        plucked.low = 57.0f;
        plucked.high = 79.0f;
        plucked.gap = 0.4f;
        plucked.steady = 0.7f;
        plucked.fade = 0.9f;
        plucked.dull = 0.6f;
        plucked.knock = -18.0f;
        plucked.width = 0.6f;
        plucked.accent = 5.0f;
        plucked.pattern = { .leap = 4.0f, .turns = 0.4f, .stays = 0.15f, .kinds = 7 };

        Layer strings;
        strings.playing = Playing::HELD;
        strings.low = 45.0f;
        strings.high = 64.0f;
        strings.voices = 3.0f;
        strings.length = 6.0f;
        strings.rise = 1.5f;
        strings.width = 0.8f;
        strings.wobble = 0.08f;
        strings.moves = { .drift = 2.0f, .driftRate = 0.2f };
        strings.share = -5.0f;

        Layer drum;
        drum.playing = Playing::HIT;
        drum.low = 50.0f;
        drum.high = 900.0f;
        drum.pitch = 70.0f;
        drum.tone = 0.7f;
        drum.fade = 0.3f;
        drum.gap = 1.6f;
        drum.steady = 0.8f;
        drum.share = -10.0f;

        Layer air;
        air.playing = Playing::AIR;
        air.low = 200.0f;
        air.high = 6000.0f;
        air.width = 1.0f;
        air.gust = 0.5f;
        air.share = -30.0f;

        CORE_ASSERT(plucked.low < plucked.high);
        CORE_ASSERT(strings.rise < strings.length);
        return { .name = "evening", .isLoop = true, .seconds = 48.0f, .tempo = 75.0f, .root = 9, .turn = 6.4f, .layers = { plucked, strings, drum, air } };
    }

    // Wind through a cave, with drops falling now and then
    Piece cave()
    {
        Layer wind;
        wind.playing = Playing::AIR;
        wind.low = 80.0f;
        wind.high = 1800.0f;
        wind.width = 1.0f;
        wind.gust = 1.2f;
        wind.gustRate = 0.12f;
        wind.moves = { .drift = 5.0f, .driftRate = 0.15f };

        Layer drops;
        drops.playing = Playing::HIT;
        drops.low = 700.0f;
        drops.high = 6000.0f;
        drops.isScattered = true;
        drops.drip = { .low = 900.0f, .high = 2600.0f, .share = 0.7f, .fade = 0.08f, .often = 0.8f, .tail = 0.2f };
        drops.gap = 1.7f;
        drops.width = 0.9f;
        drops.share = -12.0f;

        CORE_ASSERT(wind.low < wind.high);
        CORE_ASSERT(drops.drip.low < drops.drip.high);
        return { .name = "cave", .isLoop = true, .isPlace = true, .seconds = 30.0f, .layers = { wind, drops } };
    }
}

const std::vector<PieceRecipe>& getPieceRecipes()
{
    static const std::vector<PieceRecipe> recipes = {
        { evening(), -20.0f, true },
        { cave(), -30.0f, true },
    };
    CORE_ASSERT(!recipes.empty());
    return recipes;
}
