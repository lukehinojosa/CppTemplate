#include "acoustics/Picture.h"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <numbers>

#include "core/Assert.h"

namespace acoustics
{
    namespace
    {
        constexpr float FURTHEST = 1000.0f;
        constexpr float OFF_SURFACE = 0.002f;
        constexpr float NEAREST_SQUARED = 0.25f; // A sound right against a wall isn't endlessly loud
        constexpr float LONG_ENOUGH = 8.5f; // Metres between two bounces for their echoes to be told apart
        constexpr float TWO_PI = 2.0f * std::numbers::pi_v<float>;

        // The same chances as chance.hlsli has, so both ways send a ray the same way
        std::uint32_t mixBits(std::uint32_t value)
        {
            const std::uint32_t state = value * 747796405u + 2891336453u;
            const std::uint32_t word = ((state >> ((state >> 28u) + 4u)) ^ state) * 277803737u;
            return (word >> 22u) ^ word;
        }

        std::uint32_t startChance(std::uint32_t x, std::uint32_t y, std::uint32_t number)
        {
            return mixBits(x + mixBits(y + mixBits(number)));
        }

        float getChance(std::uint32_t& state)
        {
            state = mixBits(state);
            return (float)(state >> 8u) / 16777216.0f;
        }

        Vec3 pickAround(const Vec3& normal, float first, float second)
        {
            const float turn = normal.z >= 0.0f ? 1.0f : -1.0f;
            const float a = -1.0f / (turn + normal.z);
            const float b = normal.x * normal.y * a;
            const Vec3 across = { 1.0f + turn * normal.x * normal.x * a, turn * b, -turn * normal.x };
            const Vec3 along = { b, turn + normal.y * normal.y * a, -normal.y };
            const float angle = first * TWO_PI;
            const float size = std::sqrt(second);
            CORE_ASSERT(second >= 0.0f && second < 1.0f);
            return (across * (std::cos(angle) * size) + along * (std::sin(angle) * size) + normal * std::sqrt(1.0f - second)).normalized();
        }

        Picture::Spot join(float distance, const Bands& energy, float share)
        {
            return { distance, energy[0] * share, energy[1] * share, energy[2] * share };
        }

        // What a ray has met, one after another, for as long as each could be a mirror
        using Chain = core::FixedVector<Hit, MOST_REPEATS>;

        Vec3 reflect(const Vec3& direction, const Vec3& normal)
        {
            return direction - normal * (2.0f * dot(direction, normal));
        }

        // Where the source seems to be in the mirrors this ray met, if that's really where it's heard from. The way there
        // is followed exactly, bounce by bounce.
        void findMirror(const Scene& scene, Picture& picture, int ray, int source, const Chain& chain)
        {
            const Vec3 ears = picture.request.ears;
            const Vec3 position = picture.request.sources[(std::size_t)source].position;
            CORE_ASSERT(chain.size() > 0);
            Vec3 image = position;
            for (std::size_t i = chain.size(); i > 0; i--)
            {
                const float before = dot(image - chain[i - 1].position, chain[i - 1].normal);
                if (before <= OFF_SURFACE)
                {
                    return;
                }
                image = image - chain[i - 1].normal * (2.0f * before);
            }
            const float path = (image - ears).length();
            CORE_ASSERT(path > 0.0f);
            Vec3 from = ears;
            Vec3 direction = (image - ears) / path;
            float left = path;
            Bands energy = { 1.0f, 1.0f, 1.0f };
            for (const Hit& wall : chain)
            {
                const Hit seen = scene.cast(from, direction, left);
                if (!seen.isSolid || dot(seen.normal, wall.normal) <= 0.999f || std::abs(dot(seen.position - wall.position, wall.normal)) >= 0.01f)
                {
                    return;
                }
                const Feel& feel = getFeel(seen.material);
                std::transform(energy.begin(), energy.end(), feel.kept.begin(), energy.begin(),
                               [&feel](float so, float kept) { return so * kept * (1.0f - feel.roughness); });
                left = std::max(left - seen.distance, 0.0f);
                from = seen.position + seen.normal * OFF_SURFACE;
                direction = reflect(direction, seen.normal).normalized();
            }
            if (scene.isBlocked(from, position))
            {
                return;
            }
            const int row = picture.getMirrorRow(source, (int)chain.size() - 1);
            picture.at(ray, row) = { image.x, image.y, image.z, 1.0f };
            picture.at(ray, row + 1) = join(path, energy, 1.0f / std::max(path * path, NEAREST_SQUARED));
        }

