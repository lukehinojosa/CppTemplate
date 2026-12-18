#include "creatures2d/Ways.h"

#include <algorithm>
#include <cmath>
#include <limits>

#include <core/Assert.h>
#include <engine/Tilemap.h>

namespace creatures2d
{
    using engine::Vector2;

    namespace
    {
        constexpr int MOST_ACROSS = 10; // Cells a jump can go
        constexpr int MOST_UP = 8;
        constexpr int MOST_DROP = 24;
        constexpr int NEAR_CELLS = 3; // Looked round for a place to start or end at
        constexpr float JUMP_COST = 3.0f; // On top of how far it goes, so it walks when it can
        constexpr float FAR = std::numeric_limits<float>::max();
    }

    void Ways::build(const engine::Tilemap& map, const Abilities& abilities)
    {
        CORE_ASSERT(map.getWidth() > 0 && map.getHeight() > 0);
        CORE_ASSERT(abilities.height > 0.0f);
        mpMap = &map;
        mAbilities = abilities;
        mWidth = map.getWidth();
        mHeight = map.getHeight();
        const float size = abilities.canCling ? std::min(abilities.height, abilities.width) : abilities.height;
        mTall = std::max(1, (int)std::ceil(size / (float)map.getTileHeight() - 0.05f));
        const std::size_t cells = (std::size_t)mWidth * (std::size_t)mHeight;
        mIsPlace.assign(cells, false);
        for (int y = 0; y < mHeight; y++)
        {
            for (int x = 0; x < mWidth; x++)
            {
                const bool isPole = abilities.canHoldPoles && map.getShape(x, y).pole != engine::Pole::NONE;
                mIsPlace[(std::size_t)getIndex(x, y)] = fits(x, y) && (isStandable(x, y) || isPole || (abilities.canCling && isClingable(x, y)));
            }
        }
        mFirst.assign(cells + 1, 0);
        mEdges.clear();
        for (int y = 0; y < mHeight; y++)
        {
            for (int x = 0; x < mWidth; x++)
            {
                mFirst[(std::size_t)getIndex(x, y)] = (int)mEdges.size();
                if (mIsPlace[(std::size_t)getIndex(x, y)])
                {
                    addEdges(x, y);
                }
            }
        }
        mFirst[cells] = (int)mEdges.size();
        mCost.assign(cells, FAR);
        mCame.assign(cells, -1);
        mHow.assign(cells, MoveKind::WALK);
        mOpen.reserve(mEdges.size() + cells);
        mBackwards.reserve(cells);
    }

    bool Ways::isFree(int x, int y) const
    {
        return isInside(x, y) && !mpMap->getShape(x, y).isBlock();
    }

    bool Ways::fits(int x, int y) const
    {
        CORE_ASSERT(mTall >= 1);
        if (!isFree(x, y))
        {
            return false;
        }
        for (int up = 1; up < mTall; up++)
        {
            if (mpMap->getShape(x, y - up).isSolid)
            {
                return false;
            }
        }
        CORE_ASSERT(mTall >= 1);
        return true;
    }

    bool Ways::isStandable(int x, int y) const
    {
        const engine::TileShape below = mpMap->getShape(x, y + 1);
        return mpMap->getShape(x, y).isSlope() || below.isBlock() || below.isPlatform;
    }

    bool Ways::isClingable(int x, int y) const
    {
        const bool isPole = mpMap->getShape(x, y).pole != engine::Pole::NONE;
        return isPole || !isFree(x - 1, y) || !isFree(x + 1, y) || !isFree(x, y - 1) || !isFree(x, y + 1);
    }

    bool Ways::canBeAt(ai::GridPoint cell) const
    {
        return isInside(cell.x, cell.y) && mIsPlace[(std::size_t)getIndex(cell.x, cell.y)];
    }

    int Ways::countPlaces() const
    {
        return (int)std::count(mIsPlace.begin(), mIsPlace.end(), true);
    }

    void Ways::addEdge(int from, int to, float cost, MoveKind how)
    {
        CORE_ASSERT(from != to);
        CORE_ASSERT(cost > 0.0f);
        mEdges.push_back({ to, cost, how });
    }

    void Ways::addEdges(int x, int y)
    {
        CORE_ASSERT(isInside(x, y));
        if (isStandable(x, y))
        {
            addWalks(x, y);
            addFall(x, y, -1);
            addFall(x, y, 1);
            addJumps(x, y);
        }
        if (mAbilities.canCling || mpMap->getShape(x, y).pole != engine::Pole::NONE)
        {
            addClimbs(x, y);
        }
        CORE_ASSERT(mIsPlace[(std::size_t)getIndex(x, y)]);
    }

