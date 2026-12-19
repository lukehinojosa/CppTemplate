#pragma once

namespace engine
{
    // How wide the main camera sees. The player chooses with setting::FIELD_OF_VIEW, and a game can widen or narrow that at
    // any moment, such as for aiming or speed. Game has one, and gives what it comes to to getCamera() every frame.
    struct FieldOfView
    {
        float multiplier = 1.0f; // Times as much to either side, so 0.5 zooms in twice. Change it whenever you like.
        float seconds = 0.2f; // About how long it takes to get there, or 0 for at once

        // Wider with speed, on top of that. Say how fast the player goes each frame, and it does nothing until then.
        float speed = 0.0f;
        float topSpeed = 100.0f; // Where it's widest
        float atTopSpeed = 1.3f; // How much wider that is

        bool isOn = true; // Off leaves the camera's alone, for a game that sets it by itself

        // Moves along by a frame, and gives degrees from top to bottom
        float update(float chosen, float dt);
        // Without taking any time over it, such as after cutting to another place
        void finish() { mIsFresh = true; }

    private:
        float mMultiplier = 1.0f; // What it has got to
        bool mIsFresh = true;
    };
}
