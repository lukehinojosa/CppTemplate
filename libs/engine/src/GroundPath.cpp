#include "engine/GroundPath.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <limits>

#include <core/Assert.h>

#include "engine/GroundHollow.h"

namespace engine
{
    namespace
    {
        constexpr std::size_t MOST_PLACES = 16384; // Along one path
        constexpr float SAME = 0.01f; // Metres between points that count as one
        constexpr float BESIDE = 0.3f; // Metres next to it where nothing large grows either
        constexpr float LEAST_FALL = 0.003f; // Metres for each one along, where one only goes down
        constexpr float HOLLOW = 0.3f; // Metres deep that one has to be for water to stand in it
        constexpr float CLIFF = 1.5f; // Metres that land drops within CLIFF_ALONG of them for water to fall rather than run
        constexpr float CLIFF_ALONG = 1.25f;
        constexpr float EDGE = 0.2f; // Metres below where it begins that still count as the top of a cliff

        // From 0 up to one place to 1 from the other on
        float ease(float from, float to, float at)
        {
            const float share = to > from ? std::clamp((at - from) / (to - from), 0.0f, 1.0f) : (at < from ? 0.0f : 1.0f);
            CORE_ASSERT(std::isfinite(share));
            return share * share * (3.0f - 2.0f * share);
        }

        // From -1 to 1, a little different every metre or so, and always the same at a place
        float wander(Vector2 at)
        {
            const float wide = std::sin(at.x * 0.9f + 1.7f * std::sin(at.y * 0.6f)) * std::sin(at.y * 1.1f + 1.3f * std::sin(at.x * 0.7f + 2.0f));
            const float fine = std::sin(at.x * 3.1f + std::sin(at.y * 2.3f)) * std::sin(at.y * 2.7f + 0.8f);
            CORE_ASSERT(std::abs(wide) <= 1.0f && std::abs(fine) <= 1.0f);
            return wide * 0.65f + fine * 0.35f;
        }

        // Between the middle two of four in a row, without loops where some are much closer together than others
        Vector3 curve(const std::array<Vector3, 4>& near, float share)
        {
            const auto findNext = [](float from, Vector3 one, Vector3 other) { return from + std::sqrt(std::max(distance(one, other), SAME)); };
            const float second = findNext(0.0f, near[0], near[1]);
            const float third = findNext(second, near[1], near[2]);
            const float last = findNext(third, near[2], near[3]);
            const float at = std::lerp(second, third, share);
            const auto blend = [at](Vector3 one, Vector3 other, float from, float to) { return one + (other - one) * ((at - from) / (to - from)); };
            const Vector3 early = blend(near[0], near[1], 0.0f, second);
            const Vector3 middle = blend(near[1], near[2], second, third);
            const Vector3 late = blend(near[2], near[3], third, last);
            CORE_ASSERT(share >= 0.0f && share <= 1.0f);
            CORE_ASSERT(last > third && third > second);
            return blend(blend(early, middle, 0.0f, third), blend(middle, late, second, last), second, third);
        }

        // Each the average of those around it. The ends of one that isn't a loop stay where they are.
        void evenOut(std::vector<float>& heights, int reach, bool isLoop)
        {
            const int count = (int)heights.size();
            std::vector<double> sums(heights.size() * 3 + 1, 0.0); // Three times over, for going round
            CORE_ASSERT(count > 0);
            for (std::size_t i = 0; i + 1 < sums.size(); i++)
            {
                sums[i + 1] = sums[i] + (double)heights[i % heights.size()];
            }
            for (int i = 0; i < count; i++)
            {
                const int most = isLoop ? count - 1 : std::min(i, count - 1 - i);
                const int by = std::clamp(reach, 0, most);
                const double sum = sums[(std::size_t)count + (std::size_t)(i + by) + 1] - sums[(std::size_t)count + (std::size_t)i - (std::size_t)by];
                heights[(std::size_t)i] = (float)(sum / (double)(by * 2 + 1));
            }
            CORE_ASSERT(std::isfinite(heights.front()));
        }

