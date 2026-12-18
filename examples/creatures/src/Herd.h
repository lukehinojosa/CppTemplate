#pragma once

#include <array>
#include <string>
#include <vector>

#include <creatures/Creature.h>
#include <creatures/Crowd.h>
#include <creatures/Design.h>
#include <creatures/Mind.h>
#include <creatures/Mover.h>
#include <creatures/Moves.h>
#include <creatures/Reflexes.h>
#include <creatures/Rig.h>
#include <creatures/Skin.h>
#include <engine/Animator.h>
#include <engine/BoneMap.h>
#include <engine/Effects.h>
#include <engine/Feet.h>
#include <engine/Lighting.h>
#include <engine/Model.h>

#include "Ground.h"

namespace engine
{
    class Gizmos;
}

// What the sliders say
struct HerdSettings
{
    std::string who; // An animal's name, "everyone", "person from blender" or a file's
    std::string style; // Empty for its own
    float size = 1.0f;
    int extraPairs = 0;
    int missingLegs = 0;
    int count = 1;

    friend bool operator==(const HerdSettings&, const HerdSettings&) = default;
};

// What the ball they can see means to them
enum class Ball
{
    NONE,
    LEADS, // They go along with it
    CHASED,
    SCARES
};

// Creatures wandering about. The first is the one that's followed and told what to do.
class Herd
{
public:
    static constexpr int MOST = 300;

    void load();
    void start(const HerdSettings& settings, const Ground& ground);
    void update(const Ground& ground, engine::Vector3 eye, float dt);
    void draw(const engine::Lighting& lighting) const;
    void showBones(engine::Gizmos& gizmos) const;

    // Speed for its size, where 1 is as fast as it could walk
    void setSpeed(float speed) { mSpeed = speed; }
    // Playing the animations from Blender, or working the movement out
    void setPlaying(bool isPlaying) { mIsPlaying = isPlaying; }
    // Whether they find themselves things to do, or only go where they're told
    void setWandering(bool isWandering) { mIsWandering = isWandering; }
    void act(std::string_view name);
    // Whether the first knows how to sniff, sit and so on
    [[nodiscard]] bool canAct() const { return !mMembers.empty() && getFirst().hasMoves(); }
    void sendTo(engine::Vector3 place);
    // Each frame, for as long as there's one to see
    void showBall(Ball ball, engine::Vector3 place, engine::Vector3 velocity);
    // Short, so that those going fast slide
    void halt();
    // Dust from under feet that slide
    void scrape(engine::Effects& effects, float dt) const;
    void jump(const Ground& ground);
    void strike();
    // Holds a leg or arm up, or lets it down again
    void carry();
    void wave();
    // Knocks them all over the place, harder the higher it is. 1 is about as much as a person can take without falling.
    void shove(float strength);
    // Lets them drop where they stand, until they're dropped again
    void goLimp();
    // How badly one leg of each is hurt, from 0 to 1
    void setHurt(float hurt);

    [[nodiscard]] bool isEmpty() const { return mMembers.empty(); }
    const creatures::Creature& getFirst() const { return mMembers.front().creature; }

private:
    // One design, shared by all that have it
    struct Kind
    {
        creatures::Design design;
        creatures::Skin skin;
        engine::Skeleton skeleton;
        engine::BoneMap wave; // From the person's animation onto its arms, if it has any
        bool isPerson = false; // Drawn as the model from Blender
    };

    struct Walker
    {
        std::size_t kind = 0;
        creatures::Creature creature;
        creatures::Mover mover;
        creatures::Reflexes reflexes;
        creatures::Mind mind; // For those with movements of their own
        engine::Vector3 goal{};
        float rest = 0.0f; // Seconds left of standing about
        float stuck = 0.0f;
        float hurry = 0.0f; // Seconds left that it lets its feet slip for
        float wander = 0.0f;
        bool isCarrying = false;
        bool isSent = false; // On its way to where it was told to go
        engine::Animator animator; // For those that mix in animations
        engine::Feet feet;
    };

    creatures::Design makeDesign(const HerdSettings& settings, const std::string& name) const;
    void addKind(const HerdSettings& settings, const std::string& name);
    void addWalker(std::size_t kind, const Ground& ground);
    engine::Vector3 decide(Walker& walker, const Ground& ground, float dt) const;
    engine::Vector3 mind(Walker& walker, const Ground& ground, float dt) const;
    void mindBall(Walker& walker) const;
    engine::Vector3 goByBall(Walker& walker) const;
    // Back to the start, when it has gone off the end of the world
    void rescue(Walker& walker, const Ground& ground) const;
    engine::Vector3 climb(Walker& walker, const Ground& ground, float speed, float dt) const;
    engine::Vector3 keepApart(const Walker& walker) const;
    void animate(Walker& walker, const Ground& ground, float dt);
    void animatePerson(Walker& walker, const Ground& ground, float dt);
    static int findWorker(const creatures::Creature& creature);
    [[nodiscard]] const creatures::Moves* findMoves(const std::string& animal) const;

    std::array<creatures::Moves, 2> mMoves; // For the animals in MOVES_FOR, made by tools/make_dog.py and make_cat.py
    engine::Model mPerson;
    creatures::Rig mRig;
    engine::BoneMap mArms; // Of the person's animation, while its legs are worked out
    engine::Animator mActor; // Plays what the arms do
    std::vector<Kind> mKinds;
    cyclone::World mWorld{ 8192 }; // For those that fall over. It has to outlast them.
    std::vector<Walker> mMembers;
    std::vector<creatures::Member> mCrowd;
    Ball mBall = Ball::NONE;
    engine::Vector3 mBallPlace{};
    engine::Vector3 mBallSpeed{};
    float mSpeed = 0.5f;
    float mWaving = 0.0f;
    bool mIsPlaying = false;
    bool mIsWandering = true;
};
