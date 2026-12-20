#pragma once

#include "Camera.h"

namespace cyclone
{
    class World;
    struct QueryFilter;
}

namespace engine
{
    // Shakes a view from knocks and explosions, harder the more there have been lately. Leave it out in VR, where moving
    // the view for the player makes them ill.
    struct CameraShake
    {
        float reach = 0.25f; // Metres at full strength
        float turn = 3.0f; // Degrees
        float speed = 18.0f;
        float calmsIn = 0.7f; // Seconds from full strength to none

        // For a 2D view, where the reach is in pixels
        static CameraShake inPixels(float reach);

        // From 0 to 1; several add up, as far as 1
        void add(float strength);
        void update(float dt);
        // After the camera has been placed, every frame
        void apply(Camera3D& camera) const;
        void apply(Camera2D& camera) const;
        float getStrength() const { return mStrength; }

    private:
        float mStrength = 0.0f;
        float mTime = 0.0f;
    };

    // Looks at someone from behind, coming closer where a wall is in the way. A distance of 0 is through their own eyes.
    // It reads no input: games pass on the mouse or stick with look().
    struct FollowCamera
    {
        float distance = 4.5f;
        float shoulder = 0.4f; // To the right of them, so they don't hide what they're facing
        float yaw = 0.0f; // Radians; 0 faces -z and turning left is positive
        float pitch = 0.25f; // Radians; looking down is positive
        float lowest = -0.9f; // For pitch
        float highest = 1.3f;
        float radius = 0.2f; // Room it needs, so walls don't cut into the view
        float smoothing = 0.08f; // Seconds it takes to catch up with steps and bumps
        float comesBackIn = 0.35f; // Seconds to move out again after a wall

        // Radians; right and down are positive
        void look(Vector2 turn);
        // Which way along the ground a stick or keys push, for walking where the camera faces. Back is +y, as on sticks.
        Vector3 getWalk(Vector2 stick) const;
        Vector3 getForward() const;

        // The focus is about at their head. The filter has to leave them out, or the camera would see them as a wall.
        void update(Camera3D& camera, Vector3 focus, float dt, const cyclone::World& world, const cyclone::QueryFilter& filter);
        // Straight there next time, such as after a jump to somewhere else
        void reset() { mHasFocus = false; }
        // See Game::onOriginMoved()
        void moveOrigin(Vector3 by) { mFocus -= by; }

    private:
        Vector3 mFocus{};
        float mRoom = 0.0f; // How far back it is now
        bool mHasFocus = false;
    };
}
