#include "broadPhase.h"

#include <algorithm>
#include <cmath>
#include "core/Assert.h"
#include "core/FixedVector.h"

using namespace cyclone;

namespace
{
    bool spheresOverlap(const Vector3& ca, real ra, const Vector3& cb, real rb)
    {
        const real reach = ra + rb;
        return (ca - cb).squareMagnitude() <= reach * reach;
    }

    PotentialContact makePair(int a, int b)
    {
        return a < b ? PotentialContact{ a, b } : PotentialContact{ b, a };
    }

    std::uint64_t pairKey(int a, int b)
    {
        if (a > b)
        {
            std::swap(a, b);
        }
        return ((std::uint64_t)(std::uint32_t)a << 32) | (std::uint32_t)b;
    }

    real axisOf(const Vector3& v, int axis)
    {
        return axis == 0 ? v.x : (axis == 1 ? v.y : v.z);
    }
}

BoundingSphere::BoundingSphere(const BoundingSphere& one, const BoundingSphere& two)
{
    CORE_ASSERT(one.radius >= 0);
    CORE_ASSERT(two.radius >= 0);
    const Vector3 centreOffset = two.center - one.center;
    real distance = centreOffset.squareMagnitude();
    const real radiusDiff = two.radius - one.radius;

    // One already holds the other
    if (radiusDiff * radiusDiff >= distance)
    {
        if (one.radius > two.radius)
        {
            center = one.center;
            radius = one.radius;
        }
        else
        {
            center = two.center;
            radius = two.radius;
        }
        return;
    }

    distance = real_sqrt(distance);
    radius = (distance + one.radius + two.radius) * (real)0.5;
    center = one.center;
    if (distance > 0)
    {
        center += centreOffset * ((radius - one.radius) / distance);
    }
}

bool BoundingSphere::overlaps(const BoundingSphere& other) const
{
    return spheresOverlap(center, radius, other.center, other.radius);
}

real BoundingSphere::getGrowth(const BoundingSphere& other) const
{
    const BoundingSphere combined(*this, other);
    return combined.radius * combined.radius - radius * radius;
}

real BoundingSphere::getSize() const
{
    return (real)1.333333 * (real)R_PI * radius * radius * radius;
}

void BoundingVolumeHierarchy::reserve(int objects)
{
    if (!CORE_ASSERT(objects >= 0))
    {
        return;
    }
    const std::size_t count = (std::size_t)objects * 2;
    nodes.reserve(count);
    freeNodes.reserve(count);
    // Finding pairs goes down one step at a time, so it never has more waiting than there are nodes
    pairStack.reserve(count + 1);
    leafOf.reserve(objects);
    CORE_ASSERT(pairStack.capacity() > nodes.size());
}

int BoundingVolumeHierarchy::allocNode()
{
    if (freeNodes.empty())
    {
        nodes.emplace_back();
        return (int)nodes.size() - 1;
    }
    const int index = freeNodes.back();
    if (!CORE_ASSERT(index >= 0 && index < (int)nodes.size()))
    {
        return 0;
    }
    freeNodes.pop_back();
    nodes[index] = Node();
    CORE_ASSERT(nodes[index].isLeaf());
    return index;
}

void BoundingVolumeHierarchy::freeNode(int index)
{
    freeNodes.push_back(index);
}

void BoundingVolumeHierarchy::refit(int index)
{
    for (std::size_t steps = 0; steps < nodes.size() && index != NONE; steps++)
    {
        Node& node = nodes[index];
        if (!node.isLeaf())
        {
            node.volume = BoundingSphere(nodes[node.children[0]].volume, nodes[node.children[1]].volume);
        }
        CORE_ASSERT(node.parent != index);
        index = node.parent;
    }
    CORE_ASSERT(index == NONE);
}

void BoundingVolumeHierarchy::insert(int id, const BoundingSphere& volume)
{
    if (leafOf.find((std::uint32_t)id) != NONE)
    {
        update(id, volume);
        return;
    }
    addLeaf(id, volume);
}

