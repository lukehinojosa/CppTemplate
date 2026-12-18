#include "acoustics/EchoReader.h"

#include <algorithm>
#include <cmath>
#include <functional>

#include "core/Assert.h"

namespace acoustics
{
    namespace
    {
        constexpr float MILLIONTH = 13.8155f; // How many times over something fades by a factor of e until it's that
        constexpr float SHORTEST_ECHO = 0.1f; // Seconds
        constexpr float LONGEST_ECHO = 12.0f;
        constexpr float LONG_BEFORE = 5.0f; // Metres
        constexpr float SAME_MIRROR = 0.05f; // Metres
        constexpr float MOVED_MIRROR = 1.5f;
        constexpr float KEEP_MIRROR = 0.75f; // How much of the smoothing one is kept for after the rays miss it

        using Mirrors = core::FixedVector<Mirror, 64>;

        float ease(float from, float to, float share)
        {
            return from + (to - from) * share;
        }

        // Adds one unless it's there already. Many rays find the same ones.
        void addMirror(Mirrors& mirrors, const Mirror& found)
        {
            const auto isSame = [&found](const Mirror& mirror) { return (mirror.from - found.from).lengthSquared() < SAME_MIRROR * SAME_MIRROR; };
            if (std::any_of(mirrors.begin(), mirrors.end(), isSame))
            {
                return;
            }
            CORE_ASSERT(found.energy[0] >= 0.0f);
            if (!mirrors.isFull())
            {
                (void)mirrors.push(found); // Just checked for room
                return;
            }
            const auto isQuieter = [](const Mirror& a, const Mirror& b) { return a.energy[1] < b.energy[1]; };
            Mirror& least = *std::min_element(mirrors.begin(), mirrors.end(), isQuieter);
            least = isQuieter(least, found) ? found : least;
        }
    }

    void EchoReader::forget()
    {
        mHeard = {};
        mRoom = {};
        mHasRoom = false;
        CORE_ASSERT(find(1) == nullptr);
    }

    const Heard* EchoReader::find(unsigned int id) const
    {
        const auto it = std::find_if(mHeard.begin(), mHeard.end(), [id](const Heard& heard) { return id != 0 && heard.id == id; });
        return it != mHeard.end() ? &*it : nullptr;
    }

    Heard& EchoReader::claim(const Source& source, const Request& request)
    {
        CORE_ASSERT(source.id != 0);
        const auto known = std::find_if(mHeard.begin(), mHeard.end(), [&source](const Heard& heard) { return heard.id == source.id; });
        if (known != mHeard.end())
        {
            known->position = source.position;
            return *known;
        }
        const auto isDone = [&request](const Heard& heard)
        {
            return std::none_of(request.sources.begin(), request.sources.end(), [&heard](const Source& other) { return other.id == heard.id; });
        };
        const auto it = std::find_if(mHeard.begin(), mHeard.end(), isDone);
        CORE_ASSERT(it != mHeard.end()); // There are no more sources than these
        Heard& heard = it != mHeard.end() ? *it : mHeard.front();
        heard = {};
        heard.id = source.id;
        heard.position = source.position;
        heard.direct.from = source.position;
        return heard;
    }

    void EchoReader::findStraightWays(const Scene& scene, const Request& request)
    {
        CORE_ASSERT(request.sources.size() <= MOST_SOURCES);
        for (const Source& source : request.sources)
        {
            Heard& heard = claim(source, request);
            heard.direct = findDirect(scene, request.ears, source.position, heard.direct, request.seed);
            CORE_ASSERT(heard.id == source.id);
        }
    }

    // How fast everything fades, from how much energy the rays lose over how far they carry it
    void EchoReader::readRoom(const Picture& picture, float share)
    {
        Bands lost{};
        Bands carried{};
        Bands last{};
        Bands first{};
        int escaped = 0;
        const int bounces = picture.request.bounces;
        for (int ray = 0; ray < picture.request.rays; ray++)
        {
            Picture::Spot before = { 0.0f, 1.0f, 1.0f, 1.0f };
            for (int bounce = 0; bounce < bounces && before[0] >= 0.0f; bounce++)
            {
                const Picture::Spot& spot = picture.at(ray, bounce);
                const bool isGone = spot[0] < 0.0f;
                for (std::size_t band = 0; band < BANDS; band++)
                {
                    lost[band] += before[band + 1] - (isGone ? 0.0f : spot[band + 1]);
                    carried[band] += isGone ? 0.0f : before[band + 1] * (spot[0] - before[0]);
                    first[band] += bounce == 0 ? spot[band + 1] : 0.0f;
                    last[band] += bounce == bounces - 1 ? spot[band + 1] : 0.0f;
                }
                escaped += isGone && bounce == 0 ? 1 : 0;
                before = spot;
            }
        }
        CORE_ASSERT(escaped <= picture.request.rays);
        for (std::size_t band = 0; band < BANDS; band++)
        {
            const float fade = lost[band] / std::max(carried[band], 0.01f) + AIR_TAKES[band];
            const float kept = first[band] > 0.0f && bounces > 1 ? std::pow(last[band] / first[band], 1.0f / (float)(bounces - 1)) : 0.0f;
            mFade[band] = ease(mFade[band], fade, share);
            mKept[band] = ease(mKept[band], std::min(kept, 0.995f), share);
            mRoom.seconds[band] = std::clamp(MILLIONTH / (SOUND_SPEED * std::max(mFade[band], 1e-5f)), SHORTEST_ECHO, LONGEST_ECHO);
        }
        mRoom.openness = ease(mRoom.openness, (float)escaped / (float)picture.request.rays, share);
    }

