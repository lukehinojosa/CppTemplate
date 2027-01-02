#include <doctest/doctest.h>

#include <algorithm>
#include <filesystem>
#include <string>
#include <vector>

#include <core/Assert.h>
#include <engine/ColorTable.h>
#include <engine/ScreenLook.h>
#include <engine/ScreenShader.h>
#include <engine/Storage.h>
#include <objects/Camera.h>
#include <objects/CameraShader.h>
#include <objects/Water.h>
#include <objects/World.h>

using core::Data;
using engine::ScreenShader;
using objects::Camera;
using objects::CameraShader;
using Kind = ScreenShader::Setting::Kind;

namespace
{
    constexpr const char* FOLDER = "camera_look_tests";

    struct Cleaner
    {
        Cleaner() { std::filesystem::create_directories(FOLDER); }
        ~Cleaner()
        {
            std::error_code error;
            std::filesystem::remove_all(FOLDER, error);
        }
        Cleaner(const Cleaner&) = delete;
        Cleaner& operator=(const Cleaner&) = delete;
    };

    std::string writeShader(const std::string& name, const std::string& values, const std::string& code = "return readPicture(place);")
    {
        const std::string path = std::string(FOLDER) + "/" + name + ScreenShader::ENDING;
        REQUIRE(engine::writeText(path, "// float outside; // 3\ncbuffer Settings : register(b0, space3)\n{\n#include \"camera_values.hlsli\"\n" + values + "};\n#include \"camera.hlsli\"\n\nfloat3 change(float2 place)\n{\n    float inside; // 4\n    " + code + "\n}\n"));
        return path;
    }

    ScreenShader::Setting find(const ScreenShader::Settings& settings, const std::string& name)
    {
        const auto it = std::find_if(settings.begin(), settings.end(), [&name](const ScreenShader::Setting& each) { return each.name == name; });
        INFO(name);
        REQUIRE(it != settings.end());
        return *it;
    }
}

