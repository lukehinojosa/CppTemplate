#include "engine/DrawUtils.h"

#include <raylib.h>
#include <raymath.h>

#include "core/Assert.h"

namespace engine
{
    namespace
    {
        // A triangle corner of the mesh, counting through all of them in order, once moved into place
        Vector3 cornerOf(const Mesh& mesh, int corner, const Matrix& transform)
        {
            const int vertex = mesh.indices != nullptr ? mesh.indices[corner] : corner;
            if (!CORE_ASSERT(vertex >= 0) || !CORE_ASSERT(vertex < mesh.vertexCount))
            {
                return {};
            }
            const Vector3 local = { mesh.vertices[vertex * 3], mesh.vertices[vertex * 3 + 1], mesh.vertices[vertex * 3 + 2] };
            return Vector3Transform(local, transform);
        }
    }

    void drawMeshWires(const Mesh& mesh, const Matrix& transform, Color color)
    {
        if (!CORE_ASSERT(mesh.vertexCount >= 0) || !CORE_ASSERT(mesh.triangleCount >= 0))
        {
            return;
        }

        // Meshes freed from memory after upload have nothing left to read
        if (mesh.vertices == nullptr)
        {
            return;
        }
        const int cornerCount = mesh.indices != nullptr ? mesh.triangleCount * 3 : mesh.vertexCount;
        for (int i = 0; i + 2 < cornerCount; i += 3)
        {
            const Vector3 a = cornerOf(mesh, i, transform);
            const Vector3 b = cornerOf(mesh, i + 1, transform);
            const Vector3 c = cornerOf(mesh, i + 2, transform);
            DrawLine3D(a, b, color);
            DrawLine3D(b, c, color);
            DrawLine3D(c, a, color);
        }
    }

    void drawModelWiresEx(const Model& model, Vector3 position, Vector3 rotationAxis, float rotationAngle, Vector3 scale, Color color)
    {
        if (!CORE_ASSERT(model.meshCount >= 0) || !CORE_ASSERT(model.meshes != nullptr || model.meshCount == 0))
        {
            return;
        }
        // Placed the same way raylib's DrawModelEx places a model
        const Matrix scaling = MatrixScale(scale.x, scale.y, scale.z);
        const Matrix rotation = MatrixRotate(rotationAxis, rotationAngle * DEG2RAD);
        const Matrix translation = MatrixTranslate(position.x, position.y, position.z);
        const Matrix placement = MatrixMultiply(MatrixMultiply(scaling, rotation), translation);
        const Matrix transform = MatrixMultiply(model.transform, placement);
        for (int i = 0; i < model.meshCount; i++)
        {
            drawMeshWires(model.meshes[i], transform, color);
        }
    }

    void drawModelWires(const Model& model, Vector3 position, float scale, Color color)
    {
        drawModelWiresEx(model, position, { 0.0f, 1.0f, 0.0f }, 0.0f, { scale, scale, scale }, color);
    }
}
