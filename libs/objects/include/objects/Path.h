#pragma once

#include <vector>

#include <engine/GroundPath.h>

#include "Component.h"

namespace objects
{
    class Ground;

    // A way along a smooth curve that's laid over the Ground: a footpath, a road, or the bed of a river. The land under it
    // isn't changed for good, so it can be moved, and where it's gone from is as it was. Of several that cross, the one that's
    // later in the Hierarchy goes over the others. The World Painter is for drawing them.
    class Path : public Component
    {
    public:
        static constexpr const char* TYPE = "Path";
        static constexpr const char* HELP = "A path or road over the ground, which can be moved afterwards";
        static constexpr float NARROWEST = 0.2f; // Metres
        static constexpr float WIDEST = 100.0f;

        // That it goes through, from its object, across and along. Up is how far above the land it is there.
        std::vector<engine::Vector3> points = { { -5.0f, 0.0f, 0.0f }, { 5.0f, 0.0f, 0.0f } };
        bool isLoop = false;
        float width = 2.0f; // Metres
        engine::GroundSurface surface = engine::GroundSurface::SOIL;
        float cover = 1.0f; // How much it hides of what's painted under it
        float ragged = 0.3f; // Metres that its edges wander by
        bool isShaping = true; // Makes the land even along it
        float evens = 6.0f; // Metres along it that bumps are evened out over
        bool falls = false; // It only ever goes down from its first point, as water does
        float depth = 0.05f; // Metres that it's sunk in
        float banks = 1.5f; // Metres beside it until the land is as it was
        bool clears = true; // No grass or plants on it

        // As a ground needs it whose middle is there in the world
        engine::GroundPath findShape(engine::Vector3 middle) const;
        // One of the points in the world, on the ground that's under it, or as high as its object where there's none
        engine::Vector3 findPlace(std::size_t point) const;
        // The point as it's kept, for a place in the world. Its height above the land is up to you.
        engine::Vector3 findPoint(engine::Vector3 place, float above = 0.0f) const;
        // All of its middle in the world, for walking along or drawing it, with places so far apart at most
        std::vector<engine::Vector3> walk(float apart = 0.5f) const;

        void visit(Properties& values) override;
        [[nodiscard]] bool findBox(engine::Box& box) override;
        [[nodiscard]] bool canSoak() const override { return false; }
        // Only where it goes over some ground
        engine::RayHit castRay(const engine::Ray& ray) override;

    private:
        // A place in the world from its object, which may be turned and stretched
        engine::Vector3 findInside(engine::Vector3 place) const;
    };
}
