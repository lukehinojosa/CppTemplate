#include "SkinBuilder.h"

#include <algorithm>
#include <cmath>
#include <numbers>

#include "core/Assert.h"
#include "creatures/Frame.h"

using engine::Color;
using engine::Vector3;

namespace creatures
{
    namespace
    {
        constexpr float PI = std::numbers::pi_v<float>;
        constexpr std::size_t MOST_CORNERS = 60000;
        constexpr float BENDING = 0.4f; // How far into each length the one before it still counts

        // Through every place, going smoothly from one to the next
        template<typename T> T curve(const T& before, const T& from, const T& to, const T& after, float share)
        {
            const T first = (to - before) * 0.5f;
            const T second = (after - from) * 0.5f;
            const float squared = share * share;
            const float cubed = squared * share;
            return from * (2.0f * cubed - 3.0f * squared + 1.0f) + first * (cubed - 2.0f * squared + share) + to * (3.0f * squared - 2.0f * cubed) + second * (cubed - squared);
        }

        Color blend(Color from, Color to, float share)
        {
            CORE_ASSERT(share >= 0.0f && share <= 1.0f);
            const auto part = [share](unsigned char a, unsigned char b) { return (unsigned char)((float)a + ((float)b - (float)a) * share); };
            return { part(from.r, to.r), part(from.g, to.g), part(from.b, to.b), 255 };
        }
    }

    SkinBuilder::SkinBuilder(float rounder)
    {
        CORE_ASSERT(rounder >= 0.0f && rounder <= 1.0f);
        mSides = 6 + (int)(14.0f * rounder);
        mRings = 2 + (int)(5.0f * rounder);
        mParts.emplace_back();
        CORE_ASSERT(mSides >= 3);
    }

    void SkinBuilder::makeRoom(std::size_t bones, std::size_t corners)
    {
        CORE_ASSERT(bones <= engine::MOST_BONES);
        CORE_ASSERT(corners <= MOST_CORNERS);
        if (get().bones.size() + bones > engine::MOST_BONES || get().shape.positions.size() + corners > MOST_CORNERS)
        {
            mParts.emplace_back();
        }
    }

    unsigned char SkinBuilder::useBone(std::size_t bone)
    {
        std::vector<std::size_t>& bones = get().bones;
        const auto it = std::find(bones.begin(), bones.end(), bone);
        const std::size_t number = (std::size_t)(it - bones.begin());
        if (it == bones.end())
        {
            bones.push_back(bone);
        }
        CORE_ASSERT(number < engine::MOST_BONES);
        return (unsigned char)number;
    }

    void SkinBuilder::addCorner(Vector3 position, Color color, const Follow& moves)
    {
        engine::MeshData& shape = get().shape;
        shape.positions.push_back(position);
        shape.normals.push_back({});
        shape.colors.push_back(color);
        shape.bones.push_back(moves.bones);
        shape.boneShares.push_back(moves.shares);
    }

    void SkinBuilder::addTriangle(std::size_t a, std::size_t b, std::size_t c)
    {
        CORE_ASSERT(std::max({ a, b, c }) < get().shape.positions.size());
        for (const std::size_t corner : { a, b, c })
        {
            get().shape.indices.push_back((unsigned short)corner);
        }
    }

    void SkinBuilder::smooth(std::size_t from)
    {
        engine::MeshData& shape = get().shape;
        CORE_ASSERT(from % 3 == 0);
        CORE_ASSERT(shape.indices.size() % 3 == 0);
        for (std::size_t i = from; i < shape.indices.size(); i += 3)
        {
            const std::array<std::size_t, 3> corners = { shape.indices[i], shape.indices[i + 1], shape.indices[i + 2] };
            const Vector3 across = cross(shape.positions[corners[1]] - shape.positions[corners[0]], shape.positions[corners[2]] - shape.positions[corners[0]]);
            for (const std::size_t corner : corners)
            {
                shape.normals[corner] += across;
            }
        }
        for (std::size_t i = from; i < shape.indices.size(); i++)
        {
            Vector3& normal = shape.normals[shape.indices[i]];
            normal = length(normal) > 0.0f ? normalize(normal) : Vector3{ 0.0f, 1.0f, 0.0f };
        }
    }

    void SkinBuilder::addEnd(std::vector<Ring>& rings, const Ring& last, float way, int steps)
    {
        CORE_ASSERT(steps > 0);
        CORE_ASSERT(way == 1.0f || way == -1.0f);
        for (int i = 1; i <= steps; i++)
        {
            const float angle = PI / 2.0f * (float)i / (float)steps;
            Ring ring = last;
            ring.middle += last.along * (way * last.radius * std::sin(angle) * 0.85f);
            ring.radius = std::max(last.radius * std::cos(angle), last.radius * 0.02f);
            rings.push_back(ring);
        }
    }

