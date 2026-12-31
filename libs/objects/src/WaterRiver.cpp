#include "WaterRiver.h"

#include <algorithm>
#include <cmath>
#include <utility>

#include <core/Assert.h>

#include "objects/Ground.h"
#include "objects/Path.h"
#include "objects/Water.h"
#include "objects/World.h"

namespace objects
{
    using engine::RiverCourse;
    using engine::Vector2;
    using engine::Vector3;
    using engine::WaterSurface;

    namespace
    {
        constexpr float MET = 0.02f; // Metres above other water that still count as in it
        constexpr float OVER_BANKS = 1.05f; // Next to half its width, how far beside its middle is still its own
        constexpr float KEEPS_OUT = 0.12f; // Metres above the river that the other water's small waves stay out by
        constexpr float NARROWS = 0.85f; // Of its width
        constexpr float KEEPS_IN = 0.5f; // And that a river can rise by next to a cliff without running down it
        constexpr float KEEPS_OVER = 1.2f; // Past its edge, where it's fast and none of this is seen
        constexpr float OVERLAPS = 0.04f; // Of its mouth, from where on the other water is there as well
        constexpr float GRAVITY = 9.81f;
        constexpr float BENDS_DOWN = 0.7f; // Metres that its surface goes down past a cliff before all of it is falling water
        constexpr float SPRING = 0.8f; // Of half its width

        Vector2 flatten(Vector3 place)
        {
            CORE_ASSERT(std::isfinite(place.x + place.z));
            return { place.x, place.z };
        }

        bool isSame(const RiverCourse& one, const RiverCourse& other)
        {
            const auto isSamePlace = [](const RiverCourse::Place& a, const RiverCourse::Place& b) { return a.place.x == b.place.x && a.place.y == b.place.y && a.bed == b.bed && a.level == b.level && a.speed == b.speed; };
            CORE_ASSERT(one.half > 0.0f && other.half > 0.0f);
            return one.half == other.half && one.flow == other.flow && std::equal(one.places.begin(), one.places.end(), other.places.begin(), other.places.end(), isSamePlace);
        }
    }

    bool WaterRiver::Other::operator==(const Other& other) const
    {
        return id == other.id && distance(middle, other.middle) <= 0.0f && size == other.size && isSea == other.isSea && version == other.version;
    }

    bool WaterRiver::Asked::operator==(const Asked& other) const
    {
        const bool isSameGround = pGround == other.pGround && groundVersion == other.groundVersion && distance(groundPlace, other.groundPlace) <= 0.0f;
        return isSameGround && hasPath == other.hasPath && flow == other.flow && path == other.path && others == other.others;
    }

    WaterRiver::Asked WaterRiver::ask(const Water& water)
    {
        Asked asked = { .flow = water.flow };
        const Path* pPath = water.getObject().get<Path>();
        asked.hasPath = pPath != nullptr;
        if (pPath == nullptr || !pPath->isInUse() || pPath->isLoop || pPath->points.size() < 2 || water.flow <= 0.0f)
        {
            return asked;
        }
        const std::vector<const Ground*> grounds = Ground::listAll(water.getWorld());
        for (std::size_t i = 0; i < pPath->points.size() && asked.pGround == nullptr; i++)
        {
            asked.pGround = Ground::findUnder(grounds, pPath->findPlace(i));
        }
        if (asked.pGround == nullptr)
        {
            return asked;
        }
        asked.groundVersion = asked.pGround->getVersion();
        asked.groundPlace = asked.pGround->getObject().getWorldPosition();
        asked.path = pPath->findShape(asked.groundPlace);
        for (const std::unique_ptr<GameObject>& pObject : water.getWorld().getObjects())
        {
            const Water* pOther = pObject->get<Water>();
            // Of two that would run into each other only one does
            if (pOther != nullptr && pOther != &water && pOther->isInUse() && (pOther->getRiver().getInto() != water.getId() || !pOther->getRiver().isRunning()))
            {
                asked.others.push_back({ .id = pOther->getId(), .middle = pOther->findMiddle(), .size = pOther->findSize(), .isSea = pOther->isSea, .version = pOther->getRiver().getVersion() });
            }
        }
        CORE_ASSERT(asked.path.width > 0.0f);
        return asked;
    }