    void EchoReader::findWays(const Request& request)
    {
        CORE_ASSERT(request.rays > 0);
        mWays.resize((std::size_t)request.rays);
        for (int ray = 0; ray < request.rays; ray++)
        {
            mWays[(std::size_t)ray] = shareOut(findDirection(ray, request.rays, request.seed));
        }
        CORE_ASSERT(mWays.size() == (std::size_t)request.rays);
    }

    // The shortest way by this bounce, or below 0 for none
    float EchoReader::findShortest(const Picture& picture, int source, int bounce)
    {
        float shortest = -1.0f;
        const int row = picture.getHeardRow(source, bounce);
        CORE_ASSERT(source >= 0 && source < (int)picture.request.sources.size());
        for (int ray = 0; ray < picture.request.rays; ray++)
        {
            const float path = picture.at(ray, row)[0];
            shortest = path > 0.0f && (shortest < 0.0f || path < shortest) ? path : shortest;
        }
        CORE_ASSERT(shortest != 0.0f);
        return shortest;
    }

    void EchoReader::addBounce(const Picture& picture, int source, int bounce, Bands& sum, Late& late) const
    {
        const int row = picture.getHeardRow(source, bounce);
        CORE_ASSERT(mWays.size() == (std::size_t)picture.request.rays);
        for (int ray = 0; ray < picture.request.rays; ray++)
        {
            const Picture::Spot& spot = picture.at(ray, row);
            // What comes long before the rest, such as off the grass by their feet, is lost in the sound itself. Played
            // with the rest it would drown out what comes back from far away.
            if (spot[0] <= 0.0f || spot[0] < late.shortest - LONG_BEFORE)
            {
                continue;
            }
            const Bands air = crossAir(spot[0]);
            for (std::size_t band = 0; band < BANDS; band++)
            {
                sum[band] += spot[band + 1] * air[band];
            }
            for (std::size_t way = 0; way < WAYS; way++)
            {
                late.around[way] += mWays[(std::size_t)ray][way] * spot[2] * air[1];
            }
        }
        CORE_ASSERT(sum[0] >= 0.0f);
    }

    EchoReader::Late EchoReader::readLate(const Picture& picture, int source) const
    {
        Late late;
        Bands settled{}; // Of the later bounces, which fade evenly
        Bands expected{};
        const int bounces = picture.request.bounces;
        for (int bounce = 0; bounce < bounces; bounce++)
        {
            const float shortest = findShortest(picture, source, bounce);
            // The very first are often off the floor, close behind the sound itself, so the next ones say when it starts
            const bool isBetter = shortest > 0.0f && (bounce <= 1 || late.shortest < 0.0f || shortest < late.shortest);
            late.shortest = isBetter ? shortest : late.shortest;
        }
        for (int bounce = 0; bounce < bounces; bounce++)
        {
            Bands sum{};
            addBounce(picture, source, bounce, sum, late);
            for (std::size_t band = 0; band < BANDS; band++)
            {
                late.energy[band] += sum[band];
                settled[band] += bounce >= bounces / 3 ? sum[band] : 0.0f;
                expected[band] += bounce >= bounces / 3 ? std::pow(mKept[band], (float)bounce) : 0.0f;
            }
        }
        // What the rays would have found had they gone on bouncing
        for (std::size_t band = 0; band < BANDS; band++)
        {
            CORE_ASSERT(mKept[band] < 1.0f);
            const float start = settled[band] / std::max(expected[band], 1e-6f);
            late.energy[band] += start * std::pow(mKept[band], (float)bounces) / (1.0f - mKept[band]);
            CORE_ASSERT(std::isfinite(late.energy[band]));
        }
        return late;
    }

    // Ones heard before stay in the same slots, so nothing jumps
    void EchoReader::keepMirrors(Heard& heard, std::span<const Mirror> found, unsigned int& nextId)
    {
        std::array<bool, MOST_MIRRORS> isTaken{};
        for (const Mirror& one : found)
        {
            std::size_t slot = MOST_MIRRORS;
            float nearest = MOVED_MIRROR;
            for (std::size_t i = 0; i < MOST_MIRRORS; i++)
            {
                const float off = (heard.mirrors[i].from - one.from).length();
                if (heard.mirrors[i].id != 0 && !isTaken[i] && off < nearest)
                {
                    nearest = off;
                    slot = i;
                }
            }
            const bool isKnown = slot < MOST_MIRRORS;
            for (std::size_t i = 0; i < MOST_MIRRORS && slot == MOST_MIRRORS; i++)
            {
                slot = heard.mirrors[i].id == 0 ? i : slot;
            }
            if (slot < MOST_MIRRORS)
            {
                isTaken[slot] = true;
                heard.mirrors[slot] = { one.from, one.energy, 0.0f, isKnown ? heard.mirrors[slot].id : nextId++ };
            }
        }
        CORE_ASSERT(nextId > 0);
    }

