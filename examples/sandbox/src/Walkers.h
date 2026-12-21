#pragma once

#include <array>

#include <engine/Animator.h>
#include <engine/Font.h>
#include <engine/Lighting.h>
#include <engine/Model.h>
#include <engine/Terrain.h>
#include <engine/View.h>

// Small people who stroll around the bouncing cube and stop to wave now and then. They share one animated model, and
// each has an animator of its own.
class Walkers
{
public:
    void load();
    void update(double dt, const engine::Terrain& terrain);
    void draw(const engine::Lighting& lighting) const;
    // Each one's bones as rounded sticks, so they darken the ground around them
    void addTo(engine::Capsules& capsules) const;
    // Over their heads, after the sky
    void drawNames(const engine::View& view, const engine::Font3D& font) const;

private:
    struct Walker
    {
        const char* name = "";
        engine::Color color{};
        engine::Animator animator;
        engine::Matrix transform = engine::makeIdentity();
        float angle = 0.0f; // Around the ring, in radians
        float untilChange = 0.0f; // Seconds
        bool isWalking = true;
    };

    engine::Model mModel; // Before the walkers, whose animators use it
    std::array<Walker, 3> mWalkers;
    int mHead = -1;
};
