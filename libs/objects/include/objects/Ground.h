#pragma once

#include <array>
#include <cstdint>
#include <memory>
#include <optional>
#include <span>
#include <vector>

#include <cyclone/meshCollider.h>
#include <engine/Color.h>
#include <engine/Grass.h>
#include <engine/GroundMesh.h>
#include <engine/GroundPath.h>
#include <engine/GroundPictures.h>
#include <engine/LooseGrains.h>
#include <engine/LooseSand.h>
#include <engine/PaintedGround.h>
#include <engine/SandMap.h>

#include "GroundMoments.h"
#include "Id.h"
#include "Solid.h"

namespace objects
{
    class GroundSand;
    class Water;

    // Land that's shaped and painted by hand, with grass that grows on it. Its middle is where its object is. That can't be
    // turned or stretched. The World Painter is for making it. See "Painting the world" in the README.
    class Ground : public Solid
    {
    public:
        static constexpr const char* TYPE = "Ground";
        static constexpr const char* HELP = "Land that's shaped and painted by hand, with grass on it";
        static constexpr float SMALLEST = 8.0f; // Metres across
        static constexpr float LARGEST = 1024.0f;

        float size = 128.0f; // Metres across
        float detail = 1.0f; // Metres between the places it's shaped at
        std::array<engine::Color, engine::GROUND_SURFACES> colors{}; // Of each surface
        engine::Color blades = { 112, 146, 36, 255 }; // The tips of the grass on it
        float dryness = 0.1f; // How much of that has dried
        // Centimetres of water that each surface drinks in a minute, where the World Painter says nothing else
        std::array<float, engine::GROUND_SURFACES> soaks = { 10.0f, 15.0f, 0.0f, 24.0f, 8.0f };
        bool canStand = true;
        // Where it's painted with sand, that can be dug, pushed and sunk into while playing
        bool looseSand = false;
        float sandDepth = 0.8f; // Metres
        float dampFrom = 0.05f; // How far down the sand is damp, which holds steep walls
        float firmness = 1.0f; // How well it holds things up
        bool castsShadow = true;

        Ground();
        ~Ground() override;

        // The first one that's over or under a place in the world, or null
        static const Ground* findUnder(std::span<const Ground* const> grounds, engine::Vector3 place);
        // All that are in use there
        static std::vector<const Ground*> listAll(const World& world);

        // As it was made by hand
        const engine::PaintedGround& getPainted() const { return mPainted; }
        // The same with every Path laid over it, which is what's seen and stood on
        const engine::PaintedGround& getShaped() const { return mPaths.empty() ? mPainted : mShaped; }
        // Lays them again if any has changed, which it does by itself before it's drawn or stepped
        void followPaths();
        [[nodiscard]] bool hasPaths() const { return !mPaths.empty(); }
        // Whether a path keeps things from growing at a place in the world
        [[nodiscard]] bool isBare(engine::Vector3 place) const;
        void setPainted(engine::PaintedGround painted);
        // For changing some of it in place, which has to stay inside that area
        engine::PaintedGround& edit(const engine::GroundArea& area);

        // From a place in the world to squares from its middle, and back to on top of it
        engine::Vector2 toSquares(engine::Vector3 place) const;
        engine::Vector3 findPlace(engine::GroundPoint point) const;
        // Whether that's over it or under it, rather than beside it
        [[nodiscard]] bool isBeneath(engine::Vector3 place) const;
        // In the world, on the very triangles that are seen
        float getHeight(engine::Vector3 place) const;
        // How fast it drinks water at a place in the world, in centimetres a minute, and how much less of that where water is
        // fast. That's as given wherever nothing else was painted.
        struct Soaking
        {
            float speed = 0.0f;
            float calms = 0.0f;
        };
        Soaking findSoaking(engine::Vector3 place, float calms) const;
        // What there's most of there
        engine::GroundSurface getSurface(engine::Vector3 place) const;
        // Another number whenever its shape or paint is another
        int getVersion() const { return mVersion; }
        // Null unless it's loose and being played. Its places are in metres from the ground's middle.
        engine::LooseSand* getSand() const;
        // What of it is in the air or in somebody's hands, and null when that is
        engine::LooseGrains* getGrains() const;
        // Takes a handful from a place in the world, for getGrains() to carry and let go. Gives its number there, or 0 for none.
        int scoop(engine::Vector3 place, float cubicMetres = 0.002f);
        // Loose sand out of a place in the world, or onto it, about a bucket at a time
        void dig(engine::Vector3 place, float cubicMetres = 0.012f);
        void heap(engine::Vector3 place, float cubicMetres = 0.012f);