        // How far a point is from the way, in metres, and how high that is there
        struct Near
        {
            float away = std::numeric_limits<float>::max();
            float height = 0.0f;
            float lift = 0.0f;
            bool isCut = false;
        };

        void measure(const GroundWay& ground, std::size_t which, float apart, float reach, const GroundArea& area, std::vector<Near>& found)
        {
            const std::size_t next = std::min(which + 1, ground.places.size() - 1);
            const Vector3& from = ground.places[which];
            const Vector3& to = ground.places[next];
            const Vector2 start = { from.x, from.z };
            const Vector2 way = Vector2{ to.x, to.z } - start;
            const float long2 = dot(way, way);
            const float grown = reach / apart;
            const GroundPoint low = { std::max((int)std::floor(std::min(from.x, to.x) - grown), area.lowest.x), std::max((int)std::floor(std::min(from.z, to.z) - grown), area.lowest.z) };
            const GroundPoint high = { std::min((int)std::ceil(std::max(from.x, to.x) + grown), area.highest.x), std::min((int)std::ceil(std::max(from.z, to.z) + grown), area.highest.z) };
            const int across = area.highest.x - area.lowest.x + 1;
            CORE_ASSERT(apart > 0.0f);
            CORE_ASSERT(found.size() == (std::size_t)across * (std::size_t)(area.highest.z - area.lowest.z + 1));
            for (int z = low.z; z <= high.z; z++)
            {
                for (int x = low.x; x <= high.x; x++)
                {
                    const Vector2 off = Vector2{ (float)x, (float)z } - start;
                    const float share = long2 > 0.0f ? std::clamp(dot(off, way) / long2, 0.0f, 1.0f) : 0.0f;
                    const float away = length(off - way * share) * apart;
                    Near& near = found[(std::size_t)(z - area.lowest.z) * (std::size_t)across + (std::size_t)(x - area.lowest.x)];
                    near = away < near.away ? Near{ away, std::lerp(from.y, to.y, share), std::lerp(ground.lifts[which], ground.lifts[next], share), ground.cuts[which] != 0 } : near;
                }
            }
        }

        float findReach(const GroundPath& path)
        {
            const float painted = path.ragged + 1.0f + path.width * 0.25f;
            CORE_ASSERT(path.width > 0.0f);
            return path.width * 0.5f + std::max(path.isShaping ? path.banks : 0.0f, painted);
        }

        GroundArea overlap(const GroundArea& one, const GroundArea& other)
        {
            const GroundArea both = { { std::max(one.lowest.x, other.lowest.x), std::max(one.lowest.z, other.lowest.z) }, { std::min(one.highest.x, other.highest.x), std::min(one.highest.z, other.highest.z) } };
            CORE_ASSERT(both.isEmpty() || (one.has(both.lowest) && other.has(both.highest)));
            return both;
        }

        void layPoint(PaintedGround& ground, const GroundPath& path, GroundPoint point, const Near& near, float apart, bool isLaid)
        {
            const float half = path.width * 0.5f;
            const float edge = half + path.ragged * wander(Vector2{ (float)point.x, (float)point.z } * apart);
            const float soft = std::max({ path.width * 0.12f, apart * 0.5f, 0.15f });
            CORE_ASSERT(half > 0.0f);
            if (path.isShaping)
            {
                const float wanted = near.height - std::max(path.depth * (1.0f - ease(half * 0.55f, half, near.away)), near.lift);
                const float before = ground.getHeight(point);
                const float laid = std::lerp(wanted, before, ease(half, half + path.banks, near.away));
                ground.setHeight(point, path.falls && (isLaid || near.isCut) ? std::min(laid, before) : laid); // Or it would dam what it runs into
            }
            const float covers = path.paint * (1.0f - ease(edge - soft, edge + soft, near.away));
            if (covers > 0.0f)
            {
                PaintedGround::Shares shares = ground.getShares(point);
                for (std::size_t i = 0; i < shares.size(); i++)
                {
                    shares[i] = std::lerp(shares[i], i == (std::size_t)path.surface ? 1.0f : 0.0f, covers);
                }
                ground.setShares(point, shares);
            }
            if (path.clears)
            {
                ground.setGrass(point, (int)std::lround((float)ground.getGrass(point) * ease(edge - soft * 0.5f, edge + soft + BESIDE, near.away)));
            }
            CORE_ASSERT(covers <= 1.0f);
        }