    void EchoReader::readMirrors(const Picture& picture, int source, Heard& heard, float dt, Late& late)
    {
        Mirrors found;
        for (int i = 0; i < picture.request.rays * MOST_REPEATS; i++)
        {
            const int ray = i / MOST_REPEATS;
            const int row = picture.getMirrorRow(source, i % MOST_REPEATS);
            const Picture::Spot& place = picture.at(ray, row);
            const Picture::Spot& energy = picture.at(ray, row + 1);
            if (place[3] > 0.0f)
            {
                const Bands air = crossAir(energy[0]);
                addMirror(found, { { place[0], place[1], place[2] }, { energy[1] * air[0], energy[2] * air[1], energy[3] * air[2] } });
            }
        }
        std::sort(found.begin(), found.end(), [](const Mirror& a, const Mirror& b) { return a.energy[1] > b.energy[1]; });
        const float keep = smoothing * KEEP_MIRROR;
        for (Mirror& mirror : heard.mirrors)
        {
            mirror.missing += std::max(dt, 0.001f);
            mirror = mirror.missing > keep + dt ? Mirror{} : mirror;
        }
        CORE_ASSERT(found.size() <= found.capacity());
        const std::size_t kept = std::min(found.size(), MOST_MIRRORS);
        keepMirrors(heard, { found.data(), kept }, mNextMirror);
        for (std::size_t i = kept; i < found.size(); i++)
        {
            std::transform(late.energy.begin(), late.energy.end(), found[i].energy.begin(), late.energy.begin(), std::plus<>());
            const Around from = shareOut((found[i].from - picture.request.ears).normalized());
            for (std::size_t way = 0; way < WAYS; way++)
            {
                late.around[way] += from[way] * found[i].energy[1];
            }
        }
    }

    void EchoReader::addToGraph(const Picture& picture)
    {
        mRoom.graph.fill(0.0f);
        const Request& request = picture.request;
        if (request.sources.empty())
        {
            return;
        }
        const float straight = (request.sources[0].position - request.ears).length();
        const auto add = [this, straight](float path, float energy)
        {
            const float step = (path - straight) / SOUND_SPEED / GRAPH_STEP;
            if (path > 0.0f && step >= 0.0f && step < (float)GRAPH_STEPS)
            {
                mRoom.graph[(std::size_t)step] += energy;
            }
        };
        for (int bounce = 0; bounce < request.bounces; bounce++)
        {
            for (int ray = 0; ray < request.rays; ray++)
            {
                const Picture::Spot& spot = picture.at(ray, picture.getHeardRow(0, bounce));
                add(spot[0], spot[2]);
            }
        }
        const Heard* pHeard = find(request.sources[0].id);
        CORE_ASSERT(pHeard != nullptr);
        for (std::size_t i = 0; pHeard != nullptr && i < MOST_MIRRORS; i++)
        {
            const Mirror& mirror = pHeard->mirrors[i];
            add(mirror.id != 0 ? (mirror.from - request.ears).length() : 0.0f, mirror.energy[1]);
        }
    }

    void EchoReader::read(const Picture& picture, float dt)
    {
        CORE_ASSERT(dt >= 0.0f);
        CORE_ASSERT(smoothing >= 0.0f);
        const float share = smoothing > 0.0f ? 1.0f - std::exp(-dt / smoothing) : 1.0f;
        readRoom(picture, mHasRoom ? share : 1.0f);
        mHasRoom = true;
        findWays(picture.request);
        for (int i = 0; i < (int)picture.request.sources.size(); i++)
        {
            const Source& source = picture.request.sources[(std::size_t)i];
            Heard& heard = claim(source, picture.request);
            Late late = readLate(picture, i);
            readMirrors(picture, i, heard, dt, late);
            const float part = heard.lateAfter <= 0.0f ? 1.0f : share; // The first time there's nothing to blend with
            for (std::size_t band = 0; band < BANDS; band++)
            {
                heard.late[band] = ease(heard.late[band], late.energy[band], part);
            }
            const Around around = toShares(late.around);
            for (std::size_t way = 0; way < WAYS; way++)
            {
                heard.around[way] = ease(heard.around[way], around[way], part);
            }
            const float straight = (source.position - picture.request.ears).length();
            heard.lateAfter = ease(heard.lateAfter, std::max(late.shortest - straight, 0.01f), part);
        }
        addToGraph(picture);
    }
}
