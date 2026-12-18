#pragma once

#include <array>
#include <memory>
#include <vector>

#include <acoustics/Scene.h>
#include <cyclone/cyclone.h>

#include <engine/Lighting.h>
#include <engine/Mesh.h>

// Somewhere to go and listen
enum class Spot
{
    FIELD,
    HALL,
    ROOM,
    CAVE,
    GORGE,
    COUNT
};

// A field with a cliff, a gorge between two more, a stone hall, a small carpeted room with a door, and a cave, all made of boxes
class Place
{
public:
    void build();
    void addTo(cyclone::World& world);
    void addTo(acoustics::Scene& scene);
    void addLamps(engine::Lighting& lighting) const;

    // Slides it into the wall and back, and keeps the physics and the sound up with it
    void moveDoor(bool isOpen, float dt, cyclone::World& world, acoustics::Scene& scene);

    void draw(const engine::Lighting& lighting) const;

    static engine::Vector3 getFeet(Spot spot);
    static engine::Vector3 getSpeaker(Spot spot);

private:
    struct Block
    {
        engine::Vector3 middle{};
        engine::Vector3 size{};
        acoustics::Material material = acoustics::Material::STONE;
        engine::Color color = engine::WHITE;
        float turn = 0.0f; // Radians
        engine::Mesh mesh;
        std::unique_ptr<cyclone::BoxCollider> pCollider;
        std::size_t solid = 0; // In the sound's scene

        engine::Matrix getPlace() const;
    };

    Block& add(engine::Vector3 middle, engine::Vector3 size, acoustics::Material material, engine::Color color, float turn = 0.0f);
    void buildField();
    void buildGorge();
    void buildHall();
    void buildRoom();
    void buildCave();
    void buildChamber(engine::Vector3 middle);

    std::vector<Block> mBlocks;
    std::size_t mDoor = 0;
    float mOpen = 0.0f; // From 0 to 1
};
