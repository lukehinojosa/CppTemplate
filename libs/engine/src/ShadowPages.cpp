#include "engine/ShadowPages.h"

#include <algorithm>
#include <cmath>
#include <cstddef>

#include "core/Assert.h"

namespace engine
{
    namespace
    {
        constexpr std::uint32_t KEPT_FRAMES = 10; // Pages count as wanted for this long, as not every one is asked for in each frame
        constexpr int FIRST_AROUND = 7; // Levels from this one always have what's round the eye, for mist and for whatever is missing
        constexpr int AROUND = 2; // Pages each way
        constexpr float LEAST_DEPTH = 500.0f;
        constexpr float MOST_DRIFT = 1.5f; // Texels a shadow may be out by as the sun moves
        constexpr float TEXEL_PER_PIXEL = 0.4f; // Coarser ones leave gaps in the shadows of what's about as thin as a pixel
        constexpr float ROOM_PER_LEVEL = 1.45f; // How much further than it's meant for a level is used, as they're rounded
        constexpr float SMALL_CASTER = 2.0f; // Metres tall, which a level is good enough for, and how many texels more
        constexpr float TALL_CASTER = 400.0f;
        constexpr int AIMED_AT_ONCE = 3; // Levels, once they've all been aimed

        int wrap(int page)
        {
            return page & (ShadowPages::CELLS - 1);
        }

        std::size_t findCell(int level, int x, int y)
        {
            CORE_ASSERT(level >= 0 && level < ShadowPages::LEVELS);
            return ((std::size_t)level * ShadowPages::CELLS + (std::size_t)wrap(y)) * ShadowPages::CELLS + (std::size_t)wrap(x);
        }

        int toPage(float place, float size)
        {
            CORE_ASSERT(size > 0.0f);
            return (int)std::floor(place / size);
        }

        // The page that shares a cell and is nearest to where the eye was
        int unwrap(int cell, int eye)
        {
            constexpr int HALF = ShadowPages::CELLS / 2;
            CORE_ASSERT(cell >= 0 && cell < ShadowPages::CELLS);
            return eye + wrap(cell - eye + HALF) - HALF;
        }

        bool isNear(const ShadowPages::Level& level, int x, int y)
        {
            CORE_ASSERT(level.isAimed);
            return std::abs(x - level.eyeX) <= ShadowPages::REACH && std::abs(y - level.eyeY) <= ShadowPages::REACH;
        }

        bool isSameAim(const ShadowPages::Level& a, const ShadowPages::Level& b)
        {
            return distance(a.toSun, b.toSun) == 0.0f && distance(a.anchor, b.anchor) == 0.0f;
        }
    }

    float ShadowPages::getTexel(int level)
    {
        CORE_ASSERT(level >= 0 && level < LEVELS);
        return FINEST * (float)(1u << (unsigned int)std::max(level, 0));
    }

    float ShadowPages::getFineness(float pixels)
    {
        CORE_ASSERT(pixels > 0.0f);
        // Never so fine that a level is used further off than its part of the table goes, as the wrong pages would be there
        constexpr float FINEST_POSSIBLE = ROOM_PER_LEVEL / (float)(REACH * INSIDE);
        CORE_ASSERT(TEXEL_PER_PIXEL > 0.0f);
        return std::max(TEXEL_PER_PIXEL / pixels, FINEST_POSSIBLE);
    }

    void ShadowPages::reset(int room)
    {
        CORE_ASSERT(room >= 0);
        CORE_ASSERT(room <= CELLS * 256);
        mPages.assign((std::size_t)room, {});
        mFree.clear();
        for (int i = room - 1; i >= 0; i--)
        {
            mFree.push_back(i);
        }
        mTable.assign(ALL_CELLS, -1);
        mInLevel = {};
        mWishes.clear();
        mToDraw.clear();
        mLevels = {};
        mHasChanged = true;
    }

    const ShadowPages::Page& ShadowPages::getPage(int which) const
    {
        CORE_ASSERT(which >= 0 && which < getRoom());
        return mPages[(std::size_t)which];
    }

    int& ShadowPages::at(int level, int x, int y)
    {
        CORE_ASSERT(!mTable.empty());
        return mTable[findCell(level, x, y)];
    }

