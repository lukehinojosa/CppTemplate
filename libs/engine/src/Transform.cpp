#include "engine/Transform.h"

#include <raylib.h>
#include <raymath.h>
#include <rlgl.h>

#include <core/Assert.h>

namespace engine
{
    void pushTransform(const Matrix& matrix)
    {
        rlPushMatrix();
        rlMultMatrixf(MatrixToFloatV(matrix).v);
    }

    void popTransform()
    {
        rlPopMatrix();
    }

    void beginCamera2D(const Camera2D& camera)
    {
        CORE_ASSERT(camera.zoom > 0.0f);
        BeginMode2D(camera);
    }

    void endCamera2D()
    {
        EndMode2D();
    }
}
