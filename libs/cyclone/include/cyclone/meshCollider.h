#pragma once

#include <vector>

#include "collision.h"

namespace cyclone
{
    // A box around something, with its sides along the axes
    struct Bounds
    {
        Vector3 low = Vector3(REAL_MAX, REAL_MAX, REAL_MAX);
        Vector3 high = Vector3(-REAL_MAX, -REAL_MAX, -REAL_MAX);

        void add(const Vector3& point);
        void add(const Bounds& other);
        // By this much on every side
        void grow(real amount);
        [[nodiscard]] bool overlaps(const Bounds& other) const;
        Vector3 getMiddle() const { return (low + high) * (real)0.5; }
    };

    // Triangles of any shape, for level geometry and ground. It's hollow, and things only meet a triangle's front, the
    // side its corners go round anticlockwise from. Leave it without a body, or give it one of infinite mass to move it.
    class MeshCollider : public Collider
    {
    public:
        struct Triangle
        {
            Vector3 corners[3];
            Vector3 normal; // Unit length
            // Whether each edge, from a corner to the next, sticks out. Things slide over the others without catching.
            bool isOpen[3] = { true, true, true };
        };

        // How far behind the front still counts as touching, for boxes and convex shapes. More stops fast ones falling
        // through the ground, but it has to be less than the thinnest wall.
        real thickness = (real)0.05;

        explicit MeshCollider(RigidBody* body = nullptr) : Collider(ColliderType::Mesh, body) {}

        // Three indices for each triangle. Slow for big meshes, so do it while loading.
        void setTriangles(const std::vector<Vector3>& vertices, const std::vector<int>& indices);

        const std::vector<Triangle>& getTriangles() const { return triangles; }
        real getBoundingRadius() const { return boundingRadius; }
        // In its own space
        Bounds getBounds() const { return nodes.empty() ? Bounds() : nodes[0].bounds; }

        // Calls visit(const Triangle&) for each triangle whose box overlaps this one, in the mesh's own space
        template <typename Visit> void forEachIn(const Bounds& area, Visit visit) const
        {
            walk([&area](const Bounds& bounds) { return bounds.overlaps(area); }, visit);
        }

        // The same for those in every box that isNear(const Bounds&) says yes to. It's asked again as the search goes
        // on, so it can answer no once something nearer is found.
        template <typename IsNear, typename Visit> void walk(IsNear isNear, Visit visit) const
        {
            std::size_t i = 0;
            // Bounded: each pass moves on to a later node
            while (i < nodes.size())
            {
                const Node& node = nodes[i];
                if (!isNear(node.bounds))
                {
                    i = (std::size_t)node.next;
                    continue;
                }
                for (int t = node.first; t < node.first + node.count; t++)
                {
                    visit(triangles[(std::size_t)t]);
                }
                i++;
            }
        }

    private:
        // A tree of boxes, each followed by everything inside it
        struct Node
        {
            Bounds bounds;
            int next = 0; // The node after everything inside this one
            int first = 0; // Its triangles; only the smallest boxes have any
            int count = 0;
        };

        void buildTree();
        // Tells each box where to carry on from, given where its second half starts
        void linkNodes(const std::vector<int>& seconds);
        void findOpenEdges();

        std::vector<Triangle> triangles;
        std::vector<Node> nodes;
        real boundingRadius = 0;
    };
}
