#include "octree.h"

#include <algorithm>
#include <cmath>
#include "core/Assert.h"
#include "core/FixedVector.h"

using namespace cyclone;

Octree::Octree(const BoundingBox& bounds, size_t capacity, int maxDepth)
    : m_capacity(capacity == 0 ? 1 : capacity), m_maxDepth(std::clamp(maxDepth, 0, kDeepest))
{
    CORE_ASSERT(bounds.min.x < bounds.max.x && bounds.min.y < bounds.max.y && bounds.min.z < bounds.max.z);
    allocNode(bounds); // The root, at index 0
}

int Octree::allocNode(const BoundingBox& bounds)
{
    // Only grow the pool when every node in it is in use
    if (m_nodeCount == m_nodes.size())
    {
        m_nodes.emplace_back();
    }

    const int index = (int)m_nodeCount++;
    CORE_ASSERT(m_nodeCount <= m_nodes.size());
    Node& node = m_nodes[index];
    node.bounds = bounds;
    node.items.clear(); // Keeps the vector's capacity for reuse
    for (int i = 0; i < 8; i++)
    {
        node.children[i] = kNone;
    }
    node.leaf = true;
    return index;
}

bool Octree::insert(const OctreeItem& item)
{
    if (!CORE_ASSERT(isFinite(item.position)))
    {
        return false;
    }
    if (!m_nodes[0].bounds.contains(item.position))
    {
        return false;
    }

    m_nodes[findLeafFor(item)].items.push_back(item);
    m_itemCount++;
    return true;
}

void Octree::clear()
{
    clear(m_nodes[0].bounds);
}

void Octree::clear(const BoundingBox& bounds)
{
    // Copy the bounds first, since they might belong to the root that's about
    // to be reset. Every node stays allocated to be reused.
    const BoundingBox rootBounds = bounds;
    m_nodeCount = 0;
    allocNode(rootBounds);
    m_itemCount = 0;
}

int Octree::findLeafFor(const OctreeItem& item)
{
    int index = 0;
    for (int depth = 0; depth <= m_maxDepth; depth++)
    {
        if (m_nodes[index].leaf)
        {
            // A leaf with room, or one at the max depth that has to take it anyway
            if (m_nodes[index].items.size() < m_capacity || depth == m_maxDepth)
            {
                return index;
            }
            subdivide(index);
        }
        index = m_nodes[index].children[octantOf(m_nodes[index], item.position)];
        if (!CORE_ASSERT(index != kNone))
        {
            return 0;
        }
    }
    CORE_ASSERT(m_nodes[index].leaf);
    return index;
}

void Octree::subdivide(int nodeIndex)
{
    if (!CORE_ASSERT(nodeIndex >= 0 && nodeIndex < (int)m_nodeCount) || !CORE_ASSERT(m_nodes[nodeIndex].leaf))
    {
        return;
    }

    // Copy the parent's bounds first, since allocating the children can move
    // m_nodes in memory
    const BoundingBox parent = m_nodes[nodeIndex].bounds;
    const Vector3 c = parent.center();

    // Each bit of a child's index picks the high half of one axis:
    // bit 0 = x, bit 1 = y, bit 2 = z. octantOf() uses the same order.
    int children[8];
    for (int i = 0; i < 8; i++)
    {
        const Vector3 min((i & 1) ? c.x : parent.min.x, (i & 2) ? c.y : parent.min.y, (i & 4) ? c.z : parent.min.z);
        const Vector3 max((i & 1) ? parent.max.x : c.x, (i & 2) ? parent.max.y : c.y, (i & 4) ? parent.max.z : c.z);
        children[i] = allocNode(BoundingBox(min, max));
    }

    // Only link the children once every allocation is done
    Node& node = m_nodes[nodeIndex];
    for (int i = 0; i < 8; i++)
    {
        node.children[i] = children[i];
    }
    node.leaf = false;

    for (const OctreeItem& item : node.items)
    {
        // Adding to a child's item vector never resizes m_nodes, so node
        // (and the items being looped over) stay valid
        m_nodes[node.children[octantOf(node, item.position)]].items.push_back(item);
    }
    node.items.clear(); // Keeps the vector's capacity for reuse
}

int Octree::octantOf(const Node& node, Vector3 p)
{
    CORE_ASSERT(!node.leaf);
    if (!CORE_ASSERT(std::isfinite(p.x + p.y + p.z)))
    {
        return 0;
    }

    const Vector3 c = node.bounds.center();
    int octant = 0;
    if (p.x >= c.x)
    {
        octant |= 1;
    }
    if (p.y >= c.y)
    {
        octant |= 2;
    }
    if (p.z >= c.z)
    {
        octant |= 4;
    }
    return octant;
}

void Octree::queryRange(const BoundingBox& range, std::vector<OctreeItem>& out) const
{
    core::FixedVector<int, (std::size_t)kDeepest * 7 + 8> stack;
    bool hasRoom = stack.push(0);
    // Bounded: a node is visited once, from its one parent
    while (!stack.empty() && CORE_ASSERT(hasRoom))
    {
        const Node& node = m_nodes[stack.pop()];
        // Skip the whole subtree if its space misses the range
        if (!node.bounds.intersects(range))
        {
            continue;
        }
        if (node.leaf)
        {
            for (const OctreeItem& item : node.items)
            {
                if (range.contains(item.position))
                {
                    out.push_back(item);
                }
            }
            continue;
        }
        for (int i = 7; i >= 0; i--)
        {
            CORE_ASSERT(node.children[i] != kNone);
            hasRoom = stack.push(node.children[i]) && hasRoom;
        }
    }
}
