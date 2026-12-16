#pragma once

#include <array>
#include <cstddef>
#include <vector>

#include "ui/Theme.h"

namespace ui
{
    using PartStyles = std::array<Style, (std::size_t)Part::COUNT>;

    const char* getPartName(Part part);
    // Those every theme has: accent, second, surface, ink, shade, good and bad
    std::vector<NamedColor> getBaseColors(Base base);
    // Made from those colours, which the game may have changed
    PartStyles makeBaseStyles(Base base, const Theme& colors);
    // Makes the other looks suit the normal one's fill: lighter when pointed at and darker when pressed
    void matchFill(Style& style);
}
