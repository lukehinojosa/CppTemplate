#pragma once

#include <array>
#include <cstdint>

#include "ShaderText.h"
#include "renderer/Graphics.h"

namespace renderer
{
    // What the target being drawn to asks of a pipeline. The formats are the graphics library's own, 0 being none.
    struct TargetKind
    {
        std::uint32_t colorFormat = 0;
        std::uint32_t depthFormat = 0;
        std::uint8_t samples = 1;
        std::uint8_t isRightWayUp = 0; // Where the rest are stored upside down, as OpenGL's are
        std::uint8_t pictures = 1; // Drawn at once
        std::uint8_t hasDensity = 0; // Says itself how finely each part of it is drawn
    };

    // Everything that makes the card need another pipeline. Compared as bytes, so it has no gaps.
    struct PipelineKey
    {
        struct KeyInput
        {
            Element element{};
            std::uint8_t count = 0;
            std::uint16_t stride = 0;
            std::uint32_t isPerCopy = 0;
        };
        std::array<KeyInput, MAX_INPUTS> inputs{};
        std::uint32_t shader = 0;
        TargetKind target;
        std::uint8_t primitive = 0;
        std::uint8_t cull = 0;
        std::uint8_t isWireframe = 0;
        std::uint8_t testsDepth = 0;
        std::uint8_t writesDepth = 0;
        std::uint8_t isBlending = 0;
        std::uint8_t isAlwaysInFront = 0;
        std::uint8_t writesAlpha = 0;
        std::array<std::uint8_t, 6> blend{}; // In the order of Blend's parts
        std::uint8_t followsRays = 0;
        std::uint8_t unused = 0;
    };
    static_assert(sizeof(PipelineKey) == MAX_INPUTS * 8 + 4 + sizeof(TargetKind) + 16);

    [[nodiscard]] PipelineKey describePipeline(const DrawState& state, const Geometry& geometry, Primitive primitive, const ShaderText& shader, const TargetKind& target);
    [[nodiscard]] std::uint64_t hash(const PipelineKey& key);
    [[nodiscard]] bool isSame(const PipelineKey& a, const PipelineKey& b);
}
