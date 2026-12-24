#include "acoustics/Scene.h"

#include <algorithm>
#include <cmath>

#include "core/Assert.h"

namespace acoustics
{
    namespace
    {
        constexpr float OFF_SURFACE = 0.002f; // So a ray doesn't meet what it's leaving
        constexpr float SUNK = 0.04f; // Metres into the ground that still count as on it
        constexpr float LIFT = 0.12f;
        constexpr int MOST_WALLS = 8; // Counting each side. Nothing is heard through more.

        bool hasMoved(const Place& from, const Place& to)
        {
            constexpr float ENOUGH = 0.02f * 0.02f;
            return (to.position - from.position).lengthSquared() > ENOUGH || (to.right - from.right).lengthSquared() > ENOUGH ||
                   (to.up - from.up).lengthSquared() > ENOUGH || (to.back - from.back).lengthSquared() > ENOUGH;
        }

        float invert(float value)
        {
            constexpr float LEAST = 1e-9f;
            return 1.0f / (std::abs(value) > LEAST ? value : LEAST);
        }

        // Whether a ray from the middle of everything goes through a box this near
        bool isCrossed(Vec3 lowest, Vec3 highest, Vec3 perMetre, float furthest)
        {
            const float ax = lowest.x * perMetre.x;
            const float bx = highest.x * perMetre.x;
            const float ay = lowest.y * perMetre.y;
            const float by = highest.y * perMetre.y;
            const float az = lowest.z * perMetre.z;
            const float bz = highest.z * perMetre.z;
            const float in = std::max(std::max(std::min(ax, bx), std::min(ay, by)), std::min(az, bz));
            const float out = std::min(std::min(std::max(ax, bx), std::max(ay, by)), std::max(az, bz));
            return out >= 0.0f && in <= out && in <= furthest;
        }
    }

    Vec3 Place::toOwn(Vec3 world) const
    {
        const Vec3 off = world - position;
        return { dot(off, right), dot(off, up), dot(off, back) };
    }

    std::size_t Scene::add(const Solid& solid)
    {
        CORE_ASSERT(solid.pShape != nullptr);
        if (!mFree.empty())
        {
            const std::size_t number = mFree.back();
            mFree.pop_back();
            mSolids[number] = solid;
            mBounds[number] = measure(solid);
            mSettled[number] = solid.place;
            mChanges++;
            return number;
        }
        mSolids.push_back(solid);
        mBounds.push_back(measure(solid));
        mSettled.push_back(solid.place);
        mChanges++;
        CORE_ASSERT(mBounds.size() == mSolids.size());
        return mSolids.size() - 1;
    }

    void Scene::remove(std::size_t number)
    {
        if (!CORE_ASSERT(number < mSolids.size()) || !CORE_ASSERT(std::find(mFree.begin(), mFree.end(), number) == mFree.end()))
        {
            return;
        }
        mSolids[number].isOn = false;
        mFree.push_back(number);
        mChanges++;
        if (isEmpty())
        {
            clear();
        }
    }

    void Scene::clear()
    {
        mFree.clear();
        mSolids.clear();
        mBounds.clear();
        mSettled.clear();
        mChanges++;
    }

    Scene::Bounds Scene::measure(const Solid& solid)
    {
        if (!CORE_ASSERT(solid.pShape != nullptr))
        {
            return {};
        }
        const Vec3 lowest = solid.pShape->getLowest();
        const Vec3 highest = solid.pShape->getHighest();
        const Vec3 middle = solid.place.toWorld((lowest + highest) * 0.5f);
        const Vec3 half = (highest - lowest) * 0.5f;
        const Vec3 right = solid.place.right * half.x;
        const Vec3 up = solid.place.up * half.y;
        const Vec3 back = solid.place.back * half.z;
        CORE_ASSERT(half.x >= 0.0f && half.y >= 0.0f && half.z >= 0.0f);
        const Vec3 reach = { std::abs(right.x) + std::abs(up.x) + std::abs(back.x) + OFF_SURFACE, std::abs(right.y) + std::abs(up.y) + std::abs(back.y) + OFF_SURFACE,
                             std::abs(right.z) + std::abs(up.z) + std::abs(back.z) + OFF_SURFACE };
        return { middle - reach, middle + reach };
    }

    void Scene::move(std::size_t number, const Place& place)
    {
        if (CORE_ASSERT(number < mSolids.size()) && CORE_ASSERT(std::isfinite(place.position.lengthSquared())))
        {
            mSolids[number].place = place;
            mBounds[number] = measure(mSolids[number]);
            if (hasMoved(mSettled[number], place))
            {
                mSettled[number] = place;
                mChanges++;
            }
        }
    }

    void Scene::setOn(std::size_t number, bool isOn)
    {
        if (CORE_ASSERT(number < mSolids.size()))
        {
            mChanges += mSolids[number].isOn != isOn ? 1u : 0u;
            mSolids[number].isOn = isOn;
        }
    }

