#include <algorithm>
#include <array>
#include <cmath>
#include <vector>

#include <doctest/doctest.h>

#include <engine/TerrainPatches.h>

namespace
{
    constexpr int PER_SIDE = 41; // Doesn't split evenly, so the last patches are smaller
    constexpr float SIZE = 40.0f;

    std::vector<float> makeHills(float height)
    {
        std::vector<float> heights;
        for (int z = 0; z < PER_SIDE; z++)
        {
            for (int x = 0; x < PER_SIDE; x++)
            {
                heights.push_back(height * (std::sin((float)x * 0.35f) * std::cos((float)z * 0.27f + (float)x * 0.1f) + 1.0f));
            }
        }
        return heights;
    }

    engine::Vector3 cornerAt(const std::vector<float>& heights, unsigned short index)
    {
        const float half = SIZE * 0.5f;
        return { (float)(index % PER_SIDE) - half, heights[index], (float)(index / PER_SIDE) - half };
    }

    // How far along the ray the triangle is, or -1 when it misses
    float findHit(engine::Vector3 start, engine::Vector3 direction, const std::array<engine::Vector3, 3>& corners)
    {
        const engine::Vector3 one = corners[1] - corners[0];
        const engine::Vector3 other = corners[2] - corners[0];
        const engine::Vector3 p = engine::cross(direction, other);
        const float scale = engine::dot(one, p);
        if (std::fabs(scale) < 1e-7f)
        {
            return -1.0f;
        }
        const engine::Vector3 offset = start - corners[0];
        const engine::Vector3 q = engine::cross(offset, one);
        const float u = engine::dot(offset, p) / scale;
        const float v = engine::dot(direction, q) / scale;
        return u >= 0.0f && v >= 0.0f && u + v <= 1.0f ? engine::dot(other, q) / scale : -1.0f;
    }

    // The furthest ground between here and the sun, which is what a shadow map keeps, or 0 when there's none
    float findFurthest(const std::vector<float>& heights, const engine::TerrainPatches& patches, const std::vector<bool>& isDrawn,
                       engine::Vector3 start, engine::Vector3 toSun)
    {
        float furthest = 0.0f;
        const std::vector<unsigned short>& indices = patches.getIndices();
        for (std::size_t i = 0; i < isDrawn.size(); i++)
        {
            const engine::TerrainPatches::Patch& patch = patches.getPatches()[i];
            const std::size_t first = (std::size_t)patch.firstIndex;
            for (std::size_t j = first; isDrawn[i] && j < first + (std::size_t)patch.indexCount; j += 3)
            {
                const std::array<engine::Vector3, 3> corners = { cornerAt(heights, indices[j]), cornerAt(heights, indices[j + 1]),
                                                                 cornerAt(heights, indices[j + 2]) };
                furthest = std::max(furthest, findHit(start, toSun, corners));
            }
        }
        return furthest;
    }
}

TEST_CASE("Patches cover all of the ground once, each inside its ball")
{
    const std::vector<float> heights = makeHills(3.0f);
    engine::TerrainPatches patches;
    patches.make(heights, PER_SIDE, SIZE);
    REQUIRE(patches.getPatches().size() == 9);
    CHECK(patches.getIndices().size() == (PER_SIDE - 1) * (PER_SIDE - 1) * 6);
    int next = 0;
    for (const engine::TerrainPatches::Patch& patch : patches.getPatches())
    {
        CHECK(patch.firstIndex == next);
        next += patch.indexCount;
        float furthest = 0.0f;
        for (int i = patch.firstIndex; i < next; i++)
        {
            const engine::Vector3 corner = cornerAt(heights, patches.getIndices()[(std::size_t)i]);
            furthest = std::max(furthest, engine::distance(corner, patch.center));
        }
        CHECK(furthest <= patch.radius + 0.001f);
    }
    CHECK((std::size_t)next == patches.getIndices().size());
}

TEST_CASE("Leaving out ground that can't cast shadows never changes a shadow")
{
    const std::vector<float> heights = makeHills(3.0f);
    engine::TerrainPatches patches;
    patches.make(heights, PER_SIDE, SIZE);
    const std::vector<bool> all(patches.getPatches().size(), true);
    int shadowed = 0;
    int different = 0;
    std::ptrdiff_t leftOut = 0;
    for (int i = 0; i < 24; i++)
    {
        const float turn = (float)i * 0.9f;
        const float up = 0.1f + (float)(i % 8) * 0.12f;
        const engine::Vector3 toSun = engine::normalize(engine::Vector3{ std::cos(turn), up * 2.0f, std::sin(turn) });
        const std::vector<bool> casters = patches.findCasters(toSun);
        leftOut += std::count(casters.begin(), casters.end(), false);
        for (int corner = 45; corner < PER_SIDE * (PER_SIDE - 1); corner += 37)
        {
            const unsigned short index = (unsigned short)corner;
            // Just above the ground, between its corners
            const engine::Vector3 start = (cornerAt(heights, index) + cornerAt(heights, (unsigned short)(index + PER_SIDE))) * 0.5f +
                                          engine::Vector3{ 0.0f, 0.01f, 0.0f };
            const float expected = findFurthest(heights, patches, all, start, toSun);
            shadowed += expected > 0.0f ? 1 : 0;
            different += std::fabs(findFurthest(heights, patches, casters, start, toSun) - expected) > 0.001f ? 1 : 0;
        }
    }
    CHECK(shadowed > 100);
    CHECK(leftOut > 20);
    CHECK(different == 0);
}

TEST_CASE("Gentle hills cast no shadows under a high sun, and all of them do at night")
{
    engine::TerrainPatches patches;
    patches.make(makeHills(1.0f), PER_SIDE, SIZE);
    const std::vector<bool> noon = patches.findCasters(engine::normalize(engine::Vector3{ 0.2f, 1.0f, 0.1f }));
    CHECK(std::count(noon.begin(), noon.end(), true) == 0);
    const std::vector<bool> night = patches.findCasters({ 0.0f, -1.0f, 0.0f });
    CHECK(std::count(night.begin(), night.end(), true) == (std::ptrdiff_t)night.size());
}