    RiverCourse WaterRiver::findOnGround(const Asked& asked, const engine::GroundWay& way)
    {
        const Ground& ground = *asked.pGround;
        RiverCourse course = findCourse(asked.path, way, ground.detail, asked.flow, ROUGHNESS);
        const float half = (float)ground.getPainted().getAcross() * ground.detail * 0.5f;
        const auto isOn = [half](const RiverCourse::Place& place) { return std::max(std::abs(place.place.x), std::abs(place.place.y)) <= half; };
        const std::vector<RiverCourse::Place>::iterator first = std::find_if(course.places.begin(), course.places.end(), isOn);
        const std::vector<RiverCourse::Place>::iterator last = std::find_if_not(first, course.places.end(), isOn);
        course.places = std::vector<RiverCourse::Place>(first, last);
        course.places.size() < 2 ? course.places.clear() : void();
        CORE_ASSERT(half > 0.0f);
        return course;
    }

    WaterRiver::Meeting WaterRiver::findMeeting(const World& world, const RiverCourse& course, const Asked& asked)
    {
        const std::vector<RiverCourse::Place>& places = course.places;
        const auto read = [&asked](const Water& other, const RiverCourse::Place& here, float& level)
        {
            const bool isThere = other.findStill(asked.groundPlace + Vector3{ here.place.x, here.bed, here.place.y }, level);
            level -= asked.groundPlace.y;
            return isThere && level > here.bed + MET;
        };
        Meeting first = { .at = places.size() };
        CORE_ASSERT(places.size() >= 2);
        for (const Other& other : asked.others)
        {
            const Water* pOther = Water::findById(world, other.id);
            float level = 0.0f;
            if (pOther == nullptr || read(*pOther, places.front(), level)) // One that it begins in isn't one that it runs into
            {
                continue;
            }
            for (std::size_t i = 1; i < std::min(first.at, places.size()); i++)
            {
                // At its very end it may still be a little higher
                if (read(*pOther, places[i], level) && (places[i].level <= level + MET || i + 1 == places.size()))
                {
                    first = { i, level, pOther };
                }
            }
        }
        return first;
    }

    void WaterRiver::end(const World& world, RiverCourse& course, const Asked& asked)
    {
        const Meeting met = findMeeting(world, course, asked);
        const std::vector<RiverCourse::Place>& places = course.places;
        mInto = {};
        mRadius = std::max(course.half, 1.0f);
        if (met.pInto == nullptr)
        {
            return;
        }
        const bool isRiver = met.pInto->getRiver().isRunning();
        mRadius = std::max(course.half * (isRiver ? 1.6f : 2.4f), isRiver ? 1.0f : 2.0f);
        std::size_t last = met.at;
        while (last + 1 < places.size() && places[last].far < places[met.at].far + mRadius) // Bounded: goes on by one each time
        {
            last++;
        }
        course.cut(std::max(last, (std::size_t)1));
        course.holdBack(met.level); // Which slows it as well
        course.places.back().level = met.level;
        mInto = met.pInto->getId();
        CORE_ASSERT(mRadius > 0.0f && !mInto.isNone());
    }

    void WaterRiver::fall(const World& world, RiverCourse& course, const Asked& asked)
    {
        constexpr float EACH = 0.01f; // Seconds
        constexpr int LONGEST = 1000; // Of those
        const RiverCourse::Place edge = course.places.back();
        const Vector3 start = asked.groundPlace + Vector3{ edge.place.x, edge.level, edge.place.y };
        CORE_ASSERT(course.places.size() >= 2);
        course.goOver(BENDS_DOWN, mRadius * 1.5f);
        const RiverCourse::Place& past = course.places.back();
        mFall = { .lip = start, .way = edge.way, .half = course.half, .speed = past.speed, .deep = std::max(edge.level - edge.bed, 0.02f) };
        for (int i = 1; i <= LONGEST && mFall.down <= 0.0f; i++)
        {
            const float seconds = (float)i * EACH;
            const Vector3 at = start + Vector3{ edge.way.x * past.speed * seconds, -0.5f * GRAVITY * seconds * seconds, edge.way.y * past.speed * seconds };
            const float ground = asked.pGround->isBeneath(at) ? asked.pGround->getHeight(at) : at.y - 1.0f;
            for (const Other& other : asked.others)
            {
                const Water* pOther = Water::findById(world, other.id);
                float level = 0.0f;
                const bool isIn = pOther != nullptr && pOther->findStill(at, level) && level >= at.y && level > ground + MET;
                mFall.down = isIn ? start.y - level : mFall.down;
                mFall.onto = isIn ? other.id : mFall.onto;
            }
            mFall.down = mFall.down <= 0.0f && (ground >= at.y || i == LONGEST) ? start.y - at.y : mFall.down;
        }
        CORE_ASSERT(mFall.down > 0.0f);
    }