        void visit(Properties& values) override;
        void onChanged() override;
        void onPrepare(engine::Loader& loader) override;
        void connect(Events& events) override;
        void onKeep(core::Snapshot& snapshot) override;
        void onStart() override;
        void onStop() override;
        void onDrawSoon(const Showing& showing) override;
        void onDraw(const Drawing& drawing) override;
        [[nodiscard]] bool findBox(engine::Box& box) override;
        [[nodiscard]] bool canSoak() const override { return false; }
        engine::RayHit castRay(const engine::Ray& ray) override;

    private:
        // One of the squares it's drawn and stood on in
        struct Part
        {
            engine::GroundArea area{};
            engine::Mesh mesh{};
            engine::Box box{};
            std::unique_ptr<cyclone::MeshCollider> pCollider{};
            bool isMeshOld = true;
            bool isColliderOld = true;
        };

        void beforeStep(float dt) override;
        void stepLast(float dt) override;

        // As many squares as its size and detail say
        int countSquares() const;
        void noteChanged(const engine::GroundArea& area);
        // The same for what's made by hand
        void noteByHand(const engine::GroundArea& area);
        void keepNow();
        void makeParts();
        void makeMeshes(std::span<const engine::Vector3> eyes);
        void suitGrass(const engine::Quality& quality);
        void growGrass();
        // Darkens it where it's wet, a part of that each frame
        void soakGrass(std::span<Water* const> waters);
        // In the physics
        void putIn();
        void takeOut();
        void makeColliders();
        void placeColliders();
        [[nodiscard]] bool wantsSand() const;
        // Has it loose or not, as it's set now. While it isn't in the physics.
        void suitSand();
        void noteTiles();
        void spread(engine::Vector3 place, float cubicMetres, bool isHeap);
        [[nodiscard]] bool isStoodOn() const { return canStand && isInUse(); }

        struct LaidPath
        {
            engine::GroundPath path{};
            engine::GroundWay way{};
        };

        // Which of them reach it now, as they are
        std::vector<LaidPath> listPaths() const;

        engine::PaintedGround mPainted;
        std::vector<LaidPath> mPaths;
        engine::PaintedGround mShaped{ engine::PaintedGround::LEAST_ACROSS }; // With those
        std::vector<std::uint8_t> mBare; // Where nothing grows because of them, row by row
        float mPathsDetail = 0.0f; // That they were laid for
        engine::GroundArea mByHand = engine::GroundArea::nothing(); // Where that was changed since they were laid
        std::vector<Part> mParts;
        int mVersion = 0;
        GroundMoments mMoments; // While playing
        engine::GroundArea mUnkept = engine::GroundArea::nothing(); // Where it changed since the last of those
        float mPartsDetail = 0.0f; // That those were made for
        std::array<engine::Color, engine::GROUND_SURFACES> mPartsColors{};

        engine::Grass mGrass;
        engine::PaintedSurfaces mSurfaces; // As it's drawn right now
        engine::Image mField; // What that grass is like from far off, a pixel for each metre
        engine::Vector2 mFieldCorner{}; // In the world
        engine::Vector3 mGrassPlace{}; // Where the ground was when it was planted
        std::optional<engine::GroundArea> mGrassOld; // Where it has to be planted again
        engine::Color mGrassBlades{};
        float mGrassDryness = -1.0f;
        double mPlantedAt = 0.0; // Seconds
        bool mIsGrown = false;
        bool mHasPictures = false;

        std::unique_ptr<GroundSand> mpSand;
        engine::SandMap mWetMap; // Of ground without loose sand
        std::vector<Id> mWets; // What wets its grass
        int mNextWet = 0; // The row of that to ask about next
        engine::SandSettings mSandSettings; // As it's now
        const engine::PaintedGround* mpUnderSand = nullptr;
        engine::GroundArea mSandOld = engine::GroundArea::nothing(); // Where the ground under it was changed

        engine::Vector3 mPlace{}; // Where the physics has it
        bool mIsIn = false;
        bool mIsStoodOn = false;
    };
}
