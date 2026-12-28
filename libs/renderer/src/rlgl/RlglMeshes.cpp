#include "Rlgl.h"
#include "renderer/Rays.h"

#include <algorithm>

#include <core/Assert.h>

#include "shaders/shape.frag.h"
#include "shaders/shape.vert.h"

using namespace renderer;
using namespace renderer::rlgl;

namespace
{
    constexpr std::size_t INDEX_SIZE = 2; // raylib's meshes have no other kind

    VertexArray& currentArray()
    {
        return state().vertexArrays[state().vertexArray];
    }

    bool isInput(std::size_t index)
    {
        return CORE_ASSERT(index < MAX_INPUTS);
    }

    Geometry describeArray(const VertexArray& array)
    {
        Geometry geometry;
        geometry.indices = array.indices;
        for (std::size_t i = 0; i < MAX_INPUTS; i++)
        {
            if (array.isEnabled[i])
            {
                geometry.inputs[i] = array.inputs[i];
            }
        }
        return geometry;
    }

    void drawArray(IndexSize indexSize, std::size_t first, int count, int copies)
    {
        const VertexArray& array = currentArray();
        if (!CORE_ASSERT(count >= 0 && copies >= 0) || !CORE_ASSERT(indexSize == IndexSize::NONE || array.indices != 0))
        {
            return;
        }
        draw(describeArray(array), { Primitive::TRIANGLES, indexSize, (std::uint32_t)first, (std::uint32_t)count, (std::uint32_t)copies });
    }

    std::size_t getUniformSize(int type)
    {
        constexpr std::array<std::size_t, RL_SHADER_UNIFORM_SAMPLER2D + 1> SIZES = { 4, 8, 12, 16, 4, 8, 12, 16, 4, 8, 12, 16, 4 };
        return CORE_ASSERT(type >= 0 && type < (int)SIZES.size()) ? SIZES[(std::size_t)type] : 0;
    }
}

unsigned int renderer::findRayShape(unsigned int vertexArray, std::uint32_t vertices, std::uint32_t indices, bool isMoving)
{
    const auto it = state().vertexArrays.find(vertexArray);
    if (!hasRays() || !CORE_ASSERT(it != state().vertexArrays.end()) || !CORE_ASSERT(vertices > 0))
    {
        return 0;
    }
    VertexArray& array = it->second;
    if (array.rayShape == 0)
    {
        const bool isIndexed = array.indices != 0 && indices > 0;
        const Draw what = { Primitive::TRIANGLES, isIndexed ? IndexSize::TWO_BYTES : IndexSize::NONE, 0, isIndexed ? indices : vertices };
        array.rayShape = makeRayShape(describeArray(array), what, isMoving);
    }
    return array.rayShape;
}

void renderer::drawCounted(unsigned int vertexArray, unsigned int counts, std::size_t offset)
{
    const auto it = state().vertexArrays.find(vertexArray);
    if (!CORE_ASSERT(it != state().vertexArrays.end()) || !CORE_ASSERT(counts != 0))
    {
        return;
    }
    Draw what;
    what.count = 1; // Whatever isn't 0, as the buffer says
    what.counts = counts;
    what.countsOffset = offset;
    draw(describeArray(it->second), what);
}

