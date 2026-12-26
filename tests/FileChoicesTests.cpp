#include <doctest/doctest.h>

#include <algorithm>
#include <array>
#include <cstdio>
#include <fstream>

#include <engine/Audio.h>
#include <engine/FileChoices.h>
#include <engine/SpriteSheet.h>
#include <engine/Storage.h>

TEST_CASE("What was chosen about a file is kept beside it")
{
    engine::FileChoices choices;
    choices.kinds = { "character", "player" };
    choices.view = "side";
    choices.isSmooth = false;
    choices.frameWidth = 16;
    choices.frameHeight = 20;
    choices.framesPerSecond = 12.0f;
    choices.scale = 0.01f;
    choices.loudness = 1.5f;
    choices.preparedFrom = "abc";
    REQUIRE(engine::writeText(engine::FileChoices::findFile("test_choices.png"), choices.write().write()));
    const engine::FileChoices read = engine::FileChoices::read("test_choices.png");
    CHECK(read.kinds == choices.kinds);
    CHECK(read.view == "side");
    CHECK(read.isSmooth == std::optional<bool>(false));
    CHECK(read.frameWidth == 16);
    CHECK(read.frameHeight == 20);
    CHECK(read.framesPerSecond == doctest::Approx(12.0f));
    CHECK(read.scale == doctest::Approx(0.01f));
    CHECK(read.loudness == doctest::Approx(1.5f));
    CHECK(read.preparedFrom == "abc");
    std::remove("test_choices.png.import");
    CHECK(engine::FileChoices::read("test_choices.png").kinds.empty());
    CHECK(read.getSmoothing(engine::Smoothing::SMOOTH) == engine::Smoothing::NONE);
    CHECK(engine::FileChoices().getSmoothing(engine::Smoothing::MIPMAPS) == engine::Smoothing::MIPMAPS);
}

TEST_CASE("Files that only another program can read have a prepared copy")
{
    CHECK(engine::FileChoices::findReadable("assets/chest.blend") == "assets/chest.blend.glb");
    CHECK(engine::FileChoices::findReadable("assets/chest.glb") == "assets/chest.glb");
}

TEST_CASE("A picture is cut into frames as was chosen for it")
{
    REQUIRE(engine::Image(32, 20, engine::WHITE).save("test_cut.png"));
    engine::SpriteSheet sheet;
    REQUIRE(sheet.read("test_cut.png"));
    CHECK(sheet.getFrameCount() == 1);
    REQUIRE(engine::writeText("test_cut.png.import", R"({"frame_width":8,"frame_height":10,"frames_per_second":5})"));
    REQUIRE(sheet.read("test_cut.png"));
    CHECK(sheet.getFrameCount() == 8);
    CHECK(sheet.getFrame(0).seconds == doctest::Approx(0.2f));
    REQUIRE(sheet.findMotion("all") == 0);
    CHECK(sheet.getMotion(0).frames.size() == 8);
    std::remove("test_cut.png");
    std::remove("test_cut.png.import");
}

TEST_CASE("A sound is as loud as was chosen for it")
{
    // One channel of 16 bits at 8000 a second, with four samples
    constexpr std::array<unsigned char, 52> WAV = { 'R', 'I', 'F', 'F', 44, 0, 0, 0, 'W', 'A', 'V', 'E', 'f', 'm', 't', ' ', 16, 0, 0, 0, 1, 0, 1, 0, 0x40, 0x1f, 0, 0, 0x80, 0x3e, 0, 0, 2, 0, 16, 0, 'd', 'a', 't', 'a', 8, 0, 0, 0, 0, 0, 0, 0x20, 0, 0x10, 0, 0 };
    std::ofstream("test_loud.wav", std::ios::binary).write((const char*)WAV.data(), (std::streamsize)WAV.size());
    const auto findPeak = []()
    {
        const engine::SoundData sound = engine::readSound("test_loud.wav");
        int most = 0;
        for (const std::int16_t sample : sound.samples)
        {
            most = std::max(most, std::abs((int)sample));
        }
        return most;
    };
    const int before = findPeak();
    REQUIRE(before > 0);
    REQUIRE(engine::writeText("test_loud.wav.import", R"({"loudness":2})"));
    CHECK(std::abs(findPeak() - before * 2) <= 2);
    std::remove("test_loud.wav");
    std::remove("test_loud.wav.import");
}
