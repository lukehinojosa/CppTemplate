#pragma once

#include "Math.h"

namespace engine
{
    enum class Projection : int
    {
        PERSPECTIVE,
        ORTHOGRAPHIC // Nothing looks smaller with distance, as on a map
    };

    // Plain so raylib can share it; see Math.h
    struct Camera3D
    {
        Vector3 position;
        Vector3 target; // What it looks at
        Vector3 up;
        float fovy; // Degrees from top to bottom, or the height it sees when orthographic
        Projection projection;
    };

    struct Camera2D
    {
        Vector2 offset; // Where the target sits on the screen
        Vector2 target;
        float rotation; // Degrees
        float zoom; // 1 is life size
    };
}
