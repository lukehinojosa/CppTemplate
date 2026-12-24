#pragma once

#include <span>

#include <raylib.h>

#include "engine/InstancedMesh.h"
#include "engine/Mesh.h"

namespace engine
{
    class Lighting;
    class Terrain;
    class Wind;

    // An InstancedMesh, as it would be drawn
    struct GatheredCopies
    {
        const InstancedMesh& drawn;
        const Mesh& mesh;
        std::span<const InstancedMesh::Copy> copies; // Only where rays can be followed
        const Surface& surface;
        const Wind* pWind = nullptr;
    };

    // While one of these is gathering, whatever would draw a mesh gives it to that instead, so games use one function to
    // draw what's solid for shadows, rays and all the rest
    class Gathering
    {
    public:
        virtual ~Gathering() = default;

        // The one at work, or null while drawing is just that
        [[nodiscard]] static Gathering* getCurrent();

        virtual void add(const ::Mesh& mesh, const Matrix& place, Color color, const TextureHandle& picture, const Surface& surface) = 0;
        virtual void addCopies(const GatheredCopies& copies) = 0;
        // One that its bones have bent out of shape. The moves are for the bones its corners name.
        virtual void addBent(const ::Mesh& mesh, std::span<const Matrix> moves, const Matrix& place, Color color, const TextureHandle& picture,
                             const Surface& surface) = 0;
        virtual void addGround(Terrain& terrain, const ::Mesh& mesh, const Lighting& lighting, Color color) = 0;

    protected:
        void start();
        void stop();
    };
}
