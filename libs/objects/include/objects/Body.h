#pragma once

#include <memory>

#include <cyclone/cyclone.h>
#include <engine/Math.h>

#include "Component.h"

namespace objects
{
    // Makes an object solid. Physics moves it, unless it stays still or is carried by whatever else moves the object.
    class Body : public Component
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
            CAPSULE // Upright, with round ends
        };

        // From the next step on
        Kind kind = Kind::MOVES;
        Form form = Form::BOX;
        bool fits = true; // As large as what's seen of the object, rather than size
        engine::Vector3 size = { 1.0f, 1.0f, 1.0f };
        engine::Vector3 middle{};
        float mass = 1.0f; // Kilograms
        bool isTrigger = false; // Solid to nothing, and tells what comes and goes with onTouch() instead

        // Only what moves has a speed. They do nothing before it has started.
        engine::Vector3 getVelocity() const;
        void setVelocity(engine::Vector3 velocity);
        void push(engine::Vector3 force);
        // Null before it starts, and for what's still
        cyclone::RigidBody* getRigidBody() const { return mpBody.get(); }
        const cyclone::Collider* getCollider() const { return mpCollider.get(); }

        void visit(Properties& values) override;
        void onChanged() override;
        void onStart() override;
        void onStop() override;

    private:
        friend class World;

        void beforeStep(float dt);
        void afterStep();
        // Puts the object between where it was in the last two steps
        void show(float alpha);

        void build();
        void makeCollider(engine::Vector3 half);
        void putIn();
        void takeOut();
        void placeStill();
        void carry(float dt);
        // Where the middle of it should be, for where its object is now
        engine::Vector3 findMiddle() const;
        void wakeAll();

        std::unique_ptr<cyclone::RigidBody> mpBody;
        std::unique_ptr<cyclone::Collider> mpCollider;
        engine::Vector3 mOffset{}; // From the object to the middle of it, before it's turned
        engine::Vector3 mPosition{}; // The object's, where this last put or found it
        engine::Quaternion mTurn = engine::identity();
        engine::Vector3 mLastPosition{}; // The middle's, after each of the last two steps
        engine::Vector3 mNextPosition{};
        engine::Quaternion mLastTurn = engine::identity();
        engine::Quaternion mNextTurn = engine::identity();
        bool mIsIn = false; // The physics
    };
}
