#pragma once

#include <string>
#include <vector>

#include <creatures2d/Creature.h>
#include <creatures2d/Look.h>
#include <creatures2d/Soft.h>
#include <creatures2d/Ways.h>

#include "Cave.h"

// One of the animals, with the ways it can go through the cave and where it's going now
struct Critter
{
    std::string name;
    creatures2d::Creature body;
    creatures2d::Ways ways;
    creatures2d::WayFollower follower;
    std::vector<creatures2d::WayPoint> path;
    float speed = 0.4f; // When it goes somewhere on its own
    float rest = 0.0f; // Seconds before it picks somewhere new to go
};

// What the player asks of the one they drive
struct Controls
{
    engine::Vector2 way{};
    float speed = 0.4f;
    bool isJumping = false;
    bool isLimp = false;
};

// One of every animal, the blobs and the cloth hanging in the cave
class Pack
{
public:
    void start(const Cave& cave);
    // Each fixed step
    void update(const Cave& cave, int driven, const Controls& controls, bool doesAsItLikes, float dt);
    void draw(const creatures2d::Look& look, bool showsWays, int driven) const;

    // Pulling a point of any of them about with the pointer
    void grab(engine::Vector2 at);
    void drag(engine::Vector2 to) { mGrabTo = to; }
    void letGo();
    [[nodiscard]] bool isGrabbing() const { return mGrabbed >= 0; }
    // Knocks away whatever is near there
    void knock(engine::Vector2 at);
    void addBlob(engine::Vector2 at);
    void splitBlobs();

    int getCount() const { return (int)mCritters.size(); }
    const Critter& get(int critter) const { return mCritters[(std::size_t)critter]; }
    std::vector<std::string> getNames() const;

private:
    void wander(const Cave& cave, Critter& critter, float dt);
    void pickGoal(const Cave& cave, Critter& critter);
    void drive(Critter& critter, const Controls& controls);
    void pull(float dt);
    creatures2d::Points* findGrabbed();

    std::vector<Critter> mCritters;
    std::vector<creatures2d::Blob> mBlobs;
    std::vector<creatures2d::Cloth> mCloths;
    creatures2d::PhysicsSettings mPhysics;
    float mSeconds = 0.0f;
    int mGrabbed = -1; // A creature, or past the last of them a blob
    int mGrabbedPoint = -1;
    engine::Vector2 mGrabTo{};
};