void BoundingVolumeHierarchy::addLeaf(int id, const BoundingSphere& volume)
{
    const int leaf = allocNode();
    nodes[leaf].volume = volume;
    nodes[leaf].id = id;
    leafOf.set((std::uint32_t)id, leaf);
    attach(leaf);
    CORE_ASSERT(root != NONE);
    CORE_ASSERT(leafOf.find((std::uint32_t)id) == leaf);
}

int BoundingVolumeHierarchy::findSibling(const BoundingSphere& volume) const
{
    if (!CORE_ASSERT(root != NONE) || !CORE_ASSERT(volume.radius >= 0))
    {
        return root;
    }
    // Down whichever side would have to grow least to take it. Next to a single object it needs a new sphere around both,
    // and all of that counts, or everything would line up behind something huge such as the ground.
    const auto findCost = [this, &volume](int child) {
        const BoundingSphere& own = nodes[child].volume;
        return own.getGrowth(volume) + (nodes[child].isLeaf() ? own.radius * own.radius : 0);
    };
    int index = root;
    for (std::size_t steps = 0; steps < nodes.size() && !nodes[index].isLeaf(); steps++)
    {
        const int c0 = nodes[index].children[0];
        const int c1 = nodes[index].children[1];
        index = findCost(c0) < findCost(c1) ? c0 : c1;
    }
    CORE_ASSERT(nodes[index].isLeaf());
    return index;
}

void BoundingVolumeHierarchy::replaceChild(int parent, int from, int to)
{
    if (parent == NONE)
    {
        CORE_ASSERT(root == from);
        root = to;
        return;
    }
    int* children = nodes[parent].children;
    CORE_ASSERT(children[0] == from || children[1] == from);
    children[children[0] == from ? 0 : 1] = to;
}

void BoundingVolumeHierarchy::attach(int leaf)
{
    if (root == NONE)
    {
        nodes[leaf].parent = NONE;
        root = leaf;
        return;
    }

    // The leaf there becomes an inner node holding the old leaf and the new one
    const int index = findSibling(nodes[leaf].volume);
    if (!CORE_ASSERT(index != leaf) || !CORE_ASSERT(nodes[leaf].isLeaf()))
    {
        return;
    }
    const int parent = nodes[index].parent;
    const int inner = allocNode();
    nodes[inner].parent = parent;
    nodes[inner].children[0] = index;
    nodes[inner].children[1] = leaf;
    nodes[index].parent = inner;
    nodes[leaf].parent = inner;
    replaceChild(parent, index, inner);
    refit(inner);
}

void BoundingVolumeHierarchy::detach(int leaf)
{
    if (!CORE_ASSERT(root != NONE) || !CORE_ASSERT(nodes[leaf].isLeaf()))
    {
        return;
    }
    const int parent = nodes[leaf].parent;
    if (parent == NONE)
    {
        root = NONE;
        return;
    }

    // The sibling takes the parent's place
    const int sibling = nodes[parent].children[0] == leaf ? nodes[parent].children[1] : nodes[parent].children[0];
    const int grand = nodes[parent].parent;
    nodes[sibling].parent = grand;
    replaceChild(grand, parent, sibling);
    freeNode(parent);
    refit(grand);
}

bool BoundingVolumeHierarchy::remove(int id)
{
    const int leaf = leafOf.find((std::uint32_t)id);
    if (leaf == NONE)
    {
        return false;
    }
    CORE_ASSERT(nodes[leaf].id == id);
    detach(leaf);
    leafOf.erase((std::uint32_t)id);
    freeNode(leaf);
    CORE_ASSERT((leafOf.size() == 0) == (root == NONE));
    return true;
}

void BoundingVolumeHierarchy::update(int id, const BoundingSphere& volume)
{
    const int leaf = leafOf.find((std::uint32_t)id);
    if (leaf == NONE)
    {
        addLeaf(id, volume);
        return;
    }
    CORE_ASSERT(nodes[leaf].id == id);
    detach(leaf);
    nodes[leaf].volume = volume;
    attach(leaf);
    CORE_ASSERT(root != NONE);
}

void BoundingVolumeHierarchy::clear()
{
    nodes.clear();
    freeNodes.clear();
    leafOf.clear();
    root = NONE;
}

