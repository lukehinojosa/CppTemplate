#include <algorithm>
#include <cmath>
#include <filesystem>

#include <doctest/doctest.h>

#include <core/Config.h>
#include <engine/EffectDesign.h>
#include <engine/Effects.h>
#include <engine/Storage.h>

using namespace engine;

namespace
{
    constexpr float FRAME = 1.0f / 60.0f;

    ParticleSettings makeStill(int count)
    {
        ParticleSettings still;
        still.burst = count;
        still.speed = {};
        still.life = { 5.0f, 5.0f };
        return still;
    }

    core::Result<bool> set(ParticleSettings& layer, const char* pName, const core::Data& given)
    {
        const EffectValue<ParticleSettings>* pValue = findParticleValue(pName);
        REQUIRE(pValue != nullptr);
        return setValue(layer, *pValue, given);
    }
}

TEST_CASE("An effect comes back from its file as it was, with only what someone chose in it")
{
    for (const std::string& name : listUsualEffects())
    {
        EffectDesign design = makeUsualEffect(name);
        design.light.strength = 2.0f;
        design.startsFull = true;
        const std::string text = design.write().write();
        const core::Result<core::Data> data = core::Data::read(text);
        REQUIRE(data.isOk());
        const core::Result<EffectDesign> read = EffectDesign::readFrom(data.getValue());
        REQUIRE(read.isOk());
        CHECK(read.getValue().write().write() == text);
        CHECK(read.getValue().layers.size() == design.layers.size());
        CHECK(read.getValue().startsFull);
    }
    EffectDesign plain;
    plain.layers = { ParticleSettings{ .name = "Glitter", .burst = 4 } };
    const core::Data written = plain.write();
    CHECK(written.get("layers").at(0).getCount() == 2);
    CHECK(!written.has("light"));
}

TEST_CASE("What isn't an effect says so, and values that can't be are refused or brought back")
{
    CHECK(!EffectDesign::readFrom(core::Data::makeGroup()).isOk());
    CHECK(!EffectDesign::load("assets/nothing.effect").isOk());
    ParticleSettings layer;
    REQUIRE(set(layer, "life", "2 0.5").isOk());
    CHECK(layer.life.low == doctest::Approx(0.5f));
    CHECK(layer.life.high == doctest::Approx(2.0f));
    REQUIRE(set(layer, "life", -3).isOk());
    CHECK(layer.life.low > 0.0f);
    CHECK(!set(layer, "life", "long").isOk());
    CHECK(!set(layer, "place", "cube").isOk());
    REQUIRE(set(layer, "place", "ring").isOk());
    CHECK(layer.place == ParticlePlace::RING);
    REQUIRE(set(layer, "box", "2,1,3").isOk());
    CHECK(layer.box.z == doctest::Approx(3.0f));
    CHECK(!set(layer, "colors", "red").isOk());
    CHECK(!set(layer, "sizes", "").isOk());
    CHECK(findParticleValue("nothing") == nullptr);
}

TEST_CASE("Colours and sizes go from one to the next over a life")
{
    ParticleSettings layer;
    REQUIRE(set(layer, "colors", "#000000 #ffffff").isOk());
    CHECK((int)layer.findColor(0.5f).r == doctest::Approx(127).epsilon(0.02));
    REQUIRE(set(layer, "colors", "0.8 #ff000000, 0.2 #ff0000").isOk());
    CHECK(layer.colors.front().at == doctest::Approx(0.2f));
    CHECK(layer.findColor(0.0f).a == 255);
    CHECK(layer.findColor(1.0f).a == 0);
    REQUIRE(set(layer, "sizes", "0 1, 0.5 3, 1 0").isOk());
    CHECK(layer.findGrowth(0.25f) == doctest::Approx(2.0f));
    CHECK(layer.findGrowth(1.0f) == doctest::Approx(0.0f));
    CHECK(layer.findGrowth(0.5f) == doctest::Approx(3.0f));
}

