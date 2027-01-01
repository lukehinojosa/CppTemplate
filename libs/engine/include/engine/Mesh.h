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

    // For ground with several surfaces that run into each other, such as grass, soil and rock. How much there is of all but the
    // first is in the mesh's texturePlaces and bakedPlaces, in order. Its colors say what a field of tall grass there is like
    // from far off, with how much of that there is as how solid they are. See GroundPictures for the pictures.
    struct PaintedSurfaces
    {
        struct Layer
        {
            TextureHandle picture{}; // How steep it is along x and z, how light, and how high
            Color color = WHITE;
            float roughness = 0.9f;
        };

        std::array<Layer, 5> layers{}; // The same number as in painted.hlsli
        float tile = 2.5f; // Metres that each picture covers
        float grassShade = 1.0f; // For the fields of grass, from Grass::getFarShade() and getFarSurface()
        float grassSkyLight = 1.0f;
        float grassThrough = 0.0f; // Its Surface::translucency

        // How sand looks where it was moved or is damp, from SandMap
        struct Sand
        {
            TextureHandle map{}; // Or none, when all of it is as the wind left it
            Vector2 covers{}; // The middle of what the map shows, from the ground's own
            float size = 0.0f; // Metres that the map shows each way
            int changes = 0; // Another number once any of the map is
            Vector2 middle{}; // The ground's, in the world
            Vector2 windWay{ 0.6f, 0.8f }; // Which way it has blown the ripples, one long
        };
        Sand sand;
    };

    // What Lighting's shaders need to know about a surface besides its colour. The pictures are optional, belong to
    // someone else, and multiply the number beside them.
    struct Surface
    {
        float metalness = 0.0f; // 0 for nearly everything, and 1 for bare metal
        float roughness = 0.6f; // From 0 for a mirror to 1 for chalk
        float shine = 1.0f; // How much of the sky and lamps what isn't metal reflects, less for grass, whose blades hide it from each other
        float bumpiness = 1.0f; // How strongly the bump map shows
        float cutout = 0.0f; // Pixels less solid than this aren't drawn at all, for leaves and fences
        Color glow = BLACK; // Light of its own, which shows in the dark
        float glowStrength = 1.0f; // Above 1 it's brighter than white, and blooms
        float sway = 0.0f; // How easily the wind bends it from its foot, about 5 for reeds and 0.1 for trees. Only InstancedMesh does.
        float translucency = 0.0f; // How much light from behind comes through, such as 0.5 for leaves and grass
        float skyLight = 1.0f; // How much of the light from all around it catches, above 1 for grass, where it comes in from the side
        bool hasBakedLight = false;
        bool isLamp = false; // Its glow stands for one of Lighting::lights, so it lights nothing by itself
        TextureHandle metalnessMap{}; // These read the red part
        TextureHandle roughnessMap{};
        TextureHandle nooksMap{}; // Also called ambient occlusion: darker in corners that light hardly reaches
        TextureHandle bumpMap{}; // Also called a normal map, with green pointing up
        TextureHandle glowMap{};

        // With a bump map whose alpha says how high each part is, from 0 to 1, it rises up from its face, as grass and gravel
        // do. The face stays where it is, and what rises hides what's behind it. Only for drawMesh(), and after
        // Lighting::allowRaised().
        struct Raised
        {
            static constexpr int COMES_ROUND = 16; // Repeats that are picked before it starts over

            TextureHandle steps{}; // How far each spot is from anything higher, from makeRaisedSteps(). Without it, it is drawn flat.
            float height = 0.0f; // Of parts that are 1, in metres; 0 leaves it flat
            float bottomLight = 0.4f; // How much of the light gets to the bottom
            Vector2 lean{}; // How far the wind leans the tops over, in metres along x and z
            float gusts = 0.0f; // How much it comes and goes, from 0 to 1
            float swept = 0.0f; // How far gusts have swept along with the wind, in metres
            int mostSteps = 48; // Into it, for each pixel, from Quality::raiseSteps; fewer cost less but show layers
            float reach = 12.0f; // Metres away it's stepped into, from Quality::raiseReach. Further off it's a picture.
            // Its pictures hold 4 by 4 repeats that fit together in any order that corners allow, laid out as FlatGrass does
            bool picksRepeats = false;
        };
        Raised raised{};
        // What's lower than a level that way in the world is wet, which makes it darker and shinier
        struct Wet
        {
            Vector3 way = { 0.0f, 1.0f, 0.0f };
            float level = 0.0f; // Metres from the middle of the world
            float amount = 0.0f; // From 0 for dry to 1
        };
        Wet wet{};
        // In place of a colour and all the pictures. Only for drawMesh(), and after Lighting::allowPainted(). It has to outlive this.
        const PaintedSurfaces* pPainted = nullptr;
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
