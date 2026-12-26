#pragma once

#include <engine/Camera.h>
#include <engine/Color.h>

#include "Component.h"

namespace objects
{
    // Where the player sees from: where its object is, facing where that faces. With several, the first that's in use counts.
    class Camera : public Component
    {
    public:
        static constexpr const char* TYPE = "Camera";

        bool isFlat = false; // Nothing looks smaller further off, as in 2D games. It also sees what's behind it then.
        float height = 10.0f; // How much of the world it sees when it's flat, from top to bottom
        engine::Color background = { 58, 68, 92, 255 }; // Behind everything when it's flat, as there's no sky then
        float fieldOfView = 0.0f; // Degrees from top to bottom, or 0 for what the player chose

        void visit(Properties& values) override;
        // Puts the game's there
        void aim(engine::Camera3D& camera) const;
        // Puts its object where that one is, such as for a script that follows someone
        void follow(const engine::Camera3D& camera) const;
    };
}
