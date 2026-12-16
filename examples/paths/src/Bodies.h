#pragma once

#include <engine/Animator.h>
#include <engine/Lighting.h>
#include <engine/Mesh.h>
#include <engine/Model.h>

#include "Worlds.h"

// Stands something at a place, with its feet down and facing a way
engine::Matrix makePlace(engine::Vector3 place, engine::Vector3 up, engine::Vector3 forward, float size = 1.0f);

// Draws people, beetles and birds. Beetles and birds are put together from a few simple shapes as they move.
class Bodies
{
public:
    void load();
    const engine::Skeleton& getSkeleton() const { return mPerson.getSkeleton(); }

    void drawPerson(const engine::Lighting& lighting, const engine::Animator& animator, const engine::Matrix& place, engine::Color color) const;
    // The walk is how far it has gone, which its legs or wings go by
    void drawBeetle(const engine::Lighting& lighting, const engine::Matrix& place, float walk, engine::Color color) const;
    void drawBird(const engine::Lighting& lighting, const engine::Matrix& place, float beat, engine::Color color) const;
    void drawCrate(const engine::Lighting& lighting, const engine::Matrix& place, float size) const;

private:
    // Between two points in the body's own space
    void drawLeg(const engine::Lighting& lighting, const engine::Matrix& place, engine::Vector3 from, engine::Vector3 to, float width, engine::Color color) const;

    engine::Model mPerson;
    engine::Mesh mBall;
    engine::Mesh mBox;
    engine::Mesh mStick; // A metre tall
};