int BoundingVolumeHierarchy::nextAfter(int index, int firstSide) const
{
    if (!CORE_ASSERT(index != NONE) || !CORE_ASSERT(firstSide == 0 || firstSide == 1))
    {
        return NONE;
    }
    for (std::size_t steps = 0; steps < nodes.size(); steps++)
    {
        const int parent = nodes[index].parent;
        if (parent == NONE)
        {
            return NONE;
        }
        if (nodes[parent].children[firstSide] == index)
        {
            return nodes[parent].children[1 - firstSide];
        }
        index = parent;
    }
    return NONE;
}

void BoundingVolumeHierarchy::getPotentialContacts(std::vector<PotentialContact>& out)
{
    int index = root;
    for (std::size_t steps = 0; steps < nodes.size() && index != NONE; steps++)
    {
        const Node& node = nodes[index];
        if (node.isLeaf())
        {
            index = nextAfter(index, 0);
            continue;
        }
        CORE_ASSERT(node.children[1] != NONE);
        pairsBetween(node.children[0], node.children[1], out);
        index = node.children[0];
    }
    CORE_ASSERT(index == NONE);
}

void BoundingVolumeHierarchy::pairsBetween(int first, int second, std::vector<PotentialContact>& out)
{
    if (!CORE_ASSERT(first != second) || !CORE_ASSERT(first != NONE && second != NONE))
    {
        return;
    }

    pairStack.clear();
    pairStack.push_back(NodePair{ first, second });
    // Bounded: each pair is replaced by two from further down, until both are leaves
    while (!pairStack.empty())
    {
        const NodePair pair = pairStack.back();
        pairStack.pop_back();
        const Node& na = nodes[pair.a];
        const Node& nb = nodes[pair.b];
        if (!na.volume.overlaps(nb.volume))
        {
            continue;
        }
        if (na.isLeaf() && nb.isLeaf())
        {
            out.push_back(makePair(na.id, nb.id));
        }
        // Open up the bigger of the two, unless it's a leaf
        else if (na.isLeaf() || (!nb.isLeaf() && nb.volume.getSize() > na.volume.getSize()))
        {
            pairStack.push_back(NodePair{ pair.a, nb.children[1] });
            pairStack.push_back(NodePair{ pair.a, nb.children[0] });
        }
        else
        {
            pairStack.push_back(NodePair{ na.children[1], pair.b });
            pairStack.push_back(NodePair{ na.children[0], pair.b });
        }
    }
}

void BoundingVolumeHierarchy::query(const BoundingSphere& volume, std::vector<int>& out) const
{
    if (!CORE_ASSERT(volume.radius >= 0))
    {
        return;
    }
    int index = root;
    for (std::size_t steps = 0; steps < nodes.size() && index != NONE; steps++)
    {
        const Node& node = nodes[index];
        const bool isHit = node.volume.overlaps(volume);
        if (isHit && node.isLeaf())
        {
            out.push_back(node.id);
        }
        index = isHit && !node.isLeaf() ? node.children[1] : nextAfter(index, 1);
    }
    CORE_ASSERT(index == NONE);
}

int BoundingVolumeHierarchy::getDepth() const
{
    int deepest = 0;
    int index = root;
    for (std::size_t steps = 0; steps < nodes.size() && index != NONE; steps++)
    {
        int depth = 1;
        for (int above = nodes[index].parent; above != NONE && depth <= (int)nodes.size(); above = nodes[above].parent)
        {
            depth++;
        }
        deepest = std::max(deepest, depth);
        index = nodes[index].isLeaf() ? nextAfter(index, 0) : nodes[index].children[0];
    }
    CORE_ASSERT(index == NONE);
    CORE_ASSERT(deepest <= (int)nodes.size());
    return deepest;
}

void BspTree::reserve(int objects)
{
    if (!CORE_ASSERT(objects >= 0))
    {
        return;
    }
    constexpr int NEIGHBOURS = 16;
    const std::size_t count = (std::size_t)objects;
    items.reserve(count);
    values.reserve(count);
    tasks.reserve((std::size_t)DEEPEST + 2);
    pending.reserve(count * COPIES);
    leafItems.reserve(count * COPIES);
    nodes.reserve(count * COPIES + 1);
    seen.reserve(objects * NEIGHBOURS);
    CORE_ASSERT(pending.capacity() >= count);
}