    Vector3 ShadowPages::getMiddle(const Page& page) const
    {
        const Level& level = mLevels[(std::size_t)page.level];
        const float size = getPageSize(page.level);
        CORE_ASSERT(level.isAimed);
        return level.anchor + level.right * (((float)page.x + 0.5f) * size) + level.up * (((float)page.y + 0.5f) * size);
    }

    bool ShadowPages::needsAim(const Level& level, int number, Vector3 toSun, Vector3 eye) const
    {
        if (!level.isAimed || std::abs(dot(eye - level.anchor, level.toSun)) > mDepth * 0.25f)
        {
            return true;
        }
        const float turned = distance(level.toSun, toSun);
        const float texel = getTexel(number);
        CORE_ASSERT(turned >= 0.0f);
        return turned * (SMALL_CASTER / texel + TALL_CASTER) > MOST_DRIFT;
    }

    void ShadowPages::aim(int number, Vector3 toSun, Vector3 eye)
    {
        Level& level = mLevels[(std::size_t)number];
        const Level before = level;
        const Vector3 upright = std::abs(toSun.y) > 0.99f ? Vector3{ 0.0f, 0.0f, 1.0f } : Vector3{ 0.0f, 1.0f, 0.0f };
        level.toSun = toSun;
        level.right = normalize(cross(upright, toSun));
        level.up = cross(toSun, level.right);
        level.anchor = eye;
        level.eyeX = 0;
        level.eyeY = 0;
        level.isAimed = true;
        CORE_ASSERT(std::abs(length(level.up) - 1.0f) < 0.01f);
        const float size = getPageSize(number);
        for (int i = 0; i < getRoom(); i++)
        {
            const Page page = mPages[(std::size_t)i];
            if (!page.isUsed || page.level != number)
            {
                continue;
            }
            drop(i);
            if (mFrame - page.lastWanted <= KEPT_FRAMES)
            {
                CORE_ASSERT(before.isAimed);
                const Vector3 middle = before.anchor + before.right * (((float)page.x + 0.5f) * size) + before.up * (((float)page.y + 0.5f) * size) - eye;
                wantPage(number, toPage(dot(middle, level.right), size), toPage(dot(middle, level.up), size));
            }
        }
    }

    void ShadowPages::look(Vector3 toSun, Vector3 eye, float reach)
    {
        CORE_ASSERT(reach > 0.0f);
        CORE_ASSERT(std::abs(length(toSun) - 1.0f) < 0.01f);
        mFrame++;
        mWishes.clear();
        mHasOldest = false;
        mWantedNow = 0;
        mMissing = 0;
        mDepth = std::max(LEAST_DEPTH, reach * 2.0f);
        mLast = 0;
        // Bounded: there are only so many levels
        while (mLast < LEVELS - 1 && getPageSize(mLast) * (float)AROUND < reach)
        {
            mLast++;
        }
        int aimed = 0;
        for (int i = 0; i < LEVELS; i++)
        {
            Level& level = mLevels[(std::size_t)i];
            const bool isFree = mInLevel[(std::size_t)i].empty(); // Nothing to draw again
            if ((isFree || aimed < AIMED_AT_ONCE) && needsAim(level, i, toSun, eye))
            {
                aim(i, toSun, eye);
                aimed += isFree ? 0 : 1;
                mHasChanged = true;
            }
            const int x = toPage(dot(eye - level.anchor, level.right), getPageSize(i));
            const int y = toPage(dot(eye - level.anchor, level.up), getPageSize(i));
            mHasChanged = mHasChanged || x != level.eyeX || y != level.eyeY;
            level.eyeX = x;
            level.eyeY = y;
        }
        dropUnseen();
        wantAround();
    }

    // Before anything finer, as those fall back on these
    void ShadowPages::wantAround()
    {
        CORE_ASSERT(mLast < LEVELS);
        CORE_ASSERT(AROUND < REACH);
        for (int i = mLast; i >= std::min(FIRST_AROUND, mLast); i--)
        {
            const Level& level = mLevels[(std::size_t)i];
            for (int y = -AROUND; y <= AROUND; y++)
            {
                for (int x = -AROUND; x <= AROUND; x++)
                {
                    wantPage(i, level.eyeX + x, level.eyeY + y);
                }
            }
        }
    }

