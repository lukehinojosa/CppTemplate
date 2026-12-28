#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <span>

#include "Graphics.h"

// Following rays of light through everything solid, which newer graphics cards have parts for. Only straight through
// Vulkan so far; everywhere else hasRays() is false and the rest does nothing.
//
// A shader that does it has a version without as well, which is used while there's no scene or DrawState::followsRays is off.
namespace renderer
{
    inline constexpr std::size_t MOST_RAY_PICTURES = 512; // Different textures in a scene. Solids past that are left plain.

    [[nodiscard]] bool hasRays();

    // Triangles for rays to meet. The geometry has raylib's inputs, so places come first, then texture places, normals and
    // colours, with baked places sixth. Its buffers have to outlive the shape. Gives 0 when it can't.
    [[nodiscard]] unsigned int makeRayShape(const Geometry& geometry, const Draw& what, bool isMoving);
    void freeRayShape(unsigned int shape);
    // After the places in its buffer have changed, which only suits one made as moving
    void updateRayShape(unsigned int shape);
    // The one for what raylib calls a vertex array, made the first time. It's freed along with it.
    [[nodiscard]] unsigned int findRayShape(unsigned int vertexArray, std::uint32_t vertices, std::uint32_t indices, bool isMoving);

    // One thing in the scene
    struct RaySolid
    {
        std::array<float, 12> place{}; // Three rows, from its own space to the world
        unsigned int shape = 0;
        std::uint32_t marks = 0; // Whatever the shaders make of it
        std::uint8_t groups = 0xff; // A ray only meets what shares a bit with it
        bool hasHoles = false; // Its texture says where
        std::array<unsigned int, 5> textures{}; // Its colour, roughness, metalness, glow and bumps, 0 being none
        std::array<float, 4> color = { 1.0f, 1.0f, 1.0f, 1.0f };
        std::array<float, 4> numbers{}; // Whatever the shaders make of these too
        std::array<float, 4> glow{};
    };
    // Everything rays can meet in what's drawn from now on
    void setRayScene(std::span<const RaySolid> solids);
    // Shared buffers for shaders that follow rays, even those that draw, which can't be given any otherwise. See rays.hlsli.
    inline constexpr std::size_t MOST_RAY_BUFFERS = 2;
    void setRayBuffers(std::span<const unsigned int> buffers);
}