void BspTree::build(const std::vector<BroadPhaseItem>& newItems, const std::vector<BspPlane>& planes, int newMaxLeafSize, int newMaxDepth)
{
    items = newItems;
    handPlanes = planes;
    maxLeafSize = std::max(newMaxLeafSize, 1);
    maxDepth = std::clamp(newMaxDepth, 0, DEEPEST);
    nodes.clear();
    leafItems.clear();
    pending.resize(items.size());
    for (int i = 0; i < (int)items.size(); i++)
    {
        pending[i] = i;
    }

    tasks.clear();
    tasks.push_back(Task{ NONE, false, 0, (int)items.size(), 0, 0 });
    // Bounded: groups stop splitting at maxDepth
    while (!tasks.empty())
    {
        const Task task = tasks.back();
        tasks.pop_back();
        // Whatever came after this group in the list is in the tree already
        CORE_ASSERT(task.first + task.count <= (int)pending.size());
        pending.resize((std::size_t)task.first + (std::size_t)task.count);
        buildNode(task);
    }
    CORE_ASSERT(leafItems.size() >= items.size());
}

bool BspTree::separates(const Task& task, const BspPlane& plane) const
{
    if (!CORE_ASSERT(task.count >= 0) || !CORE_ASSERT(task.first + task.count <= (int)pending.size()))
    {
        return false;
    }
    int frontOnly = 0;
    int backOnly = 0;
    for (int k = task.first; k < task.first + task.count; k++)
    {
        const BroadPhaseItem& item = items[pending[k]];
        const real distance = plane.normal * item.center - plane.offset;
        if (distance > item.radius)
        {
            frontOnly++;
        }
        else if (distance < -item.radius)
        {
            backOnly++;
        }
    }
    return frontOnly > 0 && backOnly > 0;
}

bool BspTree::choosePlane(const Task& task, std::size_t& nextPlane, BspPlane& plane)
{
    if (!CORE_ASSERT(task.count > 0) || !CORE_ASSERT(nextPlane <= handPlanes.size()))
    {
        return false;
    }

    // A hand-placed plane only counts if it has objects wholly on each side
    for (; nextPlane < handPlanes.size(); nextPlane++)
    {
        if (separates(task, handPlanes[nextPlane]))
        {
            plane = handPlanes[nextPlane];
            nextPlane++;
            return true;
        }
    }

    // Otherwise the median of the centres along the axis they spread furthest on
    Vector3 low(REAL_MAX, REAL_MAX, REAL_MAX);
    Vector3 high(-REAL_MAX, -REAL_MAX, -REAL_MAX);
    for (int k = task.first; k < task.first + task.count; k++)
    {
        const Vector3& c = items[pending[k]].center;
        low = Vector3(std::min(low.x, c.x), std::min(low.y, c.y), std::min(low.z, c.z));
        high = Vector3(std::max(high.x, c.x), std::max(high.y, c.y), std::max(high.z, c.z));
    }
    const Vector3 extent = high - low;
    int axis = 0;
    if (extent.y > axisOf(extent, axis))
    {
        axis = 1;
    }
    if (extent.z > axisOf(extent, axis))
    {
        axis = 2;
    }
    if (axisOf(extent, axis) <= 0)
    {
        return false;
    }

    values.clear();
    for (int k = task.first; k < task.first + task.count; k++)
    {
        values.push_back(axisOf(items[pending[k]].center, axis));
    }
    std::nth_element(values.begin(), values.begin() + values.size() / 2, values.end());
    plane.normal = Vector3(axis == 0 ? (real)1 : 0, axis == 1 ? (real)1 : 0, axis == 2 ? (real)1 : 0);
    plane.offset = values[values.size() / 2];
    return true;
}

void BspTree::makeLeaf(int index, const Task& task)
{
    if (!CORE_ASSERT(index >= 0 && index < (int)nodes.size()) || !CORE_ASSERT(task.first + task.count <= (int)pending.size()))
    {
        return;
    }
    nodes[index].firstItem = (int)leafItems.size();
    nodes[index].itemCount = task.count;
    leafItems.insert(leafItems.end(), pending.begin() + task.first, pending.begin() + task.first + task.count);
}

