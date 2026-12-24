#include "engine/ShadowLamp.h"

#include <algorithm>
#include <cmath>

#include "SixFaces.h"
#include "core/Assert.h"
#include "engine/ShadowPages.h"

namespace engine
{
    namespace
    {
        constexpr float PANEL_ANGLE = 70.0f;
        constexpr float SAME = 0.0005f;

        float reachAlong(Vector3 half, Vector3 way)
        {
            CORE_ASSERT(half.x >= 0.0f && half.y >= 0.0f && half.z >= 0.0f);
            return std::abs(way.x) * half.x + std::abs(way.y) * half.y + std::abs(way.z) * half.z;
        }

        // As far to one side as something between two depths could look
        float findEdge(float aside, float nearest, float furthest, bool isLowest)
        {
            CORE_ASSERT(nearest > 0.0f && furthest >= nearest);
            return aside / ((aside < 0.0f) == isLowest ? nearest : furthest);
        }
    }

    ShadowLamp ShadowLamp::make(const Light& light)
    {
        CORE_ASSERT(light.range > 0.0f);
        const float nearest = std::clamp(light.size * PAST_BULB, NEAREST, std::max(light.range * 0.5f, NEAREST));
        const bool isOne = light.kind == LightKind::SPOT || light.kind == LightKind::PANEL;
        if (!isOne || !CORE_ASSERT(length(light.direction) > 0.0f))
        {
            return { light.position, { 0.0f, 0.0f, 1.0f }, six::REACH, light.range, nearest, FACES };
        }
        const float angle = light.kind == LightKind::PANEL ? PANEL_ANGLE : light.outerAngle;
        CORE_ASSERT(angle > 0.0f && angle <= 80.0f);
        return { light.position, normalize(light.direction), std::tan(toRadians(angle)), light.range, nearest, 1 };
    }

    bool ShadowLamp::isSame(const ShadowLamp& other) const
    {
        CORE_ASSERT(range >= 0.0f);
        CORE_ASSERT(other.range >= 0.0f);
        return faces == other.faces && distance(place, other.place) < SAME && distance(ahead, other.ahead) < SAME && std::abs(reach - other.reach) < SAME &&
               std::abs(range - other.range) < SAME && std::abs(nearest - other.nearest) < SAME;
    }

    ShadowLamp::Face ShadowLamp::getFace(int which) const
    {
        CORE_ASSERT(which >= 0 && which < faces);
        if (faces == 1)
        {
            const Vector3 upright = std::abs(ahead.y) > 0.99f ? Vector3{ 0.0f, 0.0f, 1.0f } : Vector3{ 0.0f, 1.0f, 0.0f };
            const Vector3 right = normalize(cross(ahead, upright));
            return { right, cross(right, ahead), ahead };
        }
        const Camera3D camera = six::makeCamera({}, (std::size_t)which);
        CORE_ASSERT(std::abs(length(camera.target) - 1.0f) < 0.01f);
        return { cross(camera.target, camera.up), camera.up, camera.target };
    }

    bool ShadowLamp::isInRange(const Box& box) const
    {
        const Vector3 inside = { std::clamp(place.x, box.lowest.x, box.highest.x), std::clamp(place.y, box.lowest.y, box.highest.y),
                                 std::clamp(place.z, box.lowest.z, box.highest.z) };
        CORE_ASSERT(box.lowest.x <= box.highest.x);
        CORE_ASSERT(box.lowest.y <= box.highest.y);
        return distance(inside, place) < range;
    }

    ShadowLamp::Part ShadowLamp::findPart(int which, const Box& box) const
    {
        const Face face = getFace(which);
        const Vector3 middle = (box.lowest + box.highest) * 0.5f - place;
        const Vector3 half = (box.highest - box.lowest) * 0.5f;
        const float deep = reachAlong(half, face.ahead);
        const float furthest = dot(middle, face.ahead) + deep;
        CORE_ASSERT(reach > 0.0f);
        if (furthest <= nearest || !isInRange(box))
        {
            return {};
        }
        const float closest = std::max(furthest - 2.0f * deep, nearest);
        const Vector2 at = { dot(middle, face.right), dot(middle, face.up) };
        const Vector2 wide = { reachAlong(half, face.right), reachAlong(half, face.up) };
        const Vector2 lowest = { findEdge(at.x - wide.x, closest, furthest, true), findEdge(at.y - wide.y, closest, furthest, true) };
        const Vector2 highest = { findEdge(at.x + wide.x, closest, furthest, false), findEdge(at.y + wide.y, closest, furthest, false) };
        CORE_ASSERT(lowest.x <= highest.x && lowest.y <= highest.y);
        const bool isAny = lowest.x < reach && lowest.y < reach && highest.x > -reach && highest.y > -reach;
        return { lowest / (2.0f * reach) + Vector2{ 0.5f, 0.5f }, highest / (2.0f * reach) + Vector2{ 0.5f, 0.5f }, isAny };
    }

    float ShadowLamp::getTexel(int mip, float away) const
    {
        CORE_ASSERT(mip >= 0 && mip < MIPS);
        CORE_ASSERT(away >= 0.0f);
        return 2.0f * reach * away / (float)(getCells(mip) * ShadowPages::INSIDE);
    }
}
