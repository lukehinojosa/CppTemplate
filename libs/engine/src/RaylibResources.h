#pragma once

#include <array>
#include <functional>
#include <map>
#include <memory>
#include <span>
#include <string>
#include <vector>

#include <raylib.h>
#include <rlgl.h>

#include "engine/Mesh.h"
#include "engine/Shader.h"

// What raylib holds behind the engine's own classes, for the few files that have to pass it on
namespace engine
{
    struct ShaderProgram
    {
        explicit ShaderProgram(::Shader loaded);
        ~ShaderProgram();
        ShaderProgram(const ShaderProgram&) = delete;
        ShaderProgram& operator=(const ShaderProgram&) = delete;

        // -1 when the shader has none by that name
        int findUniform(const char* pName);

        ::Shader shader;
        std::array<int, RL_MAX_SHADER_LOCATIONS> batchLocations{};
        std::map<std::string, int, std::less<>> uniforms; // Found so far, as asking the graphics card is slow
    };

    struct Shader::Data
    {
        std::unique_ptr<ShaderProgram> pOneEye;
        std::unique_ptr<ShaderProgram> pBothEyes; // Null unless both of a headset's eyes are drawn at once
        const Shader* pForHoles = nullptr; // Used instead for what its picture leaves holes in
        const Shader* pForRaised = nullptr; // And for what's raised out of its face
        const Shader* pForPainted = nullptr; // And for ground painted with several surfaces

        // For when its files are edited while the game runs: what it was made from, and everything it has been told
        struct Kept
        {
            int kind = 0;
            std::size_t count = 0;
            std::vector<std::byte> values;
        };
        Data() = default;
        ~Data();
        Data(const Data&) = delete;
        Data& operator=(const Data&) = delete;
        std::string vertex;
        std::string fragment;
        std::map<std::string, Kept, std::less<>> kept;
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

    // Drawing only what casts shadows is quicker without looking at its picture, so holes get a shader of their own. It
    // has to outlive the other.
    void useForHoles(const Shader& shader, const Shader& holed);
    void useForRaised(const Shader& shader, const Shader& raised);
    void useForPainted(const Shader& shader, const Shader& painted);
    [[nodiscard]] const Shader* pickShader(const Shader* pShader, const Surface& surface);

    // In the program toRaylib gives for it, or -1 without one
    int findUniformInUse(const Shader& shader, const char* pName);

    // Where each of a mesh's bones has moved it, in the order the mesh numbers them
    void sendBones(const Shader& shader, std::span<const Matrix> moves, const char* pName = "boneRows");

    // Between these, everything is drawn with the versions of shaders that draw both eyes
    void beginBothEyes();
    void endBothEyes();

    constexpr std::size_t TEXTURES_IN_MATERIAL = 12; // As many as raylib looks at
    using MaterialMaps = std::array<MaterialMap, TEXTURES_IN_MATERIAL>;

    // Puts the pictures a surface has where the lit shaders look for them
    void addSurfaceMaps(const Surface& surface, MaterialMaps& maps);

    // Frees its memory even when the window has closed, which takes everything on the graphics card with it
    void freeMesh(::Mesh mesh);
}
