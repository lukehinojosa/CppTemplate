#pragma once

#include <array>
#include <functional>
#include <map>
#include <string>

#include <raylib.h>
#include <rlgl.h>

#include "engine/Mesh.h"
#include "engine/Shader.h"

// What raylib holds behind the engine's own classes, for the few files that have to pass it on
namespace engine
{
    struct Shader::Data
    {
        explicit Data(::Shader loaded);
        ~Data();
        Data(const Data&) = delete;
        Data& operator=(const Data&) = delete;

        // -1 when the shader has none by that name
        int findUniform(const char* pName);

        ::Shader shader;
        std::array<int, RL_MAX_SHADER_LOCATIONS> batchLocations{};
        std::map<std::string, int, std::less<>> uniforms; // Found so far, as asking the graphics card is slow
    };

    struct Mesh::Data
    {
        explicit Data(::Mesh loaded) : mesh(loaded) {}
        ~Data();
        Data(const Data&) = delete;
        Data& operator=(const Data&) = delete;

        ::Mesh mesh;
    };

    // Gives the plain shader when there's none
    ::Shader toRaylib(const Shader* pShader);

    constexpr std::size_t TEXTURES_IN_MATERIAL = 12; // As many as raylib looks at
    using MaterialMaps = std::array<MaterialMap, TEXTURES_IN_MATERIAL>;

    // Frees its memory even when the window has closed, which takes everything on the graphics card with it
    void freeMesh(::Mesh mesh);
}
