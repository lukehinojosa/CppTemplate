#pragma once

#include <cstddef>
#include <optional>

struct ImVec2;

namespace objects
{
    class Rewinder;
}

namespace editor
{
    // Over the bottom of the game's picture while it's held, like that of a video. The moment to go to, or nothing.
    std::optional<std::size_t> drawRewindStrip(const objects::Rewinder& rewinder, const ImVec2& corner, const ImVec2& end);
}
