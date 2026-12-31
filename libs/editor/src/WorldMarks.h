#pragma once

#include "Overlay.h"
#include "editor/WorldPainter.h"

namespace editor
{
    // Where the brush is on the ground, or the block that's about to be there, over the Scene window's picture
    void drawWorldMarks(Overlay& overlay, const Edits& edits, const WorldPainter& painter, bool isOther);
    // Its middle along the ground, and its edges as well if it's chosen
    void drawPath(Overlay& overlay, const objects::Path& path, bool isChosen);
    // What the mouse does there right now, in a few words
    std::string describeMouse(const Edits& edits, const WorldPainter& painter);
}
