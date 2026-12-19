#pragma once

#include <array>
#include <memory>
#include <span>
#include <string>
#include <vector>

#include "Color.h"
#include "Math.h"
#include "Shader.h"
#include "TextureHandle.h"

namespace engine
{
    // Triangles for a mesh. Apart from the indices, each list is empty or has one for every position.
    struct MeshData
    {
        std::vector<Vector3> positions;
        std::vector<Vector3> normals; // Shorter ones count for less between corners, with Lighting's shaders
        std::vector<Vector2> texturePlaces; // From 0 to 1 across the texture
        std::vector<Vector2> bakedPlaces; // And across the picture of baked light, where no two triangles may overlap
        std::vector<Color> colors;
        // Three for each triangle, anticlockwise from the front. Without any, the positions are used in order.
        std::vector<unsigned short> indices;

        // For a mesh that bends: which bones move each position, up to four of them, and how much each counts, adding up to 1.
        // Bones are numbered from 0, up to MOST_BONES of them. Draw it with drawBentMesh().
        std::vector<std::array<unsigned char, 4>> bones;
        std::vector<std::array<float, 4>> boneShares;
    };

    constexpr std::size_t MOST_BONES = 72; // For one mesh, the same number as in lit_animated.vert.hlsl

    // A box around something, with its sides along the axes
    struct Box
    {
        Vector3 lowest{};
        Vector3 highest{};
    };

    // A shape on the graphics card, freed with this object. Make it after the window opens.
    class Mesh
    {
    public:
        Mesh();
        explicit Mesh(const MeshData& data);
        ~Mesh();
        Mesh(Mesh&& other) noexcept;
        Mesh& operator=(Mesh&& other) noexcept;

        // Centred on the origin, except for cylinders and cones, which stand on it
        static Mesh makeCube(Vector3 size);
        static Mesh makeSphere(float radius, int rings, int sides);
        static Mesh makeCylinder(float radius, float height, int sides);
        // Cones need more rings only for a texture, which bends at each side otherwise
        static Mesh makeCone(float radius, float height, int sides, int rings = 1);
        // Flat on the ground, split into squares so a shader can bend it
        static Mesh makePlane(Vector2 size, int squaresX, int squaresZ);

        [[nodiscard]] bool isLoaded() const { return mpData != nullptr; }
        Box getBox() const;

        // For the engine's own files
        struct Data;
        explicit Mesh(std::unique_ptr<Data> pData);
        [[nodiscard]] const Data* getData() const { return mpData.get(); }

    private:
        std::unique_ptr<Data> mpData;
    };

    // What Lighting's shaders need to know about a surface besides its colour. The pictures are optional, belong to
    // someone else, and multiply the number beside them.
    struct Surface
    {
        float metalness = 0.0f; // 0 for nearly everything, and 1 for bare metal
        float roughness = 0.6f; // From 0 for a mirror to 1 for chalk
        float bumpiness = 1.0f; // How strongly the bump map shows
        float cutout = 0.0f; // Pixels less solid than this aren't drawn at all, for leaves and fences
        Color glow = BLACK; // Light of its own, which shows in the dark
        float glowStrength = 1.0f; // Above 1 it's brighter than white, and blooms
        float sway = 0.0f; // How easily the wind bends it from its foot, about 5 for reeds and 0.1 for trees. Only InstancedMesh does.
        bool hasBakedLight = false;
        bool isLamp = false; // Its glow stands for one of Lighting::lights, so it lights nothing by itself
        TextureHandle metalnessMap{}; // These read the red part
        TextureHandle roughnessMap{};
        TextureHandle nooksMap{}; // Also called ambient occlusion: darker in corners that light hardly reaches
        TextureHandle bumpMap{}; // Also called a normal map, with green pointing up
        TextureHandle glowMap{};
    };

    // How to draw a mesh. It owns nothing, so the shader and textures have to outlive it.
    struct Material
    {
        const Shader* pShader = nullptr; // Plain and unlit when there's none; Lighting has a lit one
        Color color = WHITE;
        std::array<TextureHandle, 3> textures{}; // texture0 to texture2 in the shader; the first is white when missing
        Surface surface{}; // For Lighting's shaders, which use its pictures in place of all textures but the first
    };

    void drawMesh(const Mesh& mesh, const Matrix& transform, const Material& material);
    // With where each of its bones has moved it to since rest. The shader has to be one for bones, such as Lighting's animated
    // one.
    void drawBentMesh(const Mesh& mesh, std::span<const Matrix> moves, const Matrix& transform, const Material& material);
    // One copy for each transform, all in one go. The shader takes it as "in mat4 instanceTransform". InstancedMesh is
    // faster for copies that stay put.
    void drawMeshCopies(const Mesh& mesh, std::span<const Matrix> transforms, const Material& material);
    // The edges of every triangle. Slow, so only for looking into problems.
    void drawMeshLines(const Mesh& mesh, const Matrix& transform, Color color);
}
