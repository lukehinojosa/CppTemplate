#include "engine/View.h"

#include <algorithm>
#include <cmath>

#include <raylib.h>
#include <raymath.h>
#include <rlgl.h>

#include "BothEyes.h"
#include "RaylibResources.h"
#include "core/Assert.h"

namespace engine
{
    namespace
    {
        // Matches raylib's BeginMode3D, so a view and a plain camera give the same picture
        Matrix projectionOf(const Camera3D& camera, double aspect)
        {
            CORE_ASSERT(aspect > 0.0);
            CORE_ASSERT(camera.fovy > 0.0f);
            const double nearPlane = rlGetCullDistanceNear();
            const double farPlane = rlGetCullDistanceFar();
            if (camera.projection == Projection::ORTHOGRAPHIC)
            {
                const double top = camera.fovy / 2.0;
                return MatrixOrtho(-top * aspect, top * aspect, -top, top, nearPlane, farPlane);
            }
            const double top = nearPlane * std::tan(camera.fovy * 0.5 * DEG2RAD);
            return MatrixFrustum(-top * aspect, top * aspect, -top, top, nearPlane, farPlane);
        }

        Vector2 targetSize(const View& view)
        {
            if (view.target.id == 0)
            {
                return { (float)GetRenderWidth(), (float)GetRenderHeight() };
            }
            return { (float)view.target.texture.width, (float)view.target.texture.height };
        }

        bool fillsTarget(const View& view)
        {
            const Vector2 size = targetSize(view);
            return view.area.x == 0.0f && view.area.y == 0.0f && view.area.width == size.x && view.area.height == size.y;
        }
    }

    View makeView(const Camera3D& camera, Rectangle area)
    {
        CORE_ASSERT(area.width >= 0.0f && area.height >= 0.0f);
        CORE_ASSERT(Vector3Distance(camera.position, camera.target) > 0.0f);
        View view;
        // Whole pixels, so neighbouring views meet without a gap
        view.area.x = std::round(area.x);
        view.area.y = std::round(area.y);
        view.area.width = std::max(1.0f, std::round(area.x + area.width) - view.area.x);
        view.area.height = std::max(1.0f, std::round(area.y + area.height) - view.area.y);
        view.view = GetCameraMatrix(camera);
        view.projection = projectionOf(camera, (double)(view.area.width / view.area.height));
        view.position = camera.position;
        view.head = view.position;
        return view;
    }

    View makeTextureView(const Camera3D& camera, const RenderTexture2D& target)
    {
        CORE_ASSERT(target.id != 0);
        CORE_ASSERT(target.texture.width > 0 && target.texture.height > 0);
        View view = makeView(camera, Rectangle{ 0.0f, 0.0f, (float)target.texture.width, (float)target.texture.height });
        view.target = target;
        return view;
    }

    View makeEyeView(Vector3 position, Quaternion orientation, const ViewEdges& edges, const RenderTexture2D& target,
                     Rectangle area)
    {
        CORE_ASSERT(edges.left < edges.right && edges.down < edges.up);
        CORE_ASSERT(area.width > 0.0f && area.height > 0.0f);
        const double nearPlane = rlGetCullDistanceNear();
        View view;
        view.target = target;
        view.area = area;
        view.view =
            MatrixInvert(MatrixMultiply(QuaternionToMatrix(orientation), MatrixTranslate(position.x, position.y, position.z)));
        view.projection = MatrixFrustum(edges.left * nearPlane, edges.right * nearPlane, edges.down * nearPlane, edges.up * nearPlane,
                                        nearPlane, rlGetCullDistanceFar());
        view.position = position;
        view.head = view.position;
        return view;
    }

    View moveView(const View& view, Rectangle window, const RenderTexture2D& target)
    {
        CORE_ASSERT(window.width > 0.0f && window.height > 0.0f);
        CORE_ASSERT(target.texture.width > 0 && target.texture.height > 0);
        const float across = (float)target.texture.width / window.width;
        const float down = (float)target.texture.height / window.height;
        View moved = view;
        moved.target = target;
        moved.area.x = std::round(view.area.x * across);
        moved.area.y = std::round(view.area.y * down);
        moved.area.width = std::max(1.0f, std::round((view.area.x + view.area.width) * across) - moved.area.x);
        moved.area.height = std::max(1.0f, std::round((view.area.y + view.area.height) * down) - moved.area.y);
        return moved;
    }

    bool isFlat(const View& view)
    {
        return view.projection.m15 != 0.0f;
    }

    Rectangle getWindowArea()
    {
        return { 0.0f, 0.0f, (float)GetRenderWidth(), (float)GetRenderHeight() };
    }

    void beginView(const View& view, Color background)
    {
        CORE_ASSERT(IsWindowReady());
        CORE_ASSERT(view.area.width > 0.0f && view.area.height > 0.0f);
        if (view.target.id != 0)
        {
            BeginTextureMode(view.target);
        }
        if (view.isBothEyes)
        {
            beginBothEyes();
        }
        rlDrawRenderBatchActive();
        if (fillsTarget(view) || view.isBothEyes)
        {
            ClearBackground(background); // Nothing else is in the eyes' target, and clearing part of it is slower
        }
        if (!fillsTarget(view))
        {
            const int x = (int)view.area.x;
            const int y = (int)view.area.y;
            const int width = (int)view.area.width;
            const int height = (int)view.area.height;
            if (!view.isBothEyes)
            {
                BeginScissorMode(x, y, width, height);
                ClearBackground(background);
                EndScissorMode();
            }
            // The GPU counts rows from the bottom
            rlViewport(x, (int)targetSize(view).y - y - height, width, height);
        }

        rlMatrixMode(RL_PROJECTION);
        rlPushMatrix();
        rlLoadIdentity();
        rlMultMatrixf(MatrixToFloatV(view.projection).v);
        rlMatrixMode(RL_MODELVIEW);
        rlLoadIdentity();
        rlMultMatrixf(MatrixToFloatV(view.view).v);
        rlEnableDepthTest();
    }

    void tintView(Color color)
    {
        CORE_ASSERT(IsWindowReady());
        rlDrawRenderBatchActive();
        rlDisableDepthTest();
        // Set outright, as pushing one of these leaves the camera's place in the other
        const Matrix projection = rlGetMatrixProjection();
        const Matrix modelview = rlGetMatrixModelview();
        rlSetMatrixProjection(MatrixIdentity());
        rlSetMatrixModelview(MatrixIdentity());
        // Past the edges, as a headset's eyes each see it from a little to the side
        constexpr float REACH = 4.0f;
        // Away from the nearest they can see, where it would be cut off
        constexpr float DEPTH = 0.0f;
        DrawTriangle3D({ -REACH, REACH, DEPTH }, { -REACH, -REACH, DEPTH }, { REACH, REACH, DEPTH }, color);
        DrawTriangle3D({ REACH, REACH, DEPTH }, { -REACH, -REACH, DEPTH }, { REACH, -REACH, DEPTH }, color);
        rlDrawRenderBatchActive();
        rlSetMatrixProjection(projection);
        rlSetMatrixModelview(modelview);
        rlEnableDepthTest();
    }

    void endView(const View& view)
    {
        CORE_ASSERT(IsWindowReady());
        EndMode3D();
        if (view.isBothEyes)
        {
            endBothEyes();
            bothEyes::endEyes();
        }
        if (!fillsTarget(view))
        {
            const Vector2 size = targetSize(view);
            rlViewport(0, 0, (int)size.x, (int)size.y);
        }
        if (view.target.id != 0)
        {
            EndTextureMode();
        }
    }
}
