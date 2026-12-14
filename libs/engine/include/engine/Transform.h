#pragma once

#include "Camera.h"
#include "Math.h"

namespace engine
{
    // Everything drawn until popTransform() is moved by the matrix first, in 2D and 3D alike. They can be nested, with
    // the inner one happening first.
    void pushTransform(const Matrix& matrix);
    void popTransform();

    // 2D drawing between these is seen through the camera
    void beginCamera2D(const Camera2D& camera);
    void endCamera2D();
}
