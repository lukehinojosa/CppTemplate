#include "engine/LooseGrains.h"

#include <algorithm>
#include <array>
#include <cmath>

#include <core/Assert.h>
#include <cyclone/shapeQueries.h>

#include "GrainNumbers.h"
#include "engine/Conversions.h"

// What single grains do to each other and to what they fall on
namespace engine
{
    namespace
    {
        constexpr float RUBS = 0.6f; // Next to how hard it's pressed on, so it stays on slopes up to 31 degrees
        constexpr float STICKS = 0.03f; // Metres a second, for what others lie on, as only its own weight counts
        constexpr float IN_WALL = 0.03f; // Metres. Any deeper and it flew into a wall of sand.
        constexpr float STILL = 0.04f; // Metres a second
        constexpr float ALMOST_STILL = 0.4f; // On sand, where it soon belongs to the rest of it
        constexpr float LIES_AFTER = 0.4f; // Seconds
        constexpr float LEVEL = 0.84f; // How far up a slope faces that sand can stay on
        constexpr float CATCHES = 0.5f; // Metres a second, that one can have and still stay there
        constexpr std::size_t CHECKED_EVERY = 8; // Steps

        constexpr float RADIUS = LooseGrains::APART * 0.5f;
        constexpr float PULL = 9.81f;
        constexpr std::uint32_t NONE = 0;

        // Never NONE
        std::uint32_t numberCell(int x, int y, int z)
        {
            const std::uint32_t mixed = ((std::uint32_t)x * 73856093u) ^ ((std::uint32_t)y * 19349663u) ^ ((std::uint32_t)z * 83492791u);
            return (mixed ^ (mixed >> 15u)) * 2246822519u | 1u;
        }

        std::size_t findBlock(int x, int y, int z)
        {
            return (std::size_t)(numberCell(x, y, z) >> 19u);
        }

        int findPlace(float at)
        {
            return (int)std::floor(at / LooseGrains::APART);
        }
    }

    void LooseGrains::sort()
    {
        static_assert(BLOCKS == (std::size_t)1 << (32u - 19u));
        const auto divide = [](float at) { return (int)std::floor(at / (APART * 2.0f)); };
        const auto find = [divide](const Grain& grain) { return findBlock(divide(grain.place.x), divide(grain.place.y), divide(grain.place.z)); };
        mStarts.assign(BLOCKS + 1, 0);
        for (const std::int32_t which : mFree)
        {
            mStarts[find(mGrains[(std::size_t)which])]++;
        }
        std::int32_t sum = 0;
        for (std::int32_t& start : mStarts)
        {
            sum += start;
            start = sum;
        }
        mSorted.resize((std::size_t)sum);
        for (const std::int32_t which : mFree)
        {
            const Grain& grain = mGrains[(std::size_t)which];
            mSorted[(std::size_t)--mStarts[find(grain)]] = { grain.place, grain.place - mBefore[(std::size_t)which], which };
        }
        CORE_ASSERT(mStarts.back() == sum);
    }

    LooseGrains::Shove LooseGrains::findShove(std::size_t which) const
    {
        constexpr float DRY_RUBS = 0.7f; // Next to how far they're pushed apart
        constexpr float DAMP_RUBS = 2.0f;
        const Grain& grain = mGrains[which];
        const Vector3 moved = grain.place - mBefore[which];
        const float rubs = DRY_RUBS + (DAMP_RUBS - DRY_RUBS) * (float)grain.damp / 255.0f;
        const auto divide = [](float at) { return (int)std::floor((at - APART) / (APART * 2.0f)); };
        const Cell low = { divide(grain.place.x), divide(grain.place.y), divide(grain.place.z) };
        constexpr int MOST_BESIDE = 10;
        Shove shove;
        int beside = 0;
        std::array<std::size_t, 8> looked{};
        for (std::size_t i = 0; i < looked.size() && beside < MOST_BESIDE; i++)
        {
            const std::size_t cell = findBlock(low.x + (int)(i & 1u), low.y + (int)(i >> 1u & 1u), low.z + (int)(i >> 2u));
            looked[i] = cell;
            if (std::find(looked.begin(), looked.begin() + (std::ptrdiff_t)i, cell) != looked.begin() + (std::ptrdiff_t)i)
            {
                continue; // Two of them share a number
            }
            for (std::int32_t entry = mStarts[cell]; entry < mStarts[cell + 1]; entry++)
            {
                const Beside& other = mSorted[(std::size_t)entry];
                const Vector3 away = grain.place - other.place;
                const float squared = dot(away, away);
                if (squared >= APART * APART || other.which == (std::int32_t)which)
                {
                    continue;
                }
                const float far = std::sqrt(squared);
                const Vector3 way = far > 1.0e-6f ? away / far : Vector3{ 0.0f, (std::int32_t)which > other.which ? 1.0f : -1.0f, 0.0f };
                const Vector3 past = moved - other.moved;
                const Vector3 along = past - way * dot(past, way);
                const float slid = length(along);
                shove.aside = shove.aside + way * ((APART - far) * 0.5f);
                shove.rub = shove.rub - along * (0.5f * std::min(rubs * (APART - far) / std::max(slid, 1.0e-7f), 1.0f));
                beside++;
            }
        }
        CORE_ASSERT(std::isfinite(shove.aside.x));
        if (beside > 0)
        {
            const float each = 1.0f / std::max((float)beside * 0.25f, 1.0f);
            shove.aside = shove.aside * each;
            shove.rub = shove.rub * each;
        }
        return shove;
    }

