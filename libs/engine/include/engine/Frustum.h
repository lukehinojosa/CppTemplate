#pragma once

#include <array>

#include <raylib.h>

namespace engine
{
    // The space a view can see, for skipping what isn't in it
    class Frustum
    {
    public:
        // Takes a view's matrix multiplied by its projection, and answers for the space the view matrix starts from
        explicit Frustum(const Matrix& viewProjection);

        // False only when no part of the ball can be seen; one just outside a corner may still count as seen
        [[nodiscard]] bool canSee(Vector3 center, float radius) const;

    private:
        std::array<Vector4, 6> mSides{}; // Each faces inwards
    };
}
