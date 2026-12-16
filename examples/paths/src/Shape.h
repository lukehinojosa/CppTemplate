#pragma once

#include <vector>

#include <ai/TriangleTree.h>
#include <engine/Color.h>
#include <engine/Math.h>
#include <engine/Mesh.h>

// Builds something to look at and to walk on at the same time
class Shape
{
public:
    // Corners go round anticlockwise seen from the front
    void addTriangle(engine::Vector3 a, engine::Vector3 b, engine::Vector3 c, engine::Color color);
    void addQuad(engine::Vector3 a, engine::Vector3 b, engine::Vector3 c, engine::Vector3 d, engine::Color color);
    void addBox(engine::Vector3 middle, engine::Vector3 size, engine::Color color, engine::Quaternion turn = engine::identity());
    // Steps going up towards +z from the middle of its foot, turned about that
    void addStairs(engine::Vector3 foot, float width, float height, int steps, float depth, engine::Color color, float angle = 0.0f);
    // A wheel lying on its side round the x axis, walked on inside
    void addRing(float innerRadius, float outerRadius, float width, int sides, engine::Color floor, engine::Color hull);
    // With hills this high
    void addPlanet(float radius, float hills, int rings, engine::Color low, engine::Color high);

    const engine::MeshData& getMesh() const { return mMesh; }
    const std::vector<ai::Triangle>& getTriangles() const { return mTriangles; }

private:
    engine::MeshData mMesh;
    std::vector<ai::Triangle> mTriangles;
};

// How far out a planet's ground is in some direction, which has a length of 1
float getPlanetHeight(engine::Vector3 way, float radius, float hills);
