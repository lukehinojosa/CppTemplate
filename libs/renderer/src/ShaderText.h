#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <string>
#include <utility>
#include <vector>

#include "renderer/Graphics.h"

// What's in the .gpu files that tools/build_shaders.py writes, and the values their shaders are given
namespace renderer
{
    inline constexpr std::size_t VERTEX = 0;
    inline constexpr std::size_t FRAGMENT = 1;
    inline constexpr std::size_t COMPUTE = 1; // Those have one half, whose values go where a fragment half's do

    enum class TextureKind
    {
        PLAIN,
        COMPARED,
        CUBE,
        EYES // A picture for each eye
    };

    // One of a shader's values, which both of its halves can have
    struct Uniform
    {
        struct Place
        {
            bool isUsed = false;
            std::size_t offset = 0;
            std::size_t itemSize = 0;
            std::size_t count = 0;
            std::size_t stride = 0;
        };
        std::string name;
        std::array<Place, 2> places; // In the vertex half and the fragment half
        int texture = -1;
    };

    // What only a compute shader has
    struct ComputeParts
    {
        struct Given
        {
            std::string name;
            unsigned int id = 0; // The texture or buffer it was last given
        };
        std::array<std::uint32_t, 3> threads = { 1, 1, 1 }; // In each group
        // By their numbers, which go on from textures to the buffers that are read, and from pictures to those that are written
        std::vector<Given> textures;
        std::vector<Given> pictures;
        std::vector<Given> read;
        std::vector<Given> written;
    };

    struct ShaderText
    {
        std::array<std::vector<unsigned char>, 2> values; // Of each half's uniforms
        std::vector<Uniform> uniforms;
        std::vector<std::pair<std::string, int>> inputs;
        std::vector<TextureKind> textureKinds;
        std::array<std::size_t, MAX_TEXTURES> textures{}; // The place each one reads from
        ComputeParts compute;
        bool hasChanged = true;
    };

    enum class Code
    {
        SPIRV,
        SPIRV_BOTH_EYES, // Draws two pictures at once. Only vertex halves have it.
        SPIRV_RAYS, // Follows rays. Only some fragment halves and compute shaders have it, and it can be given more than the others.
        DXIL
    };

    // False for anything but the text of a .gpu file for this half
    [[nodiscard]] bool readHalf(const char* pText, std::size_t half, Code wanted, ShaderText& shader, std::vector<unsigned char>& code);

    // The same for a compute shader
    [[nodiscard]] bool readCompute(const char* pText, Code wanted, ShaderText& shader, std::vector<unsigned char>& code);
    // False when it has none of these by that name
    [[nodiscard]] bool give(std::vector<ComputeParts::Given>& all, const char* pName, unsigned int id);

    [[nodiscard]] int findUniform(const ShaderText& shader, const char* pName);
    [[nodiscard]] int findInput(const ShaderText& shader, const char* pName);
    void setUniform(ShaderText& shader, int uniform, const void* pItems, std::size_t itemSize, int count);
}
