#pragma once

#include <raylib.h>

namespace engine
{
    class Headset;

    // Hold right mouse to look; WASD to move, Q/E down and up, shift to go faster, wheel to zoom
    struct FlyCamera
    {
        float moveSpeed = 10.0f;
        float lookSensitivity = 0.2f;
        float sprintMultiplier = 3.0f;

        // stick is an extra way to move, such as TouchControls' stick: right is +x, back is +y
        void update(Camera3D& camera, float dt, Vector2 stick = {});

        // The same for a player in VR: the left stick flies towards where they look, and the right one turns in steps,
        // which is easier on the stomach than turning smoothly
        void updateInHeadset(Camera3D& camera, const Headset& headset, float dt);

        float headsetMoveSpeed = 4.0f;
        float headsetTurn = 30.0f; // Degrees in each step
        bool hasTurned = false; // Waiting for the stick to come back to the middle
    };
}