    void WaterRiver::fillSource(const RiverCourse& course, const Asked& asked, const engine::GroundWay& way)
    {
        mSpring = flatten(asked.path.points.front());
        mSource = {};
        if (!CORE_ASSERT(asked.pGround != nullptr) || !CORE_ASSERT(!course.places.empty()))
        {
            return;
        }
        const float apart = asked.pGround->detail;
        if (way.isFromHollow)
        {
            mSource = engine::fillHollow(asked.pGround->getPainted(), { (int)std::lround(mSpring.x / apart), (int)std::lround(mSpring.y / apart) }, course.places.front().level);
        }
        mSpring = mSource.area.isEmpty() ? course.places.front().place : mSpring;
    }

    bool WaterRiver::isInSource(Vector2 place) const
    {
        CORE_ASSERT(mSource.area.isEmpty() || mAsked.pGround != nullptr);
        if (mSource.area.isEmpty() || mAsked.pGround == nullptr)
        {
            return false;
        }
        const float apart = mAsked.pGround->detail;
        return mSource.has({ (int)std::lround(place.x / apart), (int)std::lround(place.y / apart) });
    }

    float WaterRiver::findPast(Vector2 place) const
    {
        if (mCourse.lip < 0)
        {
            return -1.0f;
        }
        const RiverCourse::Place& edge = mCourse.places[(std::size_t)mCourse.lip];
        CORE_ASSERT(isRunning());
        const Vector2 off = place - edge.place;
        const float ahead = dot(off, edge.way);
        return ahead < findReach() && std::abs(off.x * edge.way.y - off.y * edge.way.x) < mCourse.half * 2.0f ? ahead : -1.0f;
    }

    float WaterRiver::findReach() const
    {
        CORE_ASSERT(mCourse.lip >= 0 && !mCourse.places.empty());
        return mCourse.places.back().far - mCourse.places[(std::size_t)mCourse.lip].far + mRadius;
    }

    void WaterRiver::place(RiverCourse course, const Asked& asked)
    {
        const float reach = course.half + (asked.path.isShaping ? asked.path.banks : 0.0f) + 1.0f;
        Vector2 low = course.places.front().place;
        Vector2 high = low;
        for (const RiverCourse::Place& at : course.places)
        {
            low = { std::min(low.x, at.place.x), std::min(low.y, at.place.y) };
            high = { std::max(high.x, at.place.x), std::max(high.y, at.place.y) };
        }
        if (!mSource.area.isEmpty())
        {
            const float apart = asked.pGround->detail;
            low = { std::min(low.x, (float)mSource.area.lowest.x * apart), std::min(low.y, (float)mSource.area.lowest.z * apart) };
            high = { std::max(high.x, (float)mSource.area.highest.x * apart), std::max(high.y, (float)mSource.area.highest.z * apart) };
        }
        const Vector2 middle = (low + high) * 0.5f;
        const float mouth = mRadius * 2.0f;
        mSize = std::clamp(std::max(high.x - low.x, high.y - low.y) + 2.0f * std::max(reach, mouth), Water::SMALLEST, Water::LARGEST);
        mMiddle = asked.groundPlace + Vector3{ middle.x, course.places.back().level, middle.y };
        mCourse = std::move(course);
        CORE_ASSERT(std::isfinite(mMiddle.y));
    }

