#pragma once

#include <array>
#include <optional>

#include <engine/Math.h>

#include "SceneSight.h"

namespace editor
{
    enum class Tool
    {
        NONE, // Only choosing
        MOVE,
        TURN,
        SCALE
    };

    // How far things go at once while that's on
    struct Snap
    {
        bool isOn = false;
        float move = 0.5f; // Metres
        float turn = 15.0f; // Degrees
        float scale = 0.1f; // Times
    };

    // What to take hold of to move, turn or stretch something with the mouse, and how far it's then been dragged. It draws
    // nothing itself.
    class Handles
    {
    public:
        enum class Grip
        {
            NONE,
            X,
            Y,
            Z,
            YZ, // Along both, so not along x
            XZ,
            XY,
            ALL // Every way: across the picture, around the way it's looked at, or by as much each way
        };

        struct Place
        {
            engine::Vector3 middle{};
            engine::Quaternion turn = engine::identity(); // Of its axes
        };

        // Since it was taken hold of
        struct Change
        {
            engine::Vector3 moved{};
            engine::Quaternion turned = engine::identity();
            engine::Vector3 scaled = { 1.0f, 1.0f, 1.0f };
            float angle = 0.0f; // Degrees of that turn, around the axis of what's held
        };

        static constexpr float LENGTH = 92.0f; // Of an arrow, in units of the picture
        static constexpr float RING = 1.18f; // How much larger the outer one is than the others

        // Each frame, before the rest. The place is left alone while something is held.
        void put(Tool tool, const Place& place, const SceneSight& sight, bool is2D = false);
        // Only across and up, and turning the way a clock's hands do
        [[nodiscard]] bool is2D() const { return mIs2D; }
        Tool getTool() const { return mTool; }
        const Place& getPlace() const { return mPlace; }
        // How long an arrow is there, in metres
        float getSize() const { return mSize; }

        // What's under the mouse
        Grip find(engine::Vector2 spot, const SceneSight& sight) const;
        void grab(Grip grip, engine::Vector2 spot, const SceneSight& sight);
        // Where what's held has been dragged to
        const Change& drag(engine::Vector2 spot, const SceneSight& sight, const Snap& snap);
        void letGo() { mHeld = Grip::NONE; }
        Grip getHeld() const { return mHeld; }
        const Change& getChange() const { return mChange; }

        // Of x, y or z by its number, in the world
        engine::Vector3 getAxis(int axis) const;
        // Of what's held, or what it turns around
        engine::Vector3 getAxis(Grip grip, const SceneSight& sight) const;
        // Whether an arrow isn't seen from its end, where it couldn't be dragged
        [[nodiscard]] bool canUse(int axis, const SceneSight& sight) const;
        // The square to drag for two axes at once, on the side that's seen. Nothing when it's seen from its edge.
        std::optional<std::array<engine::Vector3, 4>> findSquare(int without, const SceneSight& sight) const;
        // Where a ring was taken hold of, from the middle and one long
        engine::Vector3 getStartWay() const { return mStartWay; }

    private:
        [[nodiscard]] bool isRingUnder(engine::Vector2 spot, engine::Vector3 axis, float radius, bool isHalf, const SceneSight& sight, float& nearest) const;
        Grip findRing(engine::Vector2 spot, const SceneSight& sight) const;
        Grip findArrow(engine::Vector2 spot, const SceneSight& sight) const;
        // How far along an axis through the middle the mouse is
        std::optional<float> findAlong(engine::Vector2 spot, engine::Vector3 axis, const SceneSight& sight) const;
        std::optional<engine::Vector3> findOnPlane(engine::Vector2 spot, engine::Vector3 normal, const SceneSight& sight) const;
        void move(engine::Vector2 spot, const SceneSight& sight, const Snap& snap);
        void turn(engine::Vector2 spot, const SceneSight& sight, const Snap& snap);
        void scale(engine::Vector2 spot, const SceneSight& sight, const Snap& snap);
        engine::Vector3 snapMove(engine::Vector3 moved, float step) const;

        Tool mTool = Tool::NONE;
        Place mPlace;
        float mSize = 1.0f;
        bool mIs2D = false;

        Grip mHeld = Grip::NONE;
        Change mChange;
        engine::Vector2 mStartSpot{};
        engine::Vector2 mLastSpot{};
        engine::Vector3 mStart{}; // Under the mouse, on the plane that's dragged along
        engine::Vector3 mStartWay{};
        engine::Vector3 mAxis{}; // It turns around
        float mStartAlong = 0.0f;
        float mAngle = 0.0f; // Before any snapping
        float mStartSize = 1.0f;
    };
}
