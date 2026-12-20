#pragma once

#include <array>
#include <span>
#include <vector>

#include <engine/InstancedMesh.h>
#include <engine/Light.h>
#include <engine/Lighting.h>
#include <engine/Mesh.h>
#include <engine/Mist.h>

// Places that mist shows up in: tall woods, a barn with gaps between its boards, a lane with lamps, and a pond in a hollow
class Glade
{
public:
    static constexpr std::size_t LAMPS = 4;

    void build(const engine::Lighting& lighting);
    void unload();
    void draw(const engine::Lighting& lighting) const;

    static float getHeight(float x, float z);
    // Street lamps, a pair of headlights at the end of the lane, and a searchlight that turns over the pond
    static std::vector<engine::Light> makeLights(bool areOn, float time);
    static std::vector<engine::MistBank> makeBanks();

private:
    void plant(const engine::Lighting& lighting);
    void drawBox(const engine::Lighting& lighting, engine::Vector3 middle, engine::Vector3 size, engine::Color color) const;
    void drawBarn(const engine::Lighting& lighting) const;
    void drawLane(const engine::Lighting& lighting) const;

    engine::Mesh mGround;
    engine::Mesh mWater;
    engine::Mesh mBox;
    engine::Mesh mBulb;
    engine::InstancedMesh mTrunks;
    engine::InstancedMesh mLeaves;
};
