#pragma once

#include <engine/Color.h>

namespace creatures2d
{
    class Creature;
    class Points;

    // How creatures are drawn: one smooth shape over their points, with a dark line round it
    struct Look
    {
        float outline = 1.0f; // Pixels round everything
        engine::Color outlineColor = { 26, 24, 34, 255 };
        float farShade = 0.3f; // How much darker its limbs on the far side are
        bool showPoints = false; // The physics underneath, and what the feet hold
    };

    // Inside a 2D camera's view
    void drawCreature(const Creature& creature, const Look& look);
    // Each point as a ring, and each link as a line
    void drawPoints(const Points& points, engine::Color color);
}
