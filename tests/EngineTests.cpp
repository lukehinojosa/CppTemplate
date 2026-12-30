#include <doctest/doctest.h>

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <string>
#include <vector>

#include <raylib.h>

#include <engine/Animation.h>
#include <engine/Audio.h>
#include <engine/Bindings.h>
#include <engine/Display.h>
#include <engine/MusicFade.h>
#include <engine/PixelCanvas.h>
#include <engine/Storage.h>
#include <engine/Unit.h>

#include <core/Config.h>

namespace
{
    // Sprites without a buffer: enough for timing and hit tests, no GPU needed
    engine::Animation makeAnimation(int frames, engine::Playback playback, double fps, float size = 10.0f)
    {
        engine::Animation animation(playback, fps);
        for (int i = 0; i < frames; i++)
        {
            animation.addSprite(engine::Sprite(nullptr, Rectangle{ (float)i * size, 0.0f, size, size }));
        }
        return animation;
    }
}

TEST_CASE("Animation advances at its frame rate and loops")
{
    engine::Animation animation = makeAnimation(4, engine::Playback::LOOP, 10.0);
    animation.update(0.05);
    CHECK(animation.getCurrentFrame() == 0);
    animation.update(0.06);
    CHECK(animation.getCurrentFrame() == 1);
    animation.update(0.3);
    CHECK(animation.getCurrentFrame() == 0); // Frames 2, 3, then back to 0

    animation.reset();
    CHECK(animation.getCurrentFrame() == 0);
}

TEST_CASE("A non-looping animation holds its last frame")
{
    engine::Animation animation = makeAnimation(3, engine::Playback::ONCE, 10.0);
    animation.update(5.0);
    CHECK(animation.getCurrentFrame() == 2);
    CHECK(animation.isFinished());
    CHECK(animation.getCurrentSprite().getSource().x == doctest::Approx(20.0f));
}

TEST_CASE("An empty animation is safe to update and draw from")
{
    engine::Animation animation;
    animation.update(1.0);
    CHECK(animation.getFrameCount() == 0);
    CHECK(animation.getCurrentSprite().getBuffer() == nullptr);
}

TEST_CASE("UnitManager hit-tests the top unit and toggles animations")
{
    engine::UnitManager units;
    engine::Animation primary = makeAnimation(2, engine::Playback::LOOP, 10.0, 20.0f);
    engine::Animation alternate = makeAnimation(2, engine::Playback::LOOP, 10.0, 40.0f);

    engine::Unit* pFirst = units.addUnit({ 100, 100 }, primary, alternate);
    engine::Unit* pSecond = units.addUnit({ 105, 100 }, primary, alternate);
    CHECK(pFirst->getID() != pSecond->getID());

    CHECK(units.getUnitAt({ 104, 100 }) == pSecond); // Overlap: the newer unit is on top
    CHECK(units.getUnitAt({ 91, 100 }) == pFirst);
    CHECK(units.getUnitAt({ 200, 200 }) == nullptr);

    pFirst->toggleAnimation();
    CHECK(pFirst->isShowingAlternate());
    CHECK(pFirst->containsPoint({ 81, 100 })); // The alternate frames are 40 wide

    units.setAllActive(false);
    pSecond->velocity = { 50.0f, 0.0f };
    units.update(1.0);
    CHECK(pSecond->getPosition().x == doctest::Approx(105.0f)); // Frozen

    CHECK(units.deleteUnit(pFirst->getID()));
    CHECK_FALSE(units.deleteUnit(999));
    CHECK(units.getUnitCount() == 1);
}

TEST_CASE("makeTone builds a mono 16-bit wave of the requested length")
{
    engine::ToneSettings settings;
    settings.seconds = 0.5f;
    settings.sampleRate = 8000;
    settings.volume = 1.0f;
    const engine::SoundData wave = engine::makeTone(settings);

    REQUIRE(!wave.isEmpty());
    CHECK(wave.countFrames() == 4000u);
    CHECK(wave.channels == 1);

    // Fades in from silence and out toward it, so playback never clicks
    const std::vector<std::int16_t>& samples = wave.samples;
    CHECK(samples[0] == 0);
    int loudest = 0;
    for (std::int16_t sample : samples)
    {
        loudest = std::max(loudest, std::abs((int)sample));
    }
    CHECK(loudest > 20000);
    CHECK(std::abs((int)samples.back()) < 100);

    settings.seconds = 0.0f;
    CHECK(engine::makeTone(settings).isEmpty());
}

TEST_CASE("AudioManager without a device ignores every call")
{
    engine::AudioManager audio;
    CHECK_FALSE(audio.isReady());
    CHECK_FALSE(audio.addSound("blip", {}));
    audio.playSound("blip");
    audio.playMusic("missing");
    audio.update(0.0f);
    CHECK(audio.getCurrentMusic().empty());
}