    void LooseGrains::pushApart(int first, int end)
    {
        CORE_ASSERT(first <= end);
        for (int i = first; i < end; i++)
        {
            const std::size_t which = (std::size_t)mFree[(std::size_t)i];
            mShoves[which] = findShove(which);
        }
        CORE_ASSERT(mShoves.size() == mGrains.size());
    }

    // It only ever loses speed towards those it's pushed from, so a ball of sand doesn't burst
    void LooseGrains::takeShove(std::size_t which, float dt)
    {
        const Shove& shove = mShoves[which];
        Grain& grain = mGrains[which];
        const float far = length(shove.aside);
        CORE_ASSERT(dt > 0.0f);
        if (far <= 0.0f)
        {
            return;
        }
        grain.place = grain.place + shove.rub;
        grain.speed = grain.speed + shove.rub / dt;
        const Vector3 way = shove.aside / far;
        const float towards = -dot(grain.speed, way);
        grain.place = grain.place + shove.aside;
        grain.speed = towards > 0.0f ? grain.speed + way * std::min(towards, far / dt) : grain.speed;
        mTouching[which] = way.y > 0.2f ? Held::BARELY : mTouching[which];
    }

    bool LooseGrains::touchesConvex(const cyclone::ConvexCollider& convex, Vector3 from, Vector3 to, Touch& touch)
    {
        const cyclone::Vector3 start = convex.transform.transformInverse(toCyclone(from));
        const cyclone::Vector3 last = convex.transform.transformInverse(toCyclone(to));
        const cyclone::ConvexCollider::Face* pLast = nullptr;
        float in = -1.0f; // How far along it went through the last of its sides
        float nearest = -1.0e9f;
        const cyclone::ConvexCollider::Face* pNearest = nullptr;
        for (const cyclone::ConvexCollider::Face& face : convex.getFaces())
        {
            const float above = (float)(face.normal * last - face.offset) - RADIUS;
            const float before = (float)(face.normal * start - face.offset) - RADIUS;
            if (above >= 0.0f)
            {
                return false;
            }
            const float crossed = before > 0.0f ? before / (before - above) : -1.0f;
            pLast = crossed > in ? &face : pLast;
            in = std::max(in, crossed);
            pNearest = above > nearest ? &face : pNearest;
            nearest = std::max(nearest, above);
        }
        const cyclone::ConvexCollider::Face* pFace = pLast != nullptr ? pLast : pNearest;
        if (!CORE_ASSERT(pFace != nullptr))
        {
            return false;
        }
        touch.normal = toEngine(convex.transform.transformDirection(pFace->normal));
        touch.depth = RADIUS - (float)(pFace->normal * last - pFace->offset);
        CORE_ASSERT(touch.depth >= 0.0f);
        return true;
    }

