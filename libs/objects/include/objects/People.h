#pragma once

#include <vector>

#include <core/Snapshot.h>
#include <engine/Mesh.h>

#include "GameObject.h"

// What the ready-made behaviours share about whoever walks about. See "Behaviours" in the README.
namespace objects
{
    // Whether that's who is being played: someone with a Character whose Walker listens to the player, or that has no Walker
    // and is moved by the game's own code
    [[nodiscard]] bool isPlayer(const GameObject& object);
    // To the last Checkpoint they came by, or where they started. Without either, the scene starts again.
    void sendBack(GameObject& person);
    // Has the scene that's played read from its file again
    void startAgain(const World& world);
    // The room they take up, in the world
    engine::Box findSpace(const GameObject& person);
    // Whether they come down on something from above, which has that box
    [[nodiscard]] bool isLandingOn(const GameObject& person, const engine::Box& box);
    // The other way than where that is, as long as 1, and never into or out of a flat game
    engine::Vector3 findWayFrom(engine::Vector3 place, const GameObject& person);

    // Whoever is played, without looking through everything each time
    class PlayerFinder
    {
    public:
        // Every step. Null while there's nobody.
        GameObject* find(const World& world, float dt);
        void keep(core::Snapshot& snapshot) { snapshot(mPlayer, mWait); }

    private:
        Reference<GameObject> mPlayer;
        float mWait = 0.0f; // Seconds until it looks again
    };

    // How near someone is to something, which counts from the sides of what's seen of it
    class Reach
    {
    public:
        // Once, in onStart()
        void measure(GameObject& object);
        const engine::Box& getBox() const { return mBox; }
        engine::Box findBox(const engine::Matrix& place) const;
        // In metres, from where it would be with that place. Nothing while they touch.
        float findGap(const engine::Matrix& place, const GameObject& person) const;
        // To anything else, which in a flat game can be in front of it or behind it
        float findGap(const engine::Matrix& place, const engine::Box& other, bool isFlat) const;
        void keep(core::Snapshot& snapshot) { snapshot(mBox); }

    private:
        engine::Box mBox; // In its object's own space
    };

    // Takes something out of sight, and puts back only what was there
    class Hider
    {
    public:
        // Only its looks, such as for a blink
        void hide(GameObject& object);
        // All that it is and does, except what it's still heard and seen doing, and one of its components
        void takeOut(GameObject& object, const Component& kept);
        void putBack(const World& world);
        [[nodiscard]] bool isHiding() const { return !mHidden.empty(); }
        void keep(core::Snapshot& snapshot) { snapshot(mHidden); }

    private:
        std::vector<Id> mHidden;
    };

    // Has a Body that never moves go where its object is put instead
    void letMove(const GameObject& object);
}
