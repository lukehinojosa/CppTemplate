#include "engine/InstancedMesh.h"

#include <algorithm>
#include <cmath>

#include <raylib.h>
#include <raymath.h>
#include <rlgl.h>

#include "engine/Frustum.h"
#include "engine/Lighting.h"
#include "core/Assert.h"

namespace engine
{
    namespace
    {
        constexpr std::size_t MOST_COPIES = 10000000; // Their sizes in bytes still fit an int
        constexpr std::size_t GROUP_SIZE = 48;

        Vector3 placeOf(const Matrix& transform)
        {
            return { transform.m12, transform.m13, transform.m14 };
        }

        float biggestScaleOf(const Matrix& m)
        {
            const float across = Vector3Length({ m.m0, m.m1, m.m2 });
            const float up = Vector3Length({ m.m4, m.m5, m.m6 });
            const float along = Vector3Length({ m.m8, m.m9, m.m10 });
            CORE_ASSERT(std::isfinite(across + up + along));
            return std::max({ across, up, along });
        }

        // The furthest any of the mesh is from its own middle
        float reachOf(const Mesh& mesh)
        {
            CORE_ASSERT(mesh.vertices != nullptr);
            const BoundingBox box = GetMeshBoundingBox(mesh);
            const float reach = Vector3Length({ std::max(-box.min.x, box.max.x), std::max(-box.min.y, box.max.y),
                                                std::max(-box.min.z, box.max.z) });
            CORE_ASSERT(std::isfinite(reach));
            return reach;
        }

        // Cuts the ground into strips, then each strip into groups
        void sortByPlace(std::vector<InstancedMesh::Copy>& copies)
        {
            CORE_ASSERT(!copies.empty());
            using Copy = InstancedMesh::Copy;
            std::sort(copies.begin(), copies.end(), [](const Copy& a, const Copy& b) { return a.transform.m14 < b.transform.m14; });
            const std::size_t groups = (copies.size() + GROUP_SIZE - 1) / GROUP_SIZE;
            const std::size_t strip = GROUP_SIZE * (std::size_t)std::ceil(std::sqrt((double)groups));
            CORE_ASSERT(strip > 0);
            for (std::size_t i = 0; i < copies.size(); i += strip)
            {
                std::sort(copies.begin() + (std::ptrdiff_t)i, copies.begin() + (std::ptrdiff_t)std::min(i + strip, copies.size()),
                          [](const Copy& a, const Copy& b) { return a.transform.m12 < b.transform.m12; });
            }
        }
    }

    void InstancedMesh::load(Mesh mesh, const Lighting& lighting)
    {
        CORE_ASSERT(mesh.vertexCount > 0);
        CORE_ASSERT(mesh.vaoId != 0);
        unload();
        mMesh = mesh;
        mShader = lighting.getInstancedShader();
    }

    void InstancedMesh::unload()
    {
        CORE_ASSERT(mCount == 0 || mBuffer != 0);
        if (mBuffer != 0)
        {
            rlUnloadVertexBuffer(mBuffer);
        }
        if (mMesh.vaoId != 0)
        {
            UnloadMesh(mMesh);
        }
        mMesh = Mesh{};
        mShader = Shader{};
        mGroups.clear();
        mBuffer = 0;
        mLocation = -1;
        mCount = 0;
    }

    InstancedMesh::Group InstancedMesh::makeGroup(const std::vector<Copy>& copies, std::size_t first, std::size_t count,
                                                  float meshReach) const
    {
        CORE_ASSERT(count > 0);
        CORE_ASSERT(first + count <= copies.size());
        Vector3 lowest = placeOf(copies[first].transform);
        Vector3 highest = lowest;
        for (std::size_t i = first; i < first + count; i++)
        {
            lowest = Vector3Min(lowest, placeOf(copies[i].transform));
            highest = Vector3Max(highest, placeOf(copies[i].transform));
        }
        Group group{ (int)first, (int)count, Vector3Scale(Vector3Add(lowest, highest), 0.5f), 0.0f };
        for (std::size_t i = first; i < first + count; i++)
        {
            const Matrix& transform = copies[i].transform;
            const float reach = Vector3Distance(group.center, placeOf(transform)) + meshReach * biggestScaleOf(transform);
            group.radius = std::max(group.radius, reach);
        }
        return group;
    }

