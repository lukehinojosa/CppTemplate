#pragma once

#include <vector>

#include <engine/Math.h>

namespace engine
{
    class Tilemap;
}

namespace creatures2d
{
    // Lengths are in the tilemap's pixels, with y going down, and times in seconds.

    // A round lump of a body that physics moves. How fast it goes is how far it went in the last step.
    struct Point
    {
        engine::Vector2 at{};
        engine::Vector2 before{};
        float radius = 4.0f;
        float mass = 1.0f;
        bool isSolid = true; // Meets the tiles
        bool canStand = true; // On platforms, which can be jumped up through from below
        engine::Vector2 push{}; // Speeding up, in pixels a second each second, for the next step only
        engine::Vector2 touching{}; // The way out of what it met in the last step, or nothing
    };

    enum class LinkKind
    {
        ROD, // Keeps them at its length
        ROPE // Only stops them going further apart
    };

    // Keeps two points apart. A stiffness of 1 is a bone; less is softer, such as skin or a spring.
    struct Link
    {
        int a = 0;
        int b = 0;
        float length = 1.0f;
        float stiffness = 1.0f;
        LinkKind kind = LinkKind::ROD;
    };

    // Keeps the angle at the middle one of three points, going from a round to c, near the one it was made with
    struct Bend
    {
        int a = 0;
        int b = 0;
        int c = 0;
        float angle = 0.0f; // Radians, turning towards +y from the line to a
        float stiffness = 0.5f;
    };

    // Holds a point at a place, as a hand or a foot does
    struct Pin
    {
        int point = 0;
        engine::Vector2 at{};
        float strength = 1.0f;
    };

    // Keeps the area inside a ring of points, so a blob squashes and bulges rather than shrinking
    struct Ring
    {
        int first = 0;
        int count = 0;
        float area = 0.0f;
        float stiffness = 0.5f;
    };

    struct PhysicsSettings
    {
        engine::Vector2 gravity = { 0.0f, 628.0f }; // As on Earth, for 64 pixels to a metre
        float grip = 0.93f; // How much of its speed along what it meets a point keeps, each pass
        float drag = 0.002f; // Of its speed lost in the air, each step
        int passes = 4;
    };

    // Points joined by links, bends and pins, moved together at a fixed step: bodies, tails, blobs and cloth. Each step it
    // moves them on by their speed, then puts right the links, the bends, the pins and the tiles in turn, a few times over.
    class Points
    {
    public:
        // While loading, so stepping never allocates
        void reserve(std::size_t count, std::size_t joins);

        int add(Point point);
        Point& get(int index) { return points[(std::size_t)index]; }
        const Point& get(int index) const { return points[(std::size_t)index]; }
        // At their distance now
        void link(int a, int b, float stiffness, LinkKind kind = LinkKind::ROD);
        // At their angle now
        void bend(int a, int b, int c, float stiffness);
        int keepArea(int first, int count, float stiffness);

        // Each fixed step. Without a map, nothing stops them.
        void step(const engine::Tilemap* pMap, const PhysicsSettings& settings, float dt);
        // Moved, keeping their speed
        void shift(engine::Vector2 by);
        // How fast it goes, in pixels a second
        engine::Vector2 getSpeed(int point, float dt) const;
        void setSpeed(int point, engine::Vector2 speed, float dt);

        std::vector<Point> points;
        std::vector<Link> links;
        std::vector<Bend> bends;
        std::vector<Pin> pins;
        std::vector<Ring> rings;
        float tone = 1.0f; // Times every bend's stiffness, as muscles tighten and let go

    private:
        void move(const PhysicsSettings& settings, float dt);
        void solveLinks();
        void solveBends();
        void solvePins();
        void solveRings();
    };

    // The angle from a round to b, turning towards +y, kept between -pi and pi
    float findAngle(engine::Vector2 a, engine::Vector2 b);
    float wrapAngle(float angle);
    engine::Vector2 rotate(engine::Vector2 v, float angle);
    // A quarter turn towards +y
    constexpr engine::Vector2 turnRight(engine::Vector2 v) { return { -v.y, v.x }; }
    constexpr float cross(engine::Vector2 a, engine::Vector2 b) { return a.x * b.y - a.y * b.x; }
}
