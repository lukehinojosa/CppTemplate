#include "engine/InstancedMesh.h"

#include <cstddef>

#include <raymath.h>
#include <rlgl.h>

#include "engine/Lighting.h"

namespace engine
{
    void InstancedMesh::load(Mesh mesh, const Lighting& lighting)
    {
        unload();
        mMesh = mesh;
        mShader = lighting.getInstancedShader();
    }

    void InstancedMesh::unload()
    {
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
        mBuffer = 0;
        mCount = 0;
    }

    void InstancedMesh::setCopies(const std::vector<Copy>& copies)
    {
        if (mBuffer != 0)
        {
            rlUnloadVertexBuffer(mBuffer);
            mBuffer = 0;
        }
        mCount = 0;
        const int location = mShader.id != 0 ? GetShaderLocationAttrib(mShader, "instanceTransform") : -1;
        if (copies.empty() || location < 0 || mMesh.vaoId == 0)
        {
            return;
        }

        std::vector<float> data;
        data.reserve(copies.size() * 16);
        for (const Copy& copy : copies)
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

        // The mesh's vertex array remembers this buffer, moving on one transform per copy
        rlEnableVertexArray(mMesh.vaoId);
        rlEnableVertexBuffer(mBuffer);
        for (int column = 0; column < 4; column++)
        {
            const unsigned int attribute = (unsigned int)(location + column);
            rlEnableVertexAttribute(attribute);
            rlSetVertexAttribute(attribute, 4, RL_FLOAT, false, 16 * (int)sizeof(float), column * 4 * (int)sizeof(float));
            rlSetVertexAttributeDivisor(attribute, 1);
        }
        rlDisableVertexBuffer();
        rlDisableVertexArray();
        mCount = (int)copies.size();
    }

    void InstancedMesh::draw() const
    {
        if (mCount == 0)
        {
            return;
        }
        rlDrawRenderBatchActive();
        const Matrix view = MatrixMultiply(rlGetMatrixTransform(), rlGetMatrixModelview());
        const float white[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
        const int slot = 0;
        SetShaderValueMatrix(mShader, GetShaderLocation(mShader, "mvp"), MatrixMultiply(view, rlGetMatrixProjection()));
        SetShaderValueMatrix(mShader, GetShaderLocation(mShader, "matModel"), rlGetMatrixTransform());
        SetShaderValue(mShader, GetShaderLocation(mShader, "colDiffuse"), white, SHADER_UNIFORM_VEC4);
        SetShaderValue(mShader, GetShaderLocation(mShader, "texture0"), &slot, SHADER_UNIFORM_INT);

        rlEnableShader(mShader.id);
        rlActiveTextureSlot(slot);
        rlEnableTexture(rlGetTextureIdDefault());
        if (rlEnableVertexArray(mMesh.vaoId))
        {
            if (mMesh.indices != nullptr)
            {
                rlDrawVertexArrayElementsInstanced(0, mMesh.triangleCount * 3, nullptr, mCount);
            }
            else
            {
                rlDrawVertexArrayInstanced(0, mMesh.vertexCount, mCount);
            }
        }
        rlDisableVertexArray();
        rlDisableTexture();
        rlDisableShader();
    }
}
