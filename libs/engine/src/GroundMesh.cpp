#include "engine/GroundMesh.h"

#include <algorithm>
#include <cmath>
#include <optional>

#include <core/Assert.h>

#include "GroundCorners.h"

namespace engine
{
    namespace
    {
        constexpr float FULL_FIELD = 4.0f; // Centimetres of grass that hide the ground from far off

        Color mixColors(const PaintedGround::Shares& shares, const std::array<Color, GROUND_SURFACES>& colors)
        {
            Vector3 mixed{};
            for (std::size_t i = 0; i < colors.size(); i++)
            {
                mixed = mixed + Vector3{ (float)colors[i].r, (float)colors[i].g, (float)colors[i].b } * shares[i];
            }
            CORE_ASSERT(mixed.x >= 0.0f && mixed.x < 256.0f);
            return { (unsigned char)std::lround(mixed.x), (unsigned char)std::lround(mixed.y), (unsigned char)std::lround(mixed.z), 0 };
        }

        Color mix(Color from, Color to, float amount)
        {
            const auto part = [amount](unsigned char one, unsigned char other) { return (unsigned char)std::lround(std::lerp((float)one, (float)other, amount)); };
            CORE_ASSERT(amount >= 0.0f && amount <= 1.0f);
            return { part(from.r, to.r), part(from.g, to.g), part(from.b, to.b), (unsigned char)std::lround(amount * 255.0f) };
        }
    }

    GroundCorner findCorner(const PaintedGround& ground, GroundPoint point, const GroundLook& look)
    {
        const PaintedGround::Shares shares = ground.getShares(point);
        const float grown = look.fieldAt ? std::min((float)ground.getGrass(point) / FULL_FIELD, 1.0f) : 0.0f;
        const Color bare = mixColors(shares, look.colors);
        CORE_ASSERT(look.apart > 0.0f);
        return { ground.getNormal(point, look.apart), shares, grown > 0.0f ? mix(bare, look.fieldAt(point), grown) : bare };
    }

    MeshData makeGroundMesh(const PaintedGround& ground, const GroundArea& area, const GroundLook& look)
    {
        MeshData data;
        if (!CORE_ASSERT(!area.isEmpty()) || !CORE_ASSERT(look.apart > 0.0f))
        {
            return data;
        }
        const int across = area.highest.x - area.lowest.x + 1;
        const int down = area.highest.z - area.lowest.z + 1;
        for (int i = 0; i < across * down; i++)
        {
            const GroundPoint point = { area.lowest.x + i % across, area.lowest.z + i / across };
            const GroundCorner corner = findCorner(ground, point, look);
            data.positions.push_back({ (float)point.x * look.apart, ground.getHeight(point), (float)point.z * look.apart });
            data.normals.push_back(corner.normal);
            data.texturePlaces.push_back({ corner.shares[1], corner.shares[2] });
            data.bakedPlaces.push_back({ corner.shares[3], corner.shares[4] });
            data.colors.push_back(corner.color);
        }
        for (int row = 0; row + 1 < down; row++)
        {
            for (int column = 0; column + 1 < across; column++)
            {
                if (look.isCovered && look.isCovered({ area.lowest.x + column, area.lowest.z + row }))
                {
                    continue;
                }
                // Split the same way as PaintedGround::getHeightAt() goes by
                const unsigned short corner = (unsigned short)(row * across + column);
                const unsigned short below = (unsigned short)(corner + across);
                for (const unsigned short index : { corner, below, (unsigned short)(corner + 1), (unsigned short)(corner + 1), below, (unsigned short)(below + 1) })
                {
                    data.indices.push_back(index);
                }
            }
        }
        if (data.indices.empty())
        {
            return {};
        }
        CORE_ASSERT(data.positions.size() <= 65535);
        CORE_ASSERT(data.positions.size() == data.colors.size());
        return data;
    }

    std::vector<GroundArea> splitGround(const PaintedGround& ground)
    {
        const GroundArea area = ground.getArea();
        std::vector<GroundArea> parts;
        for (int z = area.lowest.z; z < area.highest.z; z += GROUND_PART)
        {
            for (int x = area.lowest.x; x < area.highest.x; x += GROUND_PART)
            {
                parts.push_back({ { x, z }, { std::min(x + GROUND_PART, area.highest.x), std::min(z + GROUND_PART, area.highest.z) } });
            }
        }
        CORE_ASSERT(!parts.empty());
        return parts;
    }

    Box findGroundBox(const PaintedGround& ground, const GroundArea& area, float apart)
    {
        Box box = { { (float)area.lowest.x * apart, INFINITY, (float)area.lowest.z * apart }, { (float)area.highest.x * apart, -INFINITY, (float)area.highest.z * apart } };
        for (int z = area.lowest.z; z <= area.highest.z; z++)
        {
            for (int x = area.lowest.x; x <= area.highest.x; x++)
            {
                const float height = ground.getHeight({ x, z });
                box.lowest.y = std::min(box.lowest.y, height);
                box.highest.y = std::max(box.highest.y, height);
            }
        }
        CORE_ASSERT(box.highest.y >= box.lowest.y);
        return box;
    }

    RayHit castGround(const PaintedGround& ground, const Ray& ray, float apart)
    {
        RayHit hit;
        const Vector3 way = normalize(ray.direction);
        const float half = (float)ground.getAcross() * 0.5f * apart; // It's always even
        const Box around = { { -half, -PaintedGround::FURTHEST, -half }, { half, PaintedGround::FURTHEST, half } };
        const auto isIn = [half](Vector3 place) { return std::abs(place.x) <= half && std::abs(place.z) <= half && std::abs(place.y) <= PaintedGround::FURTHEST; };
        const RayHit in = isIn(ray.origin) ? RayHit{ .isHit = true } : castBox({ ray.origin, way }, around);
        const auto measure = [&ground, &ray, way, apart](float along)
        {
            const Vector3 at = ray.origin + way * along;
            return at.y - ground.getHeightAt(at.x / apart, at.z / apart);
        };
        if (!in.isHit || !CORE_ASSERT(apart > 0.0f) || measure(in.distance) < 0.0f)
        {
            return hit;
        }
        // It crosses at most so many squares, looked at a few times in each
        const float flat = std::hypot(way.x, way.z);
        const float step = std::min(apart * 0.35f / std::max(flat, 0.05f), 40.0f);
        const int most = (int)(PaintedGround::FURTHEST * 2.0f / step) + ground.getAcross() * 6;
        float before = in.distance;
        for (int i = 0; i < most; i++)
        {
            const float after = before + step;
            if (measure(after) < 0.0f)
            {
                float low = before;
                float high = after;
                for (int j = 0; j < 18; j++)
                {
                    const float middle = (low + high) * 0.5f;
                    (measure(middle) < 0.0f ? high : low) = middle;
                }
                hit.isHit = isIn(ray.origin + way * low);
                hit.distance = low;
                hit.point = ray.origin + way * low;
                hit.normal = ground.getNormal({ (int)std::lround(hit.point.x / apart), (int)std::lround(hit.point.z / apart) }, apart);
                return hit;
            }
            if (!isIn(ray.origin + way * after))
            {
                return hit;
            }
            before = after;
        }
        CORE_ASSERT(!hit.isHit);
        return hit;
    }
}
