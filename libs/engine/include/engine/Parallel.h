#pragma once

#include <functional>

namespace engine
{
    // Splits a loop across the CPU's cores, giving body(first, end) a range at a time, and returns once all are done.
    // Ranges run together, so each may only write its own items and mustn't draw or throw.
    void parallelFor(int count, const std::function<void(int first, int end)>& body, int minPerRange = 1); // Splits into no less than this

    // From here on this thread does its loops by itself, for background work that mustn't hold up the game's
    void runLoopsHere();
}
