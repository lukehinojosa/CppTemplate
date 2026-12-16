#pragma once

#include <cstddef>
#include <span>
#include <vector>

#include "Vec3.h"

namespace ai
{
    struct Triangle
    {
        Vec3 a;
        Vec3 b;
        Vec3 c;

        // Of the side its corners go round anticlockwise
        Vec3 getNormal() const { return cross(b - a, c - a).normalized(); }
    };

    // Triangles sorted so that the few near a place are quick to find, for working out where there's room to go
    class TriangleTree
    {
    public:
        struct Hit
        {
            int triangle = -1; // None when below 0
            float part = 1.0f; // Of the way along the line
            Vec3 place;
        };

        TriangleTree() = default;
        explicit TriangleTree(std::vector<Triangle> triangles);

        // The first triangle on the way from one place to another, from either side
        Hit cast(Vec3 from, Vec3 to) const;
        // Whether anything is within a distance of a line, such as a body standing up
        [[nodiscard]] bool isTouched(Vec3 from, Vec3 to, float radius) const;

        std::span<const Triangle> getTriangles() const { return mTriangles; }
        Vec3 getLowest() const { return mNodes.empty() ? Vec3{} : mNodes.front().lowest; }
        Vec3 getHighest() const { return mNodes.empty() ? Vec3{} : mNodes.front().highest; }

    private:
        // Holds the triangles from first on, or two more nodes when there are none
        struct Node
        {
            Vec3 lowest;
            Vec3 highest;
            int first = 0; // Or the first of the two nodes
            int count = 0;
        };

        void measure(Node& node) const;
        // Where to part the node's triangles, or its first when they can't be
        int sort(const Node& node);

        std::vector<Triangle> mTriangles;
        std::vector<Node> mNodes;
    };

    // Between a line and a triangle, squared
    float getDistanceSquared(Vec3 from, Vec3 to, const Triangle& triangle);
}