    void ShadowPages::drop(int which)
    {
        Page& page = mPages[(std::size_t)which];
        CORE_ASSERT(page.isUsed);
        CORE_ASSERT(at(page.level, page.x, page.y) == which);
        at(page.level, page.x, page.y) = -1;
        std::vector<int>& others = mInLevel[(std::size_t)page.level];
        const int last = others.back();
        others[(std::size_t)page.inLevel] = last;
        mPages[(std::size_t)last].inLevel = page.inLevel;
        others.pop_back();
        page = {};
        mFree.push_back(which);
        mHasChanged = true;
    }

    // Pages the eye has left behind would be taken for others that share their cells
    void ShadowPages::dropUnseen()
    {
        CORE_ASSERT(mFree.size() <= mPages.size());
        for (int i = 0; i < getRoom(); i++)
        {
            const Page& page = mPages[(std::size_t)i];
            const bool isStaleAndUnwanted = page.isWrong && mFrame - page.lastWanted > KEPT_FRAMES;
            if (page.isUsed && (page.level > mLast || isStaleAndUnwanted || !isNear(mLevels[(std::size_t)page.level], page.x, page.y)))
            {
                drop(i);
            }
        }
        CORE_ASSERT(mFree.size() <= mPages.size());
    }

    void ShadowPages::wantPage(int level, int x, int y)
    {
        CORE_ASSERT(level >= 0 && level < LEVELS);
        const int which = at(level, x, y);
        if (which >= 0 && mPages[(std::size_t)which].x == x && mPages[(std::size_t)which].y == y)
        {
            Page& page = mPages[(std::size_t)which];
            mWantedNow += page.lastWanted != mFrame ? 1 : 0;
            page.lastWanted = mFrame;
            return;
        }
        CORE_ASSERT(mWishes.size() < 1000000);
        mWishes.push_back({ level, x, y });
    }

    void ShadowPages::want(int number, int cellX, int cellY, const Levels& from)
    {
        if (!CORE_ASSERT(number >= 0 && number < LEVELS) || number > mLast)
        {
            return;
        }
        const Level& before = from[(std::size_t)number];
        const Level& level = mLevels[(std::size_t)number];
        if (!before.isAimed)
        {
            return;
        }
        int x = unwrap(cellX, before.eyeX);
        int y = unwrap(cellY, before.eyeY);
        if (!isSameAim(before, level))
        {
            const float size = getPageSize(number);
            const Vector3 middle = before.anchor + before.right * (((float)x + 0.5f) * size) + before.up * (((float)y + 0.5f) * size) - level.anchor;
            x = toPage(dot(middle, level.right), size);
            y = toPage(dot(middle, level.up), size);
        }
        CORE_ASSERT(level.isAimed);
        if (isNear(level, x, y))
        {
            wantPage(number, x, y);
        }
    }

    void ShadowPages::invalidate(const Box& box, Change change, int first, int last)
    {
        CORE_ASSERT(first >= 0 && last < LEVELS);
        CORE_ASSERT(box.lowest.x <= box.highest.x);
        const Vector3 middle = (box.lowest + box.highest) * 0.5f;
        const Vector3 half = (box.highest - box.lowest) * 0.5f;
        for (int i = first; i <= std::min(last, mLast); i++)
        {
            const Level& level = mLevels[(std::size_t)i];
            const float size = getPageSize(i);
            const float edge = getTexel(i) * (float)(BORDER + 1);
            const float wide = std::abs(level.right.x) * half.x + std::abs(level.right.y) * half.y + std::abs(level.right.z) * half.z + edge;
            const float tall = std::abs(level.up.x) * half.x + std::abs(level.up.y) * half.y + std::abs(level.up.z) * half.z + edge;
            const float x = dot(middle - level.anchor, level.right);
            const float y = dot(middle - level.anchor, level.up);
            const int left = toPage(x - wide, size);
            const int right = toPage(x + wide, size);
            const int bottom = toPage(y - tall, size);
            const int top = toPage(y + tall, size);
            for (const int which : mInLevel[(std::size_t)i])
            {
                Page& page = mPages[(std::size_t)which];
                if (page.x >= left && page.x <= right && page.y >= bottom && page.y <= top)
                {
                    page.isStale = true;
                    page.isWrong = page.isWrong || change == Change::MOVED;
                }
            }
        }
    }

