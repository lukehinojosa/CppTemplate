#pragma once

#include <string>
#include <vector>

#include <creatures/Design.h>
#include <creatures/Steps.h>
#include <engine/Color.h>
#include <engine/Math.h>

#include "Points.h"
#include "Tiles.h"

namespace creatures2d
{
    // A part that hangs off the body: a leg or an arm, drawn bending between the body and its end, or a neck, tail or
    // feeler, which is a chain of points of its own
    struct Limb
    {
        std::string name;
        creatures::LimbKind kind = creatures::LimbKind::LEG;
        int root = 0; // The body's point it hangs from
        int first = -1; // Its own points: a chain's, or only the end of a leg or arm
        int count = 0;
        int depth = 0; // 1 for one in front of the body, -1 for one behind it, 0 in its middle
        engine::Vector2 hip{}; // Where it joins the body, from its root at rest, facing right
        std::vector<engine::Vector2> rest; // Its joints from the hip at rest, facing right
        std::vector<float> lengths; // Of its bones
        std::vector<float> radii; // At each joint
        std::vector<engine::Vector2> joints; // Where they are now, for drawing
        float reach = 0.0f;
        float height = 0.0f; // How far its end is below its hip at rest
        float foot = 0.0f; // How long, for a leg with one
        bool canGrab = false;
        engine::Color color = engine::BLANK;

        // While it walks
        int step = -1; // Its leg in the steps, for one that walks
        bool isHolding = false;
        bool isSwinging = false;
        bool hasTarget = false;
        Hold hold;
        Hold target;
        engine::Vector2 from{};
        float sinceAim = 1.0f;
    };

    // What it can do, for finding ways through a map
    struct Abilities
    {
        bool canCling = false; // On walls and ceilings
        bool canHoldPoles = false;
        float height = 16.0f; // Of the gap it can get through, in pixels
        float width = 16.0f;
        float jumpUp = 16.0f; // As high as it can jump
        float jumpAcross = 32.0f;
    };

    // A creature in a 2D world seen from the side, made from the same design as one in 3D. Its body is soft points that
    // physics moves; muscles hold it up over its feet and push it along, and its feet find holds and step from one to the
    // next. Clinging ones hold on to walls and ceilings, and anything with hands can hold on to poles.
    class Creature
    {
    public:
        Creature() = default;
        // Standing with its feet at a place, facing +x for 1 or -x for -1. Sizes are in pixels.
        Creature(const creatures::Design& design, float pixelsPerMetre, engine::Vector2 feet, float gravity, int facing = 1);

        // Which way to go, and how fast for the size of its legs, as in Style: about 0.4 for a walk and 1.5 for a run.
        // A clinging one can go any way; the others only use the across part.
        void setGoal(engine::Vector2 way, float speed);
        // Crouches, then leaps that way. Its length is how hard, up to 1.
        void jump(engine::Vector2 way);
        // Lets go of everything and goes floppy, or gets up again
        void setLimp(bool isLimp);
        // A knock, in pixels a second, which makes it stumble if it's hard enough
        void knock(engine::Vector2 speed);

        // Each fixed step
        void update(const engine::Tilemap& map, const PhysicsSettings& settings, float dt);

        const creatures::Design& getDesign() const { return mDesign; }
        const Points& getPoints() const { return mPoints; }
        Points& getPoints() { return mPoints; }
        const std::vector<Limb>& getLimbs() const { return mLimbs; }
        int getSpineCount() const { return mSpineCount; }
        engine::Vector2 getMiddle() const;
        engine::Vector2 getSpeed() const;
        engine::Vector2 getUp() const { return mUp; }
        int getFacing() const { return mFacing; }
        // Where a point was at rest facing right, from the middle of its feet
        engine::Vector2 getRest(int point) const { return mRest[(std::size_t)point]; }
        // Where a place on the design at rest is in the drawing, from the middle of its feet
        engine::Vector2 flatten(engine::Vector3 place) const;
        [[nodiscard]] bool isSideways() const { return mIsSideways; }
        engine::Vector2 getAlong() const { return turnRight(mUp); } // Forward when facing +x on flat ground
        // How far through turning round it is, from 0 to 1, for drawing it narrower half way
        float getTurning() const { return mTurning; }
        float getHipHeight() const { return mHipHeight; }
        float getScale() const { return mScale; }
        float getGravity() const { return mGravity; }
        [[nodiscard]] bool isLimp() const { return mIsLimp; }
        [[nodiscard]] bool isInAir() const { return mIsInAir; }
        // How much of its weight its feet hold, from 0 to 1
        float getGrip() const { return mGrip; }
        Abilities getAbilities() const;

