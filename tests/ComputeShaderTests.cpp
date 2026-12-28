#include <doctest/doctest.h>

#include <algorithm>
#include <cstdio>
#include <string>

#include <core/Assert.h>
#include <engine/ComputeShader.h>
#include <engine/SceneShader.h>
#include <engine/Storage.h>
#include <objects/ComputeShader.h>
#include <objects/HandChange.h>
#include <objects/Shape.h>
#include <objects/World.h>

using core::Data;
using engine::SceneShader;
using objects::ComputeShader;

namespace
{
    constexpr const char* STARS = "test_stars.comp.hlsl";
    constexpr const char* POOL = "test_pool.comp.hlsl";
    constexpr const char* STARS_TEXT = "// Stars\n// Suits: count 700, picture star, glowing no\ncbuffer Settings : register(b0, space2)\n{\n#include \"scene_values.hlsli\"\n    float speed; // 2 from 0 to 9: How fast\n};\n#include \"points.hlsli\"\n";
    constexpr const char* POOL_TEXT = "cbuffer Settings : register(b0, space2)\n{\n#include \"scene_values.hlsli\"\n    float3 water; // #0000ff: Its colour\n};\n#include \"canvas.hlsli\"\n";

    [[nodiscard]] bool isListed(objects::Component& component, const std::string& name)
    {
        const objects::Properties values = objects::listValues(component);
        const auto it = std::find_if(values.getAll().begin(), values.getAll().end(), [&name](const objects::Property& property) { return property.name == name; });
        return it != values.getAll().end() && it->hints.isUsed;
    }
}

TEST_CASE("a scene's shader is known by what it includes, and says what suits it")
{
    CHECK(SceneShader::findKind(STARS_TEXT) == SceneShader::Kind::POINTS);
    CHECK(SceneShader::findKind(POOL_TEXT) == SceneShader::Kind::PICTURE);
    CHECK(SceneShader::findKind("float4 main() {}") == SceneShader::Kind::NONE);
    CHECK(SceneShader::readSuits(POOL_TEXT).empty());
    const SceneShader::Suits suits = SceneShader::readSuits(STARS_TEXT);
    REQUIRE(suits.size() == 3);
    CHECK(suits[0].first == "count");
    CHECK(suits[0].second == "700");
    CHECK(suits[2].second == "no");
    CHECK(SceneShader::readSuits("\n// Suits: ,, count").empty());
    CHECK(engine::ShaderFile::isOne("a/b.comp.hlsl"));
    CHECK_FALSE(SceneShader::isOne("a/b.frag.hlsl"));
    CHECK(engine::ShaderFile::listMade("a/b.comp.hlsl").back() == "a/generated/b.comp.gpu");
}

TEST_CASE("a component lists what its shader can be told, and only what goes with that sort")
{
    core::resetFailedAsserts();
    REQUIRE(engine::writeText(STARS, STARS_TEXT));
    REQUIRE(engine::writeText(POOL, POOL_TEXT));
    objects::World world;
    ComputeShader& shader = world.add("Stars").add<ComputeShader>();
    CHECK_FALSE(isListed(shader, "count"));
    shader.file = STARS;
    shader.suit();
    CHECK(shader.count == 700);
    CHECK(shader.picture == "star");
    CHECK_FALSE(shader.isGlowing);
    CHECK(isListed(shader, "count"));
    CHECK(isListed(shader, "speed"));
    CHECK_FALSE(isListed(shader, "width"));
    CHECK(shader.getNumber("speed") == doctest::Approx(2.0f));
    shader.set("speed", { 5.0f, 0.0f, 0.0f, 0.0f });
    shader.set("nothing", {});
    const Data kept = world.save();
    objects::World again;
    REQUIRE(again.load(kept).isOk());
    CHECK(again.findComponent<ComputeShader>()->getNumber("speed") == doctest::Approx(5.0f));
    CHECK(again.findComponent<ComputeShader>()->count == 700);

    shader.file = POOL;
    CHECK(isListed(shader, "width"));
    CHECK(isListed(shader, "water"));
    CHECK_FALSE(isListed(shader, "count"));
    CHECK_FALSE(isListed(shader, "speed"));
    CHECK_FALSE(shader.getProblem().empty()); // It has nothing to paint on
    shader.getObject().add<objects::Shape>();
    CHECK(shader.getProblem().empty());
    shader.file = "nowhere.comp.hlsl";
    (void)shader.getNumber("speed");
    CHECK_FALSE(shader.getProblem().empty());
    CHECK(core::getNumFailedAsserts() == 0);
    (void)std::remove(STARS);
    (void)std::remove(POOL);
}

TEST_CASE("nothing can be computed without a window, and nothing breaks for that")
{
    core::resetFailedAsserts();
    CHECK_FALSE(engine::ComputeShader::isPossible());
    objects::World world;
    ComputeShader& shader = world.add("Stars").add<ComputeShader>();
    world.start();
    world.update(0.1f, 1.0f);
    shader.restart();
    CHECK(shader.getProblem().empty());
    CHECK(core::getNumFailedAsserts() == 0);
}