    bool ShadowPages::makeRoom()
    {
        if (!mHasOldest)
        {
            mHasOldest = true;
            mOldest.clear();
            for (int i = 0; i < getRoom(); i++)
            {
                if (mPages[(std::size_t)i].isUsed && mFrame - mPages[(std::size_t)i].lastWanted > KEPT_FRAMES)
                {
                    mOldest.push_back(i);
                }
            }
            std::sort(mOldest.begin(), mOldest.end(), [this](int a, int b) { return mPages[(std::size_t)a].lastWanted > mPages[(std::size_t)b].lastWanted; });
        }
        if (mFree.empty() && !mOldest.empty())
        {
            const int oldest = mOldest.back();
            mOldest.pop_back();
            CORE_ASSERT(mPages[(std::size_t)oldest].isUsed);
            drop(oldest);
        }
        CORE_ASSERT(mFree.size() <= mPages.size());
        return !mFree.empty();
    }

    void ShadowPages::place(const Wish& wish)
    {
        const int there = at(wish.level, wish.x, wish.y);
        if (there >= 0)
        {
            return; // Asked for twice
        }
        mWantedNow++;
        if (!makeRoom())
        {
            mMissing++;
            return;
        }
        const int which = mFree.back();
        mFree.pop_back();
        CORE_ASSERT(!mPages[(std::size_t)which].isUsed);
        mPages[(std::size_t)which] = { wish.level, wish.x, wish.y, mFrame, 0, true, false, true, false, (int)mInLevel[(std::size_t)wish.level].size() };
        mInLevel[(std::size_t)wish.level].push_back(which);
        at(wish.level, wish.x, wish.y) = which;
        CORE_ASSERT(isNear(mLevels[(std::size_t)wish.level], wish.x, wish.y) || wish.level > mLast);
    }

    void ShadowPages::placeWishes()
    {
        CORE_ASSERT(mLast < LEVELS);
        std::stable_sort(mWishes.begin(), mWishes.end(), [](const Wish& a, const Wish& b) { return a.level > b.level; });
        for (const Wish& wish : mWishes)
        {
            if (wish.level <= mLast && isNear(mLevels[(std::size_t)wish.level], wish.x, wish.y))
            {
                place(wish);
            }
        }
        CORE_ASSERT(mMissing <= (int)mWishes.size());
    }

    std::span<const int> ShadowPages::choose(int most, int mostSwayed)
    {
        CORE_ASSERT(most > 0 && mostSwayed > 0);
        placeWishes();
        mToDraw.clear();
        mSwayed.clear();
        for (int i = 0; i < getRoom(); i++)
        {
            const Page& page = mPages[(std::size_t)i];
            if (page.isUsed && page.isStale && mFrame - page.lastWanted <= KEPT_FRAMES)
            {
                (page.isDrawn && !page.isWrong ? mSwayed : mToDraw).push_back(i);
            }
        }
        // What's missing before what's out of date
        std::sort(mToDraw.begin(), mToDraw.end(), [this](int a, int b)
        {
            const Page& one = mPages[(std::size_t)a];
            const Page& other = mPages[(std::size_t)b];
            if (one.isDrawn != other.isDrawn)
            {
                return other.isDrawn;
            }
            return one.level != other.level ? one.level > other.level : a < b;
        });
        if (mToDraw.size() > (std::size_t)most)
        {
            mMissing += (int)mToDraw.size() - most;
            mToDraw.resize((std::size_t)most);
        }
        // Then what the wind has moved, in turn
        std::sort(mSwayed.begin(), mSwayed.end(), [this](int a, int b) { return mPages[(std::size_t)a].lastDrawn < mPages[(std::size_t)b].lastDrawn; });
        const std::size_t swayed = std::min({ mSwayed.size(), (std::size_t)mostSwayed, (std::size_t)most - mToDraw.size() });
        std::sort(mSwayed.begin(), mSwayed.begin() + (std::ptrdiff_t)swayed, [this](int a, int b) { return mPages[(std::size_t)a].level > mPages[(std::size_t)b].level; });
        mToDraw.insert(mToDraw.end(), mSwayed.begin(), mSwayed.begin() + (std::ptrdiff_t)swayed);
        CORE_ASSERT(mToDraw.size() <= mPages.size());
        return mToDraw;
    }

