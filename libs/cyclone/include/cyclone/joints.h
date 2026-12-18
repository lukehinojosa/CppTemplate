#pragma once

#include "collision.h"
#include "core.h"
#include "rigidBody.h"

namespace cyclone
{
    // How far the second body may turn from how it was at rest, next to the first. An elbow has a wide turn about its hinge
    // and hardly any swing; a shoulder swings widely and turns a little about the arm.
    struct JointLimits
    {
        bool isOn = false;
        Vector3 axis = Vector3(0, 1, 0); // Unit length, in the first body's space
        real lowest = 0; // Turn about the axis, in radians
        real highest = 0;
        real swing = 0; // How far the axis itself may tip, in radians
    };

    // Turns the second body towards how it's wanted, next to the first, without ever pulling harder than its strength
    struct JointMuscle
    {
        real stiffness = 0; // Torque for each radian it's off by
        real damping = 0; // Torque for each radian a second
        real strength = 0; // The most torque it has. None at all leaves the joint loose.
        Quaternion wanted; // Counted from rest, in the first body's space
        Vector3 speed; // How fast that's changing, in the world
    };

    // Pins a point on one body to a point on another, or to a fixed point when body[1] is null; the bodies turn
    // freely about it, like a ball joint. Add it to World::joints, which holds the points together exactly.
    class Joint : public ContactGenerator
    {
    public:
        RigidBody* body[2] = { nullptr, nullptr };
        Vector3 position[2]; // Each in its own body's space; position[1] is in world space when body[1] is null
        real error = 0;

        // These need two bodies, and World::joints to solve them
        JointLimits limits;
        JointMuscle muscle;
        Quaternion rest; // How the second is turned next to the first at rest

        void set(RigidBody* a, const Vector3& aPosition, RigidBody* b, const Vector3& bPosition, real error);

        // The book's version (chapter 17.2.1): one contact pulling the points together. Added to contactGenerators
        // it lets them slide sideways, so chains wobble and spin.
        unsigned addContact(Contact* contact, unsigned limit) const override;

        Vector3 getWorldPosition(int index) const;

        // Gives both points the same velocity, as one impulse in any direction. Call prepareHolding() once the bodies are
        // where they'll be for the step, then this as often as needed.
        void prepareHolding();
        void solveVelocity() const;

        // Moves and turns the bodies so the points meet; returns how far apart they were
        real solvePosition() const;

        // A sleeping body on an awake one is woken; returns false when nothing on the joint can move
        [[nodiscard]] bool prepare() const;

        // Takes how the bodies are now as rest
        void setRest();
        // The second body's turn from rest, in the first body's space
        Quaternion getTurn() const;
        // Makes the limits wide enough for how it's turned now
        void widenLimits();
        // Works out what the muscle and limits want for a step this long, and then pulls towards it, as often as it's asked.
        // It needs prepareHolding() first.
        void prepareTurning(real duration);
        void solveTurning();

    private:
        // One way that a limit is about to be passed
        struct Stop
        {
            Vector3 axis; // In the world
            real room = 0; // How fast it may still turn that way
            real impulse = 0;
            real inverseInertia = 0;
            bool isOn = false;
        };
        // How far it's turned about the limits' axis, and how that axis has tipped, in the first body's space
        void measure(real& twisted, Vector3& swung) const;
        void prepareLimits(real duration);
        void prepareMuscle(real duration);
        void addStop(Stop& stop, const Vector3& axis, real room, real duration) const;
        void solveStop(Stop& stop);
        void solveMuscle();
        void turnApart(const Vector3& impulse);

        // For the step it's in
        Stop stops[3];
        Matrix3 inertia0; // Inverse, in the world
        Matrix3 inertia1;
        Vector3 arms[2]; // From each body's centre to its joint point
        Matrix3 holdMass;
        Matrix3 muscleMass;
        Vector3 muscleGoal;
        Vector3 muscleImpulse;
        real muscleGive = 0;
        real mostImpulse = 0;
        bool hasMuscle = false;
    };
}
