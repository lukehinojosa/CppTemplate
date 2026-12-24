#include <doctest/doctest.h>

#include <engine/Upscaling.h>

#include <array>
#include <cmath>
#include <string>
#include <vector>

using engine::Upscaler;
using engine::graphics::Readiness;
using engine::graphics::UpscalerKind;

namespace
{
    engine::SeenMesh seeAt(unsigned int mesh, float x)
    {
        return { mesh, engine::makeTranslation({ x, 0.0f, 0.0f }), 0, 0 };
    }

    std::vector<engine::MeshPair> findMoved(const std::vector<engine::SeenMesh>& now, const std::vector<engine::SeenMesh>& before)
    {
        std::vector<engine::MeshPair> moved;
        engine::findMoved({ now, {} }, { before, {} }, moved);
        return moved;
    }
}

TEST_CASE("Upscalers have names that read back")
{
    for (const Upscaler upscaler : { Upscaler::NONE, Upscaler::AUTOMATIC, Upscaler::DLSS, Upscaler::XESS, Upscaler::FSR })
    {
        CHECK(engine::findUpscaler(engine::getName(upscaler), Upscaler::NONE) == upscaler);
    }
    CHECK(engine::findUpscaler("something else", Upscaler::FSR) == Upscaler::FSR);
}

TEST_CASE("An upscaler that was asked for is used, or else one that works")
{
    UpscalerKind kind{};
    const std::array<Readiness, 3> all = { Readiness::READY, Readiness::READY, Readiness::READY };
    CHECK_FALSE(engine::pickUpscaler(Upscaler::NONE, UpscalerKind::DLSS, all, kind));
    REQUIRE(engine::pickUpscaler(Upscaler::AUTOMATIC, UpscalerKind::DLSS, all, kind));
    CHECK(kind == UpscalerKind::DLSS);
    REQUIRE(engine::pickUpscaler(Upscaler::XESS, UpscalerKind::DLSS, all, kind));
    CHECK(kind == UpscalerKind::XESS);

    const std::array<Readiness, 3> onlyFsr = { Readiness::NEVER, Readiness::NEVER, Readiness::READY };
    REQUIRE(engine::pickUpscaler(Upscaler::DLSS, UpscalerKind::FSR, onlyFsr, kind));
    CHECK(kind == UpscalerKind::FSR);
    const std::array<Readiness, 3> nothing{};
    CHECK_FALSE(engine::pickUpscaler(Upscaler::AUTOMATIC, UpscalerKind::FSR, nothing, kind));
}

TEST_CASE("One that's still starting is waited for, rather than another used until then")
{
    UpscalerKind kind{};
    const std::array<Readiness, 3> found = { Readiness::SOON, Readiness::READY, Readiness::READY };
    CHECK_FALSE(engine::pickUpscaler(Upscaler::DLSS, UpscalerKind::DLSS, found, kind));
    CHECK(kind == UpscalerKind::DLSS);
}

TEST_CASE("Cleaning up rays sees more places in each pixel before starting over")
{
    const engine::Vector2 first = engine::findShift(0, 1.0f, 32);
    for (int frame = 1; frame < 32; frame++)
    {
        const engine::Vector2 shift = engine::findShift(frame, 1.0f, 32);
        CHECK((shift.x != first.x || shift.y != first.y));
    }
    CHECK(engine::findShift(32, 1.0f, 32).x == first.x);
    CHECK(engine::findShift(8, 1.0f).x == first.x); // Fewer without
}

TEST_CASE("Over a few frames, each pixel is seen all over")
{
    for (const float scale : { 1.0f, 0.67f, 0.5f })
    {
        const int count = (int)std::ceil(8.0f / (scale * scale));
        engine::Vector2 sum{};
        std::array<int, 4> quarters{};
        for (int frame = 0; frame < count; frame++)
        {
            const engine::Vector2 shift = engine::findShift(frame, scale);
            CHECK(std::abs(shift.x) <= 0.5f);
            CHECK(std::abs(shift.y) <= 0.5f);
            sum.x += shift.x;
            sum.y += shift.y;
            quarters[(shift.x > 0.0f ? 1u : 0u) + (shift.y > 0.0f ? 2u : 0u)]++;
        }
        CHECK(std::abs(sum.x) / (float)count < 0.08f);
        CHECK(std::abs(sum.y) / (float)count < 0.08f);
        for (const int seen : quarters)
        {
            CHECK(seen > 0);
        }
        // And then it starts over
        CHECK(engine::findShift(count, scale).x == engine::findShift(0, scale).x);
    }
}

TEST_CASE("Only what moved is found, with where it was")
{
    const std::vector<engine::MeshPair> moved = findMoved({ seeAt(1, 0.0f), seeAt(2, 5.5f) }, { seeAt(2, 5.0f), seeAt(1, 0.0f) });
    REQUIRE(moved.size() == 1);
    CHECK(moved[0].now == 1);
    CHECK(moved[0].before == 0);
}

TEST_CASE("Many of one mesh are matched even when one of them goes out of view")
{
    const std::vector<engine::SeenMesh> before = { seeAt(1, 0.0f), seeAt(1, 10.0f), seeAt(1, 20.0f) };
    const std::vector<engine::MeshPair> moved = findMoved({ seeAt(1, 10.1f), seeAt(1, 20.1f) }, before);
    REQUIRE(moved.size() == 2);
    for (const engine::MeshPair& pair : moved)
    {
        CHECK(pair.before == pair.now + 1);
    }
}

TEST_CASE("What has only just come into view hasn't moved")
{
    CHECK(findMoved({ seeAt(3, 1.0f) }, { seeAt(1, 0.0f) }).empty());
    CHECK(findMoved({ seeAt(3, 1.0f) }, {}).empty());
}
