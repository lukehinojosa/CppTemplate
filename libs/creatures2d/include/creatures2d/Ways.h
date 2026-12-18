#pragma once

#include <vector>

#include <ai/GridPath.h>
#include <engine/Math.h>

#include "Creature.h"

namespace engine
{
    class Tilemap;
}

namespace creatures2d
{
    enum class MoveKind
    {
        WALK,
        CLIMB, // Along a wall, a ceiling or a pole
        JUMP,
        FALL
    };

    struct WayPoint
    {
        ai::GridPoint cell{};
        engine::Vector2 at{}; // Where its feet go, or its middle for one that clings
        MoveKind how = MoveKind::WALK; // Getting here from the one before
    };

    // Where a body with some abilities can be on a map, and how it can get from each place to the next: walking, stepping
    // up and down, dropping off edges and jumping, squeezing only through gaps it fits, and climbing if it clings
    class Ways
    {
    public:
        // While loading, or after the map changes
        void build(const engine::Tilemap& map, const Abilities& abilities);
        // The cheapest way from one place to another, which never allocates once it has been used
        [[nodiscard]] bool find(engine::Vector2 from, engine::Vector2 to, std::vector<WayPoint>& path);
        [[nodiscard]] bool canBeAt(ai::GridPoint cell) const;
        int countPlaces() const;

    private:
        struct Edge
        {
            int to = 0;
            float cost = 1.0f;
            MoveKind how = MoveKind::WALK;
        };

        struct Open
        {
            float score = 0.0f;
            int node = 0;
        };

        [[nodiscard]] bool isFree(int x, int y) const;
        [[nodiscard]] bool fits(int x, int y) const;
        [[nodiscard]] bool isStandable(int x, int y) const;
        [[nodiscard]] bool isClingable(int x, int y) const;
        [[nodiscard]] bool isClear(ai::GridPoint from, ai::GridPoint to) const;
        void addEdges(int x, int y);
        void addWalks(int x, int y);
        void addFall(int x, int y, int side);
        void addJumps(int x, int y);
        void addClimbs(int x, int y);
        void addEdge(int from, int to, float cost, MoveKind how);
        int findNear(engine::Vector2 at) const;
        engine::Vector2 findPlace(int node) const;
        int getIndex(int x, int y) const { return y * mWidth + x; }
        [[nodiscard]] bool isInside(int x, int y) const { return x >= 0 && y >= 0 && x < mWidth && y < mHeight; }
        void writePath(int start, int goal, std::vector<WayPoint>& path);

        const engine::Tilemap* mpMap = nullptr;
        Abilities mAbilities;
        int mWidth = 0;
        int mHeight = 0;
        int mTall = 1; // Cells it needs above its feet
        std::vector<bool> mIsPlace;
        std::vector<int> mFirst; // Of each place's edges, with one more at the end
        std::vector<Edge> mEdges;
        std::vector<float> mCost;
        std::vector<int> mCame;
        std::vector<MoveKind> mHow;
        std::vector<Open> mOpen;
        std::vector<int> mBackwards;
    };

    // Steers a creature along a way found by Ways
    class WayFollower
    {
    public:
        // A new way to follow, from its start
        void start(const std::vector<WayPoint>& path);
        // Each fixed step. Gives false once it's at the end, or has lost the way.
        [[nodiscard]] bool steer(Creature& creature, float speed, float dt);
        [[nodiscard]] bool isFollowing() const { return mNext < mPath.size(); }
        const std::vector<WayPoint>& getPath() const { return mPath; }

    private:
        std::vector<WayPoint> mPath;
        std::size_t mNext = 0;
        float mStuck = 0.0f;
        float mClosest = 0.0f;
    };
}
