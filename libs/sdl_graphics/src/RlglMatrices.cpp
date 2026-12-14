#include "Rlgl.h"

#include <raymath.h>

#include <core/Assert.h>

using namespace sdl_graphics::rlgl;

namespace
{
    double nearPlane = RL_CULL_DISTANCE_NEAR;
    double farPlane = RL_CULL_DISTANCE_FAR;

    Matrix& current()
    {
        Matrices& matrices = state().matrices;
        if (matrices.mode == RL_PROJECTION)
        {
            return matrices.projection;
        }
        return matrices.isChangingTransform ? matrices.transform : matrices.modelview;
    }

    // Before whatever is already being done
    void multiply(const Matrix& matrix)
    {
        current() = MatrixMultiply(matrix, current());
    }
}

namespace sdl_graphics::rlgl
{
    std::array<float, 16> toFloats(const Matrix& matrix)
    {
        return { matrix.m0, matrix.m1, matrix.m2,  matrix.m3,  matrix.m4,  matrix.m5,  matrix.m6,  matrix.m7,
                 matrix.m8, matrix.m9, matrix.m10, matrix.m11, matrix.m12, matrix.m13, matrix.m14, matrix.m15 };
    }
}

extern "C"
{
    void rlMatrixMode(int mode)
    {
        CORE_ASSERT(mode == RL_PROJECTION || mode == RL_MODELVIEW);
        state().matrices.mode = mode;
        state().matrices.isChangingTransform = false;
    }

    void rlPushMatrix(void)
    {
        Matrices& matrices = state().matrices;
        if (!CORE_ASSERT(matrices.stackSize < MATRIX_STACK_SIZE))
        {
            return;
        }
        if (matrices.mode == RL_MODELVIEW)
        {
            matrices.usesTransform = true;
            matrices.isChangingTransform = true;
        }
        matrices.stack[matrices.stackSize] = current();
        matrices.stackSize++;
        CORE_ASSERT(matrices.stackSize > 0);
    }

    void rlPopMatrix(void)
    {
        Matrices& matrices = state().matrices;
        if (matrices.stackSize > 0)
        {
            matrices.stackSize--;
            current() = matrices.stack[matrices.stackSize];
        }
        CORE_ASSERT(matrices.stackSize < MATRIX_STACK_SIZE);
        if (matrices.stackSize == 0 && matrices.mode == RL_MODELVIEW)
        {
            matrices.usesTransform = false;
            matrices.isChangingTransform = false;
        }
    }

    void rlLoadIdentity(void)
    {
        current() = MatrixIdentity();
    }

    void rlTranslatef(float x, float y, float z)
    {
        multiply(MatrixTranslate(x, y, z));
    }

    void rlRotatef(float angle, float x, float y, float z)
    {
        multiply(MatrixRotate({ x, y, z }, angle * DEG2RAD));
    }

    void rlScalef(float x, float y, float z)
    {
        multiply(MatrixScale(x, y, z));
    }

    void rlMultMatrixf(const float* matf)
    {
        if (CORE_ASSERT(matf != nullptr))
        {
            multiply({ matf[0], matf[4], matf[8], matf[12], matf[1], matf[5], matf[9], matf[13],
                       matf[2], matf[6], matf[10], matf[14], matf[3], matf[7], matf[11], matf[15] });
        }
    }

    void rlFrustum(double left, double right, double bottom, double top, double znear, double zfar)
    {
        CORE_ASSERT(zfar > znear);
        current() = MatrixMultiply(current(), MatrixFrustum(left, right, bottom, top, znear, zfar));
    }

    void rlOrtho(double left, double right, double bottom, double top, double znear, double zfar)
    {
        CORE_ASSERT(zfar > znear);
        current() = MatrixMultiply(current(), MatrixOrtho(left, right, bottom, top, znear, zfar));
    }

    void rlSetClipPlanes(double nearDistance, double farDistance)
    {
        CORE_ASSERT(farDistance > nearDistance);
        nearPlane = nearDistance;
        farPlane = farDistance;
    }

    double rlGetCullDistanceNear(void)
    {
        return nearPlane;
    }

    double rlGetCullDistanceFar(void)
    {
        return farPlane;
    }

    Matrix rlGetMatrixModelview(void)
    {
        return state().matrices.modelview;
    }

    Matrix rlGetMatrixProjection(void)
    {
        return state().matrices.projection;
    }

    Matrix rlGetMatrixTransform(void)
    {
        return state().matrices.transform;
    }

    void rlSetMatrixModelview(Matrix view)
    {
        state().matrices.modelview = view;
    }

    void rlSetMatrixProjection(Matrix proj)
    {
        state().matrices.projection = proj;
    }

    // The two eyes of raylib's pretend headset
    Matrix rlGetMatrixProjectionStereo(int eye)
    {
        CORE_ASSERT(eye == 0 || eye == 1);
        return state().matrices.eyeProjections[eye == 0 ? 0 : 1];
    }

    Matrix rlGetMatrixViewOffsetStereo(int eye)
    {
        CORE_ASSERT(eye == 0 || eye == 1);
        return state().matrices.eyeOffsets[eye == 0 ? 0 : 1];
    }

    void rlSetMatrixProjectionStereo(Matrix right, Matrix left)
    {
        state().matrices.eyeProjections = { right, left };
    }

    void rlSetMatrixViewOffsetStereo(Matrix right, Matrix left)
    {
        state().matrices.eyeOffsets = { right, left };
    }

    void rlEnableStereoRender(void)
    {
        state().matrices.hasEyes = true;
    }

    void rlDisableStereoRender(void)
    {
        state().matrices.hasEyes = false;
    }

    bool rlIsStereoRenderEnabled(void)
    {
        return state().matrices.hasEyes;
    }
}