    void InstancedMesh::setCopies(const std::vector<Copy>& copies)
    {
        if (!CORE_ASSERT(copies.size() <= MOST_COPIES))
        {
            return;
        }
        if (mBuffer != 0)
        {
            rlUnloadVertexBuffer(mBuffer);
            mBuffer = 0;
        }
        mCount = 0;
        mGroups.clear();
        mLocation = mShader.id != 0 ? GetShaderLocationAttrib(mShader, "instanceTransform") : -1;
        if (copies.empty() || mLocation < 0 || mMesh.vaoId == 0)
        {
            return;
        }

        std::vector<Copy> sorted = copies;
        sortByPlace(sorted);
        const float meshReach = reachOf(mMesh);
        for (std::size_t i = 0; i < sorted.size(); i += GROUP_SIZE)
        {
            mGroups.push_back(makeGroup(sorted, i, std::min(GROUP_SIZE, sorted.size() - i), meshReach));
        }

        std::vector<float> data;
        data.reserve(copies.size() * 16);
        for (const Copy& copy : sorted)
        {
            // A transform's last row never changes, so the colour travels there and the shader puts the row back
            Matrix packed = copy.transform;
            packed.m3 = (float)copy.color.r / 255.0f;
            packed.m7 = (float)copy.color.g / 255.0f;
            packed.m11 = (float)copy.color.b / 255.0f;
            const float16 values = MatrixToFloatV(packed);
            data.insert(data.end(), values.v, values.v + 16);
        }
        mBuffer = rlLoadVertexBuffer(data.data(), (int)(data.size() * sizeof(float)), false);
        mCount = (int)copies.size();
    }

    void InstancedMesh::connectCopies(int first) const
    {
        CORE_ASSERT(mBuffer != 0);
        CORE_ASSERT(mLocation >= 0 && first >= 0);
        constexpr int COPY_SIZE = 16 * (int)sizeof(float);
        rlEnableVertexBuffer(mBuffer);
        for (int column = 0; column < 4; column++)
        {
            const unsigned int attribute = (unsigned int)(mLocation + column);
            rlEnableVertexAttribute(attribute);
            rlSetVertexAttribute(attribute, 4, RL_FLOAT, false, COPY_SIZE, first * COPY_SIZE + column * 4 * (int)sizeof(float));
            rlSetVertexAttributeDivisor(attribute, 1);
        }
        rlDisableVertexBuffer();
    }

    void InstancedMesh::drawCopies(int first, int count) const
    {
        CORE_ASSERT(first >= 0 && count >= 0);
        CORE_ASSERT(first + count <= mCount);
        if (count == 0)
        {
            return;
        }
        connectCopies(first);
        if (mMesh.indices != nullptr)
        {
            rlDrawVertexArrayElementsInstanced(0, mMesh.triangleCount * 3, nullptr, count);
        }
        else
        {
            rlDrawVertexArrayInstanced(0, mMesh.vertexCount, count);
        }
    }

    void InstancedMesh::draw() const
    {
        if (!CORE_ASSERT(mCount >= 0) || !CORE_ASSERT(mCount == 0 || mBuffer != 0))
        {
            return;
        }
        if (mCount == 0)
        {
            return;
        }
        rlDrawRenderBatchActive();
        const Matrix view = MatrixMultiply(rlGetMatrixTransform(), rlGetMatrixModelview());
        const float white[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
        const int slot = 0;
        const Matrix toPicture = MatrixMultiply(view, rlGetMatrixProjection());
        SetShaderValueMatrix(mShader, GetShaderLocation(mShader, "mvp"), toPicture);
        SetShaderValueMatrix(mShader, GetShaderLocation(mShader, "matModel"), rlGetMatrixTransform());
        SetShaderValue(mShader, GetShaderLocation(mShader, "colDiffuse"), white, SHADER_UNIFORM_VEC4);
        SetShaderValue(mShader, GetShaderLocation(mShader, "texture0"), &slot, SHADER_UNIFORM_INT);

        rlEnableShader(mShader.id);
        rlActiveTextureSlot(slot);
        rlEnableTexture(rlGetTextureIdDefault());
        if (rlEnableVertexArray(mMesh.vaoId))
        {
            // Groups in sight that follow each other are drawn together
            const Frustum frustum(toPicture);
            int first = 0;
            int count = 0;
            for (const Group& group : mGroups)
            {
                if (frustum.canSee(group.center, group.radius))
                {
                    first = count == 0 ? group.first : first;
                    count += group.count;
                }
                else
                {
                    drawCopies(first, count);
                    count = 0;
                }
            }
            drawCopies(first, count);
        }
        rlDisableVertexArray();
        rlDisableTexture();
        rlDisableShader();
    }
}