    std::vector<SkinBuilder::Ring> SkinBuilder::makeRings(const Tube& tube) const
    {
        std::vector<Ring> middle;
        const int lengths = (int)tube.places.size() - 1;
        CORE_ASSERT(lengths > 0);
        CORE_ASSERT(tube.radii.size() == tube.places.size());
        for (int i = 0; i <= lengths * mRings; i++)
        {
            const int length = std::min(i / mRings, lengths - 1);
            const float share = (float)(i - length * mRings) / (float)mRings;
            const std::size_t from = (std::size_t)length;
            const std::size_t before = from > 0 ? from - 1 : 0;
            const std::size_t after = std::min(from + 2, tube.places.size() - 1);
            Ring ring;
            ring.middle = curve(tube.places[before], tube.places[from], tube.places[from + 1], tube.places[after], share);
            ring.radius = std::max(curve(tube.radii[before], tube.radii[from], tube.radii[from + 1], tube.radii[after], share), tube.radii[from + 1] * 0.2f);
            ring.flatness = tube.flatness.empty() ? 1.0f : engine::lerp(tube.flatness[from], tube.flatness[from + 1], share);
            ring.place = (float)length + share;
            middle.push_back(ring);
        }
        for (std::size_t i = 0; i < middle.size(); i++)
        {
            middle[i].along = normalize(middle[std::min(i + 1, middle.size() - 1)].middle - middle[i > 0 ? i - 1 : 0].middle);
        }
        const int steps = std::max(mRings - 1, 2);
        std::vector<Ring> rings;
        addEnd(rings, middle.front(), -1.0f, steps);
        std::reverse(rings.begin(), rings.end());
        rings.insert(rings.end(), middle.begin(), middle.end());
        addEnd(rings, middle.back(), 1.0f, steps);
        return rings;
    }

    SkinBuilder::Follow SkinBuilder::follow(const Tube& tube, float place)
    {
        const int lengths = (int)tube.places.size() - 1;
        const int length = std::clamp((int)place, 0, lengths - 1);
        const float share = place - (float)length;
        CORE_ASSERT(lengths > 0);
        // Half each at a joint, and all its own further along
        int other = length;
        float part = 0.0f;
        if (share < BENDING && length > 0)
        {
            other = length - 1;
            part = 0.5f * (1.0f - ease(share / BENDING));
        }
        else if (share > 1.0f - BENDING && length + 1 < lengths)
        {
            other = length + 1;
            part = 0.5f * (1.0f - ease((1.0f - share) / BENDING));
        }
        Follow moves;
        moves.bones = { useBone(tube.firstBone + (std::size_t)length), useBone(tube.firstBone + (std::size_t)other), 0, 0 };
        moves.shares = { 1.0f - part, part, 0.0f, 0.0f };
        CORE_ASSERT(part >= 0.0f && part <= 0.5f);
        return moves;
    }

    void SkinBuilder::addTube(const Tube& tube)
    {
        const std::vector<Ring> rings = makeRings(tube);
        makeRoom(tube.places.size(), rings.size() * (std::size_t)mSides);
        const std::size_t first = get().shape.positions.size();
        const std::size_t from = get().shape.indices.size();
        const std::size_t sides = (std::size_t)mSides;
        // Upright at the start, and then turned no more than the tube itself
        const Vector3 start = rings.front().along;
        Vector3 up = std::abs(start.y) < 0.9f ? Vector3{ 0.0f, 1.0f, 0.0f } : Vector3{ 0.0f, 0.0f, 1.0f };
        for (const Ring& ring : rings)
        {
            up = normalize(flatten(up, ring.along));
            const Vector3 aside = cross(up, ring.along);
            const Follow moves = follow(tube, ring.place);
            for (std::size_t side = 0; side < sides; side++)
            {
                const float angle = 2.0f * PI * (float)side / (float)sides;
                const Vector3 out = aside * std::cos(angle) + up * (std::sin(angle) * ring.flatness);
                const float under = std::clamp(0.35f - normalize(out).y * 1.1f, 0.0f, 1.0f);
                addCorner(ring.middle + out * ring.radius, blend(tube.color, tube.under, ease(under)), moves);
            }
        }
        for (std::size_t ring = 0; ring + 1 < rings.size(); ring++)
        {
            for (std::size_t side = 0; side < sides; side++)
            {
                const std::size_t a = first + ring * sides + side;
                const std::size_t b = first + ring * sides + (side + 1) % sides;
                addTriangle(a, b, a + sides);
                addTriangle(b, b + sides, a + sides);
            }
        }
        for (std::size_t side = 1; side + 1 < sides; side++)
        {
            const std::size_t last = first + (rings.size() - 1) * sides;
            addTriangle(first, first + side + 1, first + side);
            addTriangle(last, last + side, last + side + 1);
        }
        smooth(from);
        CORE_ASSERT(get().shape.positions.size() == first + rings.size() * sides);
    }