        // Where it begins in a hollow, only from where it leaves that, which is level at first
        void leaveHollow(GroundWay& way, std::vector<float>& heights, const PaintedGround& land, const GroundPath& path, float apart)
        {
            const Vector3 first = way.places.front();
            const float start = heights.front();
            CORE_ASSERT(heights.size() == way.places.size());
            if (std::none_of(heights.begin(), heights.end(), [start](float height) { return height > start + HOLLOW; }))
            {
                return;
            }
            const float brim = findBrim(land, { (int)std::lround(first.x / apart), (int)std::lround(first.z / apart) });
            const std::vector<float>::iterator out = std::find_if(heights.begin(), heights.end(), [brim](float height) { return height >= brim - 0.05f; });
            if (brim < start + HOLLOW || out == heights.end())
            {
                return;
            }
            std::vector<float>::iterator from = out;
            while (from != heights.begin() && *from >= brim - path.depth) // Bounded: goes back by one each time
            {
                --from;
            }
            std::fill(from, out, brim);
            way.isFromHollow = true;
            way.brim = brim;
            way.places.erase(way.places.begin(), way.places.begin() + (from - heights.begin()));
            heights.erase(heights.begin(), from);
            CORE_ASSERT(!heights.empty());
        }

        // Where it goes over a cliff it ends, but for a straight piece that's as long as its banks reach
        void endAtCliff(GroundWay& way, std::vector<float>& heights, const GroundPath& path, float step)
        {
            const std::size_t along = (std::size_t)std::ceil(CLIFF_ALONG / step);
            float lowest = std::numeric_limits<float>::max();
            std::size_t edge = heights.size();
            CORE_ASSERT(step > 0.0f && along > 0);
            for (std::size_t i = 0; i + along < heights.size() && edge == heights.size(); i++)
            {
                lowest = std::min(lowest, heights[i]);
                edge = i > 0 && lowest - heights[i + along] >= CLIFF ? i : edge;
            }
            if (edge == heights.size())
            {
                return;
            }
            const float top = heights[edge];
            while (heights[edge + 1] > top - EDGE) // Bounded: it has dropped by far more before the last one
            {
                edge++;
            }
            const Vector3 on = way.places[edge] - way.places[edge - 1];
            const float flat = std::max(std::hypot(on.x, on.z), 0.001f);
            const std::size_t past = (std::size_t)std::ceil((findReach(path) + CLIFF_ALONG) / step);
            way.lip = (int)edge;
            way.places.resize(edge + 1);
            heights.resize(edge + 1);
            for (std::size_t i = 1; i <= past; i++)
            {
                way.places.push_back(way.places[edge] + Vector3{ on.x, 0.0f, on.z } * ((float)i * step / flat));
            }
            CORE_ASSERT(way.places.size() == edge + 1 + past);
        }

        // How far down the slowest water gets, so many metres past an edge. What's dug through that stays under it.
        float findArc(float past)
        {
            constexpr float SLOWEST = 1.6f; // Metres a second
            constexpr float DEEPEST = 6.0f; // Metres
            const float seconds = past / SLOWEST;
            CORE_ASSERT(past >= 0.0f);
            return std::min(0.5f * 9.81f * seconds * seconds, DEEPEST);
        }

