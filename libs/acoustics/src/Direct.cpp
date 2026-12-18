#include "acoustics/Heard.h"

#include <algorithm>
#include <cmath>
#include <numbers>

#include "acoustics/Picture.h"
#include "core/Assert.h"

namespace acoustics
{
    namespace
    {
        constexpr int SIGHTS = 8; // Around the source, besides its middle
        constexpr float SIGHT_RADIUS = 0.35f; // Metres, so going behind a corner isn't sudden
        constexpr int SEARCHES = 40;
        constexpr int PULLS = 6;
        constexpr int ROUNDS = 3;
        constexpr float FURTHEST_LOOK = 25.0f;

        struct Opening
        {
            Vec3 place{};
            float path = -1.0f; // Below 0 for none
        };

        float getShareSeen(const Scene& scene, Vec3 ears, Vec3 source)
        {
            const Vec3 way = (source - ears).normalized();
            const Vec3 aside = cross(way, std::abs(way.y) < 0.9f ? Vec3{ 0.0f, 1.0f, 0.0f } : Vec3{ 1.0f, 0.0f, 0.0f }).normalized();
            const Vec3 over = cross(aside, way);
            CORE_ASSERT(std::isfinite(way.lengthSquared()));
            int seen = scene.isBlocked(ears, source) ? 0 : 1;
            int counted = 1;
            for (int i = 0; i < SIGHTS; i++)
            {
                const float angle = ((float)i + 0.3f) / (float)SIGHTS * 2.0f * std::numbers::pi_v<float>;
                const Vec3 place = source + (aside * std::cos(angle) + over * std::sin(angle)) * SIGHT_RADIUS;
                if (!scene.isBlocked(source, place)) // Spots inside a wall or the floor say nothing
                {
                    counted++;
                    seen += scene.isBlocked(ears, place) ? 0 : 1;
                }
            }
            return (float)seen / (float)counted;
        }

        void tryPlace(const Scene& scene, Vec3 ears, Vec3 source, Vec3 place, Opening& best)
        {
            const float path = (place - ears).length() + (source - place).length();
            CORE_ASSERT(std::isfinite(path));
            if ((best.path < 0.0f || path < best.path) && !scene.isBlocked(ears, place) && !scene.isBlocked(place, source))
            {
                best = { place, path };
            }
        }

        // As far towards somewhere as it can go and still be seen from both ends
        void pullTowards(const Scene& scene, Vec3 ears, Vec3 source, Vec3 target, Opening& best)
        {
            const Vec3 start = best.place;
            float part = 0.5f;
            float step = 0.25f;
            CORE_ASSERT(best.path > 0.0f);
            for (int i = 0; i < PULLS; i++)
            {
                const float before = best.path;
                tryPlace(scene, ears, source, ai::mix(start, target, part), best);
                part += best.path < before ? step : -step;
                step *= 0.5f;
            }
            CORE_ASSERT(part >= 0.0f && part <= 1.0f);
        }

        // Like a string between the two, until the edge stops it
        void pullTight(const Scene& scene, Vec3 ears, Vec3 source, Opening& best)
        {
            const Vec3 way = source - ears;
            for (int i = 0; i < ROUNDS; i++)
            {
                const float along = std::clamp(dot(best.place - ears, way) / std::max(way.lengthSquared(), 1e-6f), 0.0f, 1.0f);
                const Vec3 straight = ears + way * along;
                pullTowards(scene, ears, source, straight, best);
                // One direction at a time too, which goes along an edge where the straight way would go into it
                pullTowards(scene, ears, source, { straight.x, best.place.y, best.place.z }, best);
                pullTowards(scene, ears, source, { best.place.x, straight.y, best.place.z }, best);
                pullTowards(scene, ears, source, { best.place.x, best.place.y, straight.z }, best);
                pullTowards(scene, ears, source, source, best);
                pullTowards(scene, ears, source, ears, best);
            }
            CORE_ASSERT(std::isfinite(best.path));
            CORE_ASSERT(best.path > 0.0f);
        }

        // The shortest way with one bend, which settles on the edge of a doorway or corner
        Opening findOpening(const Scene& scene, Vec3 ears, Vec3 source, const Direct& before, unsigned int seed)
        {
            Opening best;
            if (before.hasOpening)
            {
                tryPlace(scene, ears, source, before.opening, best);
            }
            for (int i = 0; i < SEARCHES; i++)
            {
                // Half look from each end, as a small room around either makes the way out easier to find
                const Vec3 start = i % 2 == 0 ? ears : source;
                const Vec3 direction = findDirection(i, SEARCHES, seed);
                const float part = (float)((i * 7 + (int)(seed % 11u)) % 11 + 1) / 11.5f;
                const float reach = std::min(scene.cast(start, direction, FURTHEST_LOOK).distance, (source - ears).length() + 4.0f);
                tryPlace(scene, ears, source, start + direction * (reach * part), best);
            }
            if (best.path > 0.0f)
            {
                pullTight(scene, ears, source, best);
            }
            CORE_ASSERT(std::isfinite(best.path));
            CORE_ASSERT(best.path < 0.0f || best.path >= (source - ears).length() * 0.99f);
            return best;
        }

        // Low sound gets round corners far better than high
        Bands bend(float further)
        {
            CORE_ASSERT(further >= -0.1f);
            Bands left{};
            std::transform(BAND_HERTZ.begin(), BAND_HERTZ.end(), left.begin(),
                           [further](float hertz) { return 1.0f / (3.0f + 40.0f * std::max(further, 0.0f) * hertz / SOUND_SPEED); });
            return left;
        }
    }

    Direct findDirect(const Scene& scene, Vec3 ears, Vec3 source, const Direct& before, unsigned int seed)
    {
        Direct direct;
        direct.from = source;
        const float away = (source - ears).length();
        const float seen = away > 0.01f ? getShareSeen(scene, ears, source) : 1.0f;
        CORE_ASSERT(seen >= 0.0f && seen <= 1.0f);
        if (seen >= 1.0f)
        {
            return direct;
        }
        const Opening opening = findOpening(scene, ears, source, before, seed);
        const Bands passed = scene.pass(ears, source);
        const Bands bent = opening.path > 0.0f ? bend(opening.path - away) : Bands{};
        for (std::size_t band = 0; band < BANDS; band++)
        {
            direct.left[band] = std::min(seen + (1.0f - seen) * (passed[band] + bent[band]), 1.0f);
        }
        if (opening.path <= 0.0f)
        {
            return direct;
        }
        direct.hasOpening = true;
        direct.opening = opening.place;
        const float share = (1.0f - seen) * bent[1] / std::max(bent[1] + passed[1], 1e-9f);
        const Vec3 around = ears + (opening.place - ears).normalized() * away;
        direct.from = ai::mix(source, around, share);
        direct.further = std::max(opening.path - away, 0.0f) * share;
        CORE_ASSERT(std::isfinite(direct.from.lengthSquared()));
        return direct;
    }
}