    void SkinBuilder::addBall(const engine::Matrix& place, std::size_t bone, Color color, float lowest)
    {
        const std::size_t sides = (std::size_t)mSides;
        const std::size_t rings = sides / 2 + 2;
        makeRoom(1, (rings + 1) * sides);
        const std::size_t first = get().shape.positions.size();
        const std::size_t from = get().shape.indices.size();
        Follow moves;
        moves.bones[0] = useBone(bone);
        moves.shares[0] = 1.0f;
        CORE_ASSERT(sides >= 3);
        for (std::size_t ring = 0; ring <= rings; ring++)
        {
            const float down = PI * std::clamp((float)ring / (float)rings, 0.02f, 0.98f);
            for (std::size_t side = 0; side < sides; side++)
            {
                const float round = 2.0f * PI * (float)side / (float)sides;
                Vector3 corner = transform({ std::sin(down) * std::cos(round) / 2.0f, std::cos(down) / 2.0f, std::sin(down) * std::sin(round) / 2.0f }, place);
                corner.y = std::max(corner.y, lowest);
                addCorner(corner, color, moves);
            }
        }
        for (std::size_t ring = 0; ring < rings; ring++)
        {
            for (std::size_t side = 0; side < sides; side++)
            {
                const std::size_t a = first + ring * sides + side;
                const std::size_t b = first + ring * sides + (side + 1) % sides;
                addTriangle(a, b, a + sides);
                addTriangle(b, b + sides, a + sides);
            }
        }
        smooth(from);
        CORE_ASSERT(get().shape.positions.size() == first + (rings + 1) * sides);
    }

    void SkinBuilder::addBox(const engine::Matrix& place, std::size_t bone, Color color)
    {
        makeRoom(1, 24);
        const std::size_t from = get().shape.indices.size();
        Follow moves;
        moves.bones[0] = useBone(bone);
        moves.shares[0] = 1.0f;
        const std::array<std::array<Vector3, 2>, 6> sides = { { { Vector3{ 1.0f, 0.0f, 0.0f }, Vector3{ 0.0f, 1.0f, 0.0f } }, { Vector3{ -1.0f, 0.0f, 0.0f }, Vector3{ 0.0f, 1.0f, 0.0f } }, { Vector3{ 0.0f, 1.0f, 0.0f }, Vector3{ 0.0f, 0.0f, 1.0f } },
                                                                { Vector3{ 0.0f, -1.0f, 0.0f }, Vector3{ 0.0f, 0.0f, 1.0f } }, { Vector3{ 0.0f, 0.0f, 1.0f }, Vector3{ 1.0f, 0.0f, 0.0f } }, { Vector3{ 0.0f, 0.0f, -1.0f }, Vector3{ 1.0f, 0.0f, 0.0f } } } };
        for (const std::array<Vector3, 2>& side : sides)
        {
            const std::size_t first = get().shape.positions.size();
            const Vector3 other = cross(side[0], side[1]);
            for (const engine::Vector2& corner : { engine::Vector2{ -1.0f, -1.0f }, engine::Vector2{ 1.0f, -1.0f }, engine::Vector2{ 1.0f, 1.0f }, engine::Vector2{ -1.0f, 1.0f } })
            {
                addCorner(transform((side[0] + side[1] * corner.x + other * corner.y) * 0.5f, place), color, moves);
            }
            addTriangle(first, first + 1, first + 2);
            addTriangle(first, first + 2, first + 3);
        }
        smooth(from);
        CORE_ASSERT(get().shape.indices.size() == from + 36);
        CORE_ASSERT(get().shape.positions.size() >= 24);
    }

    void SkinBuilder::addCone(const engine::Matrix& place, std::size_t bone, Color color)
    {
        const std::size_t sides = (std::size_t)mSides;
        makeRoom(1, sides * 2 + 2);
        const std::size_t first = get().shape.positions.size();
        const std::size_t from = get().shape.indices.size();
        Follow moves;
        moves.bones[0] = useBone(bone);
        moves.shares[0] = 1.0f;
        CORE_ASSERT(sides >= 3);
        // Rounded at the point, so that it catches the light like the rest
        for (const engine::Vector2& ring : { engine::Vector2{ -0.5f, 0.5f }, engine::Vector2{ 0.4f, 0.09f } })
        {
            for (std::size_t side = 0; side < sides; side++)
            {
                const float round = 2.0f * PI * (float)side / (float)sides;
                addCorner(transform({ std::cos(round) * ring.y, ring.x, std::sin(round) * ring.y }, place), color, moves);
            }
        }
        addCorner(transform({ 0.0f, 0.5f, 0.0f }, place), color, moves);
        addCorner(transform({ 0.0f, -0.5f, 0.0f }, place), color, moves);
        for (std::size_t side = 0; side < sides; side++)
        {
            const std::size_t a = first + side;
            const std::size_t b = first + (side + 1) % sides;
            addTriangle(a, a + sides, b);
            addTriangle(b, a + sides, b + sides);
            addTriangle(a + sides, first + sides * 2, b + sides);
            addTriangle(b, first + sides * 2 + 1, a);
        }
        smooth(from);
        CORE_ASSERT(get().shape.positions.size() == first + sides * 2 + 2);
    }
}