    bool LooseGrains::touches(const Near& near, Vector3 from, Vector3 to, Touch& touch)
    {
        const cyclone::Collider& collider = *near.pCollider;
        const Vector3 way = to - from;
        const float far = length(way);
        if (near.reach >= 0.0f && distance(near.middle, to) > near.reach + far + RADIUS)
        {
            return false;
        }
        if (far > RADIUS)
        {
            const cyclone::ShapeHit hit = cyclone::ShapeQueries::castRay(collider, toCyclone(from), toCyclone(way / far), (cyclone::real)far);
            if (hit.isHit)
            {
                touch.normal = toEngine(hit.normal);
                touch.depth = RADIUS - dot(way, touch.normal) * (1.0f - (float)hit.distance / far);
                return touch.depth > 0.0f;
            }
        }
        if (collider.type == cyclone::ColliderType::Convex)
        {
            return touchesConvex(static_cast<const cyclone::ConvexCollider&>(collider), from, to, touch);
        }
        const cyclone::SurfacePoint surface = cyclone::ShapeQueries::findNearest(collider, toCyclone(to), (cyclone::real)RADIUS);
        touch.normal = toEngine(surface.normal);
        touch.depth = RADIUS - (float)surface.distance;
        CORE_ASSERT(std::isfinite(touch.normal.x));
        return (float)surface.distance < RADIUS;
    }

    Vector3 LooseGrains::slide(Grain& grain, const Touch& touch, Vector3 moving)
    {
        const Vector3 before = grain.speed;
        const Vector3 against = grain.speed - moving;
        const float into = -dot(against, touch.normal);
        CORE_ASSERT(std::isfinite(touch.depth));
        grain.place = grain.place + touch.normal * touch.depth;
        if (into <= 0.0f)
        {
            return {};
        }
        const Vector3 along = against + touch.normal * into;
        const float fast = length(along);
        const float left = fast > STICKS ? std::max(1.0f - RUBS * into / fast, 0.0f) : 0.0f;
        grain.speed = moving + along * left;
        CORE_ASSERT(std::isfinite(grain.speed.x));
        return grain.speed - before;
    }

    void LooseGrains::meetThings(std::size_t which, float dt)
    {
        CORE_ASSERT(dt > 0.0f);
        Grain& grain = mGrains[which];
        for (std::size_t i = 0; i < mNear.size(); i++)
        {
            const Near& near = mNear[i];
            Touch touch;
            const Vector3 at = grain.place + mMiddle;
            if (!touches(near, mBefore[which] + mMiddle, at, touch))
            {
                continue;
            }
            const Vector3 change = slide(grain, touch, near.speed + cross(near.spin, at - near.middle));
            Hit& hit = mHits[which];
            hit = { (int)i, (hit.near == (int)i ? hit.push : Vector3{}) - change };
            mTouching[which] = touch.normal.y > LEVEL ? Held::WELL : touch.normal.y > 0.2f ? std::max(mTouching[which], Held::BARELY) : mTouching[which];
        }
    }

    void LooseGrains::meetSand(std::size_t which, const LooseSand& sand, float dt)
    {
        Grain& grain = mGrains[which];
        const float deep = sand.getHeightAt(grain.place.x, grain.place.z) - grain.place.y;
        CORE_ASSERT(std::isfinite(deep));
        if (deep <= -RADIUS * 0.5f)
        {
            return;
        }
        const bool isLoose = sand.isLoose(sand.findPoint(grain.place.x, grain.place.z));
        if (deep > IN_WALL && isLoose)
        {
            grain.place = mBefore[which];
            grain.state = sand.isLoose(sand.findPoint(grain.place.x, grain.place.z)) ? State::GONE : grain.state;
            return;
        }
        const float cell = sand.getCell();
        const auto read = [&sand, &grain](float x, float z) { return sand.getHeightAt(grain.place.x + x, grain.place.z + z); };
        const Vector3 normal = normalize(Vector3{ read(-cell, 0.0f) - read(cell, 0.0f), 2.0f * cell, read(0.0f, -cell) - read(0.0f, cell) });
        slide(grain, { normal, (deep + RADIUS * 0.5f) * normal.y }, {});
        if (!isLoose)
        {
            mTouching[which] = Held::WELL;
            return;
        }
        grain.waited = length(grain.speed) < ALMOST_STILL ? grain.waited + dt : 0.0f;
        grain.state = grain.waited > 0.06f + takeShare(grain.look, 0) * 0.2f ? State::GONE : grain.state;
    }

    // For what's stuck somewhere, such as between two rocks
    void LooseGrains::rest(std::size_t which, float dt)
    {
        Grain& grain = mGrains[which];
        CORE_ASSERT(grain.state == State::FREE);
        grain.waited = isStill(which, dt) ? grain.waited + dt : 0.0f;
        if (grain.waited > LIES_AFTER)
        {
            grain.state = State::LYING;
            grain.speed = {};
        }
    }

    bool LooseGrains::isStill(std::size_t which, float dt) const
    {
        CORE_ASSERT(dt > 0.0f);
        CORE_ASSERT(which < mBefore.size());
        return distance(mGrains[which].place, mBefore[which]) < STILL * dt;
    }

