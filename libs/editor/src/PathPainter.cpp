#include "editor/PathPainter.h"

#include <algorithm>
#include <cmath>
#include <utility>

#include <core/Assert.h>
#include <engine/Tools.h>
#include <objects/Ground.h>
#include <objects/Water.h>
#include <objects/World.h>

namespace editor
{
    using engine::Vector3;
    using objects::GameObject;
    using objects::Ground;
    using objects::Path;

    namespace
    {
        constexpr float NEAR_POINT = 0.016f; // How far beside one it still counts, next to how far off that is
        constexpr float NEAR_WAY = 0.009f;
        constexpr const char* POINTS = "Path.points";
        constexpr std::array<std::string_view, engine::GROUND_SURFACES> SURFACES = { "grass", "soil", "rock", "sand", "snow" };

        // How far a line from the eye goes past a place, next to how far off that is. Endless when it's behind.
        float findPast(const engine::Ray& ray, Vector3 place)
        {
            const Vector3 to = place - ray.origin;
            const float along = dot(to, ray.direction);
            CORE_ASSERT(std::isfinite(along));
            return along > 0.05f ? length(to - ray.direction * along) / along : INFINITY;
        }

        // The point on a line straight up that a line from the eye comes closest to
        float findHeight(const engine::Ray& ray, Vector3 foot)
        {
            const Vector3 to = foot - ray.origin;
            const float up = ray.direction.y;
            const float flat = 1.0f - up * up;
            CORE_ASSERT(std::abs(length(ray.direction) - 1.0f) < 0.01f);
            return flat > 0.01f ? (up * dot(to, ray.direction) - to.y) / flat : 0.0f; // Seen from right above it stays where it is
        }

        core::Data writePoints(const std::vector<Vector3>& points)
        {
            const auto round = [](float value) { return std::round((double)value * 1000.0) / 1000.0; };
            core::Data list = core::Data::makeList();
            for (const Vector3 point : points)
            {
                core::Data one = core::Data::makeList();
                one.add(round(point.x));
                one.add(round(point.y));
                one.add(round(point.z));
                list.add(std::move(one));
            }
            CORE_ASSERT(list.getCount() == points.size());
            return list;
        }
    }

    Path* PathPainter::findPath(const Edits& edits)
    {
        CORE_ASSERT(edits.getWorld() != nullptr);
        for (const objects::Id id : edits.getChosen())
        {
            const GameObject* pObject = edits.find(id);
            Path* pPath = pObject != nullptr ? pObject->get<Path>() : nullptr;
            if (pPath != nullptr)
            {
                return pPath;
            }
        }
        return nullptr;
    }

    std::optional<PathPainter::Spot> PathPainter::findSpot(const Path& path, const engine::Ray& ray)
    {
        std::optional<Spot> found;
        float nearest = NEAR_POINT;
        std::vector<Vector3> places;
        for (std::size_t i = 0; i < path.points.size(); i++)
        {
            places.push_back(path.findPlace(i));
            const float past = findPast(ray, places.back());
            if (past < nearest)
            {
                nearest = past;
                found = Spot{ i, true, places.back() };
            }
        }
        if (found.has_value() || places.size() < 2)
        {
            return found;
        }
        nearest = NEAR_WAY;
        std::size_t next = 1; // The point that the way goes to from there
        for (const Vector3 place : path.walk(0.25f))
        {
            const bool isAtNext = next < places.size() && std::hypot(place.x - places[next].x, place.z - places[next].z) < 0.02f;
            next = isAtNext ? next + 1 : next;
            const float past = findPast(ray, place);
            if (past < nearest)
            {
                nearest = past;
                found = Spot{ next, false, place };
            }
        }
        CORE_ASSERT(!found.has_value() || found->point <= places.size());
        return found;
    }

    void PathPainter::point(const Edits& edits, const engine::Ray& ray, std::optional<Vector3> ground)
    {
        const Path* pPath = findPath(edits);
        mRay = ray;
        mGround = ground;
        if (!mHeld.has_value())
        {
            mSpot = pPath != nullptr ? findSpot(*pPath, ray) : std::nullopt;
        }
        else if (pPath != nullptr && *mHeld < pPath->points.size())
        {
            mSpot = Spot{ *mHeld, true, pPath->findPlace(*mHeld) };
        }
        CORE_ASSERT(edits.getWorld() != nullptr);
    }

    void PathPainter::leave()
    {
        mGround.reset();
        mSpot.reset();
        CORE_ASSERT(!mSpot.has_value());
    }