TEST_CASE("Settings files say how effects look as well")
{
    const std::string file = (std::filesystem::temp_directory_path() / "engine_effect_settings.yaml").string();
    REQUIRE(writeText(file, "effects:\n  ring:\n    wave: { picture: ring, burst: 1, life: 0.5, speed: 0, grow: 3.5, fade_in: 0, color: \"#ffe28c\" }\n    streaks: { rate: 4, life: 0.3 0.6, color: \"#ffe9a8\", color_end: \"#ff9c38\" }\n"));
    core::Config config;
    REQUIRE(config.load(file));
    std::filesystem::remove(file);
    const std::vector<std::pair<std::string, EffectDesign>> read = readEffects(config);
    REQUIRE(read.size() == 1);
    CHECK(read.front().first == "ring");
    REQUIRE(read.front().second.layers.size() == 2);
    const auto wave = std::find_if(read.front().second.layers.begin(), read.front().second.layers.end(), [](const ParticleSettings& layer) { return layer.name == "wave"; });
    REQUIRE(wave != read.front().second.layers.end());
    CHECK(wave->picture == "ring");
    CHECK(wave->fadeIn == 0.0f);
    CHECK(wave->findGrowth(1.0f) == doctest::Approx(3.5f));
    CHECK(wave->findColor(1.0f).b == 0x8c);
    CHECK(read.front().second.isLasting());
}

TEST_CASE("Particles start where their place says, turned with the effect")
{
    EffectDesign design;
    design.layers.assign(3, makeStill(200));
    design.layers[0].place = ParticlePlace::RING;
    design.layers[0].radius = 2.0f;
    design.layers[1].place = ParticlePlace::BOX;
    design.layers[1].box = { 2.0f, 0.0f, 4.0f };
    design.layers[1].offset = { 0.0f, 10.0f, 0.0f };
    design.layers[2].isShown = false;
    Effects effects;
    effects.addEffect("places", design);
    effects.play("places", { 1.0f, 0.0f, 0.0f });
    effects.update(FRAME);
    REQUIRE(effects.countParticles() == 400);
    for (std::size_t i = 0; i < 400; i++)
    {
        const Vector3 place = effects.getParticle(i) - Vector3{ 1.0f, 0.0f, 0.0f };
        const bool isInRing = std::abs(length(place) - 2.0f) < 0.01f && std::abs(place.y) < 0.01f;
        const bool isInBox = std::abs(place.x) <= 1.001f && std::abs(place.y - 10.0f) < 0.01f && std::abs(place.z) <= 2.001f;
        CHECK((i < 200 ? isInRing : isInBox));
    }
    effects.clear();
    effects.play("places", {}, { 1.0f, 0.0f, 0.0f });
    effects.update(FRAME);
    CHECK(std::abs(effects.getParticle(0).x) < 0.01f);
    CHECK(effects.getParticle(300).x == doctest::Approx(10.0f));
}

TEST_CASE("Particles go round the middle, are drawn to it, and go along with an effect that moves")
{
    ParticleSettings round = makeStill(1);
    round.place = ParticlePlace::RING;
    round.radius = 1.0f;
    round.orbit = 90.0f;
    round.isCarried = true;
    ParticleSettings drawn = makeStill(1);
    drawn.place = ParticlePlace::RING;
    drawn.radius = 1.0f;
    drawn.pull = 1.0f;
    Effects effects;
    effects.addEffect("round", { round });
    effects.addEffect("drawn", { drawn });
    const EffectHandle handle = effects.play("round", {});
    effects.play("drawn", {});
    effects.update(0.0001f);
    REQUIRE(effects.countParticles() == 2);
    const Vector3 first = effects.getParticle(0);
    for (int i = 0; i < 60; i++)
    {
        effects.move(handle, { 3.0f * (float)(i + 1) / 60.0f, 0.0f, 0.0f });
        effects.update(FRAME);
    }
    CHECK(!effects.isOver(handle));
    const Vector3 now = effects.getParticle(0) - Vector3{ 3.0f, 0.0f, 0.0f };
    CHECK(length(now) == doctest::Approx(1.0f).epsilon(0.01));
    CHECK(std::abs(dot(now, first)) < 0.05f); // A quarter of the way round
    CHECK(length(effects.getParticle(1)) == doctest::Approx(0.5f).epsilon(0.05));
}

