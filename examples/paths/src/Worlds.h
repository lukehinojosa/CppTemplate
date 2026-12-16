#pragma once

#include <memory>
#include <vector>

#include <ai/NavMap.h>
#include <ai/TriangleTree.h>
#include <engine/Color.h>
#include <engine/Math.h>
#include <engine/Mesh.h>

// Who goes about in a world
enum class Body
{
    PERSON,
    BEETLE,
    BIRD
};

struct World
{
    const char* pName = "";
    const char* pAbout = "";
    Body body = Body::PERSON;
    float speed = 1.6f;
    bool isInSpace = false;
    engine::Vector3 start{}; // Everyone begins somewhere that can be got to from here
    engine::Vector3 focus{}; // For the view
    float distance = 20.0f;
    float mapReach = 9.0f; // How much of its map to show, as a fine one is a lot of lines

    engine::MeshData shape; // Until it's on the graphics card
    engine::Mesh mesh;
    ai::TriangleTree tree; // For finding what was clicked
    std::unique_ptr<ai::NavMap> pMap;
};

constexpr int WORLDS = 5;

// Takes a moment, and can be done on any thread. The mesh still has to be made afterwards.
World makeWorld(int number);
