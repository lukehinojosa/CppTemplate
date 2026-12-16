#pragma once

#include <array>
#include <cstddef>

#include "engine/Camera.h"
#include "engine/Math.h"

// Six pictures that together see every way from a place, for shadows and reflections
namespace engine::six
{
    inline constexpr std::size_t COUNT = 6;
    inline constexpr int ACROSS = 3; // How they're laid out, with two rows
    inline constexpr float REACH = 1.03f; // A little over a quarter turn, so the edges have something to blend with

    // In the order that findInSix in six.hlsli has them
    Camera3D makeCamera(Vector3 place, std::size_t face);
}
