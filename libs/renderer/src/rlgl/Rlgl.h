#pragma once

#include <array>
#include <cstdint>
#include <unordered_map>
#include <vector>

#include <rlgl.h>

#include "renderer/Graphics.h"

// raylib draws through the functions of its rlgl.h. The Rlgl files here are another version of them, which does the same
// with renderer instead of OpenGL. What isn't used by raylib or the engine is left out.
namespace renderer::rlgl
{
    inline constexpr std::size_t MATRIX_STACK_SIZE = 32;
    inline constexpr std::size_t MAX_SHADER_LOCATIONS = 32;
    inline constexpr std::size_t MAX_EXTRA_TEXTURES = 4; // Beside the one of the shape itself
    inline constexpr std::size_t VERTICES_PER_QUAD = 4;
    inline constexpr std::size_t INDICES_PER_QUAD = 6;
    inline constexpr std::size_t MAX_BATCH_VERTICES = 8192 * VERTICES_PER_QUAD;
    inline constexpr std::size_t MAX_BATCH_DRAWS = 256;
    inline constexpr float FIRST_DEPTH = -1.0f;

    // Shapes and text are collected as these, and drawn together when something about how to draw them changes
    struct BatchVertex
    {
        std::array<float, 3> position;
        std::array<float, 2> texturePlace;
        std::array<float, 3> normal;
        std::array<unsigned char, 4> color;
    };

    struct BatchDraw
    {
        int mode = RL_QUADS;
        unsigned int texture = 0;
        std::size_t count = 0;
    };

    struct Matrices
    {
        Matrix projection{};
        Matrix modelview{};
        Matrix transform{};
        std::array<Matrix, MATRIX_STACK_SIZE> stack{};
        std::size_t stackSize = 0;
        int mode = RL_MODELVIEW;
        bool usesTransform = false; // Pushed ones are applied to vertices as they come in
        bool isChangingTransform = false; // Until the mode is set again, as in raylib
        std::array<Matrix, 2> eyeProjections{};
        std::array<Matrix, 2> eyeOffsets{};
        bool hasEyes = false;
    };

    struct Batch
    {
        std::vector<BatchVertex> vertices;
        std::vector<BatchDraw> draws;
        BatchVertex next{}; // Its position is filled in last
        float depth = FIRST_DEPTH; // Later shapes go in front of earlier ones
        unsigned int texture = 0;
        unsigned int shader = 0;
        int* pLocations = nullptr;
        std::array<unsigned int, MAX_EXTRA_TEXTURES> extraTextures{};
        unsigned int quadIndices = 0;
    };

    struct VertexArray
    {
        std::array<Input, MAX_INPUTS> inputs;
        std::array<bool, MAX_INPUTS> isEnabled{};
        unsigned int indices = 0;
        unsigned int rayShape = 0;
    };

    struct State
    {
        Matrices matrices;
        Batch batch;
        std::unordered_map<unsigned int, VertexArray> vertexArrays;
        unsigned int lastVertexArray = 0;
        unsigned int vertexArray = 0;
        unsigned int vertexBuffer = 0;
        std::size_t textureSlot = 0;
        unsigned int whiteTexture = 0;
        unsigned int shader = 0;
        std::array<int, MAX_SHADER_LOCATIONS> locations{};
        Color clearColor = { 0.0f, 0.0f, 0.0f, 1.0f };
        int blendMode = RL_BLEND_ALPHA;
        Blend customBlend;
        bool isCustomBlendNew = false;
        int width = 0;
        int height = 0;
    };
    [[nodiscard]] State& state();

    // In the order shaders want it
    [[nodiscard]] std::array<float, 16> toFloats(const Matrix& matrix);
    // Where each part of a batch's vertices is
    [[nodiscard]] Geometry describeBatch(const Stream& stream);
    void drawBatch();
}