        // What each source sends by way of this spot. Where it's a mirror too, that has the rest.
        void hearFrom(const Scene& scene, Picture& picture, int ray, int bounce, const Hit& hit, float travelled, const Bands& energy, bool isMirror)
        {
            const float share = 4.0f / (float)picture.request.rays * (isMirror ? getFeel(hit.material).roughness : 1.0f);
            CORE_ASSERT(travelled >= 0.0f);
            for (int i = 0; i < (int)picture.request.sources.size(); i++)
            {
                const Vec3 toSource = picture.request.sources[(std::size_t)i].position - hit.position;
                const float away = toSource.length();
                const float facing = dot(hit.normal, toSource) / std::max(away, OFF_SURFACE);
                if (facing <= 0.0f || scene.isBlocked(hit.position + hit.normal * OFF_SURFACE, picture.request.sources[(std::size_t)i].position))
                {
                    continue;
                }
                const float loudness = share * facing / std::max(away * away, NEAREST_SQUARED);
                CORE_ASSERT(std::isfinite(loudness));
                picture.at(ray, picture.getHeardRow(i, bounce)) = join(travelled + away, energy, loudness);
            }
        }

        void traceColumn(const Scene& scene, Picture& picture, int ray)
        {
            const Request& request = picture.request;
            Vec3 from = request.ears;
            Vec3 direction = findDirection(ray, request.rays, request.seed);
            Bands energy = { 1.0f, 1.0f, 1.0f };
            float travelled = 0.0f;
            std::uint32_t chance = startChance((std::uint32_t)ray, request.seed, 11u);
            Chain chain;
            bool isMirror = true; // Until it bounces off at random
            CORE_ASSERT(request.bounces > 0);
            for (int bounce = 0; bounce < request.bounces; bounce++)
            {
                const Hit hit = scene.cast(from, direction, FURTHEST);
                if (!hit.isSolid)
                {
                    picture.at(ray, bounce) = join(-1.0f, {}, 1.0f);
                    return;
                }
                travelled += hit.distance;
                const Feel& feel = getFeel(hit.material);
                for (std::size_t band = 0; band < BANDS; band++)
                {
                    energy[band] *= feel.kept[band];
                }
                picture.at(ray, bounce) = join(travelled, energy, 1.0f);
                isMirror = isMirror && !chain.isFull() && (bounce == 0 || hit.distance >= LONG_ENOUGH) && chain.push(hit);
                hearFrom(scene, picture, ray, bounce, hit, travelled, energy, isMirror);
                for (int i = 0; isMirror && i < (int)request.sources.size(); i++)
                {
                    findMirror(scene, picture, ray, i, chain);
                }
                const float first = getChance(chance);
                const Vec3 scattered = pickAround(hit.normal, first, getChance(chance));
                const bool isScattered = getChance(chance) < feel.roughness;
                isMirror = isMirror && !isScattered;
                from = hit.position + hit.normal * OFF_SURFACE;
                direction = isScattered ? scattered : reflect(direction, hit.normal).normalized();
            }
        }
    }

    void Picture::fit()
    {
        CORE_ASSERT(request.rays > 0 && request.bounces > 0);
        spots.assign((std::size_t)getWidth() * (std::size_t)getHeight(), Spot{});
        CORE_ASSERT(spots.size() == (std::size_t)getWidth() * (std::size_t)getHeight());
    }

    Picture::Spot& Picture::at(int ray, int row)
    {
        const std::size_t place = (std::size_t)row * (std::size_t)getWidth() + (std::size_t)ray;
        CORE_ASSERT(ray >= 0 && ray < getWidth());
        return spots[CORE_ASSERT(place < spots.size()) ? place : 0];
    }

    const Picture::Spot& Picture::at(int ray, int row) const
    {
        const std::size_t place = (std::size_t)row * (std::size_t)getWidth() + (std::size_t)ray;
        CORE_ASSERT(ray >= 0 && ray < getWidth());
        return spots[CORE_ASSERT(place < spots.size()) ? place : 0];
    }

    Vec3 findDirection(int ray, int rays, unsigned int seed)
    {
        constexpr float GOLDEN = 0.618034f;
        CORE_ASSERT(ray >= 0 && ray < rays);
        std::uint32_t state = startChance(seed, 3u, 5u);
        const float shift = getChance(state);
        const float spin = getChance(state);
        const float y = 1.0f - 2.0f * ((float)ray + shift) / (float)rays;
        const float around = (float)ray * GOLDEN + spin;
        const float angle = (around - std::floor(around)) * TWO_PI;
        const float flat = std::sqrt(std::max(1.0f - y * y, 0.0f));
        CORE_ASSERT(std::abs(y) <= 1.0f);
        return Vec3{ std::cos(angle) * flat, y, std::sin(angle) * flat }.normalized();
    }

    void traceColumns(const Scene& scene, Picture& picture, int first, int end)
    {
        CORE_ASSERT(first >= 0 && end <= picture.request.rays);
        CORE_ASSERT(picture.spots.size() == (std::size_t)picture.getWidth() * (std::size_t)picture.getHeight());
        for (int ray = first; ray < end; ray++)
        {
            traceColumn(scene, picture, ray);
        }
    }
}
