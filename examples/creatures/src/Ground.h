#pragma once

#include <memory>
#include <vector>

#include <ai/TriangleTree.h>
#include <cyclone/meshCollider.h>
#include <engine/Color.h>
#include <engine/Math.h>
#include <engine/Mesh.h>
#include <engine/Picking.h>

// Somewhere to walk: what it looks like, and the same triangles for feet to find
class Ground
{
public:
    static constexpr int PLACES = 3;

    // Hills, walls or a planet
    static Ground make(int place);

    void draw(const engine::Shader& shader) const;
    engine::RayHit cast(engine::Vector3 from, engine::Vector3 to) const;
    // The same triangles for physics
    cyclone::MeshCollider& getSolid() const { return *mpSolid; }
    // How well it holds feet, where 1 is dry ground
    void setGrip(float grip) { mGrip = grip; }
    float getGrip() const { return mGrip; }
    // Away from the middle on a planet
    engine::Vector3 getUp(engine::Vector3 place) const;
    // Somewhere to go, up to so far away. It's on the ground.
    engine::Vector3 pickPlace(engine::Vector3 from, float reach) const;
    // Straight up or down from there, or the place itself when there's nothing
    engine::Vector3 findFloor(engine::Vector3 place) const;

    [[nodiscard]] bool isInSpace() const { return mIsPlanet; }
    engine::Vector3 getStart() const { return mStart; }
    float getSize() const { return mSize; } // How far from the middle there's ground

private:
    void addTriangle(engine::Vector3 a, engine::Vector3 b, engine::Vector3 c, engine::Color color);
    void addQuad(engine::Vector3 a, engine::Vector3 b, engine::Vector3 c, engine::Vector3 d, engine::Color color);
    void addBox(engine::Vector3 middle, engine::Vector3 size, engine::Color color, engine::Quaternion turn = engine::identity());
    void addHills();
    void addBall(float radius);
    void makeHills();
    void makeWalls();
    void makePlanet();

    engine::MeshData mShape;
    std::vector<ai::Triangle> mTriangles;
    engine::Mesh mMesh;
    ai::TriangleTree mTree;
    std::unique_ptr<cyclone::MeshCollider> mpSolid; // Stays where it is when this moves, as the world points at it
    engine::Vector3 mStart{};
    float mSize = 28.0f;
    float mGrip = 1.0f;
    bool mIsPlanet = false;
};