    void PathPainter::press(Edits& edits, bool isOther)
    {
        const Path* pPath = findPath(edits);
        CORE_ASSERT(!mHeld.has_value());
        mHasChanged = false;
        mProblem.clear();
        if (pPath == nullptr)
        {
            // One that's there already is gone on with, rather than another begun on top of it
            const std::vector<objects::World::Met> met = edits.getWorld()->castRay(mRay);
            const auto it = std::find_if(met.begin(), met.end(), [](const objects::World::Met& each) { return each.pObject->get<Path>() != nullptr; });
            it != met.end() ? edits.choose({ it->pObject->getId() }) : void();
            mStart = it == met.end() && !isOther ? mGround : std::nullopt;
            mHeld = mStart.has_value() ? std::optional<std::size_t>(0) : std::nullopt;
            return;
        }
        if (isOther)
        {
            const Edits::Outcome taken = mSpot.has_value() && mSpot->isThere ? removePoint(edits, *pPath, mSpot->point) : Edits::Outcome(false);
            taken.isOk() ? void() : engine::logWarning("EDITOR: %s", taken.getError().c_str());
            mSpot.reset();
            return;
        }
        if (!mSpot.has_value() && !mGround.has_value())
        {
            return;
        }
        std::vector<Vector3> points = pPath->points;
        std::size_t held = mSpot.has_value() ? mSpot->point : points.size();
        if (!mSpot.has_value() || !mSpot->isThere)
        {
            const float before = points.empty() ? 0.0f : points[held > 0 ? held - 1 : 0].y;
            const float after = held < points.size() ? points[held].y : before;
            points.insert(points.begin() + (std::ptrdiff_t)held, pPath->findPoint(mSpot.has_value() ? mSpot->place : *mGround, mSpot.has_value() ? (before + after) * 0.5f : 0.0f));
            const Edits::Outcome added = keepPoints(edits, *pPath, points, true);
            mProblem = added.isOk() ? std::string() : added.getError();
            mHasChanged = added.isOk();
        }
        mHeld = held;
        mFoot = findPath(edits)->findPlace(held);
        mFoot.y -= points[held].y;
        hold(points[held].y, false);
        CORE_ASSERT(held < points.size());
    }

    void PathPainter::hold(float above, bool isUpwards)
    {
        mBeside = mGround.has_value() ? mFoot - *mGround : Vector3{};
        mAbove = above - findHeight(mRay, mFoot);
        mIsUpwards = isUpwards;
        CORE_ASSERT(std::isfinite(mAbove));
    }

    void PathPainter::drag(Edits& edits, bool isUpwards)
    {
        constexpr float MOST = 50.0f; // Metres off the land
        const Path* pPath = findPath(edits);
        if (!mHeld.has_value() || mStart.has_value())
        {
            mStart = mStart.has_value() && mGround.has_value() ? mGround : mStart;
            return;
        }
        if (pPath == nullptr || *mHeld >= pPath->points.size())
        {
            mHeld.reset();
            return;
        }
        std::vector<Vector3> points = pPath->points;
        Vector3& point = points[*mHeld];
        mIsUpwards != isUpwards ? hold(point.y, isUpwards) : void();
        if (isUpwards)
        {
            point.y = std::clamp(std::round((findHeight(mRay, mFoot) + mAbove) * 20.0f) / 20.0f, -MOST, MOST);
        }
        else if (mGround.has_value())
        {
            mFoot = *mGround + mBeside;
            point = pPath->findPoint(mFoot, point.y);
        }
        if (distance(point, pPath->points[*mHeld]) > 0.001f)
        {
            const Edits::Outcome moved = keepPoints(edits, *pPath, points, true);
            mProblem = moved.isOk() ? mProblem : moved.getError();
            mHasChanged = mHasChanged || moved.isOk();
        }
        CORE_ASSERT(mHeld.has_value());
    }

    Edits::Outcome PathPainter::letGo(Edits& edits)
    {
        const std::optional<Vector3> start = std::exchange(mStart, std::nullopt);
        mHeld.reset();
        mHasChanged = false;
        edits.letGo();
        CORE_ASSERT(kind < PATH_KINDS.size());
        if (start.has_value())
        {
            return add(edits, PATH_KINDS[kind], { *start });
        }
        const std::string problem = std::exchange(mProblem, {});
        return problem.empty() ? Edits::Outcome(true) : Edits::Outcome::failure(problem);
    }

    void PathPainter::giveUp(Edits* pEdits)
    {
        if (mHeld.has_value() && mHasChanged && pEdits != nullptr && pEdits->getWorld() != nullptr)
        {
            pEdits->letGo();
            const std::string undone = pEdits->undo();
            CORE_ASSERT(!undone.empty());
        }
        mHeld.reset();
        mStart.reset();
        mHasChanged = false;
        mProblem.clear();
        leave();
        CORE_ASSERT(!isHeld());
    }

    core::Data PathPainter::writeKind(const PathKind& kind)
    {
        core::Data values = core::Data::makeGroup();
        const auto set = [&values](const char* pName, float value) { values.set(pName, std::round((double)value * 1000.0) / 1000.0); };
        CORE_ASSERT((std::size_t)kind.surface < SURFACES.size());
        values.set("surface", std::string(SURFACES[(std::size_t)kind.surface]));
        set("width", kind.width);
        set("cover", kind.cover);
        set("ragged", kind.ragged);
        set("evens", kind.evens);
        set("depth", kind.depth);
        set("banks", kind.banks);
        values.set("falls", kind.flow > 0.0f);
        CORE_ASSERT(values.getCount() == 8);
        return values;
    }

