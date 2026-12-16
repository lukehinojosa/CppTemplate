#include "meshCollider.h"

#include <algorithm>
#include <cmath>
#include <map>
#include <tuple>

#include "core/Assert.h"

using namespace cyclone;

namespace
{
    constexpr int MOST_IN_NODE = 4;
    constexpr real WELD = (real)0.001; // Corners this close are taken as one
    constexpr real FLAT = (real)0.01; // How far an edge has to stick out to count, as a share of the triangle's size

    Bounds boundsOf(const MeshCollider::Triangle& triangle)
    {
        Bounds bounds;
        for (const Vector3& corner : triangle.corners)
        {
            bounds.add(corner);
        }
        return bounds;
    }

    using Spot = std::tuple<long long, long long, long long>;

    Spot spotOf(const Vector3& v)
    {
        return { std::llround(v.x / WELD), std::llround(v.y / WELD), std::llround(v.z / WELD) };
    }

    struct EdgeUse
    {
        int triangle;
        int side;
    };
}

void Bounds::add(const Vector3& point)
{
    low = Vector3(std::min(low.x, point.x), std::min(low.y, point.y), std::min(low.z, point.z));
    high = Vector3(std::max(high.x, point.x), std::max(high.y, point.y), std::max(high.z, point.z));
}

void Bounds::add(const Bounds& other)
{
    add(other.low);
    add(other.high);
}

void Bounds::grow(real amount)
{
    low -= Vector3(amount, amount, amount);
    high += Vector3(amount, amount, amount);
}

bool Bounds::overlaps(const Bounds& other) const
{
    return low.x <= other.high.x && high.x >= other.low.x && low.y <= other.high.y && high.y >= other.low.y && low.z <= other.high.z &&
           high.z >= other.low.z;
}

void MeshCollider::setTriangles(const std::vector<Vector3>& vertices, const std::vector<int>& indices)
{
    CORE_ASSERT(indices.size() % 3 == 0);
    triangles.clear();
    boundingRadius = 0;
    for (std::size_t i = 0; i + 2 < indices.size(); i += 3)
    {
        Triangle triangle;
        bool isInRange = true;
        for (std::size_t c = 0; c < 3; c++)
        {
            const int index = indices[i + c];
            isInRange = isInRange && CORE_ASSERT(index >= 0 && index < (int)vertices.size());
            triangle.corners[c] = isInRange ? vertices[(std::size_t)index] : Vector3();
        }
        const Vector3 across = (triangle.corners[1] - triangle.corners[0]) % (triangle.corners[2] - triangle.corners[0]);
        // Ones with no area have no front, and hold nothing up
        if (!isInRange || across.magnitude() < (real)1e-8)
        {
            continue;
        }
        triangle.normal = across.unit();
        triangles.push_back(triangle);
        for (const Vector3& corner : triangle.corners)
        {
            boundingRadius = std::max(boundingRadius, corner.magnitude());
        }
    }
    findOpenEdges();
    buildTree();
}

void MeshCollider::findOpenEdges()
{
    using Edges = std::map<std::pair<Spot, Spot>, std::vector<EdgeUse>>;
    Edges edges;
    for (int t = 0; t < (int)triangles.size(); t++)
    {
        for (int side = 0; side < 3; side++)
        {
            const Spot a = spotOf(triangles[(std::size_t)t].corners[side]);
            const Spot b = spotOf(triangles[(std::size_t)t].corners[(side + 1) % 3]);
            edges[{ std::min(a, b), std::max(a, b) }].push_back(EdgeUse{ t, side });
        }
    }
    CORE_ASSERT(edges.size() <= triangles.size() * 3);

    for (const Edges::value_type& edge : edges)
    {
        const std::vector<EdgeUse>& uses = edge.second;
        for (const EdgeUse& use : uses)
        {
            Triangle& triangle = triangles[(std::size_t)use.triangle];
            for (const EdgeUse& other : uses)
            {
                if (other.triangle == use.triangle)
                {
                    continue;
                }
                // The neighbour's far corner is below this triangle where the edge sticks out
                const Vector3& far = triangles[(std::size_t)other.triangle].corners[(other.side + 2) % 3];
                const Vector3 toFar = far - triangle.corners[use.side];
                if (toFar * triangle.normal > -FLAT * toFar.magnitude())
                {
                    triangle.isOpen[use.side] = false;
                }
            }
        }
    }
}

void MeshCollider::buildTree()
{
    struct Task
    {
        int first;
        int count;
        int leftOf; // The node this is the second half of, or -1
    };
    nodes.clear();
    if (triangles.empty())
    {
        return;
    }
    std::vector<int> seconds; // Where each node's second half starts, or -1
    std::vector<Task> tasks = { Task{ 0, (int)triangles.size(), -1 } };
    // Bounded: each pass splits a group of triangles in two, or finishes with it
    while (!tasks.empty())
    {
        const Task task = tasks.back();
        tasks.pop_back();
        const int index = (int)nodes.size();
        if (task.leftOf >= 0)
        {
            seconds[(std::size_t)task.leftOf] = index;
        }
        Node node;
        for (int t = task.first; t < task.first + task.count; t++)
        {
            node.bounds.add(boundsOf(triangles[(std::size_t)t]));
        }
        seconds.push_back(-1);
        if (task.count <= MOST_IN_NODE)
        {
            node.first = task.first;
            node.count = task.count;
            nodes.push_back(node);
            continue;
        }
        // Halves the group along its longest side
        const Vector3 size = node.bounds.high - node.bounds.low;
        const unsigned axis = size.x >= size.y && size.x >= size.z ? 0u : (size.y >= size.z ? 1u : 2u);
        const int half = task.count / 2;
        std::nth_element(triangles.begin() + task.first, triangles.begin() + task.first + half, triangles.begin() + task.first + task.count,
                         [axis](const Triangle& a, const Triangle& b) { return boundsOf(a).getMiddle()[axis] < boundsOf(b).getMiddle()[axis]; });
        nodes.push_back(node);
        tasks.push_back(Task{ task.first + half, task.count - half, index });
        tasks.push_back(Task{ task.first, half, -1 });
    }
    linkNodes(seconds);
}

void MeshCollider::linkNodes(const std::vector<int>& seconds)
{
    if (!CORE_ASSERT(!nodes.empty()) || !CORE_ASSERT(seconds.size() == nodes.size()))
    {
        return;
    }
    nodes[0].next = (int)nodes.size();
    for (std::size_t i = 0; i < nodes.size(); i++)
    {
        if (seconds[i] >= 0)
        {
            nodes[i + 1].next = seconds[i];
            nodes[(std::size_t)seconds[i]].next = nodes[i].next;
        }
    }
    CORE_ASSERT(nodes[0].next == (int)nodes.size());
}