TEST_CASE("Music with an intro plays it once, then loops the rest")
{
    const std::vector<short> samples = { 1, -1, 2, -2, 3, -3, 4, -4 }; // Four stereo frames
    std::vector<short> out(12);
    unsigned int next = engine::readLooped(samples.data(), 4, 2, 2, 0, out);
    CHECK(out == std::vector<short>{ 1, -1, 2, -2, 3, -3, 4, -4, 3, -3, 4, -4 });
    engine::readLooped(samples.data(), 4, 2, 2, next, out);
    CHECK(out == std::vector<short>{ 3, -3, 4, -4, 3, -3, 4, -4, 3, -3, 4, -4 });
}

TEST_CASE("Music that doesn't loop plays once, then leaves silence")
{
    const std::vector<short> samples = { 1, -1, 2, -2, 3, -3 }; // Three stereo frames
    std::vector<short> out(4);
    unsigned int next = engine::readLooped(samples.data(), 3, 2, 3, 0, out);
    CHECK(out == std::vector<short>{ 1, -1, 2, -2 });
    out.assign(4, 0);
    next = engine::readLooped(samples.data(), 3, 2, 3, next, out);
    CHECK(out == std::vector<short>{ 3, -3, 0, 0 });
    CHECK(next == 3);
}

TEST_CASE("Music ducks under a jingle, and fades out before another track takes over")
{
    engine::MusicFade fade;
    fade.duck(1.0f);
    fade.duck(0.2f); // A shorter jingle on top
    fade.update(0.5f, 0.4f);
    CHECK(fade.getLevel() == doctest::Approx(0.4f));
    for (int i = 0; i < 20; ++i)
    {
        fade.update(0.1f, 0.4f);
    }
    CHECK(fade.getLevel() == doctest::Approx(1.0f));

    fade.leaveTrack();
    fade.update(0.5f, 1.0f);
    CHECK_FALSE(fade.isTrackOver());
    fade.update(0.6f, 1.0f);
    CHECK(fade.isTrackOver());
    fade.startTrack();
    CHECK(fade.getLevel() == doctest::Approx(1.0f));

    fade.leaveTrack(4.0f);
    fade.update(2.0f, 1.0f);
    CHECK(fade.getLevel() == doctest::Approx(0.5f));
    fade.keepTrack(); // Wanted again after all
    fade.update(2.0f, 1.0f);
    CHECK(fade.getLevel() == doctest::Approx(1.0f));
    fade.startTrack(2.0f);
    CHECK(fade.getLevel() == doctest::Approx(0.0f));
    fade.update(1.0f, 1.0f);
    CHECK(fade.getLevel() == doctest::Approx(0.5f));
}

TEST_CASE("A pixel canvas grows by whole numbers, and sits in the middle of the window")
{
    const engine::PixelCanvas canvas(384, 216);
    const Rectangle wide = canvas.getRectIn(1280, 720);
    CHECK(wide.width == doctest::Approx(1152.0f));
    CHECK(wide.height == doctest::Approx(648.0f));
    CHECK(wide.x == doctest::Approx(64.0f));
    CHECK(wide.y == doctest::Approx(36.0f));
    CHECK(canvas.getRectIn(576, 400).width == doctest::Approx(576.0f)); // Too small for 2x, so it fills instead
}

TEST_CASE("Saved text comes back the same, and text never saved comes back empty")
{
    CHECK(engine::loadText("storage_test_missing.txt").empty());
    REQUIRE(engine::saveText("storage_test.txt", "volume = 7\nname = a b\n"));
    CHECK(engine::loadText("storage_test.txt") == "volume = 7\nname = a b\n");
    REQUIRE(engine::saveText("storage_test.txt", "shorter"));
    CHECK(engine::loadText("storage_test.txt") == "shorter");
    engine::removeText("storage_test.txt");
    CHECK(engine::loadText("storage_test.txt").empty());
}

TEST_CASE("The GUI takes up the same share of every screen of one shape, and fits the tighter side of others")
{
    CHECK(engine::uiScaleFor(1280, 720) == doctest::Approx(1.0f));
    CHECK(engine::uiScaleFor(1920, 1080) == doctest::Approx(1.5f));
    CHECK(engine::uiScaleFor(2560, 1440) == doctest::Approx(2.0f));
    CHECK(engine::uiScaleFor(3440, 1440) == doctest::Approx(2.0f));
    CHECK(engine::uiScaleFor(1280, 1440) == doctest::Approx(1.0f));
    CHECK(engine::uiScaleFor(1920, 1080, engine::Pointer::FINGER) == doctest::Approx(2.0f)); // bigger for fingers
    CHECK(engine::uiScaleFor(0, 0) == doctest::Approx(1.0f)); // before there's a window
}

