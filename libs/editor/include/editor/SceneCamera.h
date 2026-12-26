#pragma once

#include <optional>

#include <core/Data.h>
#include <engine/Camera.h>
#include <engine/Math.h>

namespace editor
{
    // The camera that the Scene window looks through. It goes around a spot in front of it, or flies, and glides to where it's
    // sent. Turns are in degrees.
    class SceneCamera
    {
    public:
        // Which way it looks from, for face()
        struct Facing
        {
            float turn = 0.0f; // To the right of -z
            float tilt = 0.0f; // Upwards
        };

        // Turns its head, where it is
        void look(float right, float up);
        // Goes around the spot
        void orbit(float right, float up);
        // Sideways, so that what's at the spot stays under the mouse. In units of a picture this high.
        void slide(engine::Vector2 by, float height);
        // Nearer to the spot, or away from it when it's less than none. In 2D it can be towards somewhere else, which stays where
        // it's seen.
        void zoom(float notches, std::optional<engine::Vector3> to = {});
        // Along its right, its up and the way it looks, until the next frame
        void fly(engine::Vector3 way, bool isFast);
        void changeSpeed(float notches);
        void setSpeed(float speed);

        // Glides to where a ball can be seen whole
        void frame(engine::Vector3 middle, float radius);
        // Glides around the spot
        void face(Facing facing);
        void place(engine::Vector3 from, engine::Vector3 at);
        // Without anything looking smaller further off, as on a map
        void setFlat(bool isFlat);
        // Straight from the front and flat, for 2D games. It only slides and zooms until it's off, or turned to another side.
        void set2D(bool is2D);

        // Once a frame. Whether it's still on the move.
        [[nodiscard]] bool update(float dt);

        engine::Camera3D get() const;
        engine::Vector3 getPosition() const { return mNow.spot - getForward() * mNow.away; }
        engine::Vector3 getForward() const;
        engine::Vector3 getSpot() const { return mNow.spot; }
        Facing getFacing() const { return mNow.facing; }
        float getAway() const { return mNow.away; }
        float getSpeed() const { return mSpeed; }
        [[nodiscard]] bool isFlat() const { return mIsFlat; }
        [[nodiscard]] bool is2D() const { return mIs2D; }
        // At once, to see this much of a flat scene around somewhere
        void show2D(engine::Vector3 middle, float height);

        core::Data save() const;
        void load(const core::Data& data);

        float fieldOfView = 60.0f;

    private:
        struct State
        {
            engine::Vector3 spot = { 0.0f, 1.0f, 0.0f };
            float away = 12.0f; // From the spot
            Facing facing = { -35.0f, -25.0f };
        };

        void glideTo(const State& state);
        // Goes on from where a glide has got to
        void settle();
        void turn(float right, float up);

        State mNow;
        State mFrom;
        State mTo;
        float mGlided = 1.0f; // From 0 to 1
        engine::Vector3 mWay{}; // Asked for this frame, in metres a second
        engine::Vector3 mVelocity{};
        float mZoomLeft = 0.0f; // Notches
        float mSpeed = 6.0f; // Metres a second
        std::optional<engine::Vector3> mZoomTo;
        bool mIsFlat = false;
        bool mIs2D = false;
        Facing mFacingBefore = { -35.0f, -25.0f }; // It was in 2D
        bool mWasFlat = false;
    };
}
