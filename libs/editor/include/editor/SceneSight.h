#pragma once

#include <optional>

#include <engine/Camera.h>
#include <engine/Math.h>
#include <engine/Picking.h>

namespace editor
{
    // How places in the world and spots in a picture of it go together, for a camera and for where the picture is
    class SceneSight
    {
    public:
        SceneSight(const engine::Camera3D& camera, engine::Rectangle area);

        // Nothing when it's behind the eye
        std::optional<engine::Vector2> find(engine::Vector3 place) const;
        engine::Ray makeRay(engine::Vector2 spot) const;
        // How many metres one unit of the picture is there
        float findUnit(engine::Vector3 place) const;
        // From the eye to a place, one long
        engine::Vector3 findWay(engine::Vector3 place) const;
        // How far in front of the eye it is
        float findDepth(engine::Vector3 place) const { return dot(place - mPosition, mForward); }
        // Shortens a line to what's in front of the eye. False when none of it is.
        [[nodiscard]] bool clip(engine::Vector3& from, engine::Vector3& to) const;

        const engine::Rectangle& getArea() const { return mArea; }
        engine::Vector3 getForward() const { return mForward; }
        engine::Vector3 getRight() const { return mRight; }
        engine::Vector3 getUp() const { return mUp; }

    private:
        engine::Rectangle mArea;
        engine::Vector3 mPosition;
        engine::Vector3 mForward;
        engine::Vector3 mRight;
        engine::Vector3 mUp;
        float mUnit = 1.0f; // Metres for each unit of the picture, a metre away
        bool mIsFlat = false;
    };
}