bool BspTree::hasRoomToSplit(const Task& task) const
{
    CORE_ASSERT(task.count >= 0);
    CORE_ASSERT(leafItems.size() <= items.size() * COPIES);
    const std::size_t room = items.size() * COPIES;
    const std::size_t copied = leafItems.size() + pending.size() + (std::size_t)task.count * 2;
    return copied <= room && nodes.size() + tasks.size() + 2 <= room;
}

int BspTree::addSide(const Task& task, const BspPlane& plane, Side side)
{
    int count = 0;
    for (int k = task.first; k < task.first + task.count; k++)
    {
        const int i = pending[k];
        CORE_ASSERT(i >= 0 && i < (int)items.size());
        const real distance = plane.normal * items[i].center - plane.offset;
        // Straddling objects go both ways
        if (side == Side::FRONT ? distance > -items[i].radius : distance < items[i].radius)
        {
            pending.push_back(i);
            count++;
        }
    }
    CORE_ASSERT(count <= task.count);
    return count;
}

void BspTree::buildNode(const Task& task)
{
    const int index = (int)nodes.size();
    nodes.emplace_back();
    if (task.parent != NONE)
    {
        CORE_ASSERT(task.parent < index);
        (task.isFront ? nodes[task.parent].front : nodes[task.parent].back) = index;
    }

    BspPlane plane;
    std::size_t cursor = task.nextPlane;
    if (task.count <= maxLeafSize || task.depth >= maxDepth || !hasRoomToSplit(task) || !choosePlane(task, cursor, plane))
    {
        makeLeaf(index, task);
        return;
    }
    const int backFirst = (int)pending.size();
    const int backCount = addSide(task, plane, Side::BACK);
    const int frontFirst = (int)pending.size();
    const int frontCount = addSide(task, plane, Side::FRONT);

    // A cut that doesn't separate anything would go on forever
    if (frontCount == task.count && backCount == task.count)
    {
        makeLeaf(index, task);
        return;
    }
    nodes[index].plane = plane;
    CORE_ASSERT(frontFirst == backFirst + backCount);
    tasks.push_back(Task{ index, false, backFirst, backCount, cursor, task.depth + 1 });
    tasks.push_back(Task{ index, true, frontFirst, frontCount, cursor, task.depth + 1 });
}

void BspTree::getPotentialContacts(std::vector<PotentialContact>& out)
{
    seen.clear();
    for (const Node& node : nodes)
    {
        if (node.front != NONE)
        {
            continue;
        }
        CORE_ASSERT(node.firstItem + node.itemCount <= (int)leafItems.size());
        const int end = node.firstItem + node.itemCount;
        for (int i = node.firstItem; i < end; i++)
        {
            for (int j = i + 1; j < end; j++)
            {
                const BroadPhaseItem& a = items[leafItems[i]];
                const BroadPhaseItem& b = items[leafItems[j]];
                const std::uint64_t key = pairKey(a.id, b.id);
                if (spheresOverlap(a.center, a.radius, b.center, b.radius) && seen.find(key) == KeyTable::NONE)
                {
                    seen.set(key, 1);
                    out.push_back(makePair(a.id, b.id));
                }
            }
        }
    }
    CORE_ASSERT(seen.size() <= (int)out.size());
}

void BspTree::query(const BoundingSphere& volume, std::vector<int>& out) const
{
    if (nodes.empty() || !CORE_ASSERT(volume.radius >= 0))
    {
        return;
    }
    const std::size_t start = out.size();

    core::FixedVector<int, DEEPEST + 2> stack;
    bool hasRoom = stack.push(0);
    // Bounded: a node is visited once, from its one parent
    while (!stack.empty() && CORE_ASSERT(hasRoom))
    {
        const Node& node = nodes[stack.pop()];
        for (int k = node.firstItem; k < node.firstItem + node.itemCount; k++)
        {
            const BroadPhaseItem& item = items[leafItems[k]];
            if (spheresOverlap(item.center, item.radius, volume.center, volume.radius))
            {
                out.push_back(item.id);
            }
        }
        if (node.front == NONE)
        {
            continue;
        }
        const real distance = node.plane.normal * volume.center - node.plane.offset;
        if (distance < volume.radius)
        {
            hasRoom = stack.push(node.back);
        }
        if (distance > -volume.radius)
        {
            hasRoom = stack.push(node.front) && hasRoom;
        }
    }
    std::sort(out.begin() + (std::ptrdiff_t)start, out.end());
    out.erase(std::unique(out.begin() + (std::ptrdiff_t)start, out.end()), out.end());
}

