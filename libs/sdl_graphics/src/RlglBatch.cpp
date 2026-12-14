#include "Rlgl.h"

#include <algorithm>
#include <cstring>

#include <raymath.h>

#include <core/Assert.h>

using namespace sdl_graphics;
using namespace sdl_graphics::rlgl;

namespace
{
    constexpr float DEPTH_STEP = 1.0f / 20000.0f;
    constexpr float MOST_COLOR = 255.0f;

    BatchDraw& currentDraw()
    {
        Batch& batch = state().batch;
        CORE_ASSERT(!batch.draws.empty());
        return batch.draws.back();
    }

    // Draws what there is, then goes on with the same kind of shape
    void makeRoom()
    {
        const BatchDraw before = currentDraw();
        drawBatch();
        currentDraw().mode = before.mode;
        currentDraw().texture = before.texture;
        CORE_ASSERT(currentDraw().count == 0);
    }

    void startDraw()
    {
        Batch& batch = state().batch;
        if (currentDraw().count > 0)
        {
            const int mode = currentDraw().mode;
            batch.draws.push_back({ mode, state().whiteTexture, 0 });
        }
        if (batch.draws.size() >= MAX_BATCH_DRAWS)
        {
            makeRoom();
        }
        CORE_ASSERT(currentDraw().count == 0);
    }

    void setMatrix(int location, const Matrix& matrix)
    {
        const Batch& batch = state().batch;
        CORE_ASSERT(location >= 0 && location < (int)MAX_SHADER_LOCATIONS);
        const std::array<float, 16> values = toFloats(matrix);
        setUniform(batch.shader, batch.pLocations[location], values.data(), sizeof(values), 1);
    }

    void prepareShader()
    {
        constexpr Color WHITE = { 1.0f, 1.0f, 1.0f, 1.0f };
        constexpr int SHAPE_TEXTURE = 0;
        const Batch& batch = state().batch;
        const Matrices& matrices = state().matrices;
        CORE_ASSERT(batch.shader != 0);
        if (!CORE_ASSERT(batch.pLocations != nullptr))
        {
            return;
        }
        getState().shader = batch.shader;
        setMatrix(RL_SHADER_LOC_MATRIX_MVP, MatrixMultiply(matrices.modelview, matrices.projection));
        setMatrix(RL_SHADER_LOC_MATRIX_PROJECTION, matrices.projection);
        setMatrix(RL_SHADER_LOC_MATRIX_VIEW, matrices.modelview);
        setMatrix(RL_SHADER_LOC_MATRIX_MODEL, matrices.transform);
        if (batch.pLocations[RL_SHADER_LOC_MATRIX_NORMAL] >= 0)
        {
            setMatrix(RL_SHADER_LOC_MATRIX_NORMAL, MatrixTranspose(MatrixInvert(matrices.transform)));
        }
        setUniform(batch.shader, batch.pLocations[RL_SHADER_LOC_COLOR_DIFFUSE], WHITE.data(), sizeof(WHITE), 1);
        setUniform(batch.shader, batch.pLocations[RL_SHADER_LOC_MAP_DIFFUSE], &SHAPE_TEXTURE, sizeof(SHAPE_TEXTURE), 1);
        for (std::size_t i = 0; i < MAX_EXTRA_TEXTURES; i++)
        {
            if (batch.extraTextures[i] != 0)
            {
                bindTexture(i + 1, batch.extraTextures[i]);
            }
        }
    }

    void drawAll(const Geometry& geometry)
    {
        const Batch& batch = state().batch;
        CORE_ASSERT(geometry.indices != 0);
        std::size_t start = 0;
        prepareShader();
        for (const BatchDraw& shapes : batch.draws)
        {
            bindTexture(0, shapes.texture);
            Draw what;
            what.primitive = shapes.mode == RL_LINES ? Primitive::LINES : Primitive::TRIANGLES;
            if (shapes.mode == RL_QUADS)
            {
                what.indexSize = IndexSize::FOUR_BYTES;
                what.count = (std::uint32_t)(shapes.count / VERTICES_PER_QUAD * INDICES_PER_QUAD);
                what.firstVertex = (std::int32_t)start;
            }
            else
            {
                what.count = (std::uint32_t)shapes.count;
                what.first = (std::uint32_t)start;
            }
            draw(geometry, what);
            start += shapes.count;
        }
        CORE_ASSERT(start == batch.vertices.size());
        bindTexture(0, 0);
        getState().shader = 0;
        state().textureSlot = 0;
    }

    // Both halves of the window, for raylib's pretend headset
    void drawForEyes(const Geometry& geometry)
    {
        Matrices& matrices = state().matrices;
        const Matrix projection = matrices.projection;
        const Matrix modelview = matrices.modelview;
        const int half = state().width / 2;
        CORE_ASSERT(half > 0);
        for (std::size_t eye = 0; eye < matrices.eyeOffsets.size(); eye++)
        {
            rlViewport((int)eye * half, 0, half, state().height);
            matrices.modelview = MatrixMultiply(modelview, matrices.eyeOffsets[eye]);
            matrices.projection = matrices.eyeProjections[eye];
            drawAll(geometry);
        }
        rlViewport(0, 0, state().width, state().height);
        matrices.projection = projection;
        matrices.modelview = modelview;
    }

    Input describeInput(const Stream& stream, Element element, std::uint8_t count, std::size_t offset)
    {
        return { element, count, false, (std::uint16_t)sizeof(BatchVertex), stream.buffer, stream.offset + offset };
    }
}

