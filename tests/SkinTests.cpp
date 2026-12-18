#include <doctest/doctest.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <map>
#include <string>
#include <tuple>
#include <utility>
#include <vector>

#include <creatures/Animals.h>
#include <creatures/Creature.h>
#include <creatures/Design.h>
#include <creatures/Skin.h>

#include "BodyField.h"
#include "SmoothSkin.h"
#include "Wrap.h"

using creatures::Design;
using creatures::Skin;
using creatures::SkinShape;
using engine::Vector3;

namespace
{
    using Key = std::tuple<long long, long long, long long>;

    // The same for corners at the same place in different parts
    Key makeKey(Vector3 place)
    {
        const auto round = [](float value) { return (long long)std::llround((double)value * 1.0e9); };
        return { round(place.x), round(place.y), round(place.z) };
    }

    struct Count
    {
        std::size_t corners = 0;
        std::size_t triangles = 0;
        std::size_t open = 0; // Edges with only one triangle on them, which would be holes
        std::size_t pinched = 0; // With more than two, where two parts touch in one cell
    };

    // Triangles turned the other way from their corners' normals, in the skin as it's made with the limbs spread out.
    // Once they're folded back a joint can fold the skin over itself, as a shut clam would.
    std::size_t countBackwards(const Design& design)
    {
        const float cell = creatures::findCell(design, 0.0f);
        const creatures::BodyField field(design, cell);
        const creatures::Wrapped wrapped = creatures::wrap(field, cell);
        std::size_t backwards = 0;
        for (std::size_t i = 0; i < wrapped.indices.size(); i += 3)
        {
            const Vector3 a = wrapped.positions[wrapped.indices[i]];
            const Vector3 facing = cross(wrapped.positions[wrapped.indices[i + 1]] - a, wrapped.positions[wrapped.indices[i + 2]] - a);
            backwards += dot(facing, wrapped.normals[wrapped.indices[i]]) < 0.0f ? 1 : 0;
        }
        return backwards;
    }

    // The smooth skin only, which comes before the details
    Count countSkin(const std::vector<Skin::Part>& parts, std::size_t smoothParts)
    {
        Count count;
        std::map<std::pair<Key, Key>, int> edges;
        for (std::size_t p = 0; p < smoothParts; p++)
        {
            const engine::MeshData& shape = parts[p].shape;
            count.corners += shape.positions.size();
            for (std::size_t i = 0; i < shape.indices.size(); i += 3)
            {
                const std::array<Vector3, 3> at = { shape.positions[shape.indices[i]], shape.positions[shape.indices[i + 1]], shape.positions[shape.indices[i + 2]] };
                count.triangles++;
                for (std::size_t j = 0; j < 3; j++)
                {
                    const Key a = makeKey(at[j]);
                    const Key b = makeKey(at[(j + 1) % 3]);
                    edges[a < b ? std::make_pair(a, b) : std::make_pair(b, a)]++;
                }
            }
        }
        count.open = (std::size_t)std::count_if(edges.begin(), edges.end(), [](const auto& edge) { return edge.second < 2; });
        count.pinched = (std::size_t)std::count_if(edges.begin(), edges.end(), [](const auto& edge) { return edge.second > 2; });
        return count;
    }

    // Parts that bend with more than one bone, which the details never do
    std::size_t countSmoothParts(const std::vector<Skin::Part>& parts)
    {
        const auto isSmooth = [](const Skin::Part& part)
        { return std::any_of(part.shape.boneShares.begin(), part.shape.boneShares.end(), [](const std::array<float, 4>& shares) { return shares[0] < 0.999f; }); };
        return (std::size_t)std::count_if(parts.begin(), parts.end(), isSmooth);
    }
}

TEST_CASE("Every animal's smooth skin is closed, faces outwards and bends with its bones")
{
    for (const std::string& name : creatures::getAnimalNames())
    {
        CAPTURE(name);
        const Design design = creatures::makeAnimal(name);
        const int bones = creatures::Creature(design).getSkeleton().getBoneCount();
        const std::vector<Skin::Part> parts = Skin::build(design, 0.0f, SkinShape::SMOOTH);
        REQUIRE_FALSE(parts.empty());
        const std::size_t smooth = countSmoothParts(parts);
        REQUIRE(smooth >= 1);
        const Count count = countSkin(parts, smooth);
        CHECK(count.open == 0);
        CHECK(count.pinched < count.triangles / 400);
        CHECK(countBackwards(design) < count.triangles / 100);
        for (const Skin::Part& part : parts)
        {
            CHECK(part.shape.positions.size() < 65536);
            CHECK(part.bones.size() <= engine::MOST_BONES);
            CHECK(std::all_of(part.bones.begin(), part.bones.end(), [bones](std::size_t bone) { return (int)bone < bones; }));
            for (const std::array<float, 4>& shares : part.shape.boneShares)
            {
                CHECK(shares[0] + shares[1] + shares[2] + shares[3] == doctest::Approx(1.0f));
            }
        }
    }
}

TEST_CASE("A smooth skin's feet move with the legs alone, and its back with the spine")
{
    const Design design = creatures::makeAnimal("dog");
    const std::size_t spineBones = design.spine.size() - 1;
    const float hips = design.getHipHeight();
    const std::vector<Skin::Part> parts = Skin::build(design, 0.0f, SkinShape::SMOOTH);
    const std::size_t smooth = countSmoothParts(parts);
    std::size_t low = 0;
    std::size_t high = 0;
    for (std::size_t p = 0; p < smooth; p++)
    {
        const engine::MeshData& shape = parts[p].shape;
        for (std::size_t i = 0; i < shape.positions.size(); i++)
        {
            float onSpine = 0.0f;
            for (std::size_t j = 0; j < 4; j++)
            {
                onSpine += parts[p].bones[shape.bones[i][j]] < spineBones ? shape.boneShares[i][j] : 0.0f;
            }
            if (shape.positions[i].y < hips * 0.3f)
            {
                CHECK(onSpine < 0.01f);
                low++;
            }
            const float middle = engine::lerp(design.spine.front().place.z, design.spine.back().place.z, 0.5f);
            if (shape.positions[i].y > hips * 1.1f && std::abs(shape.positions[i].z - middle) < hips * 0.2f && std::abs(shape.positions[i].x) < hips * 0.1f)
            {
                CHECK(onSpine > 0.99f);
                high++;
            }
        }
    }
    CHECK(low > 50);
    CHECK(high > 20);
}

TEST_CASE("Folding limbs back leaves a smooth skin almost nowhere turned inside out")
{
    for (const std::string& name : creatures::getAnimalNames())
    {
        CAPTURE(name);
        const std::vector<Skin::Part> parts = Skin::build(creatures::makeAnimal(name), 1.0f, SkinShape::SMOOTH);
        double backwards = 0.0;
        double all = 0.0;
        for (const Skin::Part& part : parts)
        {
            const engine::MeshData& shape = part.shape;
            for (std::size_t i = 0; part.isBothSides && i < shape.indices.size(); i += 3)
            {
                const std::array<std::size_t, 3> corners = { shape.indices[i], shape.indices[i + 1], shape.indices[i + 2] };
                const Vector3 face = cross(shape.positions[corners[1]] - shape.positions[corners[0]], shape.positions[corners[2]] - shape.positions[corners[0]]);
                const Vector3 normal = shape.normals[corners[0]] + shape.normals[corners[1]] + shape.normals[corners[2]];
                all += (double)length(face);
                backwards += dot(face, normal) < 0.0f ? (double)length(face) : 0.0;
            }
        }
        REQUIRE(all > 0.0);
        CHECK(backwards / all < 0.01);
    }
}