int BspTree::getLeafCount() const
{
    CORE_ASSERT(nodes.empty() || leafItems.size() >= items.size());
    int count = 0;
    for (const Node& node : nodes)
    {
        if (node.front == NONE)
        {
            count++;
        }
    }
    return count;
}

MultiResolutionMap::MultiResolutionMap(real smallestCellSize, int levelCount)
{
    CORE_ASSERT(smallestCellSize > 0);
    CORE_ASSERT(levelCount > 0);
    real size = smallestCellSize > 0 ? smallestCellSize : 1;
    levels.resize(std::max(levelCount, 1));
    for (Level& level : levels)
    {
        level.cellSize = size;
        size *= 2;
    }
}

void MultiResolutionMap::clear()
{
    for (Level& level : levels)
    {
        level.cells.clear();
    }
    items.clear();
    itemLevel.clear();
    nextItem.clear();
    cells.clear();
}

void MultiResolutionMap::reserve(int objects)
{
    if (!CORE_ASSERT(objects >= 0))
    {
        return;
    }
    const std::size_t count = (std::size_t)objects;
    items.reserve(count);
    itemLevel.reserve(count);
    nextItem.reserve(count);
    cells.reserve(count);
    for (Level& level : levels)
    {
        level.cells.reserve(objects);
    }
    CORE_ASSERT(cells.capacity() >= count);
}

std::uint64_t MultiResolutionMap::key(int x, int y, int z)
{
    const std::uint64_t bias = 1u << 20;
    return (((std::uint64_t)(x + (int)bias)) & 0x1FFFFF) | ((((std::uint64_t)(y + (int)bias)) & 0x1FFFFF) << 21) |
           ((((std::uint64_t)(z + (int)bias)) & 0x1FFFFF) << 42);
}

void MultiResolutionMap::cellOf(const Level& level, const Vector3& point, int& x, int& y, int& z) const
{
    x = (int)std::floor(point.x / level.cellSize);
    y = (int)std::floor(point.y / level.cellSize);
    z = (int)std::floor(point.z / level.cellSize);
}

int MultiResolutionMap::firstIn(const Level& level, std::uint64_t cellKey) const
{
    const int cell = level.cells.find(cellKey);
    return cell == KeyTable::NONE ? KeyTable::NONE : cells[cell].firstItem;
}

int MultiResolutionMap::getLevelOf(real radius) const
{
    if (!CORE_ASSERT(radius >= 0) || !CORE_ASSERT(!levels.empty()))
    {
        return 0;
    }
    for (int i = 0; i < (int)levels.size(); i++)
    {
        if (levels[i].cellSize >= radius * 2)
        {
            return i;
        }
    }
    return (int)levels.size(); // Too big for any grid: checked against everything
}

void MultiResolutionMap::insert(const BroadPhaseItem& item)
{
    if (!CORE_ASSERT(item.radius >= 0))
    {
        return;
    }
    const int index = (int)items.size();
    items.push_back(item);
    nextItem.push_back(KeyTable::NONE);
    const int level = getLevelOf(item.radius);
    itemLevel.push_back(level);
    CORE_ASSERT(itemLevel.size() == items.size());
    if (level >= (int)levels.size())
    {
        return;
    }

    int x = 0;
    int y = 0;
    int z = 0;
    cellOf(levels[level], item.center, x, y, z);
    const std::uint64_t cellKey = key(x, y, z);
    const int known = levels[level].cells.find(cellKey);
    if (known == KeyTable::NONE)
    {
        levels[level].cells.set(cellKey, (int)cells.size());
        cells.push_back(Cell{ index, index });
        return;
    }
    nextItem[cells[known].lastItem] = index;
    cells[known].lastItem = index;
}