    bool WaterRiver::follow(const Water& water)
    {
        static int sLast = 0; // So no two are ever the same
        Asked asked = ask(water);
        if (asked == mAsked)
        {
            return false;
        }
        const RiverCourse before = mCourse;
        const Id beforeInto = mInto;
        const engine::GroundWay way = asked.pGround != nullptr ? findWay(asked.pGround->getPainted(), asked.path, asked.pGround->detail) : engine::GroundWay{};
        RiverCourse course = asked.pGround != nullptr ? findOnGround(asked, way) : RiverCourse{};
        const Fall beforeFall = std::exchange(mFall, {});
        const std::vector<std::uint8_t> beforeSource = mSource.covered;
        mInto = {};
        mSource = {};
        mCourse.places.clear();
        if (!course.places.empty())
        {
            fillSource(course, asked, way);
            end(water.getWorld(), course, asked);
            mInto.isNone() && way.lip >= 0 ? fall(water.getWorld(), course, asked) : void();
            place(std::move(course), asked);
        }
        const bool isOtherEnd = beforeInto != mInto || beforeFall.onto != mFall.onto || beforeFall.down != mFall.down || beforeSource != mSource.covered;
        const bool isOther = !isSame(before, mCourse) || isOtherEnd || distance(asked.groundPlace, mAsked.groundPlace) > 0.0f;
        mAsked = std::move(asked);
        mVersion = isOther ? ++sLast : mVersion;
        CORE_ASSERT(!isRunning() || mSize > 0.0f);
        return isOther;
    }

    void WaterRiver::clear()
    {
        mAsked = {};
        mCourse.places.clear();
        mNear.clear();
        mSource = {};
        mFall = {};
        mInto = {};
        mAcross = 0;
        CORE_ASSERT(!isRunning());
    }

    float WaterRiver::getRise() const
    {
        CORE_ASSERT(isRunning());
        return isRunning() ? mCourse.places.front().level - mCourse.places.back().level : 0.0f;
    }

    Water* WaterRiver::findInto(const World& world) const
    {
        CORE_ASSERT(mInto.isNone() || isRunning());
        return mInto.isNone() ? nullptr : Water::findById(world, mInto);
    }

    Vector3 WaterRiver::getMouth() const
    {
        if (!CORE_ASSERT(isRunning()))
        {
            return mMiddle;
        }
        const Vector2 at = mCourse.places.back().place;
        return { mAsked.groundPlace.x + at.x, mMiddle.y, mAsked.groundPlace.z + at.y };
    }

    WaterSurface::Current WaterRiver::makeCurrent(Vector3 middle) const
    {
        CORE_ASSERT(isRunning());
        CORE_ASSERT(mRadius > 0.0f);
        const RiverCourse::Place& last = mCourse.places.back();
        return { .place = flatten(getMouth() - middle), .radius = mRadius, .speed = last.way * last.speed, .way = last.way, .half = mCourse.half };
    }

    std::vector<WaterSurface::Bed> WaterRiver::listBeds(Vector3 middle, float size, std::size_t most) const
    {
        constexpr float WAVES = 2.0f; // Metres that those may go up to
        std::vector<Vector2> low;
        CORE_ASSERT(most > 0 && size > 0.0f);
        CORE_ASSERT(isRunning());
        for (const RiverCourse::Place& each : mCourse.places)
        {
            const Vector2 at = each.place + flatten(mAsked.groundPlace - middle);
            const bool isPast = std::max(std::abs(at.x), std::abs(at.y)) > 0.5f * size - mCourse.half;
            isPast && mAsked.groundPlace.y + each.bed < middle.y + WAVES ? low.push_back(at) : void();
        }
        std::vector<WaterSurface::Bed> beds;
        const std::size_t each = std::max((low.size() + most - 1) / most, (std::size_t)2);
        for (std::size_t first = 0; first + 1 < low.size(); first += each)
        {
            const std::size_t last = std::min(first + each, low.size() - 1);
            WaterSurface::Bed bed = { .from = low[first], .to = low[last], .half = mCourse.half };
            const Vector2 way = normalize(bed.to - bed.from);
            for (std::size_t i = first; i <= last; i++)
            {
                const Vector2 off = low[i] - bed.from;
                bed.half = std::max(bed.half, mCourse.half + std::abs(off.x * way.y - off.y * way.x)); // As wide as it bends
            }
            beds.push_back(bed);
        }
        return beds;
    }