        // Close to its lip and where it leaves a hollow
        void findCuts(GroundWay& way, const GroundPath& path, float step)
        {
            const std::size_t reach = (std::size_t)std::ceil(findReach(path) / step);
            const std::size_t count = way.places.size();
            CORE_ASSERT(step > 0.0f);
            way.cuts.assign(count, 0);
            for (std::size_t i = 0; i < count; i++)
            {
                const bool isAtLip = way.lip >= 0 && i + reach >= (std::size_t)way.lip;
                way.cuts[i] = isAtLip || (way.isFromHollow && i <= reach) ? 1 : 0;
            }
            CORE_ASSERT(way.cuts.size() == count);
        }
    }

    bool operator==(const GroundPath& one, const GroundPath& other)
    {
        const auto isSame = [](Vector3 a, Vector3 b) { return a.x == b.x && a.y == b.y && a.z == b.z; };
        const bool isSameLook = one.surface == other.surface && one.paint == other.paint && one.ragged == other.ragged && one.clears == other.clears;
        const bool isSameShape = one.isLoop == other.isLoop && one.width == other.width && one.banks == other.banks && one.depth == other.depth && one.evens == other.evens && one.falls == other.falls && one.isShaping == other.isShaping;
        return isSameLook && isSameShape && std::equal(one.points.begin(), one.points.end(), other.points.begin(), other.points.end(), isSame);
    }

    bool operator==(const GroundWay& one, const GroundWay& other)
    {
        const auto isSame = [](Vector3 a, Vector3 b) { return a.x == b.x && a.y == b.y && a.z == b.z; };
        const bool isSameKind = one.isFromHollow == other.isFromHollow && one.brim == other.brim && one.lip == other.lip;
        return one.area == other.area && isSameKind && one.lifts == other.lifts && one.cuts == other.cuts && std::equal(one.places.begin(), one.places.end(), other.places.begin(), other.places.end(), isSame);
    }

    std::vector<Vector3> walkCurve(std::span<const Vector3> points, bool isLoop, float apart)
    {
        std::vector<Vector3> through;
        CORE_ASSERT(apart > 0.0f);
        for (const Vector3 point : points)
        {
            const bool isNew = through.empty() || distance(through.back(), point) > SAME;
            isNew && std::isfinite(point.x + point.y + point.z) ? through.push_back(point) : void();
        }
        isLoop && through.size() > 1 && distance(through.front(), through.back()) <= SAME ? through.pop_back() : void();
        const int count = (int)through.size();
        const bool goesRound = isLoop && count > 2;
        if (count < 2)
        {
            return through;
        }
        const auto get = [&through, count, goesRound](int which)
        {
            if (goesRound)
            {
                return through[(std::size_t)((which + count) % count)];
            }
            const auto at = [&through](int i) { return through[(std::size_t)i]; };
            return which < 0 ? at(0) * 2.0f - at(1) : which >= count ? at(count - 1) * 2.0f - at(count - 2) : at(which); // It goes on straight past its ends
        };
        std::vector<Vector3> places;
        const int parts = goesRound ? count : count - 1;
        const std::size_t room = MOST_PLACES / (std::size_t)parts;
        for (int i = 0; i < parts; i++)
        {
            const std::array<Vector3, 4> near = { get(i - 1), get(i), get(i + 1), get(i + 2) };
            const float bends = 1.2f; // Longer than straight there, about
            const std::size_t steps = std::clamp((std::size_t)std::ceil(std::min(distance(near[1], near[2]) * bends / apart, (float)MOST_PLACES)), (std::size_t)1, std::max(room, (std::size_t)1));
            for (std::size_t j = 0; j < steps; j++)
            {
                places.push_back(curve(near, (float)j / (float)steps));
            }
        }
        places.push_back(goesRound ? through.front() : through.back());
        CORE_ASSERT(places.size() >= 2);
        return places;
    }