TEST_CASE("Keys and buttons go by name")
{
    CHECK(engine::keyFromName("w") == engine::Key::W);
    CHECK(engine::keyFromName(" Left Shift ") == engine::Key::LEFT_SHIFT);
    CHECK(engine::keyFromName("F11") == engine::Key::F11);
    CHECK(engine::keyFromName("F") == engine::Key::F);
    CHECK(engine::keyFromName("F13") == engine::Key::NONE);
    CHECK(engine::keyFromName("") == engine::Key::NONE);
    for (engine::Key key : { engine::Key::SPACE, engine::Key::Q, engine::Key::SEVEN, engine::Key::F1, engine::Key::KP_3, engine::Key::PAGE_DOWN })
    {
        CHECK(engine::keyFromName(engine::keyName(key)) == key);
    }

    CHECK(engine::padButtonFromName("A") == engine::PadButton::FACE_DOWN);
    CHECK(engine::padButtonFromName("cross") == engine::PadButton::FACE_DOWN);
    CHECK(engine::padButtonFromName("nothing") == engine::PadButton::NONE);
    CHECK(engine::padButtonName(engine::PadButton::FACE_DOWN, engine::PadBrand::NINTENDO) == "B");
}

TEST_CASE("A controller's brand comes from its vendor, or else its name")
{
    CHECK(engine::padBrandFrom(0x054C, "") == engine::PadBrand::PLAYSTATION);
    CHECK(engine::padBrandFrom(0, "Wireless Controller") == engine::PadBrand::PLAYSTATION);
    CHECK(engine::padBrandFrom(0, "Xbox Wireless Controller") == engine::PadBrand::XBOX);
    CHECK(engine::padBrandFrom(0, "Pro Controller (STANDARD GAMEPAD Vendor: 057e Product: 2009)") == engine::PadBrand::NINTENDO);
    CHECK(engine::padBrandFrom(0, "Some Gamepad") == engine::PadBrand::XBOX);
}

TEST_CASE("A settings file changes bindings, and a name it gets wrong keeps the old ones")
{
    const std::filesystem::path path = std::filesystem::temp_directory_path() / "cpptemplate_bindings.yaml";
    std::ofstream(path) << "controls:\n  keyboard:\n    jump: \"W, Up\"\n    duck: Nonsense\n  gamepad:\n    jump: Circle\n";
    core::Config config;
    REQUIRE(config.load(path.string()));
    std::filesystem::remove(path);
    CHECK(config.getKeys("controls.keyboard") == std::vector<std::string>{ "jump", "duck" });
    CHECK(config.getKeys("missing").empty());

    engine::Bindings bindings;
    bindings.bind("jump", { engine::Key::SPACE }, { engine::PadButton::FACE_DOWN });
    bindings.bind("duck", { engine::Key::S });
    SetTraceLogLevel(LOG_NONE);
    bindings.load(config);
    SetTraceLogLevel(LOG_INFO);
    CHECK(bindings.getKeys("jump") == std::vector<engine::Key>{ engine::Key::W, engine::Key::UP });
    CHECK(bindings.getKeyLabel("jump") == "W");
    CHECK(bindings.getPadLabel("jump", engine::PadBrand::PLAYSTATION) == "Circle");
    CHECK(bindings.getKeys("duck") == std::vector<engine::Key>{ engine::Key::S });
    CHECK(bindings.getPadLabel("duck", engine::PadBrand::XBOX).empty());

    // Without any code, or with it coming later
    engine::Bindings other;
    SetTraceLogLevel(LOG_NONE);
    other.load(config);
    SetTraceLogLevel(LOG_INFO);
    CHECK(other.getActions() == std::vector<std::string>{ "duck", "jump" });
    other.bind("jump", { engine::Key::SPACE });
    other.bind("duck", { engine::Key::S });
    CHECK(other.getKeys("jump") == std::vector<engine::Key>{ engine::Key::W, engine::Key::UP });
    CHECK(other.getKeys("duck") == std::vector<engine::Key>{ engine::Key::S });
}

TEST_CASE("Samples become a wave without wrapping round")
{
    const engine::SoundData wave = engine::makeSound({ 0.0f, 1.0f, -1.0f, 2.0f }, 24000, 2);
    CHECK(wave.countFrames() == 2);
    CHECK(wave.channels == 2);
    CHECK(wave.samples[1] == 32767);
    CHECK(wave.samples[3] == 32767);
    CHECK(engine::makeSound({}, 24000).isEmpty());
}
