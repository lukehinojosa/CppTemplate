#include "engine/RiverCourse.h"

#include <algorithm>
#include <cmath>
#include <limits>
#include <span>

#include <core/Assert.h>

namespace engine
{
    namespace
    {
        constexpr float FLAT_SHARE = 0.55f; // Of the bed's width, from where on its sides rise, as in GroundPath.cpp
        constexpr float FULLEST = 0.95f; // Of how deep the bed is, as more would be on the land
        constexpr float LEAST_DEEP = 0.02f; // Metres
        constexpr float LEAST_SLOPE = 0.001f;

        constexpr int SLICES = 12; // Of half its width

        constexpr float GRAVITY = 9.81f;
        constexpr float OVER_EDGE = 0.1f; // Metres between places past a cliff

        // How high the bed is, next to its middle, for a share of the way to its bank
        float findBank(float aside, float depth)
        {
            const float out = std::clamp((aside - FLAT_SHARE) / (1.0f - FLAT_SHARE), 0.0f, 1.0f);
            CORE_ASSERT(depth >= 0.0f);
            return depth * out * out * (3.0f - 2.0f * out);
        }

        // How much flows by when it's so deep in the middle, and how fast it is there
        Vector2 findCarried(const RiverCourse& course, float depth, float slope, float deep)
        {
            const float pull = std::sqrt(slope) / course.roughness;
            float all = 0.0f;
            CORE_ASSERT(slope > 0.0f && course.roughness > 0.0f);
            for (int i = 0; i < SLICES; i++)
            {
                all += std::pow(std::max(deep - findBank(((float)i + 0.5f) / (float)SLICES, depth), 0.0f), 5.0f / 3.0f);
            }
            return { all * pull * 2.0f * course.half / (float)SLICES, std::pow(deep, 2.0f / 3.0f) * pull };
        }

        // How deep so much water gets on a slope before the ground holds it back as much as it's pulled down
        float findDeep(const RiverCourse& course, float depth, float slope)
        {
            float low = LEAST_DEEP;
            float high = std::max(depth * FULLEST, LEAST_DEEP);
            CORE_ASSERT(slope > 0.0f);
            for (int i = 0; i < 16; i++)
            {
                const float middle = (low + high) * 0.5f;
                (findCarried(course, depth, slope, middle).x < course.flow ? low : high) = middle;
            }
            return high;
        }
    }

    RiverCourse::Place RiverCourse::read(float at) const
    {
        if (!CORE_ASSERT(!places.empty()))
        {
            return {};
        }
        const float kept = std::clamp(at, 0.0f, (float)(places.size() - 1));
        const std::size_t low = std::min((std::size_t)kept, places.size() - 1);
        const Place& one = places[low];
        const Place& other = places[std::min(low + 1, places.size() - 1)];
        const float share = kept - (float)low;
        const Vector2 way = one.way + (other.way - one.way) * share;
        const float long1 = length(way);
        Place between = { .place = one.place + (other.place - one.place) * share, .way = long1 > 0.001f ? way / long1 : one.way };
        between.far = std::lerp(one.far, other.far, share);
        between.bed = std::lerp(one.bed, other.bed, share);
        between.level = std::lerp(one.level, other.level, share);
        between.speed = std::lerp(one.speed, other.speed, share);
        return between;
    }

    RiverCourse::Near RiverCourse::find(Vector2 place, float reach) const
    {
        Near nearest = { .away = reach };
        CORE_ASSERT(reach > 0.0f);
        for (std::size_t i = 0; i + 1 < places.size(); i++)
        {
            const Vector2 way = places[i + 1].place - places[i].place;
            const Vector2 off = place - places[i].place;
            const float long2 = dot(way, way);
            const float share = long2 > 0.0f ? std::clamp(dot(off, way) / long2, 0.0f, 1.0f) : 0.0f;
            const float away = length(off - way * share);
            nearest = away < nearest.away ? Near{ (float)i + share, away } : nearest;
        }
        return nearest;
    }

    std::vector<RiverCourse::Near> RiverCourse::findAll(Vector2 corner, float apart, int across, float reach) const
    {
        std::vector<Near> all((std::size_t)across * (std::size_t)across, Near{ .away = reach });
        CORE_ASSERT(apart > 0.0f && across > 0);
        CORE_ASSERT(reach > 0.0f);
        const auto clip = [across](float cell) { return (int)std::clamp(cell, 0.0f, (float)(across - 1)); };
        for (std::size_t i = 0; i + 1 < places.size(); i++)
        {
            const Vector2 from = places[i].place;
            const Vector2 way = places[i + 1].place - from;
            const float long2 = dot(way, way);
            const Vector2 low = (Vector2{ std::min(from.x, from.x + way.x), std::min(from.y, from.y + way.y) } - corner - Vector2{ reach, reach }) / apart;
            const Vector2 high = (Vector2{ std::max(from.x, from.x + way.x), std::max(from.y, from.y + way.y) } - corner + Vector2{ reach, reach }) / apart;
            if (std::max(low.x, low.y) > (float)across || std::min(high.x, high.y) < 0.0f)
            {
                continue;
            }
            for (int z = clip(low.y); z <= clip(high.y + 1.0f); z++)
            {
                for (int x = clip(low.x); x <= clip(high.x + 1.0f); x++)
                {
                    const Vector2 off = corner + Vector2{ (float)x, (float)z } * apart - from;
                    const float share = long2 > 0.0f ? std::clamp(dot(off, way) / long2, 0.0f, 1.0f) : 0.0f;
                    const Vector2 past = off - way * share;
                    Near& near = all[(std::size_t)z * (std::size_t)across + (std::size_t)x];
                    if (dot(past, past) < near.away * near.away)
                    {
                        near = { (float)i + share, length(past) };
                    }
                }
            }
        }
        return all;
    }

