#pragma once

#include <vector>

#include <ai/PathFinder.h>
#include <ai/PathFollower.h>
#include <engine/Animator.h>

#include "Bodies.h"
#include "Worlds.h"

namespace engine
{
    class Gizmos;
}

// Everyone in a world, each on their way somewhere. They find another place to go once they arrive, and another way
// when something is put in theirs.
class Travellers
{
public:
    static constexpr int COUNT = 9;

    void start(World& world, const engine::Skeleton& skeleton);
    void update(float dt);
    // All of them, to stand near there
    void sendTo(engine::Vector3 place);
    // Something in the way. False when it isn't near anywhere they could go.
    [[nodiscard]] bool addCrate(engine::Vector3 place);
    void removeCrates();

    void draw(const engine::Lighting& lighting, const Bodies& bodies) const;
    void showPaths(engine::Gizmos& gizmos) const;
    int getPlacesLooked() const { return mFinder.getPlacesLooked(); }

private:
    struct Traveller
    {
        ai::PathFollower follower;
        ai::Vec3 goal;
        engine::Vector3 place{}; // Shown, which follows smoothly up and down stairs
        engine::Vector3 up = { 0.0f, 1.0f, 0.0f };
        engine::Vector3 forward = { 0.0f, 0.0f, 1.0f };
        engine::Color color{};
        float walk = 0.0f; // How far they've gone
        float rest = 0.0f; // Seconds left of standing about
        float leap = 0.0f; // From 0 to 1 through a jump
        engine::Animator animator;
    };

    struct Crate
    {
        engine::Matrix place{};
        int obstacle = -1;
    };

    void goSomewhere(Traveller& traveller);
    void putSomewhere(Traveller& traveller);
    // False when they can only get near it
    [[nodiscard]] bool goTo(Traveller& traveller, ai::Vec3 goal);
    void move(Traveller& traveller, float dt);
    void leap(Traveller& traveller, float dt);
    void show(Traveller& traveller, ai::Vec3 place, ai::Vec3 up, ai::Vec3 forward, float dt) const;

    World* mpWorld = nullptr;
    ai::PathFinder mFinder;
    std::vector<Traveller> mTravellers;
    std::vector<Crate> mCrates;
    int mVersion = 0; // Of the map their ways were found on
};