TEST_CASE("An effect's light fades once it has happened, stays while it goes on, and goes out when it's stopped")
{
    EffectDesign design;
    design.layers = { makeStill(1) };
    design.light = { .strength = 4.0f, .reach = 5.0f, .height = 1.0f, .flicker = 0.0f, .seconds = 0.5f };
    Effects effects;
    effects.addEffect("flash", design);
    const auto findShine = [&effects]()
    {
        std::vector<Light> lights;
        effects.addLights(lights);
        return lights.empty() ? 0.0f : lights.front().intensity;
    };
    effects.play("flash", {}, { 0.0f, 1.0f, 0.0f }, 2.0f);
    effects.update(0.01f);
    std::vector<Light> lights;
    effects.addLights(lights);
    REQUIRE(lights.size() == 1);
    CHECK(lights.front().position.y == doctest::Approx(2.0f));
    CHECK(lights.front().range == doctest::Approx(10.0f));
    const float early = findShine();
    effects.update(0.25f);
    CHECK(findShine() < early * 0.5f);
    effects.update(0.3f);
    effects.update(0.01f);
    CHECK(findShine() == 0.0f);
    const EffectHandle handle = effects.start("flash", {});
    effects.update(1.0f);
    effects.update(1.0f);
    CHECK(findShine() == doctest::Approx(4.0f));
    effects.stop(handle);
    CHECK(effects.isOver(handle));
    effects.update(0.2f);
    CHECK(findShine() < 3.0f);
    CHECK(findShine() > 0.0f);
    effects.update(0.3f);
    CHECK(findShine() == 0.0f);
}

TEST_CASE("One that starts full is there at once, and a file is read when it's needed and again when it's edited")
{
    EffectDesign rain;
    rain.startsFull = true;
    rain.layers = { ParticleSettings{ .rate = 100.0f, .life = { 2.0f, 2.0f } } };
    Effects effects;
    effects.addEffect("rain", rain);
    CHECK(effects.start("rain", {}).id != 0);
    CHECK(effects.countParticles() > 150);
    effects.clear();

    const std::filesystem::path folder = std::filesystem::temp_directory_path() / "engine_effect_tests";
    std::filesystem::create_directories(folder);
    const std::string file = (folder / "bang.effect").generic_string();
    EffectDesign bang;
    bang.layers = { makeStill(7) };
    REQUIRE(writeText(file, bang.write().write()));
    CHECK(effects.prepare(file));
    CHECK(effects.hasEffect(file));
    effects.play(file, {});
    effects.update(FRAME);
    CHECK(effects.countParticles() == 7);
    CHECK(!effects.prepare((folder / "missing.effect").generic_string()));
    CHECK(!effects.prepare("nothing like it"));
    std::filesystem::remove(folder / "bang.effect");
    std::filesystem::remove(folder);
}

TEST_CASE("A ring can stand like a doorway, and turns with what it's on")
{
    ParticleSettings ring = makeStill(60);
    ring.place = ParticlePlace::RING;
    ring.radius = 1.0f;
    ring.isUpright = true;
    Effects effects;
    effects.addEffect("door", { ring });
    effects.playTurned("door", {}, Quaternion{ 0.0f, 0.0f, 0.0f, 1.0f });
    effects.update(0.0001f);
    REQUIRE(effects.countParticles() == 60);
    for (std::size_t i = 0; i < 60; i++)
    {
        CHECK(std::abs(effects.getParticle(i).z) < 0.01f);
    }
    effects.clear();
    const float half = std::sqrt(0.5f);
    effects.playTurned("door", {}, Quaternion{ 0.0f, half, 0.0f, half }); // A quarter round
    effects.update(0.0001f);
    REQUIRE(effects.countParticles() == 60);
    for (std::size_t i = 0; i < 60; i++)
    {
        CHECK(std::abs(effects.getParticle(i).x) < 0.01f);
    }
}

TEST_CASE("There's a picture for each of the names, none in the place of another")
{
    std::vector<Rectangle> parts;
    for (const std::string_view name : listUsualPictures())
    {
        const Rectangle part = findUsualPicture(name);
        CHECK(part.width > 0.0f);
        const auto isSame = [part](const Rectangle& other) { return part.x == other.x && part.y == other.y; };
        CHECK(std::none_of(parts.begin(), parts.end(), isSame));
        parts.push_back(part);
    }
    CHECK(parts.size() == 13);
    CHECK(drawUsualPictures().getWidth() > 0);
}
