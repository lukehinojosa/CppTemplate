#pragma once

#include <cstdint>
#include <memory>
#include <vector>

#include <cyclone/cyclone.h>

#include "Creature.h"

namespace creatures
{
    // How hard a ragdoll is held, from 0 for not at all
    struct Hold
    {
        float body = 0.0f; // How quickly the body gets back to the creature's own pose, in times its size makes natural
        float legs = 0.0f; // The same for its legs
        float weight = 0.0f; // How much of its weight is held up, from 0 to 1
        float tone = 0.0f; // How hard its muscles pull, where 1 can just hold up its own limbs
    };

    // A creature's body in the physics world: a solid for each bone, joints that bend as far as its own do, and muscles. It's
    // only there while it's needed, and the world has to outlive its stay.
    class Ragdoll
    {
    public:
        static constexpr float DENSITY = 1000.0f; // Kilograms in a cubic metre, the same as water

        explicit Ragdoll(const Design& design, float gravity = 9.81f);
        ~Ragdoll();
        Ragdoll(const Ragdoll&) = delete;
        Ragdoll& operator=(const Ragdoll&) = delete;

        // Starts from the pose the creature is in, going as fast as it was
        void enter(cyclone::World& world, const Creature& creature, engine::Vector3 velocity);
        void leave();
        [[nodiscard]] bool isIn() const { return mpWorld != nullptr; }

        // Once a frame, before hold(): where the creature's own pose is now
        // Something that stands upright can bow over its feet, by so many radians, with its arms hanging down.
        void follow(const Creature& creature, float dt, float bow = 0.0f);
        // Its muscles keep to how its joints are now
        void tense();
        // Before each step of the world, with how far through the frame that step ends
        void hold(const Hold& hold, engine::Vector3 up, float through, float dt);
        // Once the steps are done. Puts back whatever went through the ground.
        void finish(const FindGround& findGround);
        // Whether its limbs and body get in each other's way, as they should when it's lying about
        void setSolid(bool isSolid);

        // A knock, in kilograms times metres a second. It lands on whichever part is nearest.
        void push(engine::Vector3 place, engine::Vector3 knock);
        // Draws the creature in this pose until its next update
        void show(Creature& creature) const;

        float getMass() const { return mMass; }
        engine::Vector3 getMiddle() const; // Of its weight
        engine::Vector3 getVelocity() const;
        // Of its fastest part, leaving out the light ones
        float getFastest() const;
        // How its body is turned as a whole, where standing is none
        engine::Quaternion getTurn() const;
        // How far it is from the creature's own pose on average, in metres
        float getApart() const;

    private:
        // A length of the body, from one end to the other
        struct Shape
        {
            engine::Vector3 from{};
            engine::Vector3 to{};
            float radius = 0.1f;
            float flatness = 1.0f;
        };

        struct Part
        {
            cyclone::RigidBody body;
            std::vector<std::unique_ptr<cyclone::CapsuleCollider>> solids; // Two for something flat
            cyclone::Joint joint; // To the part it hangs on
            cyclone::JointLimits limits; // Before they're widened
            int parent = -1;
            int root = -1; // The first part of its limb, or nothing for the body
            bool isLeg = false;
            bool isSpine = false;
            engine::Vector3 half{}; // From its joint to its middle, at rest
            engine::Vector3 rest{}; // Its middle
            float radius = 0.1f;
            float mass = 1.0f;
            float strain = 1.0f; // The torque it takes to hold up everything past its joint
            float spin = 1.0f; // How hard all of that is to turn
            engine::Vector3 before{}; // Where it was last frame
            Frame from; // The creature's own pose last frame, and now
            Frame to;
        };

        Part& addPart(const Shape& shape, int parent);
        static void addSolids(Part& part, const Shape& shape);
        void addSpine(const Design& design);
        void addLimb(const LimbDesign& limb, int lastSpine);
        static Shape findShape(const LimbDesign& limb, std::size_t joint);
        static void limitHip(Part& part, const LimbDesign& limb);
        static void limitBend(Part& part, const LimbDesign& limb, std::size_t joint);
        void weigh();
        // Adds up what hangs on each joint
        void findStrains();
        void chooseTouching();
        [[nodiscard]] bool canPartsTouch(int one, int other) const;
        [[nodiscard]] bool isJustAbove(int above, int part) const;
        // Bends the creature's own pose forward at the hips
        void bowGoals(const Frame& base, float bow);
        Frame findGoal(const Creature& creature, std::size_t part) const;
        void joinUp(Part& part, cyclone::World& world);
        void pull(Part& part, float rate, float through, float dt) const;

        std::vector<std::unique_ptr<Part>> mParts; // One for each bone
        std::vector<std::uint64_t> mTouching; // Which parts each can touch
        cyclone::World* mpWorld = nullptr;
        float mGravity = 9.81f;
        float mHeight = 1.0f;
        float mBeat = 0.3f;
        float mMass = 1.0f;
        float mFrameSeconds = 0.0f;
    };
}
