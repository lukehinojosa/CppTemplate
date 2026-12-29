#pragma once

#include <cstddef>
#include <memory>

#include <cyclone/cyclone.h>
#include <engine/Math.h>

#include "Solid.h"

namespace objects
{
    // Makes an object solid. Physics moves it, unless it stays still or is carried by whatever else moves the object.
    class Body : public Solid
    {
    public:
        static constexpr const char* TYPE = "Body";

        enum class Kind
        {
            MOVES, // Falls, and is pushed about
            STILL, // Never moves, such as walls. The cheapest.
            CARRIED // Goes where its object is put, pushing others and taking along what's on it, such as a lift
        };
        enum class Form
        {
            BOX,
            BALL,
            CAPSULE, // Upright, with round ends
            CYLINDER, // Upright, with twelve sides
            RAMP, // Goes up the way its object faces
            STAIRS, // The same with steps while it's still, and otherwise a ramp
            ROCK // As its Shape is
        };
        // What it's made of, as far as sounds go, which bounce off it and are held back by it
        enum class Echo
        {
            NONE, // They go straight through, which is quickest
            STONE,
            PLASTER,
            WOOD,
            METAL,
            GLASS,
            CLOTH,
            EARTH,
            WATER
        };

        // From the next step on
        Kind kind = Kind::MOVES;
        Form form = Form::BOX;
        SeenFrom seenFrom = SeenFrom::ANYWHERE;
        float depth = 4.0f; // From front to back, when it's flat. Flat things bump into each other wherever these overlap.
        bool fits = true; // As large as what's seen of the object, rather than size
        engine::Vector3 size = { 1.0f, 1.0f, 1.0f };
        engine::Vector3 middle{};
        float mass = 1.0f; // Kilograms
        float drag = 0.01f; // How much of its speed it loses each second, from 0 to 1
        float spinDrag = 0.01f; // The same for spinning, which also stops what rolls
        bool floats = true; // Water carries it when it's lighter than that, and slows it anyway
        bool isTrigger = false; // Solid to nothing, and tells what comes and goes with onTouch() instead
        Echo echo = Echo::NONE;

        // Only what moves has a speed. One it's given before it has started is what it starts with.
        engine::Vector3 getVelocity() const;
        void setVelocity(engine::Vector3 velocity);
        void push(engine::Vector3 force);
        // Null before it starts, and for what's still
        cyclone::RigidBody* getRigidBody() const { return mpBody.get(); }
        const cyclone::Collider* getCollider() const { return mpCollider.get(); }

        void visit(Properties& values) override;
        void connect(Events& events) override;
        void onKeep(core::Snapshot& snapshot) override;
        void onChanged() override;
        void onStart() override;
        void onStop() override;

    private:
        void goBack() override;
        void beforeStep(float dt) override;
        void afterStep() override;
        void show(float alpha) override;

        void showCarried(float alpha);
        // In BodySound.cpp
        void addEcho();
        void moveEcho();
        void removeEcho();
        void build();
        [[nodiscard]] bool isFlat() const { return seenFrom != SeenFrom::ANYWHERE; }
        void makeCollider(engine::Vector3 half);
        // Gives how hard it is to turn. As seen from the front, or upright when it isn't flat.
        cyclone::Matrix3 makeForm(engine::Vector3 half);
        cyclone::Matrix3 makeFlatForm(engine::Vector3 half);
        void makeBody(const cyclone::Matrix3& inertia);
        // Takes back whatever would have it leave a flat game
        void keepFlat();
        void putIn();
        void takeOut();
        void placeStill();
        void carry(float dt);
        // Where the middle of it should be, for where its object is now
        engine::Vector3 findMiddle() const;
        void wakeAll();

        // Where its object is inside another
        struct OwnPlace
        {
            engine::Vector3 position{};
            engine::Quaternion turn = engine::identity();
        };

        std::unique_ptr<cyclone::RigidBody> mpBody;
        std::unique_ptr<cyclone::Collider> mpCollider;
        engine::Vector3 mOffset{}; // From the object to the middle of it, before it's turned
        engine::Vector3 mPosition{}; // The object's, where this last put or found it
        engine::Quaternion mTurn = engine::identity();
        engine::Vector3 mLastPosition{}; // The middle's, after each of the last two steps
        engine::Vector3 mNextPosition{};
        engine::Quaternion mLastTurn = engine::identity();
        engine::Quaternion mNextTurn = engine::identity();
        engine::Vector3 mStartVelocity{};
        // For what's carried, in the last two steps, and where this last left it in between
        OwnPlace mLastOwn;
        OwnPlace mNextOwn;
        OwnPlace mShown;
        engine::Vector3 mNextAngles{};
        engine::Vector3 mHalf{};
        engine::Quaternion mFormTurn = engine::identity(); // For one that lies down, such as a flat ball
        std::size_t mEchoNumber = 0;
        bool mHasEcho = false;
        bool mIsIn = false; // The physics
    };
}
