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
        std::vector<Color> colors;
        // Three for each triangle, anticlockwise from the front. Without any, the positions are used in order.
        std::vector<unsigned short> indices;
    };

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

    // How to draw a mesh. It owns nothing, so the shader and textures have to outlive it.
    struct Material
    {
        const Shader* pShader = nullptr; // Plain and unlit when there's none; Lighting has a lit one
        Color color = WHITE;
        std::array<TextureHandle, 3> textures{}; // texture0 to texture2 in the shader; the first is white when missing
    };

    void drawMesh(const Mesh& mesh, const Matrix& transform, const Material& material);
    // One copy for each transform, all in one go. The shader takes it as "in mat4 instanceTransform". InstancedMesh is
    // faster for copies that stay put.
    void drawMeshCopies(const Mesh& mesh, std::span<const Matrix> transforms, const Material& material);
    // The edges of every triangle. Slow, so only for looking into problems.
    void drawMeshLines(const Mesh& mesh, const Matrix& transform, Color color);
}