namespace sdl_graphics::rlgl
{
    Geometry describeBatch(const Stream& stream)
    {
        CORE_ASSERT(stream.buffer != 0);
        CORE_ASSERT(state().batch.quadIndices != 0);
        Geometry geometry;
        geometry.inputs[RL_DEFAULT_SHADER_ATTRIB_LOCATION_POSITION] = describeInput(stream, Element::FLOAT, 3, offsetof(BatchVertex, position));
        geometry.inputs[RL_DEFAULT_SHADER_ATTRIB_LOCATION_TEXCOORD] = describeInput(stream, Element::FLOAT, 2, offsetof(BatchVertex, texturePlace));
        geometry.inputs[RL_DEFAULT_SHADER_ATTRIB_LOCATION_NORMAL] = describeInput(stream, Element::FLOAT, 3, offsetof(BatchVertex, normal));
        geometry.inputs[RL_DEFAULT_SHADER_ATTRIB_LOCATION_COLOR] = describeInput(stream, Element::UBYTE_NORMALIZED, 4, offsetof(BatchVertex, color));
        geometry.indices = state().batch.quadIndices;
        return geometry;
    }

    void drawBatch()
    {
        Batch& batch = state().batch;
        if (!batch.vertices.empty())
        {
            const std::size_t size = batch.vertices.size() * sizeof(BatchVertex);
            const Stream stream = streamVertices(size);
            if (CORE_ASSERT(stream.pData != nullptr))
            {
                std::memcpy(stream.pData, batch.vertices.data(), size);
                const Geometry geometry = describeBatch(stream);
                state().matrices.hasEyes ? drawForEyes(geometry) : drawAll(geometry);
            }
        }
        CORE_ASSERT(batch.vertices.size() <= MAX_BATCH_VERTICES);
        batch.vertices.clear();
        batch.depth = FIRST_DEPTH;
        batch.draws.clear();
        batch.draws.push_back({ RL_QUADS, state().whiteTexture, 0 });
        batch.extraTextures.fill(0);
    }
}

extern "C"
{
    void rlBegin(int mode)
    {
        State& now = state();
        CORE_ASSERT(mode == RL_LINES || mode == RL_TRIANGLES || mode == RL_QUADS);
        CORE_ASSERT(now.whiteTexture != 0);
        if (currentDraw().mode != mode)
        {
            startDraw();
            currentDraw().mode = mode;
            currentDraw().texture = now.batch.texture;
            now.batch.texture = now.whiteTexture;
        }
    }

    void rlEnd(void)
    {
        state().batch.depth += DEPTH_STEP;
    }

    void rlVertex3f(float x, float y, float z)
    {
        State& now = state();
        Batch& batch = now.batch;
        if (batch.vertices.size() > MAX_BATCH_VERTICES - VERTICES_PER_QUAD)
        {
            const BatchDraw& shapes = currentDraw();
            const std::size_t perShape = shapes.mode == RL_LINES ? 2 : shapes.mode == RL_TRIANGLES ? 3 : VERTICES_PER_QUAD;
            if (shapes.count % perShape == 0)
            {
                makeRoom();
            }
        }
        if (!CORE_ASSERT(batch.vertices.size() < MAX_BATCH_VERTICES))
        {
            return;
        }
        batch.next.position = { x, y, z };
        if (now.matrices.usesTransform)
        {
            const Matrix& by = now.matrices.transform;
            batch.next.position = { by.m0 * x + by.m4 * y + by.m8 * z + by.m12, by.m1 * x + by.m5 * y + by.m9 * z + by.m13,
                                    by.m2 * x + by.m6 * y + by.m10 * z + by.m14 };
        }
        batch.vertices.push_back(batch.next);
        currentDraw().count++;
    }

    void rlVertex2f(float x, float y)
    {
        rlVertex3f(x, y, state().batch.depth);
    }

    void rlVertex2i(int x, int y)
    {
        rlVertex3f((float)x, (float)y, state().batch.depth);
    }

    void rlTexCoord2f(float x, float y)
    {
        state().batch.next.texturePlace = { x, y };
    }

    void rlNormal3f(float x, float y, float z)
    {
        State& now = state();
        now.batch.next.normal = { x, y, z };
        if (now.matrices.usesTransform)
        {
            const Matrix& by = now.matrices.transform;
            now.batch.next.normal = { by.m0 * x + by.m4 * y + by.m8 * z, by.m1 * x + by.m5 * y + by.m9 * z, by.m2 * x + by.m6 * y + by.m10 * z };
        }
    }

    void rlColor4ub(unsigned char r, unsigned char g, unsigned char b, unsigned char a)
    {
        state().batch.next.color = { r, g, b, a };
    }

    void rlColor4f(float x, float y, float z, float w)
    {
        rlColor4ub((unsigned char)(x * MOST_COLOR), (unsigned char)(y * MOST_COLOR), (unsigned char)(z * MOST_COLOR), (unsigned char)(w * MOST_COLOR));
    }

    void rlColor3f(float x, float y, float z)
    {
        rlColor4f(x, y, z, 1.0f);
    }

    void rlSetTexture(unsigned int id)
    {
        State& now = state();
        now.batch.texture = id != 0 ? id : now.whiteTexture;
        if (id != 0 && currentDraw().texture != id)
        {
            startDraw();
            currentDraw().texture = id;
            CORE_ASSERT(currentDraw().count == 0);
        }
    }

    void rlDrawRenderBatchActive(void)
    {
        drawBatch();
    }

    void rlSetShader(unsigned int id, int* locs)
    {
        Batch& batch = state().batch;
        if (batch.shader != id)
        {
            drawBatch();
            CORE_ASSERT(locs != nullptr);
            batch.shader = id;
            batch.pLocations = locs;
        }
    }
}
