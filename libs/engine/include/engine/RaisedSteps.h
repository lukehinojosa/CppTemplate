#pragma once

#include "Texture.h"

namespace engine
{
    // For Surface::Raised::steps, from a bump map whose alpha holds heights: how far each spot is from anything higher, so
    // that finding what a pixel sees takes few looks. A few pixels across the finest part are enough. Pictures that
    // picksRepeats is for are laid out over Surface::Raised::COMES_ROUND repeats each way. Empty if it can't be made.
    [[nodiscard]] Texture makeRaisedSteps(const Texture& bumps, int size, bool picksRepeats = false);
}
