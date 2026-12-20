#include <doctest/doctest.h>

#include <engine/Fog.h>
#include <engine/Mist.h>
#include <engine/Quality.h>

namespace
{
    engine::Fog makeFog(float visibility)
    {
        engine::Fog fog;
        fog.visibility = visibility;
        fog.height = 10.0f;
        fog.floor = 0.0f;
        return fog;
    }
}

TEST_CASE("Mist is only worked out where there's something to show")
{
    engine::Mist mist;
    CHECK(mist.isWanted(makeFog(80.0f)));
    CHECK_FALSE(mist.isWanted(makeFog(0.0f)));
    mist.banks.push_back({ { 0.0f, 1.0f, 0.0f }, { 10.0f, 2.0f, 10.0f }, 20.0f });
    CHECK(mist.isWanted(makeFog(0.0f)));
    mist.detail = engine::MistDetail::NONE;
    CHECK_FALSE(mist.isWanted(makeFog(80.0f)));
}

TEST_CASE("Flying high above fog costs nothing")
{
    engine::Mist mist;
    const engine::Fog fog = makeFog(80.0f);
    CHECK(mist.isInReach(fog, { 0.0f, 2.0f, 0.0f }));
    // Its top is still in reach from here
    CHECK(mist.isInReach(fog, { 0.0f, mist.range, 0.0f }));
    CHECK_FALSE(mist.isInReach(fog, { 0.0f, 2000.0f, 0.0f }));
}

TEST_CASE("A bank of mist counts however high it is")
{
    engine::Mist mist;
    const engine::Fog none = makeFog(0.0f);
    CHECK_FALSE(mist.isInReach(none, { 0.0f, 2.0f, 0.0f }));
    mist.banks.push_back({ { 0.0f, 1990.0f, 0.0f }, { 10.0f, 2.0f, 10.0f }, 20.0f });
    CHECK(mist.isInReach(none, { 0.0f, 2000.0f, 0.0f }));
    CHECK_FALSE(mist.isInReach(none, { 0.0f, 2.0f, 0.0f }));
}

TEST_CASE("The plainest quality has even fog")
{
    CHECK(engine::makeQuality(engine::QualityLevel::LOW).mist == engine::MistDetail::NONE);
    CHECK(engine::makeQuality(engine::QualityLevel::HIGH).mist == engine::MistDetail::FULL);
}