    WaterRiver::Still WaterRiver::look(Vector3 place) const
    {
        if (!isRunning())
        {
            return {};
        }
        const Vector2 from = flatten(place - mAsked.groundPlace);
        const RiverCourse::Near near = mCourse.find(from, mCourse.half * OVER_BANKS);
        if (near.at < 0.0f && isInSource(from))
        {
            return { true, mAsked.groundPlace.y + mCourse.places.front().level, {} };
        }
        if (near.at < 0.0f || findPast(from) > 0.0f || (!mInto.isNone() && findMouth(from) > 0.5f))
        {
            return {};
        }
        const RiverCourse::Place at = mCourse.read(near.at);
        const float aside = near.away / mCourse.half;
        CORE_ASSERT(std::isfinite(at.level));
        return { true, mAsked.groundPlace.y + at.level, at.way * (at.speed * std::max(1.0f - aside * aside, 0.0f)) };
    }

    float WaterRiver::findMouth(Vector2 place) const
    {
        CORE_ASSERT(isRunning());
        return std::clamp(2.0f - 2.0f * distance(place, mCourse.places.back().place) / mRadius, 0.0f, 1.0f);
    }

    void WaterRiver::prepare(int across, float cell)
    {
        CORE_ASSERT(across > 1 && cell > 0.0f);
        CORE_ASSERT(isRunning());
        const float half = 0.5f * (float)(across - 1) * cell;
        const Vector2 corner = flatten(mMiddle - mAsked.groundPlace) - Vector2{ half, half };
        mAcross = across;
        mCell = cell;
        mNear = mCourse.findAll(corner, cell, across, mCourse.half + 2.0f * cell);
    }

    std::vector<WaterSurface::Cell> WaterRiver::fill(std::span<const float> ground) const
    {
        std::vector<WaterSurface::Cell> cells(ground.size());
        const float mouth = mCourse.places.empty() ? 0.0f : mCourse.places.back().level;
        const Vector2 corner = flatten(mMiddle - mAsked.groundPlace) - Vector2{ 0.5f, 0.5f } * ((float)(mAcross - 1) * mCell);
        if (!CORE_ASSERT(mNear.size() == ground.size()))
        {
            return cells;
        }
        for (std::size_t i = 0; i < cells.size(); i++)
        {
            const int row = (int)i / mAcross;
            const Vector2 at = corner + Vector2{ (float)((int)i % mAcross), (float)row } * mCell;
            if (mNear[i].at < 0.0f)
            {
                const float level = isInSource(at) ? mCourse.places.front().level - mouth : 0.0f;
                cells[i].depth = level > 0.0f || (mFall.down <= 0.0f && findMouth(at) > 0.0f) ? std::max(level - ground[i], 0.0f) : 0.0f;
                continue;
            }
            const RiverCourse::Place place = mCourse.read(mNear[i].at);
            const float depth = std::max(place.level - mouth - ground[i], 0.0f);
            // Slower where it's shallow
            const float speed = place.speed * std::pow(std::clamp(depth / std::max(place.level - place.bed, 0.01f), 0.0f, 1.0f), 2.0f / 3.0f);
            cells[i] = { .depth = depth, .u = place.way.x * speed, .w = place.way.y * speed };
        }
        return cells;
    }

    WaterSurface::Spring WaterRiver::makeSpring() const
    {
        if (!CORE_ASSERT(isRunning()))
        {
            return {};
        }
        CORE_ASSERT(mCourse.flow > 0.0f);
        return { .place = mSpring - flatten(mMiddle - mAsked.groundPlace), .radius = mCourse.half * SPRING, .flow = mCourse.flow };
    }

    WaterSurface::Mouth WaterRiver::makeMouth(float level) const
    {
        const Vector3 at = getMouth() - mMiddle;
        CORE_ASSERT(std::isfinite(level));
        WaterSurface::Mouth mouth = { .place = flatten(at), .radius = mRadius, .level = level - mMiddle.y, .way = mCourse.places.back().way, .half = mInto.isNone() && !isFalling() ? 0.0f : mCourse.half, .speed = mCourse.places.back().speed };
        if (isFalling())
        {
            mouth.level -= mFall.deep * 0.5f; // It thins out as it speeds up
            mouth.lip = flatten(mFall.lip - mMiddle);
            mouth.seen = mFall.speed * std::sqrt(2.0f * BENDS_DOWN / GRAVITY);
            mouth.reach = findReach();
        }
        return mouth;
    }

