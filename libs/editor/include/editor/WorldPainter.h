#pragma once

#include <memory>
#include <optional>
#include <random>
#include <string>
#include <vector>

#include <engine/Clouds.h>
#include <engine/PaintedGround.h>
#include <engine/PaintedSpots.h>
#include <engine/Picking.h>
#include <objects/Ground.h>
#include <objects/Plants.h>
#include <objects/Shape.h>

#include "Edits.h"
#include "PathPainter.h"

namespace editor
{
    class GroundStroke;

    // Something simple and solid to build a level from, as it's to stand
    struct BlockPlan
    {
        enum class Kind
        {
            BOX,
            RAMP, // Goes up from where it was begun
            STAIRS,
            WALL, // From one place straight to the other
            PILLAR
        };

        Kind kind = Kind::BOX;
        engine::Vector3 middle{};
        engine::Vector3 size{};
        float turn = 0.0f; // Degrees
    };
    // Between two places on the ground, this tall. When they're the same it's as large as such things usually are.
    BlockPlan planBlock(BlockPlan::Kind kind, engine::Vector3 from, engine::Vector3 to, float height);

    // Shapes and paints the ground, plants it, paints clouds and puts up blocks with the mouse. The World Painter says what
    // with, and the Scene window where.
    class WorldPainter
    {
    public:
        enum class Page
        {
            SHAPE,
            SURFACES,
            PLANTS,
            SKY,
            BLOCKS,
            PATHS
        };
        enum class Shaping
        {
            RAISE,
            DIG,
            SMOOTH,
            FLATTEN,
            RAMP,
            ROUGHEN
        };
        enum class Planting
        {
            GRASS,
            PINES, // From here on in the order of engine::PlantKind
            TREES,
            BUSHES,
            STONES,
            FLOWERS,
            REEDS,
            YOURS
        };

        // What the window has, which each page keeps its own of
        struct Brush
        {
            Page page = Page::SHAPE;
            Shaping shaping = Shaping::RAISE;
            engine::GroundSurface surface = engine::GroundSurface::SOIL;
            // How water soaks in rather than a surface
            bool paintsSoaking = false;
            bool soaksOwn = true; // At a speed of its own, rather than as fast as the surface does
            float soakSpeed = 0.0f; // Centimetres a minute
            bool calmsOwn = false; // The same for how much less of it soaks in where it's fast
            float soakCalms = 0.5f;
            Planting planting = Planting::GRASS;
            BlockPlan::Kind block = BlockPlan::Kind::BOX;
            bool clears = false; // The sky, rather than adding to it
            float shapeSize = 8.0f; // Metres across
            float shapeStrength = 0.5f;
            float soft = 0.7f;
            float paintSize = 4.0f;
            float paintStrength = 0.8f;
            float plantSize = 6.0f;
            float thickness = 0.4f; // How close together they are
            int grass = 25; // Centimetres
            float tallness = 1.0f; // Of plants, next to how tall they usually are
            float skySize = 3.0f; // Kilometres
            float height = 3.0f; // Of blocks
            float snap = 0.5f; // Metres, or 0 for none
            bool showsPerson = false; // Beside what's pointed at
            std::string yours{}; // The file of something in the project to plant

            // Of what's on now, in metres
            float getSize() const;
            void setSize(float size);
            // By notches of the mouse wheel. Blocks get taller, as they're as wide as they're drawn.
            void grow(float notches);
        };
        static constexpr float SMALLEST = 0.5f;
        static constexpr float LARGEST = 200.0f;

        WorldPainter();
        ~WorldPainter();
        WorldPainter(const WorldPainter&) = delete;
        WorldPainter& operator=(const WorldPainter&) = delete;

        Brush brush;

        // Whether the mouse paints in the Scene window
        [[nodiscard]] bool isOn() const { return mIsOn; }
        void setOn(bool isOn);