    private:
        // Making it
        void addSpine(engine::Vector2 origin);
        void addLimb(const creatures::LimbDesign& design, engine::Vector2 origin);
        void addChain(Limb& limb, const creatures::LimbDesign& design, engine::Vector2 origin);
        void addReacher(Limb& limb, const creatures::LimbDesign& design, engine::Vector2 origin);
        int findDepth(engine::Vector3 place) const;
        std::vector<creatures::Steps::Leg> pairLegs() const;

        // Moving it
        void updateFrame(float dt);
        // A climber about to meet a wall rears up to it
        void senseWall(const engine::Tilemap& map);
        // How much it wants to go along what it's on; a climber pressed into a wall goes on up it
        [[nodiscard]] float findWayAlong() const;
        void updateFeet(const engine::Tilemap& map, float dt);
        void updateFoot(const engine::Tilemap& map, Limb& limb, float dt);
        void swingFoot(const engine::Tilemap& map, Limb& limb, const creatures::Steps::Leg& leg, float dt);
        void plantFoot(Limb& limb, const creatures::Steps::Leg& leg);
        void reachInAir(const engine::Tilemap& map, Limb& limb);
        [[nodiscard]] bool findFoothold(const engine::Tilemap& map, const Limb& limb, engine::Vector2 ideal, Hold& hold) const;
        [[nodiscard]] bool isStandable(const Hold& hold, const Limb& limb) const;
        void holdUp(float dt);
        void pushAlong(float dt);
        void keepPosture(float dt);
        // Necks, tails and the like held the way they are at rest, more or less firmly
        void carryParts(float dt);
        void moveHands(const engine::Tilemap& map, float dt);
        void moveHand(const engine::Tilemap& map, Limb& limb, float dt);
        void updateJump(float dt);
        void land();
        void turnRound();
        void solveLimbs();
        void solveLimb(Limb& limb);
        void setPin(const Limb& limb, engine::Vector2 at, float strength);
        void mirrorPoint(Point& point, engine::Vector2 middle, engine::Vector2 across) const;
        void clearPins();

        // Where it is
        engine::Vector2 getHip(const Limb& limb) const;
        engine::Vector2 getRestFoot(const Limb& limb) const;
        float getBodyAngle() const;
        float getRestAngle() const;
        // How far the body has turned from how it is at rest, facing the way it does
        float getBodyTurn() const;
        engine::Vector2 mirror(engine::Vector2 v) const { return { v.x * (float)mFacing, v.y }; }

        creatures::Design mDesign;
        Points mPoints;
        std::vector<Limb> mLimbs;
        std::vector<int> mLegs; // The limb of each leg in the steps
        std::vector<int> mRootHolds; // How many feet are holding up each point of the spine
        std::vector<engine::Vector2> mRest; // Every point at rest facing right, from the middle of its feet
        creatures::Steps mSteps;
        int mSpineCount = 0;
        float mScale = 64.0f;
        float mGravity = 628.0f;
        float mHipHeight = 32.0f;
        float mRestAngle = 0.0f; // Of its spine, from its tail end to its head end
        engine::Vector2 mUp = { 0.0f, -1.0f }; // Away from what it's standing on
        engine::Vector2 mWallOut{};
        engine::Vector2 mWay{};
        float mSpeed = 0.0f;
        float mGrip = 0.0f;
        float mTone = 1.0f;
        float mCrouch = 0.0f;
        float mCrouchSpeed = 0.0f;
        float mLooseSeconds = 0.0f; // With nothing to hold on to
        float mJumpWait = -1.0f;
        float mStumble = 0.0f;
        float mTurning = 1.0f;
        float mLastAngle = 0.0f;
        float mLastStep = 1.0f / 60.0f;
        float mLongestStep = 32.0f;
        engine::Vector2 mJumpWay{};
        int mFacing = 1;
        bool mIsLimp = false;
        bool mIsInAir = false;
        bool mIsClinging = false;
        bool mIsSideways = false;
    };
}