    core::Data PathPainter::writeWater(const PathKind& kind)
    {
        const auto round = [](float value) { return std::round((double)value * 1000.0) / 1000.0; };
        CORE_ASSERT(kind.flow > 0.0f && kind.width > 0.0f);
        core::Data values = core::Data::makeGroup();
        values.set("flow", round(kind.flow));
        values.set("detail", round(std::clamp(kind.width / 40.0f, 0.0625f, 0.25f)));
        values.set("color", std::string("#2c6058")); // Greener than the sea
        values.set("clearness", 1.6);
        return values;
    }

    std::optional<std::size_t> PathPainter::findKind(const Path& path)
    {
        const auto isLike = [&path](const PathKind& like)
        {
            const std::array<float, 6> apart = { path.width - like.width, path.cover - like.cover, path.ragged - like.ragged, path.evens - like.evens, path.depth - like.depth, path.banks - like.banks };
            const bool isWet = path.falls && path.getObject().get<objects::Water>() != nullptr;
            return path.surface == like.surface && isWet == (like.flow > 0.0f) && std::all_of(apart.begin(), apart.end(), [](float by) { return std::abs(by) < 0.002f; });
        };
        const auto it = std::find_if(PATH_KINDS.begin(), PATH_KINDS.end(), isLike);
        CORE_ASSERT(path.hasObject());
        return it != PATH_KINDS.end() ? std::optional((std::size_t)(it - PATH_KINDS.begin())) : std::nullopt;
    }

    Edits::Outcome PathPainter::setKind(Edits& edits, const Path& path, const PathKind& kind)
    {
        CORE_ASSERT(edits.getWorld() != nullptr);
        const GameObject& object = path.getObject();
        std::vector<Edits::Part> parts = { { .object = object.getId(), .component = path.getId(), .values = writeKind(kind) } };
        const objects::Water* pWater = object.get<objects::Water>();
        const bool isWet = kind.flow > 0.0f;
        if (isWet || (pWater != nullptr && path.falls))
        {
            const objects::Id water = pWater != nullptr ? pWater->getId() : objects::Id{};
            parts.push_back({ .object = object.getId(), .component = water, .values = isWet ? std::optional(writeWater(kind)) : std::nullopt, .type = objects::Water::TYPE });
        }
        return edits.changeParts(std::string("Make It a ") + kind.pLabel, Path::TYPE, parts);
    }

    Edits::Outcome PathPainter::add(Edits& edits, const PathKind& kind, const std::vector<Vector3>& places, const std::string& name, bool isLoop)
    {
        CORE_ASSERT(kind.width > 0.0f);
        if (edits.getWorld() == nullptr || places.empty())
        {
            return Edits::Outcome::failure(places.empty() ? "a path goes through at least one place" : "there's no scene open");
        }
        return edits.make("Add a Path", {}, [&kind, &places, &name, isLoop](objects::World& world)
        {
            GameObject& object = world.add(name.empty() ? kind.pLabel : name);
            object.setPosition(places.front());
            Path& path = object.add<Path>();
            setValues(path, writeKind(kind));
            path.isLoop = isLoop;
            kind.flow > 0.0f ? setValues(object.add<objects::Water>(), writeWater(kind)) : void();
            path.points.clear();
            std::for_each(places.begin(), places.end(), [&path](Vector3 place) { path.points.push_back(path.findPoint(place)); });
            CORE_ASSERT(path.points.size() == places.size());
            return std::vector<GameObject*>{ &object };
        });
    }

    Edits::Outcome PathPainter::keepPoints(Edits& edits, const Path& path, const std::vector<Vector3>& points, bool isDragged)
    {
        CORE_ASSERT(!points.empty());
        CORE_ASSERT(edits.getWorld() != nullptr);
        return edits.set({ path.getObject().getId() }, POINTS, writePoints(points), isDragged);
    }

    Edits::Outcome PathPainter::removePoint(Edits& edits, const Path& path, std::size_t point)
    {
        std::vector<Vector3> points = path.points;
        if (point >= points.size())
        {
            return Edits::Outcome::failure("the path has no such point");
        }
        points.erase(points.begin() + (std::ptrdiff_t)point);
        CORE_ASSERT(points.size() + 1 == path.points.size());
        return points.empty() ? edits.remove({ path.getObject().getId() }) : keepPoints(edits, path, points);
    }

    void PathPainter::widen(Edits& edits, float notches)
    {
        constexpr float EACH = 1.1f;
        const Path* pPath = findPath(edits);
        CORE_ASSERT(std::isfinite(notches));
        if (pPath != nullptr)
        {
            const double wanted = std::round((double)std::clamp(pPath->width * std::pow(EACH, notches), Path::NARROWEST, Path::WIDEST) * 100.0) / 100.0;
            const Edits::Outcome done = edits.set({ pPath->getObject().getId() }, "Path.width", core::Data(wanted), true);
            CORE_ASSERT(done.isOk());
        }
    }
}