    void RiverCourse::cut(std::size_t last)
    {
        CORE_ASSERT(last > 0);
        places.resize(std::clamp(last + 1, std::min((std::size_t)2, places.size()), places.size()));
    }

    void RiverCourse::holdBack(float level)
    {
        float below = level;
        CORE_ASSERT(std::isfinite(level));
        for (std::size_t i = places.size(); i > 0; i--)
        {
            Place& place = places[i - 1];
            const float before = std::max(place.level - place.bed, LEAST_DEEP);
            below = std::max(below, place.level);
            place.level = below;
            place.speed *= before / std::max(place.level - place.bed, before);
        }
        CORE_ASSERT(places.empty() || places.front().level >= level);
    }

    float RiverCourse::findRise(float away) const
    {
        CORE_ASSERT(half > 0.0f);
        return findBank(away / half, sunk);
    }

    void RiverCourse::goOver(float drop, float level)
    {
        CORE_ASSERT(drop > 0.0f && level >= 0.0f);
        if (places.size() < 2 || lip >= 0)
        {
            return;
        }
        lip = (int)places.size() - 1;
        const Place edge = places.back();
        // It's never slower there than its own waves are, as nothing holds it back
        const float deep = std::max(edge.level - edge.bed, LEAST_DEEP);
        const float speed = std::max(edge.speed, std::sqrt(GRAVITY * deep));
        const float reach = speed * std::sqrt(2.0f * drop / GRAVITY);
        for (int i = 1; (float)(i - 1) * OVER_EDGE < reach + level; i++)
        {
            const float far = (float)i * OVER_EDGE;
            const float seconds = std::min(far, reach) / speed;
            const float falls = 0.5f * GRAVITY * seconds * seconds;
            places.push_back({ .place = edge.place + edge.way * far, .way = edge.way, .far = edge.far + far, .bed = edge.bed - falls, .level = edge.level - falls, .speed = speed });
        }
        CORE_ASSERT(places.size() > (std::size_t)lip + 1);
    }

    RiverCourse findCourse(const GroundPath& path, const GroundWay& way, float apart, float cubicMetresASecond, float roughness)
    {
        RiverCourse course = { .half = path.width * 0.5f, .flow = std::max(cubicMetresASecond, 0.0f), .roughness = std::max(roughness, 0.001f) };
        const float sunk = path.isShaping ? path.depth : 0.0f;
        CORE_ASSERT(apart > 0.0f && path.width > 0.0f);
        course.sunk = sunk;
        const std::size_t past = way.lip >= 0 ? (std::size_t)way.lip + 1 : way.places.size();
        for (const Vector3 at : std::span<const Vector3>(way.places).first(past))
        {
            const Vector2 place = Vector2{ at.x, at.z } * apart;
            const float further = course.places.empty() ? 0.0f : distance(course.places.back().place, place);
            if (course.places.empty() || further > 0.001f)
            {
                course.places.push_back({ .place = place, .far = course.places.empty() ? 0.0f : course.places.back().far + further, .bed = at.y - sunk });
            }
        }
        const std::size_t count = course.places.size();
        if (count < 2)
        {
            course.places.clear();
            return course;
        }
        const float around = std::max(path.width, 2.0f); // Metres that the slope is measured over, to both sides
        std::size_t first = 0;
        std::size_t last = 0;
        for (std::size_t i = 0; i < count; i++)
        {
            RiverCourse::Place& here = course.places[i];
            while (course.places[first].far < here.far - around) // Bounded: never past the place itself
            {
                first++;
            }
            while (last + 1 < count && course.places[last].far < here.far + around) // Bounded: by how many there are
            {
                last++;
            }
            const RiverCourse::Place& above = course.places[first];
            const RiverCourse::Place& below = course.places[last];
            const float slope = std::max((above.bed - below.bed) / (below.far - above.far), LEAST_SLOPE);
            const float deep = findDeep(course, sunk, slope);
            const Vector2 on = course.places[std::min(i + 1, count - 1)].place - course.places[i > 0 ? i - 1 : 0].place;
            here.way = on / std::max(length(on), 0.001f);
            here.level = here.bed + deep;
            here.speed = findCarried(course, sunk, slope, deep).y;
        }
        course.holdBack(-std::numeric_limits<float>::max()); // Where the bed is flat the water above it stands higher
        CORE_ASSERT(course.places.front().level >= course.places.back().level);
        return course;
    }
}
