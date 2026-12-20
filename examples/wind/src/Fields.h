#pragma once

#include <array>
#include <vector>

#include <acoustics/Scene.h>
#include <engine/InstancedMesh.h>
#include <engine/Lighting.h>
#include <engine/Mesh.h>
#include <engine/WindNoise.h>

// Places to listen to the wind in: open grass, a leafy wood, pines, reeds round a pond, wires on poles, and a shed of
// boards with gaps between them
class Fields
{
public:
    static constexpr std::size_t SPOTS = 6;

    void build(const engine::Lighting& lighting);
    void unload();
    void draw(const engine::Lighting& lighting) const;

    void addTo(engine::WindNoise& noise);
    void addTo(acoustics::Scene& scene);
    // The shed's door, which closes its biggest gap and keeps the wind out
    void setDoor(bool isOpen, engine::WindNoise& noise, acoustics::Scene& scene);

    static engine::Vector3 getEye(std::size_t spot);
    static engine::Vector3 getLookAt(std::size_t spot);

private:
    struct Box
    {
        engine::Vector3 middle{};
        engine::Vector3 size{};
        engine::Color color = engine::WHITE;
    };

    void plant(const engine::Lighting& lighting);
    void sow();
    void buildShed();
    void buildLine();
    void drawBoxes(const engine::Lighting& lighting) const;

    engine::Mesh mGround;
    engine::Mesh mWater;
    engine::Mesh mBox;
    engine::InstancedMesh mTrunks;
    engine::InstancedMesh mCrowns;
    engine::InstancedMesh mPines;
    engine::InstancedMesh mReeds;
    std::vector<Box> mBoxes;
    std::vector<engine::WindThing> mThings;
    std::size_t mDoor = 0; // Of the boxes
    std::size_t mDoorSolid = 0;
    std::vector<std::size_t> mDoorGaps; // Of the things
    std::vector<std::size_t> mDoorGapsAdded;
    bool mIsOpen = true;
};
