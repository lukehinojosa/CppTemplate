#pragma once

#include <cstdint>
#include <span>
#include <vector>

#include <engine/GroundHollow.h>
#include <engine/GroundPath.h>
#include <engine/RiverCourse.h>
#include <engine/WaterSurface.h>

#include "objects/Id.h"

namespace objects
{
    class Ground;
    class Water;
    class World;

    // Where a Water runs that's on the same object as a Path: down along that from its first point, and into whatever other water
    // it comes to at its end. Each place belongs to only one of the two: up to its mouth it's the river's.
    class WaterRiver
    {
    public:
        static constexpr float ROUGHNESS = 0.04f; // Of a bed of stones

        // Looks again whether and where it runs. True when that's not as it was.
        [[nodiscard]] bool follow(const Water& water);
        void clear();
        [[nodiscard]] bool isRunning() const { return !mCourse.places.empty(); }
        // Whether there's a path to run along that goes nowhere, such as over no ground, so that there's no water at all
        [[nodiscard]] bool isDry() const { return mAsked.hasPath && !isRunning(); }
        // Another number whenever it runs another way
        int getVersion() const { return mVersion; }

        // The middle of all that it may flow over, as high as the water at its mouth, and how far that goes each way
        engine::Vector3 getMiddle() const { return mMiddle; }
        float getSize() const { return mSize; }
        // How far above its mouth it begins
        float getRise() const;
        // The water that it runs into, or null
        Water* findInto(const World& world) const;
        Id getInto() const { return mInto; }
        // Where it goes over the edge of a cliff and falls. Places are in the world.
        struct Fall
        {
            engine::Vector3 lip{}; // The middle of its surface right at the edge
            engine::Vector2 way{ 1.0f, 0.0f };
            float half = 1.0f; // Metres from its middle to its sides
            float speed = 1.0f; // Metres a second that it leaves with
            float deep = 0.1f; // Metres
            float down = 0.0f; // Metres to where it lands, or 0 when it doesn't fall
            Id onto{}; // The water that it lands in, or none on the ground
        };
        const Fall& getFall() const { return mFall; }
        [[nodiscard]] bool isFalling() const { return isRunning() && mFall.down > 0.0f; }
        // What it runs over, or null when it doesn't
        const Ground* getGround() const { return isRunning() ? mAsked.pGround : nullptr; }
        // In the world
        engine::Vector3 getMouth() const;
        // Which goes on into what it runs into, whose middle is there
        engine::WaterSurface::Current makeCurrent(engine::Vector3 middle) const;
        // Where its bed is low enough to be under that water past its edges, which goes so far each way, in so many pieces at most
        std::vector<engine::WaterSurface::Bed> listBeds(engine::Vector3 middle, float size, std::size_t most) const;

        // Whether a place in the world is its own rather than of the water it runs into, where the ground is so high
        [[nodiscard]] bool owns(engine::Vector3 ground) const;

        // How it is before it's been worked out, at a place in the world
        struct Still
        {
            bool isIn = false;
            float level = 0.0f;
            engine::Vector2 flow{};
        };
        Still look(engine::Vector3 place) const;

        // For all the cells that it's worked out in, before what follows. Heights are from the water at its mouth.
        void prepare(int across, float cell);
        std::vector<engine::WaterSurface::Cell> fill(std::span<const float> ground) const;
        engine::WaterSurface::Spring makeSpring() const;
        engine::WaterSurface::Mouth makeMouth(float level) const;
        // Whether a cell is on its bed, in what it begins in or at its mouth, which are full of water
        [[nodiscard]] bool isBed(int x, int z) const;
        // The ground there as it's for the river, which doesn't run on into all of the other water
        float wall(int x, int z, float height) const;
        // And as it's for that other water, which the river keeps out. Both are places in the world.
        [[nodiscard]] bool isNear(engine::Vector2 place, float reach) const;
        float dam(engine::Vector2 place, float height) const;

    private:
        // Other water that it may run into
        struct Other
        {
            Id id{};
            engine::Vector3 middle{};
            float size = 0.0f;
            bool isSea = false;
            int version = 0;

            bool operator==(const Other& other) const;
        };
        struct Asked
        {
            bool hasPath = false;
            const Ground* pGround = nullptr;
            int groundVersion = -1;
            engine::Vector3 groundPlace{};
            engine::GroundPath path{};
            float flow = 0.0f;
            std::vector<Other> others{};

            bool operator==(const Asked& other) const;
        };

        static Asked ask(const Water& water);
        // Without what's beside the ground
        static engine::RiverCourse findOnGround(const Asked& asked, const engine::GroundWay& way);
        // Has it end where it comes to other water
        void end(const World& world, engine::RiverCourse& course, const Asked& asked);
        // Or go over a cliff, down to whatever is there
        void fall(const World& world, engine::RiverCourse& course, const Asked& asked);
        // Finds the hollow that it begins in, which it fills
        void fillSource(const engine::RiverCourse& course, const Asked& asked, const engine::GroundWay& way);
        void place(engine::RiverCourse course, const Asked& asked);
        // Whether a place from the ground's middle is in that
        [[nodiscard]] bool isInSource(engine::Vector2 place) const;
        // How far past the edge of the cliff a place is, in metres, or less than 0 before it
        float findPast(engine::Vector2 place) const;
        // How far its bed goes on past there, unseen
        float findReach() const;
        float findMouth(engine::Vector2 place) const;
        // The ground close to the edge of a cliff and past it, where there's a bed in the air for as long as it's seen
        float carry(const engine::RiverCourse::Near& near, float height) const;
        // From where on it's in other water: which of its places, how high that is, and which one of the others
        struct Meeting
        {
            std::size_t at = 0;
            float level = 0.0f;
            const Water* pInto = nullptr;
        };
        static Meeting findMeeting(const World& world, const engine::RiverCourse& course, const Asked& asked);

        Asked mAsked;
        engine::RiverCourse mCourse;
        Id mInto{};
        float mRadius = 0.0f; // Of its mouth
        Fall mFall;
        engine::GroundHollow mSource;
        engine::Vector2 mSpring{}; // Where it comes out of the ground, from the ground's middle
        engine::Vector3 mMiddle{};
        float mSize = 0.0f;
        int mVersion = 0;
        int mAcross = 0;
        float mCell = 0.0f;
        std::vector<engine::RiverCourse::Near> mNear; // Of each cell
    };
}