TEST_CASE("a camera shader's values are told by what's beside them")
{
    core::resetFailedAsserts();
    const Cleaner cleaner;
    const std::string path = writeShader("told", "    float height; // 0.5 from 0 to 2: How far it sways\r\n    int count; // 3 from 1 to 9\n    int isRound; // yes: Whether it is\n    float2 middle; // 0.5,0.25: Of it\n    float3 color; // #ff8000: Of it all\n    float plain;\n    float words; // Only what it's for\n    float list[4]; // 1\n");
    const ScreenShader::Settings all = ScreenShader::readSettings(engine::readText(path));
    REQUIRE(all.size() == 7);
    const ScreenShader::Setting height = find(all, "height");
    CHECK(height.usual.x == doctest::Approx(0.5f));
    CHECK(height.least == doctest::Approx(0.0f));
    CHECK(height.most == doctest::Approx(2.0f));
    CHECK(height.help == "How far it sways");
    CHECK(find(all, "count").kind == Kind::WHOLE);
    CHECK(find(all, "count").most == doctest::Approx(9.0f));
    CHECK(find(all, "isRound").kind == Kind::FLAG);
    CHECK(find(all, "isRound").usual.x == doctest::Approx(1.0f));
    CHECK(find(all, "middle").kind == Kind::PLACE);
    CHECK(find(all, "middle").usual.y == doctest::Approx(0.25f));
    CHECK(find(all, "color").kind == Kind::COLOR);
    CHECK(find(all, "color").usual.y == doctest::Approx(128.0f / 255.0f));
    CHECK_FALSE(find(all, "plain").hasLimits());
    CHECK(find(all, "words").help == "Only what it's for");
    CHECK(ScreenShader::readSettings("nothing of the kind").empty());
    CHECK(ScreenShader::readSettings("cbuffer Settings {").empty());
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("a camera shader that goes by the time is told from one that doesn't")
{
    CHECK(ScreenShader::usesTime("return sin(time * 2.0);"));
    CHECK(ScreenShader::usesTime("a;\nx = time"));
    CHECK_FALSE(ScreenShader::usesTime("float sometimes = timely; // time\ntime_ = 1;"));
    CHECK_FALSE(ScreenShader::usesTime(""));
    const std::vector<std::string> made = ScreenShader::listMade("assets/shaders/waves.frag.hlsl");
    REQUIRE(made.size() == 2);
    CHECK(made.front() == "assets/shaders/generated/waves.frag");
    CHECK(made.back() == "assets/shaders/generated/waves.frag.gpu");
}

TEST_CASE("a table of colours that changes nothing has every colour in its own place")
{
    core::resetFailedAsserts();
    const Cleaner cleaner;
    const engine::Image plain = engine::makeColorTable(16);
    REQUIRE(plain.getWidth() == 256);
    REQUIRE(plain.getHeight() == 16);
    CHECK(plain.getPixel(15, 0).r == 255); // Red goes right
    CHECK(plain.getPixel(0, 15).g == 255); // Green goes down
    CHECK(plain.getPixel(240, 0).b == 255); // Blue goes from square to square
    CHECK(plain.getPixel(240, 0).r == 0);

    const std::string picture = std::string(FOLDER) + "/plain.png";
    REQUIRE(plain.save(picture));
    CHECK(engine::readColorTable(picture).getWidth() == 256);

    const std::string cube = std::string(FOLDER) + "/turned.cube";
    REQUIRE(engine::writeText(cube, "TITLE \"Turned\"\n# Red and blue change places\nLUT_3D_SIZE 2\nDOMAIN_MIN 0 0 0\n0 0 0\n0 0 1\n0 1 0\n0 1 1\n1 0 0\n1 0 1\n1 1 0\n1 1 1\n"));
    const engine::Image turned = engine::readColorTable(cube);
    REQUIRE(turned.getWidth() == 4);
    CHECK(turned.getPixel(1, 0).b == 255);
    CHECK(turned.getPixel(1, 0).r == 0);
    CHECK(turned.getPixel(0, 1).g == 255);
    CHECK(turned.getPixel(2, 0).r == 255);

    REQUIRE(engine::writeText(cube, "LUT_3D_SIZE 3\n0 0 0\n"));
    CHECK(engine::readColorTable(cube).isEmpty());
    REQUIRE(engine::Image(20, 10, engine::WHITE).save(picture));
    CHECK(engine::readColorTable(picture).isEmpty());
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("a new camera looks as games without one do")
{
    core::resetFailedAsserts();
    objects::World world;
    Camera& camera = world.add("Camera").add<Camera>();
    const engine::ScreenLook look = camera.makeLook(nullptr);
    const engine::ScreenLook usual;
    CHECK(look.exposure == usual.exposure);
    CHECK(look.bloom == usual.bloom);
    CHECK(look.bloomFrom == usual.bloomFrom);
    CHECK(look.contrast == usual.contrast);
    CHECK(look.saturation == usual.saturation);
    CHECK(look.warmth == usual.warmth);
    CHECK(look.vignette == usual.vignette);
    CHECK(look.sharpening == usual.sharpening);
    CHECK(look.grain == usual.grain);
    CHECK(look.isExact == usual.isExact);
    CHECK(look.tone == usual.tone);
    CHECK(look.blur.amount == 0.0f);
    CHECK(look.focus.blur == 0.0f);
    CHECK(look.lines.width == 0.0f);
    CHECK(look.adapting.seconds == 0.0f);
    CHECK(look.colorTable.id == 0);
    CHECK(look.shaders.empty());
    CHECK_FALSE(camera.needsDistances());
    CHECK_FALSE(camera.isMoving());
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("each effect of a camera has a switch, and settings that only count while it's on")
{
    core::resetFailedAsserts();
    objects::World world;
    Camera& camera = world.add("Camera").add<Camera>();
    const std::vector<std::string> effects = camera.listEffects();
    CHECK(effects.size() == 15);
    camera.vignette = 0.7f;
    CHECK(camera.makeLook(nullptr).vignette == 0.0f);
    camera.setEffect("vignette", true);
    CHECK(camera.makeLook(nullptr).vignette == doctest::Approx(0.7f));
    camera.setEffect("bloom", false);
    CHECK(camera.makeLook(nullptr).bloom == 0.0f);
    camera.setEffect("flat", true); // That's no effect
    CHECK_FALSE(camera.isFlat);
    camera.setEffect("grain", true);
    CHECK(camera.isMoving());
    camera.setEffect("outlines", true);
    CHECK(camera.needsDistances());

    objects::Properties values;
    camera.visit(values);
    CHECK(values.find("vignetteAmount")->hints.isUsed);
    CHECK_FALSE(values.find("bendAmount")->hints.isUsed);
    camera.isFlat = true;
    CHECK_FALSE(camera.needsDistances());
    CHECK(camera.makeLook(nullptr).isExact);
    CHECK(camera.makeLook(nullptr).lines.width == 0.0f);
    objects::Properties flat;
    camera.visit(flat);
    CHECK_FALSE(flat.find("depthOfField")->hints.isUsed);
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("water runs down the lens for a while after the camera comes out of it")
{
    core::resetFailedAsserts();
    objects::World world;
    objects::Water& water = world.add("Pool").add<objects::Water>();
    water.isSea = false;
    Camera& camera = world.add("Camera").add<Camera>();
    const auto show = [&world](int seconds)
    {
        for (int step = 0; step < seconds * 10; step++)
        {
            world.update(0.1f, 1.0f);
        }
    };
    camera.getObject().setPosition({ 0.0f, 1.0f, 0.0f });
    world.start();
    show(1);
    CHECK(camera.makeLook(nullptr).sinceWater < 0.0f); // It never was in any
    CHECK(objects::Water::findOver(world, { 0.0f, 0.5f, 0.0f }) == nullptr);
    CHECK(objects::Water::findOver(world, { 0.0f, -0.2f, 0.0f }) == &water);
    CHECK(objects::Water::findOver(world, { 500.0f, -0.2f, 0.0f }) == nullptr);
    camera.getObject().setPosition({ 0.0f, -0.3f, 0.0f });
    show(1);
    CHECK_FALSE(camera.isMoving());
    camera.getObject().setPosition({ 0.0f, 1.0f, 0.0f });
    show(1);
    CHECK(camera.makeLook(nullptr).sinceWater > 0.5f);
    CHECK(camera.isMoving());
    camera.hasWaterOnLens = false;
    CHECK(camera.makeLook(nullptr).sinceWater < 0.0f);
    camera.hasWaterOnLens = true;
    show(8);
    CHECK(camera.makeLook(nullptr).sinceWater < 0.0f);
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("water on the lens comes and goes bit by bit, however often small waves reach it")
{
    core::resetFailedAsserts();
    objects::World world;
    world.add("Pool").add<objects::Water>().isSea = false;
    Camera& camera = world.add("Camera").add<Camera>();
    const auto move = [&world, &camera](float height, int steps)
    {
        camera.getObject().setPosition({ 0.0f, height, 0.0f });
        float most = 0.0f;
        for (int i = 0; i < steps; i++)
        {
            const float before = camera.makeLook(nullptr).waterShows;
            world.update(0.02f, 1.0f);
            most = std::max(most, std::abs(camera.makeLook(nullptr).waterShows - before));
        }
        return most;
    };
    move(-0.3f, 1);
    world.start();
    move(-0.3f, 30);
    CHECK(move(1.0f, 30) < 0.2f);
    const engine::ScreenLook wet = camera.makeLook(nullptr);
    CHECK(wet.waterShows == doctest::Approx(1.0f));
    CHECK(wet.sinceWater > 0.5f);
    CHECK(move(-0.3f, 2) < 0.2f);
    CHECK(move(1.0f, 2) < 0.2f);
    CHECK(camera.makeLook(nullptr).sinceWater > wet.sinceWater - 0.001f); // Its drops stay where they were
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("a camera keeps something sharp wherever it goes")
{
    core::resetFailedAsserts();
    objects::World world;
    Camera& camera = world.add("Camera").add<Camera>();
    objects::GameObject& hero = world.add("Hero");
    hero.setPosition({ 3.0f, 0.0f, -8.0f });
    camera.hasFocus = true;
    CHECK(camera.makeLook(nullptr).focus.distance == doctest::Approx(5.0f));
    camera.focusOn = hero;
    CHECK(camera.makeLook(nullptr).focus.distance == doctest::Approx(8.0f)); // Straight ahead, as a lens has it
    hero.setPosition({ 0.0f, 0.0f, 8.0f });
    CHECK(camera.makeLook(nullptr).focus.distance > 0.0f);
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("a camera shader's own values are listed, saved and read again")
{
    core::resetFailedAsserts();
    const Cleaner cleaner;
    const std::string path = writeShader("kept", "    float height; // 0.5 from 0 to 2: How far\n    int isRound; // no\n    float3 color; // #ffffff\n    float file; // 1\n");
    objects::World world;
    objects::GameObject& object = world.add("Camera");
    object.add<Camera>();
    CameraShader& shader = object.add<CameraShader>();
    CHECK(object.get<Camera>()->needsDistances());
    shader.file = path;
    CHECK(shader.getNumber("height") == doctest::Approx(0.5f));
    shader.set("height", { 1.25f, 0.0f, 0.0f, 0.0f });
    shader.set("nothing", {});
    objects::Properties values;
    shader.visit(values);
    REQUIRE(values.find("color") != nullptr);
    CHECK(values.find("file")->kind == objects::Property::Kind::FILE); // Not the shader's one by that name
    values.find("color")->write(Data("#ff0000"));
    values.find("isRound")->write(Data(true));
    values.find("height")->write(Data(9.0));
    CHECK(shader.getNumber("height") == doctest::Approx(2.0f)); // No more than its most

    const Data saved = world.save();
    objects::World again;
    REQUIRE(again.load(saved).isOk());
    CameraShader* pRead = again.findComponent<CameraShader>();
    REQUIRE(pRead != nullptr);
    CHECK(pRead->file == path);
    CHECK(pRead->getNumber("height") == doctest::Approx(2.0f));
    CHECK(pRead->getNumber("isRound") == doctest::Approx(1.0f));
    CHECK(again.save().write() == saved.write());

    pRead->file = writeShader("other", "    float before; // 7\n    float height; // 0.1 from 0 to 2\n");
    CHECK(pRead->getNumber("before") == doctest::Approx(7.0f));
    CHECK(pRead->getNumber("height") == doctest::Approx(2.0f)); // The same name keeps its value
    CHECK(core::getNumFailedAsserts() == 0);
}

TEST_CASE("a camera shader without its file says so and shows nothing")
{
    core::resetFailedAsserts();
    ScreenShader shader;
    CHECK(shader.follow("camera_look_tests/missing.frag.hlsl"));
    CHECK_FALSE(shader.follow("camera_look_tests/missing.frag.hlsl"));
    CHECK(shader.getProblem().find("there's no") != std::string::npos);
    CHECK(shader.getShader() == nullptr);
    CHECK(shader.follow("assets/picture.png"));
    CHECK(shader.getProblem().find("has to end in") != std::string::npos);
    CHECK(shader.follow({}));
    CHECK(shader.getProblem().empty());
    CHECK(core::getNumFailedAsserts() == 0);
}