void MultiResolutionMap::addOversizedPairs(int index, std::vector<PotentialContact>& out) const
{
    if (!CORE_ASSERT(index >= 0 && index < (int)items.size()) || !CORE_ASSERT(itemLevel[index] >= (int)levels.size()))
    {
        return;
    }
    // Against every oversized item after it, and every smaller one
    const BroadPhaseItem& a = items[index];
    for (int j = 0; j < (int)items.size(); j++)
    {
        if (j == index || (itemLevel[j] >= (int)levels.size() && j < index))
        {
            continue;
        }
        if (spheresOverlap(a.center, a.radius, items[j].center, items[j].radius))
        {
            out.push_back(makePair(a.id, items[j].id));
        }
    }
}

void MultiResolutionMap::addNearbyPairs(int index, int levelIndex, std::vector<PotentialContact>& out) const
{
    constexpr int NEIGHBOURS = 27;
    const Level& level = levels[levelIndex];
    const BroadPhaseItem& a = items[index];
    const bool isOwnLevel = levelIndex == itemLevel[index];
    CORE_ASSERT(levelIndex >= itemLevel[index]);
    int cx = 0;
    int cy = 0;
    int cz = 0;
    cellOf(level, a.center, cx, cy, cz);
    for (int n = 0; n < NEIGHBOURS; n++)
    {
        const std::uint64_t cellKey = key(cx + n % 3 - 1, cy + n / 3 % 3 - 1, cz + n / 9 - 1);
        for (int j = firstIn(level, cellKey); j != KeyTable::NONE; j = nextItem[j])
        {
            CORE_ASSERT(nextItem[j] == KeyTable::NONE || nextItem[j] > j);
            if (isOwnLevel && j <= index)
            {
                continue;
            }
            if (spheresOverlap(a.center, a.radius, items[j].center, items[j].radius))
            {
                out.push_back(makePair(a.id, items[j].id));
            }
        }
    }
}

void MultiResolutionMap::getPotentialContacts(std::vector<PotentialContact>& out) const
{
    if (!CORE_ASSERT(nextItem.size() == items.size()))
    {
        return;
    }

    const int levelCount = (int)levels.size();
    CORE_ASSERT(itemLevel.size() == items.size());
    for (int i = 0; i < (int)items.size(); i++)
    {
        if (itemLevel[i] >= levelCount)
        {
            addOversizedPairs(i, out);
            continue;
        }
        // Its own level and every coarser one; anything that can touch it is in a neighbouring cell there
        for (int l = itemLevel[i]; l < levelCount; l++)
        {
            addNearbyPairs(i, l, out);
        }
    }
}

void MultiResolutionMap::query(const BoundingSphere& volume, std::vector<int>& out) const
{
    if (!CORE_ASSERT(volume.radius >= 0) || !CORE_ASSERT(itemLevel.size() == items.size()))
    {
        return;
    }

    for (const Level& level : levels)
    {
        // Items here are at most half a cell in radius, so widen the search by that much
        const real reach = volume.radius + level.cellSize * (real)0.5;
        int x0 = 0;
        int y0 = 0;
        int z0 = 0;
        int x1 = 0;
        int y1 = 0;
        int z1 = 0;
        cellOf(level, volume.center - Vector3(reach, reach, reach), x0, y0, z0);
        cellOf(level, volume.center + Vector3(reach, reach, reach), x1, y1, z1);
        for (int z = z0; z <= z1; z++)
        {
            for (int y = y0; y <= y1; y++)
            {
                for (int x = x0; x <= x1; x++)
                {
                    for (int j = firstIn(level, key(x, y, z)); j != KeyTable::NONE; j = nextItem[j])
                    {
                        if (spheresOverlap(items[j].center, items[j].radius, volume.center, volume.radius))
                        {
                            out.push_back(items[j].id);
                        }
                    }
                }
            }
        }
    }
    for (int j = 0; j < (int)items.size(); j++)
    {
        if (itemLevel[j] >= (int)levels.size() && spheresOverlap(items[j].center, items[j].radius, volume.center, volume.radius))
        {
            out.push_back(items[j].id);
        }
    }
}