    bool Scene::meet(const Solid& solid, Vec3 from, Vec3 direction, Hit& hit)
    {
        const Vec3 start = solid.place.toOwn(from);
        const Vec3 end = solid.place.toOwn(from + direction * hit.distance);
        const Shape::Hit met = solid.pShape->cast(start, end);
        if (met.triangle < 0)
        {
            return false;
        }
        CORE_ASSERT(met.part >= 0.0f && met.part <= 1.0f);
        const Vec3 normal = solid.place.turn(solid.pShape->getTriangles()[(std::size_t)met.triangle].getNormal());
        hit.isSolid = true;
        hit.distance *= met.part;
        hit.normal = dot(normal, direction) > 0.0f ? -normal : normal;
        hit.material = solid.material;
        return true;
    }

    Hit Scene::castFor(Vec3 from, Vec3 direction, float furthest, Wanted wanted) const
    {
        Hit hit;
        CORE_ASSERT(std::isfinite(from.lengthSquared()) && furthest >= 0.0f);
        CORE_ASSERT(std::abs(direction.lengthSquared() - 1.0f) < 0.01f);
        hit.distance = furthest;
        const Vec3 perMetre = { invert(direction.x), invert(direction.y), invert(direction.z) };
        for (std::size_t i = 0; i < mSolids.size(); i++)
        {
            if (mSolids[i].isOn && isCrossed(mBounds[i].lowest - from, mBounds[i].highest - from, perMetre, hit.distance) &&
                meet(mSolids[i], from, direction, hit) && wanted == Wanted::ANY)
            {
                break;
            }
        }
        hit.position = from + direction * hit.distance;
        return hit;
    }

    bool Scene::isBlocked(Vec3 from, Vec3 to) const
    {
        const Vec3 way = to - from;
        const float away = way.length();
        CORE_ASSERT(std::isfinite(away));
        return away > OFF_SURFACE * 2.0f && castFor(from, way / away, away - OFF_SURFACE, Wanted::ANY).isSolid;
    }

    Vec3 Scene::liftOff(Vec3 place) const
    {
        constexpr Vec3 UP = { 0.0f, 1.0f, 0.0f };
        CORE_ASSERT(std::isfinite(place.lengthSquared()));
        const Hit above = cast(place, UP, SUNK);
        const Hit below = cast(place, -UP, LIFT);
        CORE_ASSERT(above.distance >= 0.0f);
        if (above.isSolid)
        {
            return above.position + UP * LIFT;
        }
        return below.isSolid ? below.position + UP * LIFT : place;
    }

    Bands Scene::pass(Vec3 from, Vec3 to) const
    {
        Bands left = { 1.0f, 1.0f, 1.0f };
        const Vec3 way = to - from;
        const float away = way.length();
        CORE_ASSERT(std::isfinite(away));
        if (away <= OFF_SURFACE)
        {
            return left;
        }
        const Vec3 direction = way / away;
        float gone = 0.0f;
        for (int i = 0; i < MOST_WALLS && gone < away; i++)
        {
            const Hit hit = cast(from + direction * gone, direction, away - gone);
            if (!hit.isSolid)
            {
                return left;
            }
            for (std::size_t band = 0; band < BANDS; band++)
            {
                left[band] *= std::sqrt(getFeel(hit.material).passed[band]); // It has two sides
            }
            gone += hit.distance + OFF_SURFACE;
        }
        return gone < away ? Bands{} : left;
    }

    std::shared_ptr<const Shape> makeBoxShape(Vec3 size)
    {
        CORE_ASSERT(size.x > 0.0f && size.y > 0.0f && size.z > 0.0f);
        std::vector<ai::Triangle> triangles;
        triangles.reserve(12);
        for (int side = 0; side < 6; side++)
        {
            const float sign = side % 2 == 0 ? 1.0f : -1.0f;
            const int axis = side / 2;
            const auto at = [size, sign, axis](float u, float v)
            {
                const std::array<float, 3> half = { size.x * 0.5f, size.y * 0.5f, size.z * 0.5f };
                std::array<float, 3> corner{};
                corner[(std::size_t)axis] = sign * half[(std::size_t)axis];
                corner[(std::size_t)((axis + 1) % 3)] = u * half[(std::size_t)((axis + 1) % 3)];
                corner[(std::size_t)((axis + 2) % 3)] = sign * v * half[(std::size_t)((axis + 2) % 3)];
                return Vec3{ corner[0], corner[1], corner[2] };
            };
            triangles.push_back({ at(-1.0f, -1.0f), at(1.0f, -1.0f), at(1.0f, 1.0f) });
            triangles.push_back({ at(-1.0f, -1.0f), at(1.0f, 1.0f), at(-1.0f, 1.0f) });
        }
        CORE_ASSERT(triangles.size() == 12);
        return std::make_shared<const Shape>(std::move(triangles));
    }
}
