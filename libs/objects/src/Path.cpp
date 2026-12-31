#include "objects/Path.h"

#include <algorithm>
#include <cmath>
#include <iterator>
#include <span>

#include <core/Assert.h>

#include "objects/Ground.h"
#include "objects/World.h"

namespace objects
{
    using engine::Vector3;

    namespace
    {
        constexpr float FURTHEST = 50000.0f; // Metres, which no ground is as large as

        // Onto whichever ground is under it, and so far above that
        Vector3 stand(Vector3 place, float above, std::span<const Ground* const> grounds)
        {
            const Ground* pUnder = Ground::findUnder(grounds, place);
            CORE_ASSERT(std::isfinite(above));
            return { place.x, pUnder != nullptr ? pUnder->getHeight(place) : place.y + above, place.z };
        }
    }

    void Path::visit(Properties& values)
    {
        values("points", points, { .help = "What it goes through, in metres from its object. The middle number is how far above the land it is there.", .unit = "m" });
        values("isLoop", isLoop, { .help = "The last point goes on to the first" });
        values("width", width, { .unit = "m", .least = (double)NARROWEST, .most = (double)WIDEST });
        values("surface", surface, { .help = "What it's painted with. The colours are the ground's.", .choices = { "grass", "soil", "rock", "sand", "snow" } });
        values("cover", cover, { .help = "How much it hides of what's painted under it", .least = 0.0, .most = 1.0 });
        values("ragged", ragged, { .help = "How far its edges wander in and out", .unit = "m", .least = 0.0, .most = 3.0 });
        values("isShaping", isShaping, { .help = "Makes the land even along it. Off, it's only painted." });
        values("evens", evens, { .help = "How long the bumps are that it evens out. With more it cuts through hills and fills up dips.", .unit = "m", .least = 0.0, .most = 200.0, .isUsed = isShaping });
        values("falls", falls, { .help = "It only ever goes down from its first point, as water does. With Water on the same object it's a river.", .isUsed = isShaping && !isLoop });
        values("depth", depth, { .help = "How far it's sunk in, or less than 0 to have it stand out", .unit = "m", .least = -5.0, .most = 20.0, .isUsed = isShaping });
        values("banks", banks, { .help = "How far beside it the land is as it was", .unit = "m", .least = 0.0, .most = 50.0, .isUsed = isShaping });
        values("clears", clears, { .help = "No grass or plants grow on it" });
        CORE_ASSERT(values.holds("points"));
    }

    engine::GroundPath Path::findShape(Vector3 middle) const
    {
        engine::GroundPath shape = { .isLoop = isLoop, .width = std::clamp(width, NARROWEST, WIDEST), .banks = std::max(banks, 0.0f), .depth = depth, .evens = std::max(evens, 0.0f), .falls = falls && !isLoop, .isShaping = isShaping };
        shape.surface = surface;
        shape.paint = std::clamp(cover, 0.0f, 1.0f);
        shape.ragged = std::max(ragged, 0.0f);
        shape.clears = clears;
        const engine::Matrix place = getObject().getPlace();
        std::transform(points.begin(), points.end(), std::back_inserter(shape.points), [&place, middle](Vector3 point)
        {
            const Vector3 at = transform({ point.x, 0.0f, point.z }, place) - middle;
            return Vector3{ std::clamp(at.x, -FURTHEST, FURTHEST), std::clamp(point.y, -FURTHEST, FURTHEST), std::clamp(at.z, -FURTHEST, FURTHEST) };
        });
        CORE_ASSERT(shape.width > 0.0f);
        return shape;
    }

    Vector3 Path::findPlace(std::size_t point) const
    {
        if (!CORE_ASSERT(point < points.size()))
        {
            return getObject().getWorldPosition();
        }
        const Vector3 at = points[point];
        return stand(transform({ at.x, 0.0f, at.z }, getObject().getPlace()), at.y, Ground::listAll(getObject().getWorld()));
    }

    Vector3 Path::findInside(Vector3 place) const
    {
        const GameObject& object = getObject();
        const Vector3 at = rotate(place - object.getWorldPosition(), inverse(object.getWorldTurn()));
        const Vector3 scale = object.getWorldScale();
        const auto shrink = [](float along, float by) { return std::abs(by) > 1.0e-6f ? along / by : 0.0f; };
        CORE_ASSERT(std::isfinite(at.x + at.y + at.z));
        return { shrink(at.x, scale.x), shrink(at.y, scale.y), shrink(at.z, scale.z) };
    }

    Vector3 Path::findPoint(Vector3 place, float above) const
    {
        const Vector3 at = findInside(place);
        CORE_ASSERT(std::isfinite(above));
        return { at.x, above, at.z };
    }

    std::vector<Vector3> Path::walk(float apart) const
    {
        const Vector3 middle = getObject().getWorldPosition();
        const std::vector<const Ground*> grounds = Ground::listAll(getObject().getWorld());
        std::vector<Vector3> places = engine::walkCurve(findShape(middle).points, isLoop, std::max(apart, 0.01f));
        std::transform(places.begin(), places.end(), places.begin(), [middle, &grounds](Vector3 at) { return stand({ middle.x + at.x, middle.y, middle.z + at.z }, at.y, grounds); });
        CORE_ASSERT(points.empty() || !places.empty());
        return places;
    }

    // In its object's own space
    bool Path::findBox(engine::Box& box)
    {
        constexpr float THICK = 0.1f;
        box = { { INFINITY, INFINITY, INFINITY }, { -INFINITY, -INFINITY, -INFINITY } };
        for (const Vector3 place : walk(2.0f))
        {
            const Vector3 at = findInside(place);
            const float half = width * 0.5f;
            box.lowest = { std::min(box.lowest.x, at.x - half), std::min(box.lowest.y, at.y - THICK), std::min(box.lowest.z, at.z - half) };
            box.highest = { std::max(box.highest.x, at.x + half), std::max(box.highest.y, at.y + THICK), std::max(box.highest.z, at.z + half) };
        }
        CORE_ASSERT(points.empty() || box.highest.x > box.lowest.x);
        return box.highest.x > box.lowest.x && std::isfinite(box.highest.y);
    }

    engine::RayHit Path::castRay(const engine::Ray& ray)
    {
        constexpr float OVER = 0.01f; // Metres, so that it's met before the ground
        engine::RayHit nearest;
        for (const Ground* pGround : Ground::listAll(getObject().getWorld()))
        {
            const engine::RayHit hit = pGround->getObject().get<Ground>()->castRay(ray);
            nearest = hit.isHit && (!nearest.isHit || hit.distance < nearest.distance) ? hit : nearest;
        }
        const std::vector<Vector3> places = nearest.isHit ? walk(std::max(width * 0.25f, 0.25f)) : std::vector<Vector3>();
        const Vector3 at = nearest.point;
        const float half = width * 0.5f;
        const bool isOnIt = std::any_of(places.begin(), places.end(), [at, half](Vector3 place) { return std::hypot(place.x - at.x, place.z - at.z) <= half; });
        nearest.distance = std::max(nearest.distance - OVER, 0.0f);
        CORE_ASSERT(half > 0.0f);
        return isOnIt ? nearest : engine::RayHit{};
    }
}
