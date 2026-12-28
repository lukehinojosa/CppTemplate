#pragma once

#include <cstdint>
#include <functional>
#include <span>
#include <vector>

#include <raylib.h>

#include "Gathering.h"
#include "engine/Graphics.h"

namespace engine
{
    // Everything solid, for rays to meet
    class RayScene : public Gathering
    {
    public:
        // The same numbers as in rays.hlsli
        static constexpr std::uint32_t IS_BAKED = 1;
        static constexpr std::uint32_t IS_LAMP = 2;
        static constexpr std::uint32_t IS_RESTLESS = 4; // It sways or bends all the time. Only Changes makes something of it.
        static constexpr std::uint8_t CASTS_SHADOWS = 1; // Lamps don't, as their light would never get out of them
        static constexpr std::uint8_t CASTS_NONE = 2;

        void begin();
        // Hands it all to the graphics card
        void end();
        void unload();

        void add(const ::Mesh& mesh, const Matrix& place, Color color, const TextureHandle& picture, const Surface& surface) override;
        void addCopies(const GatheredCopies& given) override;
        void addBent(const ::Mesh& mesh, std::span<const Matrix> moves, const Matrix& place, Color color, const TextureHandle& picture,
                     const Surface& surface) override;
        void addGround(Terrain& terrain, const ::Mesh& mesh, const Lighting& lighting, Color color) override;

        [[nodiscard]] bool isEmpty() const { return mSolids.empty(); }
        std::span<const graphics::RaySolid> getSolids() const { return mSolids; }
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
        void addShape(unsigned int shape, const Matrix& local, Color color, const TextureHandle& picture, const Surface& surface, bool isRestless = false);
        void mixIn(std::span<const float> values);

        std::vector<graphics::RaySolid> mSolids;
        std::vector<Bent> mBent;
        std::vector<Vector3> mPlaces; // Of the one being bent
        std::vector<Vector3> mNormals;
        std::uint64_t mHash = 0;
    };
}