extern "C"
{
    unsigned int rlLoadVertexArray(void)
    {
        State& now = state();
        now.lastVertexArray++;
        now.vertexArrays[now.lastVertexArray] = {};
        return now.lastVertexArray;
    }

    void rlUnloadVertexArray(unsigned int vaoId)
    {
        freeRayShape(state().vertexArrays[vaoId].rayShape);
        state().vertexArrays.erase(vaoId);
        state().vertexArray = 0;
    }

    bool rlEnableVertexArray(unsigned int vaoId)
    {
        state().vertexArray = vaoId;
        return true;
    }

    void rlDisableVertexArray(void)
    {
        state().vertexArray = 0;
    }

    unsigned int rlLoadVertexBuffer(const void* buffer, int size, bool)
    {
        state().vertexBuffer = makeBuffer(BufferUse::VERTICES, buffer, (std::size_t)size);
        return state().vertexBuffer;
    }

    unsigned int rlLoadVertexBufferElement(const void* buffer, int size, bool)
    {
        currentArray().indices = makeBuffer(BufferUse::INDICES, buffer, (std::size_t)size);
        return currentArray().indices;
    }

    void rlUnloadVertexBuffer(unsigned int vboId)
    {
        freeBuffer(vboId);
    }

    void rlUpdateVertexBuffer(unsigned int bufferId, const void* data, int dataSize, int offset)
    {
        if (CORE_ASSERT(dataSize >= 0 && offset >= 0))
        {
            updateBuffer(bufferId, data, (std::size_t)dataSize, (std::size_t)offset);
        }
    }

    void rlUpdateVertexBufferElements(unsigned int id, const void* data, int dataSize, int offset)
    {
        rlUpdateVertexBuffer(id, data, dataSize, offset);
    }

    void rlEnableVertexBuffer(unsigned int id)
    {
        state().vertexBuffer = id;
    }

    void rlDisableVertexBuffer(void)
    {
        state().vertexBuffer = 0;
    }

    void rlEnableVertexBufferElement(unsigned int id)
    {
        currentArray().indices = id;
    }

    void rlDisableVertexBufferElement(void)
    {
        currentArray().indices = 0;
    }

    void rlEnableVertexAttribute(unsigned int index)
    {
        if (isInput(index))
        {
            currentArray().isEnabled[index] = true;
        }
    }

    void rlDisableVertexAttribute(unsigned int index)
    {
        if (isInput(index))
        {
            currentArray().isEnabled[index] = false;
        }
    }

    void rlSetVertexAttribute(unsigned int index, int compSize, int type, bool normalized, int stride, int offset)
    {
        CORE_ASSERT(type == RL_FLOAT || type == RL_UNSIGNED_BYTE);
        if (!isInput(index) || !CORE_ASSERT(compSize >= 1 && compSize <= 4))
        {
            return;
        }
        const int tight = compSize * (type == RL_FLOAT ? (int)sizeof(float) : 1);
        Input& input = currentArray().inputs[index];
        input.element = type == RL_FLOAT ? Element::FLOAT : normalized ? Element::UBYTE_NORMALIZED : Element::UBYTE;
        input.count = (std::uint8_t)compSize;
        input.stride = (std::uint16_t)(stride != 0 ? stride : tight);
        input.buffer = state().vertexBuffer;
        input.offset = (std::size_t)offset;
    }

    void rlSetVertexAttributeDivisor(unsigned int index, int divisor)
    {
        CORE_ASSERT(divisor == 0 || divisor == 1);
        if (isInput(index))
        {
            currentArray().inputs[index].isPerCopy = divisor != 0;
        }
    }

    void rlSetVertexAttributeDefault(int locIndex, const void* value, int, int count)
    {
        if (locIndex < 0 || !CORE_ASSERT(value != nullptr && count >= 1 && count <= 4))
        {
            return;
        }
        CORE_ASSERT(locIndex < (int)MAX_INPUTS);
        Color filled = { 0.0f, 0.0f, 0.0f, 1.0f };
        std::copy_n((const float*)value, count, filled.begin());
        setConstantInput((std::size_t)locIndex, filled);
    }

    void rlDrawVertexArray(int offset, int count)
    {
        drawArray(IndexSize::NONE, (std::size_t)offset, count, 1);
    }

    void rlDrawVertexArrayInstanced(int offset, int count, int instances)
    {
        drawArray(IndexSize::NONE, (std::size_t)offset, count, instances);
    }

    // As in OpenGL, the pointer is really how far into the buffer to start
    void rlDrawVertexArrayElementsInstanced(int offset, int count, const void* buffer, int instances)
    {
        drawArray(IndexSize::TWO_BYTES, (std::size_t)offset + (std::size_t)buffer / INDEX_SIZE, count, instances);
    }

    void rlDrawVertexArrayElements(int offset, int count, const void* buffer)
    {
        rlDrawVertexArrayElementsInstanced(offset, count, buffer, 1);
    }

    unsigned int rlLoadShaderProgram(const char* vsCode, const char* fsCode)
    {
        return makeShader(vsCode != nullptr ? vsCode : shaders::SHAPE_VERT, fsCode != nullptr ? fsCode : shaders::SHAPE_FRAG);
    }

    void rlUnloadShaderProgram(unsigned int id)
    {
        freeShader(id);
    }

    void rlEnableShader(unsigned int id)
    {
        getState().shader = id;
    }

    void rlDisableShader(void)
    {
        getState().shader = 0;
    }

    int rlGetLocationUniform(unsigned int id, const char* uniformName)
    {
        return findUniform(id, uniformName);
    }

    int rlGetLocationAttrib(unsigned int id, const char* attribName)
    {
        return findInput(id, attribName);
    }

    void rlSetUniform(int locIndex, const void* value, int uniformType, int count)
    {
        setUniform(getState().shader, locIndex, value, getUniformSize(uniformType), count);
    }

    void rlSetUniformMatrix(int locIndex, Matrix mat)
    {
        const std::array<float, 16> values = toFloats(mat);
        setUniform(getState().shader, locIndex, values.data(), sizeof(values), 1);
    }

    void rlSetUniformMatrices(int locIndex, const Matrix* mat, int count)
    {
        if (!CORE_ASSERT(mat != nullptr && count >= 0))
        {
            return;
        }
        std::vector<std::array<float, 16>> values((std::size_t)count);
        std::transform(mat, mat + count, values.begin(), toFloats);
        setUniform(getState().shader, locIndex, values.data(), sizeof(values[0]), count);
    }

    // For the shapes that come next. They're drawn later, so the texture is only noted down.
    void rlSetUniformSampler(int locIndex, unsigned int textureId)
    {
        CORE_ASSERT(textureId != 0);
        std::array<unsigned int, MAX_EXTRA_TEXTURES>& extras = state().batch.extraTextures;
        auto it = std::find(extras.begin(), extras.end(), textureId);
        it = it != extras.end() ? it : std::find(extras.begin(), extras.end(), 0u);
        if (!CORE_ASSERT(it != extras.end()))
        {
            return;
        }
        *it = textureId;
        const int place = 1 + (int)(it - extras.begin());
        setUniform(getState().shader, locIndex, &place, sizeof(place), 1);
    }
}
