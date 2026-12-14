#pragma once

#include <cstdint>
#include <vector>

#include "core.h"
#include "keyTable.h"

namespace cyclone
{
    // An object as the broad phase sees it: a bounding sphere and the caller's id for it
    struct BroadPhaseItem
    {
        int id = 0;
        Vector3 center;
        real radius = 0;
    };

    // Two objects whose bounding volumes overlap, so the narrow phase should test them; the lower id comes first
    struct PotentialContact
    {
        int a = 0;
        int b = 0;
    };

    struct BoundingSphere
    {
        Vector3 center;
        real radius = 0;

        BoundingSphere() = default;
        BoundingSphere(const Vector3& center, real radius) : center(center), radius(radius) {}

        // The smallest sphere holding both
        BoundingSphere(const BoundingSphere& one, const BoundingSphere& two);

        [[nodiscard]] bool overlaps(const BoundingSphere& other) const;

        // How much bigger (in squared radius) this sphere would have to grow to hold other
        real getGrowth(const BoundingSphere& other) const;
        real getSize() const;
    };

    // A tree of bounding spheres (chapter 12.3). New objects go down the side that would grow least, so it stays
    // compact while objects come and go.
    class BoundingVolumeHierarchy
    {
    public:
        void insert(int id, const BoundingSphere& volume);
        [[nodiscard]] bool remove(int id);

        // For moving objects; the same as remove then insert
        void update(int id, const BoundingSphere& volume);
        void clear();
        // Makes room for this many objects, so using up to that many never allocates
        void reserve(int objects);

        void getPotentialContacts(std::vector<PotentialContact>& out);
        void query(const BoundingSphere& volume, std::vector<int>& out) const;

        int getLeafCount() const { return leafOf.size(); }
        int getDepth() const;

    private:
        static constexpr int NONE = -1;

        struct Node
        {
            BoundingSphere volume;
            int parent = NONE;
            int children[2] = { NONE, NONE };
            int id = 0;
            [[nodiscard]] bool isLeaf() const { return children[0] == NONE; }
        };

        struct NodePair
        {
            int a;
            int b;
        };

        int allocNode();
        void freeNode(int index);
        void refit(int index);
        // Puts a leaf into the tree, or takes it out and leaves its node free to use again
        void addLeaf(int id, const BoundingSphere& volume);
        void attach(int leaf);
        void detach(int leaf);
        // The inner node where a new leaf should go, and swapping one child of a node for another
        int findSibling(const BoundingSphere& volume) const;
        void replaceChild(int parent, int from, int to);
        void pairsBetween(int first, int second, std::vector<PotentialContact>& out);
        // The node after everything below this one, going down side 0 or 1 first; NONE at the end
        int nextAfter(int index, int firstSide) const;

        std::vector<Node> nodes;
        std::vector<int> freeNodes;
        KeyTable leafOf; // From a caller's id to its leaf
        std::vector<NodePair> pairStack; // Only used while finding pairs
        int root = NONE;
    };

    struct BspPlane
    {
        Vector3 normal; // Unit length
        real offset = 0; // How far the plane is from the origin along its normal
    };

    // A binary space partitioning tree (chapter 12.4.1). Hand-placed planes such as walls are used first, then it
    // splits each group across its widest direction.
    class BspTree
    {
    public:
        void build(const std::vector<BroadPhaseItem>& items, const std::vector<BspPlane>& planes = {}, int maxLeafSize = 8,
                   int maxDepth = 20);
        // Makes room for this many objects. Only a crowd where they average over 16 neighbours each needs more.
        void reserve(int objects);

        void getPotentialContacts(std::vector<PotentialContact>& out);
        void query(const BoundingSphere& volume, std::vector<int>& out) const;

        int getNodeCount() const { return (int)nodes.size(); }
        int getLeafCount() const;

    private:
        static constexpr int NONE = -1;
        static constexpr int DEEPEST = 64; // However deep maxDepth asks for
        static constexpr int COPIES = 8; // Objects on both sides of a cut are listed twice, up to this many times over

        struct Node
        {
            BspPlane plane;
            int front = NONE;
            int back = NONE;
            int firstItem = 0; // Where its items are in leafItems; leaves only
            int itemCount = 0;
        };

        // A group of objects waiting to become a node, kept in the pending list
        enum class Side
        {
            FRONT,
            BACK
        };

        struct Task
        {
            int parent;
            bool isFront;
            int first;
            int count;
            std::size_t nextPlane;
            int depth;
        };

        // Makes the node for a group, and adds the two groups it splits into to the pending ones
        void buildNode(const Task& task);
        void makeLeaf(int index, const Task& task);
        // False once crowded objects have been copied so often that cutting further only adds work
        [[nodiscard]] bool hasRoomToSplit(const Task& task) const;
        // Copies into pending everything in a group that reaches the plane's front or back, and returns how many
        int addSide(const Task& task, const BspPlane& plane, Side side);
        [[nodiscard]] bool choosePlane(const Task& task, std::size_t& nextPlane, BspPlane& plane);
        [[nodiscard]] bool separates(const Task& task, const BspPlane& plane) const;

        std::vector<BroadPhaseItem> items;
        std::vector<BspPlane> handPlanes;
        std::vector<Node> nodes;
        std::vector<int> leafItems; // Indices into items, leaf by leaf
        int maxLeafSize = 8;
        int maxDepth = 20;
        // Only used while building or finding pairs, and kept so they don't allocate every time
        std::vector<Task> tasks;
        std::vector<int> pending;
        std::vector<real> values;
        KeyTable seen;
    };

    // Grids of several cell sizes (chapter 12.4.4). Each object goes in the finest grid its size fits, so a few big
    // objects don't force big cells on many small ones. Rebuild it each frame.
    class MultiResolutionMap
    {
    public:
        explicit MultiResolutionMap(real smallestCellSize = 1, int levels = 8);

        void clear();
        // Makes room for this many objects, so using up to that many never allocates
        void reserve(int objects);
        void insert(const BroadPhaseItem& item);

        void getPotentialContacts(std::vector<PotentialContact>& out) const;
        void query(const BoundingSphere& volume, std::vector<int>& out) const;

        int getLevelOf(real radius) const;
        int getLevelCount() const { return (int)levels.size(); }

    private:
        struct Level
        {
            real cellSize = 1;
            KeyTable cells; // From a cell's key to where it is in the cells list
        };

        // The items in a cell, each pointing to the next, in the order they were added
        struct Cell
        {
            int firstItem = KeyTable::NONE;
            int lastItem = KeyTable::NONE;
        };

        static std::uint64_t key(int x, int y, int z);
        void cellOf(const Level& level, const Vector3& point, int& x, int& y, int& z) const;
        int firstIn(const Level& level, std::uint64_t cellKey) const;
        void addOversizedPairs(int index, std::vector<PotentialContact>& out) const;
        void addNearbyPairs(int index, int levelIndex, std::vector<PotentialContact>& out) const;

        std::vector<Level> levels;
        std::vector<BroadPhaseItem> items;
        std::vector<int> itemLevel;
        std::vector<int> nextItem; // The next item in the same cell, or NONE
        std::vector<Cell> cells; // Every level's
    };
}
