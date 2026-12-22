#pragma once

#include <vector>

#include <engine/FlatGrass.h>
#include <engine/Grass.h>
#include <engine/Lighting.h>
#include <engine/Mesh.h>

// Gently rolling ground covered in grass, with a mown path across it, a meadow left to grow tall, and stones and posts
// that throw shadows on it
class Field
{
public:
    static constexpr float SIZE = 200.0f;

    void build(engine::Lighting& lighting);
    void unload();
    // The ground, stones and posts, for shadows as well
    void drawSolids(const engine::Lighting& lighting) const;
    void drawGrass() const;
    // Works out the ground past the grass again, after a change to how dry it is
    void paintFar();
    engine::Grass& getGrass() { return mGrass; }
    engine::FlatGrass& getFlatGrass() { return mFlat; }
    // Grass as pictures on the ground, in place of blades
    void setFlat(bool isFlat) { mIsFlat = isFlat; }
    [[nodiscard]] bool isFlat() const { return mIsFlat; }

    static float getHeight(float x, float z);
    // How tall the grass is there, as a share of the settings' height
    static float getLength(float x, float z);

private:
    engine::Mesh mGround;
    engine::Mesh mFarGround; // The same, for a picture across all of it
    engine::Texture mFar;
    engine::Mesh mStone;
    engine::Mesh mPost;
    std::vector<engine::Matrix> mStones;
    std::vector<engine::Matrix> mPosts;
    engine::Grass mGrass;
    engine::FlatGrass mFlat;
    bool mIsFlat = false;
};