        // Where the mouse points now, or nothing when there's nothing to paint there
        void point(const Edits& edits, const engine::Ray& ray);
        void leave() { mPointed.reset(); }
        const std::optional<engine::Vector3>& getPointed() const { return mPointed; }
        // While it's pressed. The other way round, it takes away instead.
        void press(Edits& edits, bool isOther);
        // Upwards is for a path's points, off the land or into it
        void drag(float dt, bool isUpwards = false);
        // Keeps it as one change, and says what's wrong if it can't
        [[nodiscard]] Edits::Outcome letGo();
        // Puts everything back
        void giveUp();
        [[nodiscard]] bool isPainting() const { return mpStroke != nullptr || mPaths.isHeld(); }
        // From "12,-4", across and along the ground, or "12,3,-4" with a height, which is that of the ground there otherwise
        static std::optional<engine::Vector3> readPlace(const Edits& edits, const std::string& text);
        // Has the brush, or the path that's chosen, be larger or smaller by notches of the mouse wheel
        void grow(Edits& edits, float notches);
        PathPainter& getPaths() { return mPaths; }
        const PathPainter& getPaths() const { return mPaths; }
        // All that the mouse would do between two places, for commands
        [[nodiscard]] Edits::Outcome run(Edits& edits, const Brush& used, engine::Vector3 from, engine::Vector3 to, bool isOther);
        // What there is where it points, in a few words
        std::string describe(const Edits& edits) const;
        // The block that's being drawn, or would be
        std::optional<BlockPlan> findPlan(const Edits& edits) const;

        // The first ground of a scene as it is with its paths now, or null
        static objects::Ground* findGround(const Edits& edits);
        // The plants of a kind there, or null
        static objects::Plants* findPlants(const Edits& edits, engine::PlantKind kind);
        // All of it as one change
        [[nodiscard]] static Edits::Outcome keepGround(Edits& edits, objects::Ground& ground, const std::string& name, const engine::PaintedGround& painted);
        [[nodiscard]] static Edits::Outcome keepPlants(Edits& edits, engine::PlantKind kind, const std::string& name, engine::PaintedSpots spots);
        [[nodiscard]] static Edits::Outcome keepClouds(Edits& edits, const std::string& name, const core::Data& values);
        [[nodiscard]] static Edits::Outcome addBlock(Edits& edits, const BlockPlan& plan);
        // Someone plain to walk about as, on whatever is there, until there's a player of the game's own. With a camera behind
        // them that the mouse turns.
        [[nodiscard]] static Edits::Outcome addPlayer(Edits& edits, engine::Vector3 at);
        // Puts some where there's room for them, a share of what the place would hold
        static std::size_t plant(const Edits& edits, engine::PaintedSpots& spots, engine::Vector3 at, const Brush& brush, float share, std::minstd_rand& random);
        // Makes a place cloudier or clearer. False when there's no room for more of those.
        [[nodiscard]] static bool addCloud(std::vector<engine::CloudPatch>& painted, engine::Vector2 at, float radius, float amount);
        static const char* getName(BlockPlan::Kind kind);
        static const char* getName(engine::PlantKind kind);

    private:
        struct Stroke;

        std::optional<engine::Vector3> findOnGround(const Edits& edits, const engine::Ray& ray) const;
        std::optional<engine::Vector3> findOnSolid(const Edits& edits, const engine::Ray& ray) const;
        void dragGround(float dt, float moved);
        void dragRamp(objects::Ground& ground);
        void dragPlants(float dt, float moved);
        void dragYours(float dt, float moved);
        void takeYours();
        void dragClouds(float dt, float moved);
        [[nodiscard]] Edits::Outcome keepStroke(Stroke& stroke) const;
        // Whether what it paints is still there
        [[nodiscard]] bool isStillThere() const;

        std::unique_ptr<Stroke> mpStroke;
        PathPainter mPaths;
        Edits* mpPathEdits = nullptr; // While one is held, along with its world
        const objects::World* mpPathWorld = nullptr;
        std::optional<engine::Vector3> mPointed;
        std::minstd_rand mRandom;
        bool mIsOn = false;
    };
}
