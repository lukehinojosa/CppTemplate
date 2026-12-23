#pragma once

#include <array>
#include <cmath>

#include <raylib.h>
#include <raymath.h>
#include <rlgl.h>

#include "BothEyes.h"
#include "core/Assert.h"

// What the shaders for drawMotion() and sayNearness() are given, whichever graphics library they go through
namespace engine::bothEyes
{
    inline constexpr double NEAREST_SAID = 0.1; // In metres. Nearer things count as this near.

    // One over the distance to the nearest and furthest things that are drawn, and how many steps of opacity lie between
    [[nodiscard]] inline Vector3 findNearness()
    {
        const double furthest = rlGetCullDistanceFar();
        CORE_ASSERT(furthest > NEAREST_SAID);
        CORE_ASSERT(rlGetCullDistanceNear() > 0.0);
        return { (float)(1.0 / rlGetCullDistanceNear()), (float)(1.0 / furthest), (float)std::log(furthest / NEAREST_SAID) };
    }

    // Sends each value by its name, as so many items of 1 to 4 numbers, or 16 for a matrix
    template <typename Send>
    void sendMotion(const Motion& motion, Send send)
    {
        CORE_ASSERT(motion.size.width > 0 && motion.size.height > 0);
        CORE_ASSERT(motion.nearestSaid > 0.0);
        const auto sendMatrices = [&send](const char* pName, const Matrix* pMatrices, int count)
        {
            std::array<float16, 6> values{};
            CORE_ASSERT(count <= (int)values.size());
            for (int i = 0; i < count; i++)
            {
                values[(std::size_t)i] = MatrixToFloatV(pMatrices[i]);
            }
            send(pName, values[0].v, 16, count);
        };
        const auto sendEdges = [&send](const char* pName, const std::array<ViewEdges, 2>& edges)
        {
            const std::array<float, 8> values = { edges[0].left, edges[0].right, edges[0].down, edges[0].up,
                                                  edges[1].left, edges[1].right, edges[1].down, edges[1].up };
            CORE_ASSERT(edges[0].left < edges[0].right);
            send(pName, values.data(), 4, 2);
        };
        const std::array<float, 4> part = { motion.part.x, motion.part.y, motion.part.width, motion.part.height };
        const std::array<float, 2> quarterPixel = { 0.25f / (float)motion.size.width, 0.25f / (float)motion.size.height };
        const Vector3 nearness = findNearness();
        const float nearestSaid = (float)(1.0 / motion.nearestSaid);
        send("part", part.data(), 4, 1);
        send("quarterPixel", quarterPixel.data(), 2, 1);
        send("nearness", &nearness.x, 3, 1);
        send("nearestSaid", &nearestSaid, 1, 1);
        sendEdges("edges", motion.edges);
        sendEdges("oldEdges", motion.oldEdges);
        sendMatrices("worldMoves", motion.worldMoves.data(), (int)motion.worldMoves.size());
        sendMatrices("carriedMoves", motion.carriedMoves.data(), (int)motion.carriedMoves.size());
        sendMatrices("intoCarried", motion.intoCarried.data(), (int)motion.intoCarried.size());
        send("hands", &motion.hands[0].x, 4, (int)motion.hands.size());
        send("panel", &motion.panel.x, 2, 1);
        send("bar", &motion.bar.x, 4, 1);
        send("button", &motion.button.x, 3, 1);
    }
}
