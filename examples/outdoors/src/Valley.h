#pragma once

#include <engine/InstancedMesh.h>
#include <engine/Lighting.h>
#include <engine/Mesh.h>
#include <engine/Terrain.h>
#include <engine/Wind.h>
#include <engine/WindNoise.h>

// The ground and all that stands on it: woods, reeds, a windmill that turns with the wind, and things that show the sky off
class Valley
{
public:
    void build(const engine::Lighting& lighting, bool isSmall);
    void unload();

    void update(const engine::Wind& wind, float dt);
    // Anywhere, such as for shadows
    void draw(const engine::Lighting& lighting);

    // Where its middle is now, which changes as the start of everyone's numbers does
    void moveTo(engine::Vector3 place) { mPlace = place; }

    // These are all where things are now, too
    float getHeight(float x, float z) const { return mPlace.y + mGround.getHeight(x - mPlace.x, z - mPlace.z); }
    // Its trees and reeds, for the noise the wind makes in them, from where it is now
    void addTo(engine::WindNoise& noise) const;
    // Where the fire burns
    engine::Vector3 getFire() const;
    // The middle of the mill's sails
    engine::Vector3 getHub() const;

private:
    engine::Vector3 getCamp() const;
    engine::Vector3 getAxle() const;
    void plant(const engine::Lighting& lighting, bool isSmall);
    void drawMill(const engine::Lighting& lighting) const;
    void drawCamp(const engine::Lighting& lighting) const;
    void drawBalls(const engine::Lighting& lighting) const;

    engine::Terrain mGround;
    engine::InstancedMesh mPines;
    engine::InstancedMesh mBroadleaves;
    engine::InstancedMesh mReeds;
    std::vector<engine::WindThing> mWindThings; // Where they are in it
    engine::Mesh mBox;
    engine::Mesh mBall;
    engine::Mesh mTower;
    engine::Mesh mRoof;
    engine::Mesh mLog;
    engine::Vector3 mPlace{};
    float mFacing = 0.0f; // Radians, for the mill's cap
    float mTurned = 0.0f;
    float mTurning = 0.0f; // Radians a second
};