    bool WaterRiver::owns(Vector3 ground) const
    {
        CORE_ASSERT(isRunning());
        const Vector2 from = flatten(ground - mAsked.groundPlace);
        if (findPast(from) > 0.0f)
        {
            return false; // Which is far below it
        }
        if (isFalling() && !mFall.onto.isNone() && ground.y < mFall.lip.y - mFall.down)
        {
            return false; // It's under the water that it falls into
        }
        const bool isBeside = ground.y < mMiddle.y && mCourse.find(from, mCourse.half * OVER_BANKS).at < 0.0f;
        return mInto.isNone() || (!isBeside && findMouth(from) <= 0.5f);
    }

    bool WaterRiver::isBed(int x, int z) const
    {
        CORE_ASSERT(x >= 0 && z >= 0 && x < mAcross && z < mAcross);
        const Vector2 at = (Vector2{ (float)x, (float)z } - Vector2{ 0.5f, 0.5f } * (float)(mAcross - 1)) * mCell + flatten(mMiddle - mAsked.groundPlace);
        const RiverCourse::Near& near = mNear[(std::size_t)z * (std::size_t)mAcross + (std::size_t)x];
        return (near.at >= 0.0f && near.away <= mCourse.half * OVER_BANKS) || isInSource(at) || findMouth(at) > 0.0f;
    }

    float WaterRiver::wall(int x, int z, float height) const
    {
        CORE_ASSERT(x >= 0 && z >= 0 && x < mAcross && z < mAcross);
        const Vector2 at = (Vector2{ (float)x, (float)z } - Vector2{ 0.5f, 0.5f } * (float)(mAcross - 1)) * mCell + flatten(mMiddle - mAsked.groundPlace);
        const RiverCourse::Near& near = mNear[(std::size_t)z * (std::size_t)mAcross + (std::size_t)x];
        if (isFalling())
        {
            // All around its end too, where the ground is far below
            const bool isAtEnd = near.at < 0.0f && distance(at, mCourse.places.back().place) < mRadius * 1.2f + 4.0f * mCell;
            return isAtEnd ? std::max(height, KEEPS_OVER) : carry(near, height);
        }
        if (mInto.isNone() || height >= 0.0f)
        {
            return height;
        }
        const bool isOwn = near.at >= 0.0f && near.away <= mCourse.half * OVER_BANKS;
        return isOwn || distance(at, mCourse.places.back().place) < mRadius ? height : KEEPS_OUT; // Only a low sill, as what runs over it would show how high a wall is
    }

    float WaterRiver::carry(const RiverCourse::Near& near, float height) const
    {
        CORE_ASSERT(mCourse.lip >= 0);
        const float lip = mCourse.places[(std::size_t)mCourse.lip].far;
        if (near.at < 0.0f || mCourse.read(near.at).far < lip - 2.0f * mCourse.half)
        {
            return height;
        }
        const RiverCourse::Place at = mCourse.read(near.at);
        const float level = mCourse.places.back().level;
        const float edge = mCourse.places[(std::size_t)mCourse.lip].level;
        const float side = at.far > lip ? edge + KEEPS_OVER : at.level + std::lerp(KEEPS_OVER, KEEPS_IN, std::clamp((lip - at.far) / mCourse.half, 0.0f, 1.0f));
        CORE_ASSERT(std::isfinite(level));
        return std::max(height, (near.away < mCourse.half ? at.bed + mCourse.findRise(near.away) : side) - level);
    }

    bool WaterRiver::isNear(Vector2 place, float reach) const
    {
        CORE_ASSERT(reach >= 0.0f);
        return isRunning() && mCourse.find(place - flatten(mAsked.groundPlace), mCourse.half * OVER_BANKS + reach).at >= 0.0f;
    }

    float WaterRiver::dam(Vector2 place, float height) const
    {
        const Vector2 from = place - flatten(mAsked.groundPlace);
        // Narrower where the two meet, as it fades towards its sides there
        const float wide = findMouth(from) > 0.0f ? NARROWS : OVER_BANKS;
        const RiverCourse::Near near = mCourse.find(from, mCourse.half * wide);
        CORE_ASSERT(std::isfinite(height));
        return near.at < 0.0f || findMouth(from) > OVERLAPS ? height : std::max(height, mAsked.groundPlace.y + mCourse.read(near.at).level + KEEPS_OUT);
    }
}
