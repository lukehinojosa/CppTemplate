#pragma once

#include <array>
#include <cstdint>
#include <span>
#include <unordered_map>
#include <utility>
#include <vector>

#include <raylib.h>

#include "Gathering.h"
#include "engine/Frustum.h"
#include "engine/ShadowPages.h"

namespace engine
{
    // Everything that casts shadows, noted once a frame, so each page of a shadow map can be drawn with only what's in it. It
    // also finds what has moved since the frame before, and what hasn't for so long that it can be drawn once and kept.
    class CasterScene : public Gathering
    {
    public:
        void begin();
        void end();
        void unload();

        void add(const ::Mesh& mesh, const Matrix& place, Color color, const TextureHandle& picture, const Surface& surface) override;
        void addCopies(const GatheredCopies& copies) override;
        void addBent(const ::Mesh& mesh, std::span<const Matrix> moves, const Matrix& place, Color color, const TextureHandle& picture,
                     const Surface& surface) override;
        void addGround(Terrain& terrain, const ::Mesh& mesh, const Lighting& lighting, Color color) override;

        enum class Part : std::uint8_t
        {
            ALL,
            STILL, // What hasn't moved for a while
            MOVING
        };

        // Marks every page that something has moved in, or that the wind has
        void invalidate(ShadowPages& pages, Vector3 eye);

        // Before draw(), so that leaves out what isn't in a level
        void lookAlong(const ShadowPages::Level& level, float texel);
        // The same for one way that a lamp looks, in which places are from 0 to 1. The least is what's too small to show there.
        void lookFrom(const ShadowLamp& lamp, int face, float least);
        // What's in a square of that level this far each way from its middle, with the lighting's shaders of the moment
        void draw(const Lighting& lighting, Vector2 middle, float half, Part part) const;
        // All that a view can see
        void draw(const Lighting& lighting, const Frustum& seen) const;

        std::size_t getCount() const { return mCasters.size(); }

    private:
        enum class Kind : std::uint8_t
        {
            MESH,
            BENT,
            COPIES,
            GROUND
        };

        struct Caster
        {
            Kind kind = Kind::MESH;
            ::Mesh mesh{};
            Matrix place{};
            Color color = WHITE;
            TextureHandle picture{};
            float cutout = 0.0f;
            std::size_t firstMove = 0;
            std::size_t moves = 0;
            const InstancedMesh* pCopies = nullptr;
            Terrain* pGround = nullptr;
            Box box{};
            bool isStill = false;
        };

        // Where a mesh is at rest, and for one that bends, what each of its bones holds
        struct Shape
        {
            int vertices = 0;
            Box box{};
            std::vector<Box> held;
        };

        struct Seen
        {
            std::uint64_t hash = 0;
            Box box{};
            std::size_t caster = 0;
            int age = 0; // Frames it's been there like this
            bool isStill = false;
            bool wasStill = false;
        };

        // Where some copies were, and where the wind had them when each level was last drawn
        struct Swaying
        {
            unsigned int version = 0; // They're sent again whenever they change
            std::vector<Box> boxes;
            std::vector<std::array<Vector3, (std::size_t)ShadowPages::LEVELS + ShadowLamp::MIPS>> tips; // The last ones are for lamps
            int age = 0; // Frames since they were sent
            bool isUsed = false;
        };

        using SwayingOf = std::pair<const InstancedMesh* const, Swaying>;

        struct Shadow
        {
            Vector2 middle{}; // Across the level
            Vector2 half{};
        };

        const Shape& findShape(const ::Mesh& mesh);
        [[nodiscard]] Box findBentBox(const ::Mesh& mesh, std::span<const Matrix> moves, const Matrix& place);
        void note(const Caster& caster, std::span<const Matrix> moves);
        // Copies are looked at one by one, as in a flock most of what's between them hasn't changed
        void follow(const Caster& caster, Swaying& swaying, ShadowPages& pages) const;
        void blow(const Caster& caster, Swaying& swaying, ShadowPages& pages, Vector3 eye);
        static void blowForLamps(std::span<Vector3> before, const InstancedMesh::Sway& now, const Box& box, std::span<const ShadowLamp> lamps, ShadowPages& pages);
        void findMoved(ShadowPages& pages);
        // What has just settled down or started moving is in the wrong copies
        void findSettled(ShadowPages& pages);
        void drawOne(const Lighting& lighting, const Caster& caster) const;
        void drawMesh(const Shader& shader, const Caster& caster) const;

        std::vector<Caster> mCasters;
        std::vector<Matrix> mMoves;
        std::vector<Seen> mNow;
        std::vector<Seen> mBefore;
        std::vector<Shadow> mShadows; // Of each caster, in the level being drawn
        std::vector<ShadowLamp> mNearLamps; // Those that reach the copies being looked at
        std::size_t mFrame = 0;
        std::unordered_map<unsigned int, Shape> mShapes;
        std::unordered_map<const InstancedMesh*, Swaying> mSwaying;
    };
}