    void LooseGrains::sinkIn(std::size_t which, float dt)
    {
        constexpr float WEDGED_FOR = 0.2f; // Seconds, which is less than until it would lie there
        constexpr int DEEPEST = 3; // Cells
        Grain& grain = mGrains[which];
        CORE_ASSERT(grain.state == State::FREE);
        if (!isStill(which, dt))
        {
            return;
        }
        grain.waited += dt;
        const Vector3 at = grain.place + mMiddle;
        Touch touch;
        const bool isWedged = grain.waited > WEDGED_FOR && std::none_of(mNear.begin(), mNear.end(), [&at, &touch](const Near& near) { return touches(near, at, at - Vector3{ 0.0f, APART * 0.45f, 0.0f }, touch); });
        const Cell cell = findCellOf(grain.place);
        for (int down = 0; down < DEEPEST && isWedged && !isTaken({ cell.x, cell.y - down, cell.z }); down++)
        {
            const Cell lower = { cell.x, cell.y - down, cell.z };
            if (isOnOthers(lower))
            {
                grain.place.y = down > 0 ? ((float)lower.y + 0.3f) * APART : grain.place.y;
                grain.state = State::LYING;
                grain.speed = {};
                takeCell(lower);
                return;
            }
        }
    }

    LooseGrains::Cell LooseGrains::findCellOf(Vector3 place)
    {
        return { findPlace(place.x), findPlace(place.y), findPlace(place.z) };
    }

    bool LooseGrains::isTaken(Cell cell) const
    {
        const std::uint32_t number = numberCell(cell.x, cell.y, cell.z);
        std::size_t at = number % PLACES;
        CORE_ASSERT(mTaken.size() == PLACES);
        while (mTakenCount > 0 && mTaken[at] != NONE && mTaken[at] != number) // Bounded: there's room for more than there can be grains
        {
            at = (at + 1) % PLACES;
        }
        return mTakenCount > 0 && mTaken[at] == number;
    }

    bool LooseGrains::isOnOthers(Cell cell) const
    {
        bool isOn = false;
        for (int i = 0; i < 9 && !isOn; i++)
        {
            isOn = isTaken({ cell.x + i % 3 - 1, cell.y - 1, cell.z + i / 3 - 1 });
        }
        return isOn;
    }

    void LooseGrains::takeCell(Cell cell)
    {
        const std::uint32_t number = numberCell(cell.x, cell.y, cell.z);
        std::size_t at = number % PLACES;
        CORE_ASSERT(mTaken.size() == PLACES);
        while (mTaken[at] != NONE && mTaken[at] != number) // Bounded: as above
        {
            at = (at + 1) % PLACES;
        }
        mTakenCount += mTaken[at] == NONE ? 1 : 0;
        mTaken[at] = number;
    }

    void LooseGrains::takeCells()
    {
        mTaken.assign(PLACES, NONE);
        mTakenCount = 0;
        for (const Grain& grain : mGrains)
        {
            grain.state == State::LYING ? takeCell(findCellOf(grain.place)) : void();
        }
        CORE_ASSERT(mTaken.size() > MOST);
    }

    // To where there's nothing beside it nor below that, one way or another
    bool LooseGrains::roll(Grain& grain, Cell cell, std::uint32_t mixed) const
    {
        constexpr float ROLLS = 0.3f; // Metres a second
        constexpr float FURTHER = 0.6f; // How many also look two cells away, which makes slopes less steep
        const int furthest = takeShare(mixed, 8) < FURTHER ? 2 : 1;
        CORE_ASSERT(grain.state == State::FREE);
        for (int i = 0; i < 8 * furthest; i++)
        {
            const int turn = (int)((mixed + (std::uint32_t)i) % 8u);
            const int far = i / 8 + 1;
            const int x = turn < 3 ? -1 : turn < 5 ? 0 : 1;
            const int z = turn < 3 ? turn - 1 : turn < 5 ? (turn - 3) * 2 - 1 : turn - 6;
            const bool isOpen = !isTaken({ cell.x + x, cell.y, cell.z + z }) && (far == 1 || !isTaken({ cell.x + x * 2, cell.y, cell.z + z * 2 }));
            if (isOpen && !isTaken({ cell.x + x * far, cell.y - 1, cell.z + z * far }))
            {
                const Vector3 way = normalize(Vector3{ (float)x, 0.0f, (float)z });
                grain.speed = way * ROLLS;
                return true;
            }
        }
        return false;
    }