    void Ways::addWalks(int x, int y)
    {
        CORE_ASSERT(isInside(x, y));
        const bool hasHeadroom = !mpMap->getShape(x, y - mTall).isSolid;
        for (int side = -1; side <= 1; side += 2)
        {
            for (int rise = -1; rise <= 1; rise++)
            {
                const int nx = x + side;
                const int ny = y + rise;
                if (!canBeAt({ nx, ny }) || !isStandable(nx, ny) || (rise < 0 && !hasHeadroom))
                {
                    continue;
                }
                addEdge(getIndex(x, y), getIndex(nx, ny), rise == 0 ? 1.0f : 1.4f, MoveKind::WALK);
            }
        }
        CORE_ASSERT(mTall >= 1);
    }

    void Ways::addFall(int x, int y, int side)
    {
        CORE_ASSERT(side == 1 || side == -1);
        const int nx = x + side;
        if (!fits(nx, y) || isStandable(nx, y))
        {
            return;
        }
        for (int ny = y + 1; ny <= y + MOST_DROP; ny++)
        {
            if (!fits(nx, ny))
            {
                return;
            }
            if (canBeAt({ nx, ny }) && isStandable(nx, ny))
            {
                addEdge(getIndex(x, y), getIndex(nx, ny), 1.0f + (float)(ny - y) * 0.5f, MoveKind::FALL);
                return;
            }
        }
        CORE_ASSERT(side == 1 || side == -1);
    }

    void Ways::addJumps(int x, int y)
    {
        CORE_ASSERT(isInside(x, y));
        const int across = std::min((int)(mAbilities.jumpAcross / (float)mpMap->getTileWidth()), MOST_ACROSS);
        const int up = std::min((int)(mAbilities.jumpUp / (float)mpMap->getTileHeight()), MOST_UP);
        for (int dy = -up; dy <= 3; dy++)
        {
            for (int dx = -across; dx <= across; dx++)
            {
                const bool isNear = std::abs(dx) <= 1 && std::abs(dy) <= 1;
                if (isNear || !canBeAt({ x + dx, y + dy }) || !isStandable(x + dx, y + dy) || !isClear({ x, y }, { x + dx, y + dy }))
                {
                    continue;
                }
                addEdge(getIndex(x, y), getIndex(x + dx, y + dy), std::sqrt((float)(dx * dx + dy * dy)) + JUMP_COST, MoveKind::JUMP);
            }
        }
        CORE_ASSERT(across >= 0 && up >= 0);
    }

    void Ways::addClimbs(int x, int y)
    {
        CORE_ASSERT(isInside(x, y));
        for (int dy = -1; dy <= 1; dy++)
        {
            for (int dx = -1; dx <= 1; dx++)
            {
                const bool isDiagonal = dx != 0 && dy != 0;
                const bool isPoleOnly = !mAbilities.canCling && (dx != 0);
                if ((dx == 0 && dy == 0) || isPoleOnly || !canBeAt({ x + dx, y + dy }))
                {
                    continue;
                }
                if (isDiagonal && !fits(x + dx, y) && !fits(x, y + dy))
                {
                    continue; // Round the corner of a block, not through it
                }
                addEdge(getIndex(x, y), getIndex(x + dx, y + dy), isDiagonal ? 1.42f : 1.0f, MoveKind::CLIMB);
            }
        }
        CORE_ASSERT(isInside(x, y));
    }

    bool Ways::isClear(ai::GridPoint from, ai::GridPoint to) const
    {
        CORE_ASSERT(isInside(from.x, from.y) && isInside(to.x, to.y));
        const int samples = 2 * std::max(std::abs(to.x - from.x), std::abs(to.y - from.y));
        CORE_ASSERT(samples > 0);
        for (int i = 1; i < samples; i++)
        {
            const float part = (float)i / (float)samples;
            const float arc = 4.0f * part * (1.0f - part) * 1.5f; // It goes up in a curve, and needs room above the line
            const int x = (int)std::lround((float)from.x + (float)(to.x - from.x) * part);
            const int y = (int)std::lround((float)from.y + (float)(to.y - from.y) * part - arc);
            if (!fits(x, y))
            {
                return false;
            }
        }
        return true;
    }

    Vector2 Ways::findPlace(int node) const
    {
        const int x = node % mWidth;
        const int y = node / mWidth;
        const engine::Rectangle cell = mpMap->getCellArea(x, y);
        const bool isHanging = !isStandable(x, y);
        CORE_ASSERT(node >= 0 && node < mWidth * mHeight);
        return { cell.x + cell.width / 2.0f, isHanging ? cell.y + cell.height / 2.0f : cell.y + cell.height };
    }

    int Ways::findNear(Vector2 at) const
    {
        CORE_ASSERT(mpMap != nullptr);
        const ai::GridPoint middle = mpMap->getCell(at);
        int best = -1;
        float nearest = FAR;
        for (int y = middle.y - NEAR_CELLS; y <= middle.y + NEAR_CELLS; y++)
        {
            for (int x = middle.x - NEAR_CELLS; x <= middle.x + NEAR_CELLS; x++)
            {
                const float far = canBeAt({ x, y }) ? engine::distance(findPlace(getIndex(x, y)), at) : FAR;
                best = far < nearest ? getIndex(x, y) : best;
                nearest = std::min(far, nearest);
            }
        }
        CORE_ASSERT(best < mWidth * mHeight);
        return best;
    }

