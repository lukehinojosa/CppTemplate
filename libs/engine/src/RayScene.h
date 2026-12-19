#pragma once

#include <cstdint>
#include <functional>
#include <span>
#include <vector>

#include <raylib.h>

#include "engine/Graphics.h"
#include "engine/InstancedMesh.h"
#include "engine/Mesh.h"

namespace engine
{
    class Wind;

    // Everything solid, for rays to meet. While it's being gathered, whatever would draw a mesh gives it to this instead,
    // so games use one function to draw what's solid for shadows, rays and all the rest.
    class RayScene
    {
    public:
        // The same numbers as in rays.hlsli
        static constexpr std::uint32_t IS_BAKED = 1;
        static constexpr std::uint32_t IS_LAMP = 2;
        static constexpr std::uint8_t CASTS_SHADOWS = 1; // Lamps don't, as their light would never get out of them
        static constexpr std::uint8_t CASTS_NONE = 2;

        // The one being gathered, or null while drawing is just that
        [[nodiscard]] static RayScene* getGathering();

        void begin();
        // Hands it all to the graphics card
        void end();
        void unload();

        void add(const ::Mesh& mesh, const Matrix& place, Color color, const TextureHandle& picture, const Surface& surface);
        void addCopies(const Mesh& mesh, std::span<const InstancedMesh::Copy> copies, const Surface& surface, const Wind* pWind);
        // One that its bones have bent out of shape. The moves are for the bones its corners name.
        void addBent(const ::Mesh& mesh, std::span<const Matrix> moves, const Matrix& place, Color color, const TextureHandle& picture,
                     const Surface& surface);

        [[nodiscard]] bool isEmpty() const { return mSolids.empty(); }
        // Differs once anything in it has changed
        [[nodiscard]] std::uint64_t getHash() const { return mHash; }

    private:
        // A mesh of its own for each bent one, as they're all different
        struct Bent
        {
            unsigned int source = 0; // The mesh it's made from
            unsigned int vertexArray = 0;
            unsigned int places = 0;
            unsigned int normals = 0;
            unsigned int shape = 0;
            bool isUsed = false; // This time
        };

        [[nodiscard]] Bent& findBent(const ::Mesh& mesh);
        void makeBent(const ::Mesh& mesh, Bent& bent);
        static void freeBent(const Bent& bent);
        void addShape(unsigned int shape, const Matrix& place, Color color, const TextureHandle& picture, const Surface& surface);
        void mixIn(std::span<const float> values);

        std::vector<graphics::RaySolid> mSolids;
        std::vector<Bent> mBent;
        std::vector<Vector3> mPlaces; // Of the one being bent
        std::vector<Vector3> mNormals;
        std::uint64_t mHash = 0;
    };
}
