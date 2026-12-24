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

        constexpr int FACES_ACROSS = ShadowPages::TABLE_WIDTH / ShadowLamp::CELLS; // Side by side in the table
        constexpr int FACE_ROWS = ShadowLamp::CELLS * 2; // Its sizes are below each other
        constexpr int LAMP_ALWAYS = ShadowLamp::MIPS - 1; // The coarsest is always there for lamps in sight

        std::size_t findLampCell(int face, int mip, int x, int y)
        {
            CORE_ASSERT(face >= 0 && face < ShadowLamp::MOST * ShadowLamp::FACES);
            CORE_ASSERT(x >= 0 && y >= 0 && std::max(x, y) < ShadowLamp::getCells(mip));
            const int row = ShadowPages::CELLS + face / FACES_ACROSS * FACE_ROWS + FACE_ROWS - (FACE_ROWS >> mip) + y;
            return (std::size_t)row * ShadowPages::TABLE_WIDTH + (std::size_t)(face % FACES_ACROSS * ShadowLamp::CELLS + x);
        }

        std::size_t findCell(int level, int x, int y)
        {
            CORE_ASSERT(level >= 0 && level < ShadowPages::LEVELS + ShadowPages::LAMP_LEVELS);
            if (ShadowPages::isLamp(level))
            {
                const ShadowPages::LampLevel lamp = ShadowPages::getLampLevel(level);
                return findLampCell(lamp.lamp * ShadowLamp::FACES + lamp.face, lamp.mip, x, y);
            }
            return ((std::size_t)level * ShadowPages::CELLS + (std::size_t)wrap(y)) * ShadowPages::CELLS + (std::size_t)wrap(x);
        }

        // Higher ones come first, as whatever is missing falls back on them
        int getRank(int level)
        {
            CORE_ASSERT(level >= 0);
            if (!ShadowPages::isLamp(level))
            {
                return level;
            }
            const int mip = ShadowPages::getLampLevel(level).mip;
            return mip == LAMP_ALWAYS ? ShadowPages::LEVELS : mip * 2;
        }

        bool isHigher(int level, int other)
        {
            const int rank = getRank(level);
            const int otherRank = getRank(other);
            CORE_ASSERT(rank >= 0 && otherRank >= 0);
            return rank != otherRank ? rank > otherRank : level > other;
        }

        int toCell(float place, int cells)
        {
            CORE_ASSERT(cells > 0);
            return (int)std::floor(std::clamp(place, -1.0f, (float)cells));
        }

        ShadowPages::Cell toPool(int page)
        {
            CORE_ASSERT(page >= 0 && page < ShadowPages::CELLS * 256);
            return { (std::uint8_t)(page % ShadowPages::CELLS), (std::uint8_t)(page / ShadowPages::CELLS), 0, 0 };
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

    float ShadowPages::easeCoarser(float coarser, int wanted, int room)
    {
        constexpr float FULL = 0.92f; // Of the room
        constexpr float ROOMY = 0.68f; // Low enough that going finer doesn't fill it again
        constexpr float MOST = 8.0f;
        CORE_ASSERT(coarser >= 1.0f && wanted >= 0);
        CORE_ASSERT(room > 0);
        const float share = (float)wanted / (float)room;
        if (share > FULL)
        {
            return std::min(coarser * 1.03f, MOST);
        }
        return share < ROOMY ? std::max(coarser * 0.995f, 1.0f) : coarser;
    }

    ShadowPages::LampLevel ShadowPages::getLampLevel(int level)
    {
        CORE_ASSERT(isLamp(level));
        CORE_ASSERT(level < LEVELS + LAMP_LEVELS);
        const int which = level - LEVELS;
        const int face = which / ShadowLamp::MIPS;
        return { face / ShadowLamp::FACES, face % ShadowLamp::FACES, which % ShadowLamp::MIPS };
    }

    int ShadowPages::getLevel(const LampLevel& level)
    {
        CORE_ASSERT(level.lamp >= 0 && level.lamp < ShadowLamp::MOST);
        CORE_ASSERT(level.face >= 0 && level.face < ShadowLamp::FACES && level.mip >= 0 && level.mip < ShadowLamp::MIPS);
        return LEVELS + (level.lamp * ShadowLamp::FACES + level.face) * ShadowLamp::MIPS + level.mip;
    }

    int ShadowPages::countResting() const
    {
        CORE_ASSERT(mResting.size() <= mPages.size());
        return (int)(mResting.size() - (std::size_t)std::count(mResting.begin(), mResting.end(), -1));
    }

    void ShadowPages::reset(int room, int resting)
    {
        CORE_ASSERT(room >= 0);
        CORE_ASSERT(resting >= 0 && resting <= room);
        CORE_ASSERT(room <= CELLS * 256);
        mPages.assign((std::size_t)room, {});
        mFree.clear();
        for (int i = room - 1; i >= 0; i--)
        {
            mFree.push_back(i);
        }
        mTable.assign(ALL_CELLS, -1);
        mInLevel.assign((std::size_t)LEVELS + LAMP_LEVELS, {});
        mResting.assign((std::size_t)resting, -1);
        mLamps = {};
        mHasFaceChanged.fill(true);
        mLast = -1;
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
        CORE_ASSERT(!isLamp(page.level));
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

    void ShadowPages::start()
    {
        mFrame++;
        mWishes.clear();
        mToDraw.clear();
        mHasOldest = false;
        mHasSpareResting = false;
        mWantedNow = 0;
        mMissing = 0;
        CORE_ASSERT(mInLevel.size() > (std::size_t)LEVELS);
    }

    void ShadowPages::lookWithoutSun()
    {
        start();
        mHasChanged = mHasChanged || mLast >= 0;
        mLast = -1;
        dropUnseen();
        CORE_ASSERT(mWishes.empty());
    }

    void ShadowPages::setLamp(int number, const ShadowLamp& lamp, bool isInSight)
    {
        CORE_ASSERT(number >= 0 && number < ShadowLamp::MOST);
        CORE_ASSERT(lamp.faces == 0 || lamp.range > 0.0f);
        ShadowLamp& before = mLamps[(std::size_t)number];
        const bool isSame = lamp.isSame(before);
        const bool isOther = lamp.faces != before.faces;
        before = isSame ? before : lamp;
        for (int i = 0; i < ShadowLamp::FACES * ShadowLamp::MIPS && !isSame; i++)
        {
            const int level = getLevel({ number, 0, 0 }) + i;
            const std::vector<int>& pages = mInLevel[(std::size_t)level];
            for (std::size_t j = pages.size(); j-- > 0;)
            {
                Page& page = mPages[(std::size_t)pages[j]];
                if (isOther || mFrame - page.lastWanted > KEPT_FRAMES)
                {
                    drop(pages[j]);
                    continue;
                }
                page.isStale = true;
                page.isWrong = true;
                page.isResting = false;
            }
        }
        constexpr int AROUND_LAMP = ShadowLamp::getCells(LAMP_ALWAYS);
        for (int i = 0; i < lamp.faces * AROUND_LAMP * AROUND_LAMP && isInSight; i++)
        {
            const int cell = i % (AROUND_LAMP * AROUND_LAMP);
            wantPage(getLevel({ number, i / (AROUND_LAMP * AROUND_LAMP), LAMP_ALWAYS }), cell % AROUND_LAMP, cell / AROUND_LAMP);
        }
    }

    void ShadowPages::wantOfLamp(const LampLevel& level, int x, int y)
    {
        CORE_ASSERT(x >= 0 && y >= 0);
        const bool isThere = level.lamp < ShadowLamp::MOST && level.mip < ShadowLamp::MIPS && level.face < mLamps[(std::size_t)std::clamp(level.lamp, 0, ShadowLamp::MOST - 1)].faces;
        if (isThere && std::max(x, y) < ShadowLamp::getCells(level.mip))
        {
            wantPage(getLevel(level), x, y);
        }
    }

    void ShadowPages::noteChange(int level)
    {
        CORE_ASSERT(level >= 0);
        if (!isLamp(level))
        {
            mHasChanged = true;
            return;
        }
        const LampLevel lamp = getLampLevel(level);
        CORE_ASSERT(lamp.lamp < ShadowLamp::MOST);
        mHasFaceChanged[(std::size_t)lamp.lamp * ShadowLamp::FACES + (std::size_t)lamp.face] = true;
    }

    void ShadowPages::look(Vector3 toSun, Vector3 eye, float reach)
    {
        CORE_ASSERT(reach > 0.0f);
        CORE_ASSERT(std::abs(length(toSun) - 1.0f) < 0.01f);
        start();
        const int last = mLast;
        mDepth = std::max(LEAST_DEPTH, reach * 2.0f);
        mLast = 0;
        // Bounded: there are only so many levels
        while (mLast < LEVELS - 1 && getPageSize(mLast) * (float)AROUND < reach)
        {
            mLast++;
        }
        mHasChanged = mHasChanged || mLast != last;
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
        noteChange(page.level);
        if (page.resting >= 0)
        {
            mResting[(std::size_t)page.resting] = -1;
        }
        page = {};
        mFree.push_back(which);
    }

    // Pages the eye has left behind would be taken for others that share their cells
    void ShadowPages::dropUnseen()
    {
        CORE_ASSERT(mFree.size() <= mPages.size());
        for (int i = 0; i < getRoom(); i++)
        {
            const Page& page = mPages[(std::size_t)i];
            const bool isStaleAndUnwanted = page.isWrong && mFrame - page.lastWanted > KEPT_FRAMES;
            const bool isPast = page.isUsed && !isLamp(page.level) && (page.level > mLast || !isNear(mLevels[(std::size_t)page.level], page.x, page.y));
            if (page.isUsed && (isPast || isStaleAndUnwanted))
            {
                drop(i);
            }
        }
        CORE_ASSERT(mFree.size() <= mPages.size());
    }

    void ShadowPages::wantPage(int level, int x, int y)
    {
        CORE_ASSERT(level >= 0 && level < LEVELS + LAMP_LEVELS);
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

    void ShadowPages::change(int level, Change how, const std::array<int, 4>& part)
    {
        CORE_ASSERT(level >= 0);
        CORE_ASSERT(part[0] <= part[2] && part[1] <= part[3]);
        for (const int which : mInLevel[(std::size_t)level])
        {
            Page& page = mPages[(std::size_t)which];
            if (page.x < part[0] || page.x > part[2] || page.y < part[1] || page.y > part[3])
            {
                continue;
            }
            if (how == Change::SETTLED)
            {
                page.isResting = false;
                continue;
            }
            page.isStale = true;
            page.isWrong = page.isWrong || how == Change::MOVED;
        }
    }

    void ShadowPages::invalidateAll(const Box& box, Change how)
    {
        CORE_ASSERT(box.lowest.x <= box.highest.x);
        CORE_ASSERT(box.lowest.y <= box.highest.y);
        invalidate(box, how);
        invalidateLamps(box, how);
    }

    void ShadowPages::invalidateLamps(const Box& box, Change how, int first, int last)
    {
        CORE_ASSERT(first >= 0 && last < ShadowLamp::MIPS);
        CORE_ASSERT(box.lowest.x <= box.highest.x);
        for (int number = 0; number < ShadowLamp::MOST; number++)
        {
            const ShadowLamp& lamp = mLamps[(std::size_t)number];
            if (lamp.faces == 0 || !lamp.isInRange(box))
            {
                continue;
            }
            for (int face = 0; face < lamp.faces; face++)
            {
                const ShadowLamp::Part part = lamp.findPart(face, box);
                for (int mip = first; mip <= last && part.isAny; mip++)
                {
                    const int cells = ShadowLamp::getCells(mip);
                    constexpr float EDGE = (float)(BORDER + 1) / (float)INSIDE;
                    change(getLevel({ number, face, mip }), how,
                           { toCell(part.lowest.x * (float)cells - EDGE, cells), toCell(part.lowest.y * (float)cells - EDGE, cells),
                             toCell(part.highest.x * (float)cells + EDGE, cells), toCell(part.highest.y * (float)cells + EDGE, cells) });
                }
            }
        }
    }

    void ShadowPages::invalidate(const Box& box, Change how, int first, int last)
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
            change(i, how, { toPage(x - wide, size), toPage(y - tall, size), toPage(x + wide, size), toPage(y + tall, size) });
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
    }

    void ShadowPages::placeWishes()
    {
        CORE_ASSERT(mLast < LEVELS);
        std::stable_sort(mWishes.begin(), mWishes.end(), [](const Wish& a, const Wish& b) { return isHigher(a.level, b.level); });
        for (const Wish& wish : mWishes)
        {
            if (isLamp(wish.level) || (wish.level <= mLast && isNear(mLevels[(std::size_t)wish.level], wish.x, wish.y)))
            {
                place(wish);
            }
        }
        CORE_ASSERT(mMissing <= (int)mWishes.size());
    }

    void ShadowPages::findSpareResting()
    {
        CORE_ASSERT(!mHasSpareResting);
        mHasSpareResting = true;
        mSpareResting.clear();
        // Those not drawn from for longest go to others first, after any that are free
        const auto getLast = [this](int resting)
        {
            const int page = mResting[(std::size_t)resting];
            return page < 0 ? 0 : mPages[(std::size_t)page].lastDrawn;
        };
        for (int i = 0; i < (int)mResting.size(); i++)
        {
            if (mResting[(std::size_t)i] < 0 || mFrame - getLast(i) > KEPT_FRAMES)
            {
                mSpareResting.push_back(i);
            }
        }
        std::sort(mSpareResting.begin(), mSpareResting.end(), [getLast](int a, int b) { return getLast(a) > getLast(b); });
        CORE_ASSERT(mSpareResting.size() <= mResting.size());
    }

    void ShadowPages::giveResting(int which)
    {
        Page& page = mPages[(std::size_t)which];
        CORE_ASSERT(page.isUsed);
        if (page.resting >= 0)
        {
            return;
        }
        if (!mHasSpareResting)
        {
            findSpareResting();
        }
        if (mSpareResting.empty())
        {
            return;
        }
        const int resting = mSpareResting.back();
        mSpareResting.pop_back();
        const int before = mResting[(std::size_t)resting];
        CORE_ASSERT(before != which);
        if (before >= 0)
        {
            mPages[(std::size_t)before].resting = -1;
            mPages[(std::size_t)before].isResting = false;
        }
        mResting[(std::size_t)resting] = which;
        page.resting = resting;
        page.isResting = false;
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
            return one.level != other.level ? isHigher(one.level, other.level) : a < b;
        });
        if (mToDraw.size() > (std::size_t)most)
        {
            mMissing += (int)mToDraw.size() - most;
            mToDraw.resize((std::size_t)most);
        }
        // Then what the wind has moved, in turn
        std::sort(mSwayed.begin(), mSwayed.end(), [this](int a, int b) { return mPages[(std::size_t)a].lastDrawn < mPages[(std::size_t)b].lastDrawn; });
        const std::size_t swayed = std::min({ mSwayed.size(), (std::size_t)mostSwayed, (std::size_t)most - mToDraw.size() });
        std::sort(mSwayed.begin(), mSwayed.begin() + (std::ptrdiff_t)swayed, [this](int a, int b) { return isHigher(mPages[(std::size_t)a].level, mPages[(std::size_t)b].level); });
        mToDraw.insert(mToDraw.end(), mSwayed.begin(), mSwayed.begin() + (std::ptrdiff_t)swayed);
        // Whatever is drawn again is likely to be once more
        for (const int which : mToDraw)
        {
            if (mPages[(std::size_t)which].isDrawn)
            {
                giveResting(which);
            }
        }
        CORE_ASSERT(mToDraw.size() <= mPages.size());
        return mToDraw;
    }

    void ShadowPages::finish()
    {
        for (const int which : mToDraw)
        {
            Page& page = mPages[(std::size_t)which];
            CORE_ASSERT(page.isUsed);
            if (!page.isDrawn)
            {
                noteChange(page.level);
            }
            page.isDrawn = true;
            page.isResting = page.resting >= 0;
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
                    cell = toPool(which);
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

    void ShadowPages::fillFace(std::vector<Cell>& cells, int face) const
    {
        CORE_ASSERT(face >= 0);
        CORE_ASSERT(cells.size() == mTable.size());
        for (int mip = LAMP_ALWAYS; mip >= 0; mip--)
        {
            const int across = ShadowLamp::getCells(mip);
            for (int i = 0; i < across * across; i++)
            {
                const int x = i % across;
                const int y = i / across;
                const std::size_t place = findLampCell(face, mip, x, y);
                const int which = mTable[place];
                cells[place] = {};
                if (which >= 0 && mPages[(std::size_t)which].isDrawn)
                {
                    cells[place] = toPool(which);
                }
                else if (mip < LAMP_ALWAYS)
                {
                    const std::uint8_t up = cells[findLampCell(face, mip + 1, x / 2, y / 2)].levelsUp;
                    cells[place].levelsUp = up == NONE ? NONE : (std::uint8_t)(up + 1);
                }
            }
        }
    }

    ShadowPages::Changes ShadowPages::fillTable(std::vector<Cell>& cells)
    {
        CORE_ASSERT(!mTable.empty());
        cells.resize(mTable.size());
        const bool isSun = mHasChanged;
        if (isSun)
        {
            std::fill(cells.begin(), cells.begin() + TABLE_WIDTH * CELLS, Cell{});
            for (int i = mLast; i >= 0; i--)
            {
                fillLevel(cells, i);
            }
        }
        mHasChanged = false;
        mChangedFaces.clear();
        for (std::size_t i = 0; i < mHasFaceChanged.size(); i++)
        {
            if (mHasFaceChanged[i])
            {
                fillFace(cells, (int)i);
                mChangedFaces.push_back((int)i);
            }
        }
        mHasFaceChanged.fill(false);
        CORE_ASSERT(cells.size() == ALL_CELLS);
        return { isSun, mChangedFaces };
    }

    void ShadowPages::moveOrigin(Vector3 by)
    {
        CORE_ASSERT(std::isfinite(length(by)));
        CORE_ASSERT(mLevels.size() == (std::size_t)LEVELS);
        std::for_each(mLevels.begin(), mLevels.end(), [by](Level& level) { level.anchor -= by; });
        std::for_each(mLamps.begin(), mLamps.end(), [by](ShadowLamp& lamp) { lamp.place -= by; });
    }
}