    bool Ways::find(Vector2 from, Vector2 to, std::vector<WayPoint>& path)
    {
        CORE_ASSERT(mCost.size() == mIsPlace.size());
        path.clear();
        const int start = mpMap != nullptr ? findNear(from) : -1;
        const int goal = start >= 0 ? findNear(to) : -1;
        if (goal < 0)
        {
            return false;
        }
        std::fill(mCost.begin(), mCost.end(), FAR);
        std::fill(mCame.begin(), mCame.end(), -1);
        mOpen.clear();
        mCost[(std::size_t)start] = 0.0f;
        mOpen.push_back({ 0.0f, start });
        const auto isLater = [](const Open& a, const Open& b) { return a.score > b.score; };
        const auto guess = [this, goal](int node) {
            const int across = node % mWidth - goal % mWidth;
            const int down = node / mWidth - goal / mWidth;
            return std::hypot((float)across, (float)down);
        };
        // Bounded: each edge is pushed at most once for each time its place gets cheaper, and there's room for that
        while (!mOpen.empty() && mOpen.size() < mOpen.capacity())
        {
            std::pop_heap(mOpen.begin(), mOpen.end(), isLater);
            const Open now = mOpen.back();
            mOpen.pop_back();
            if (now.node == goal)
            {
                writePath(start, goal, path);
                return true;
            }
            if (now.score - guess(now.node) > mCost[(std::size_t)now.node] + 1e-3f)
            {
                continue; // Found more cheaply since
            }
            for (int e = mFirst[(std::size_t)now.node]; e < mFirst[(std::size_t)now.node + 1]; e++)
            {
                const Edge& edge = mEdges[(std::size_t)e];
                const float cost = mCost[(std::size_t)now.node] + edge.cost;
                if (cost < mCost[(std::size_t)edge.to])
                {
                    mCost[(std::size_t)edge.to] = cost;
                    mCame[(std::size_t)edge.to] = now.node;
                    mHow[(std::size_t)edge.to] = edge.how;
                    mOpen.push_back({ cost + guess(edge.to), edge.to });
                    std::push_heap(mOpen.begin(), mOpen.end(), isLater);
                }
            }
        }
        CORE_ASSERT(start >= 0);
        return false;
    }

    void Ways::writePath(int start, int goal, std::vector<WayPoint>& path)
    {
        CORE_ASSERT(start >= 0 && goal >= 0);
        std::vector<int>& backwards = mBackwards;
        backwards.clear();
        // Bounded: every place on the way was reached from one found before it, so it comes back to the start
        for (int node = goal; node >= 0 && backwards.size() < mBackwards.capacity(); node = node == start ? -1 : mCame[(std::size_t)node])
        {
            backwards.push_back(node);
        }
        for (std::size_t i = backwards.size(); i-- > 0;)
        {
            const int node = backwards[i];
            path.push_back({ { node % mWidth, node / mWidth }, findPlace(node), mHow[(std::size_t)node] });
        }
        CORE_ASSERT(!path.empty());
    }

    void WayFollower::start(const std::vector<WayPoint>& path)
    {
        mPath = path;
        mNext = path.size() > 1 ? 1 : path.size();
        mStuck = 0.0f;
        mClosest = std::numeric_limits<float>::max();
    }

    bool WayFollower::steer(Creature& creature, float speed, float dt)
    {
        CORE_ASSERT(dt > 0.0f);
        if (mNext >= mPath.size())
        {
            creature.setGoal({}, 0.0f);
            return false;
        }
        const bool isClinging = creature.getDesign().style.isClinging;
        const Vector2 middle = creature.getMiddle();
        const Vector2 feet = isClinging ? middle : middle - creature.getUp() * creature.getHipHeight();
        const Vector2 way = mPath[mNext].at - feet;
        const float cell = creature.getHipHeight() * 0.5f + 6.0f;
        const bool isThere = std::abs(way.x) < cell && std::abs(way.y) < cell * 2.0f;
        if (isThere)
        {
            mNext++;
            mStuck = 0.0f;
            mClosest = std::numeric_limits<float>::max();
            return true;
        }
        if (mPath[mNext].how == MoveKind::JUMP && !creature.isInAir() && creature.getGrip() > 0.5f)
        {
            const float side = std::clamp(way.x / (std::abs(way.x) + std::abs(way.y) + cell), -0.8f, 0.8f);
            const float need = std::clamp(std::sqrt((std::max(-way.y, 0.0f) + cell) / creature.getAbilities().jumpUp), 0.55f, 1.0f);
            creature.jump(engine::normalize(Vector2{ side, -1.0f }) * need);
        }
        creature.setGoal(engine::normalize(way), speed);
        // Stuck means getting no nearer, however busy its legs are
        const float far = engine::length(way);
        mStuck = far < mClosest - cell * 0.25f ? 0.0f : mStuck + dt;
        mClosest = std::min(mClosest, far);
        CORE_ASSERT(mStuck >= 0.0f);
        return mStuck < 4.0f;
    }
}