    void LooseGrains::stack(float dt)
    {
        constexpr float ROLLS_FOR = 0.7f; // Seconds at most
        constexpr int HIGHEST = 24; // Cells that one looks up for a free one
        CORE_ASSERT(dt > 0.0f);
        for (const std::int32_t which : mFree)
        {
            const std::size_t i = (std::size_t)which;
            Grain& grain = mGrains[i];
            if (grain.state != State::FREE)
            {
                continue;
            }
            Cell cell = findCellOf(grain.place);
            const bool isInside = isTaken(cell);
            if (isInside && !isTaken(findCellOf(mBefore[i])))
            {
                grain.place = mBefore[i];
                cell = findCellOf(grain.place);
            }
            for (int up = 0; up < HIGHEST && isTaken(cell); up++)
            {
                cell.y++;
                grain.place.y = ((float)cell.y + 0.3f) * APART;
            }
            const bool isOnThing = mTouching[i] == Held::WELL;
            const bool isOnOne = isTaken({ cell.x, cell.y - 1, cell.z });
            if (!isOnThing && !isOnOne)
            {
                grain.speed = isInside ? grain.speed * 0.5f : grain.speed;
                sinkIn(i, dt);
                continue;
            }
            grain.waited += dt;
            const bool isTired = grain.waited > ROLLS_FOR;
            const std::uint32_t mixed = mixNumber(i + (std::size_t)grain.look * 77);
            if (!isOnThing && !isTired && roll(grain, cell, mixed))
            {
                continue;
            }
            if (!isTired && length(grain.speed) > CATCHES + PULL * dt)
            {
                grain.speed = isOnOne ? Vector3{ grain.speed.x * 0.6f, 0.0f, grain.speed.z * 0.6f } : grain.speed;
                continue;
            }
            grain.state = State::LYING;
            grain.speed = {};
            takeCell(cell);
        }
    }

    void LooseGrains::check(std::size_t which, const LooseSand& sand)
    {
        Grain& grain = mGrains[which];
        const Vector3 at = grain.place + mMiddle;
        const Cell cell = findCellOf(grain.place);
        CORE_ASSERT(grain.state == State::LYING);
        bool isHeld = grain.place.y < sand.getHeightAt(grain.place.x, grain.place.z) + APART && !sand.isLoose(sand.findPoint(grain.place.x, grain.place.z));
        isHeld = isHeld || isOnOthers(cell);
        bool isPushed = false;
        for (std::size_t i = 0; i < mNear.size() && !isPushed; i++)
        {
            Touch touch;
            if (touches(mNear[i], at, at - Vector3{ 0.0f, APART * 0.45f, 0.0f }, touch))
            {
                isHeld = isHeld || touch.normal.y > 0.0f;
                isPushed = length(mNear[i].speed) + length(mNear[i].spin) * mNear[i].reach > STILL;
            }
        }
        if (!isHeld || isPushed)
        {
            mWakes[which] = 1;
        }
    }

    void LooseGrains::meet(int first, int end, const LooseSand& sand, float dt)
    {
        CORE_ASSERT(mShoves.size() == mGrains.size());
        for (int i = first; i < end; i++)
        {
            const std::size_t which = (std::size_t)mFree[(std::size_t)i];
            takeShove(which, dt);
            meetThings(which, dt);
            meetSand(which, sand, dt);
            mGrains[which].state == State::FREE && mTouching[which] == Held::BARELY ? rest(which, dt) : void();
        }
    }

    void LooseGrains::wake(const LooseSand& sand)
    {
        const std::size_t every = mHasWoken ? 2 : CHECKED_EVERY; // What lay on those that woke soon has nothing to lie on
        mWakes.assign(mGrains.size(), 0);
        for (std::size_t i = 0; i < mGrains.size(); i++)
        {
            mGrains[i].state == State::LYING && (i + (std::size_t)mSteps) % every == 0 ? check(i, sand) : void();
        }
        for (std::size_t i = 0; i < mGrains.size(); i++)
        {
            Grain& grain = mGrains[i];
            grain.waited = mWakes[i] != 0 ? 0.0f : grain.waited;
            grain.state = mWakes[i] != 0 ? State::FREE : grain.state;
        }
        mHasWoken = std::find(mWakes.begin(), mWakes.end(), (std::uint8_t)1) != mWakes.end();
        CORE_ASSERT(mWakes.size() == mGrains.size());
    }
}