    void ShadowPages::finish()
    {
        for (const int which : mToDraw)
        {
            Page& page = mPages[(std::size_t)which];
            CORE_ASSERT(page.isUsed);
            mHasChanged = mHasChanged || !page.isDrawn;
            page.isDrawn = true;
            page.isStale = false;
            page.isWrong = false;
            page.lastDrawn = mFrame;
        }
        CORE_ASSERT(mToDraw.size() <= mPages.size());
        mToDraw.clear();
    }

    void ShadowPages::fillLevel(std::vector<Cell>& cells, int number) const
    {
        const Level& level = mLevels[(std::size_t)number];
        const bool hasNext = number < mLast;
        const Level& next = mLevels[(std::size_t)(hasNext ? number + 1 : number)];
        const float size = getPageSize(number);
        const float nextSize = getPageSize(hasNext ? number + 1 : number);
        // From this level's pages straight to the next one's, as both are flat
        const Vector3 apart = level.anchor - next.anchor;
        const Vector4 turn = { dot(level.right, next.right) * size / nextSize, dot(level.up, next.right) * size / nextSize,
                               dot(level.right, next.up) * size / nextSize, dot(level.up, next.up) * size / nextSize };
        const Vector2 start = { dot(apart, next.right) / nextSize, dot(apart, next.up) / nextSize };
        CORE_ASSERT(level.isAimed && next.isAimed);
        for (int cellY = 0; cellY < CELLS; cellY++)
        {
            for (int cellX = 0; cellX < CELLS; cellX++)
            {
                Cell& cell = cells[((std::size_t)cellY * LEVELS + (std::size_t)number) * CELLS + (std::size_t)cellX];
                cell = {};
                const int which = mTable[findCell(number, cellX, cellY)];
                if (which >= 0 && mPages[(std::size_t)which].isDrawn)
                {
                    cell = { (std::uint8_t)(which % CELLS), (std::uint8_t)(which / CELLS), 0, 0 };
                    continue;
                }
                if (!hasNext)
                {
                    continue;
                }
                const float x = (float)unwrap(cellX, level.eyeX) + 0.5f;
                const float y = (float)unwrap(cellY, level.eyeY) + 0.5f;
                const int nextX = (int)std::floor(start.x + x * turn.x + y * turn.y);
                const int nextY = (int)std::floor(start.y + x * turn.z + y * turn.w);
                const Cell& above = cells[((std::size_t)wrap(nextY) * LEVELS + (std::size_t)number + 1) * CELLS + (std::size_t)wrap(nextX)];
                cell.levelsUp = above.levelsUp == NONE ? NONE : (std::uint8_t)(above.levelsUp + 1);
            }
        }
        CORE_ASSERT(cells.size() == mTable.size());
    }

    bool ShadowPages::fillTable(std::vector<Cell>& cells)
    {
        CORE_ASSERT(!mTable.empty());
        if (!mHasChanged)
        {
            return false;
        }
        cells.resize(mTable.size());
        std::fill(cells.begin(), cells.end(), Cell{});
        for (int i = mLast; i >= 0; i--)
        {
            fillLevel(cells, i);
        }
        mHasChanged = false;
        CORE_ASSERT(cells.size() == ALL_CELLS);
        return true;
    }

    void ShadowPages::moveOrigin(Vector3 by)
    {
        CORE_ASSERT(std::isfinite(length(by)));
        CORE_ASSERT(mLevels.size() == (std::size_t)LEVELS);
        std::for_each(mLevels.begin(), mLevels.end(), [by](Level& level) { level.anchor -= by; });
    }
}