    GroundWay findWay(const PaintedGround& land, const GroundPath& path, float apart)
    {
        GroundWay way;
        const float step = std::max(apart * 0.5f, 0.125f);
        CORE_ASSERT(apart > 0.0f);
        way.places = walkCurve(path.points, path.isLoop, step);
        if (way.places.empty())
        {
            return way;
        }
        std::vector<float> heights(way.places.size());
        std::transform(way.places.begin(), way.places.end(), heights.begin(), [&land, apart](Vector3 place) { return land.getHeightAt(place.x / apart, place.z / apart); });
        const int reach = (int)std::lround(std::clamp(path.evens, 0.0f, 1000.0f) * 0.5f / step);
        const bool goesRound = path.isLoop && way.places.size() > 3;
        const bool isBed = path.falls && path.isShaping && !goesRound && way.places.size() > 2;
        isBed ? leaveHollow(way, heights, land, path, apart) : void();
        isBed ? endAtCliff(way, heights, path, step) : void();
        goesRound ? heights.pop_back() : void(); // Which is the first one again
        for (int i = 0; i < 2 && reach > 0; i++) // Twice, so that there's no edge where a bump comes into it
        {
            evenOut(heights, reach, goesRound);
        }
        goesRound ? heights.push_back(heights.front()) : void();
        const float edge = heights.back();
        for (std::size_t i = heights.size(); i < way.places.size(); i++)
        {
            heights.push_back(edge - findArc((float)(i - (std::size_t)way.lip) * step));
        }
        findCuts(way, path, step);
        const float grown = findReach(path) / apart;
        for (std::size_t i = 0; i < way.places.size(); i++)
        {
            Vector3& place = way.places[i];
            // A bed comes up to the land at its end, or it would leave a hole in what it runs into
            const float left = path.falls && !goesRound && way.lip < 0 ? (float)(way.places.size() - 1 - i) * step / std::max(path.width, 0.1f) : 1.0f;
            const float lies = heights[i] + place.y;
            const float height = lies + path.depth * (1.0f - ease(0.0f, 1.0f, left));
            const float before = i > 0 && path.falls && !goesRound ? way.places[i - 1].y - LEAST_FALL * step : height;
            place = { place.x / apart, std::min(height, before), place.z / apart };
            way.lifts.push_back(std::max(place.y - lies, 0.0f));
            way.area = way.area.join({ { (int)std::floor(place.x - grown), (int)std::floor(place.z - grown) }, { (int)std::ceil(place.x + grown), (int)std::ceil(place.z + grown) } });
        }
        way.area = overlap(way.area, land.getArea());
        CORE_ASSERT(way.places.size() == heights.size());
        return way;
    }

    void layPath(PaintedGround& ground, const GroundPath& path, const GroundWay& way, float apart, const GroundArea& within, std::span<std::uint8_t> bare)
    {
        const GroundArea area = overlap(way.area, within);
        const float reach = findReach(path);
        const int half = ground.getAcross() / 2;
        CORE_ASSERT(way.lifts.size() == way.places.size() && way.cuts.size() == way.places.size());
        CORE_ASSERT(bare.size() == (std::size_t)(ground.getAcross() + 1) * (std::size_t)(ground.getAcross() + 1));
        if (area.isEmpty() || way.places.empty())
        {
            return;
        }
        const int across = area.highest.x - area.lowest.x + 1;
        std::vector<Near> found((std::size_t)across * (std::size_t)(area.highest.z - area.lowest.z + 1));
        for (std::size_t i = 0; i < way.places.size(); i++)
        {
            i == 0 || i + 1 < way.places.size() ? measure(way, i, apart, reach, area, found) : void();
        }
        for (int z = area.lowest.z; z <= area.highest.z; z++)
        {
            for (int x = area.lowest.x; x <= area.highest.x; x++)
            {
                const Near& near = found[(std::size_t)(z - area.lowest.z) * (std::size_t)across + (std::size_t)(x - area.lowest.x)];
                if (near.away > reach)
                {
                    continue;
                }
                std::uint8_t& isBare = bare[(std::size_t)(z + half) * (std::size_t)(ground.getAcross() + 1) + (std::size_t)(x + half)];
                layPoint(ground, path, { x, z }, near, apart, isBare != 0);
                isBare = path.clears && near.away < path.width * 0.5f + BESIDE ? (std::uint8_t)1 : isBare;
            }
        }
        CORE_ASSERT(across > 0);
    }
}
