#include <doctest/doctest.h>

#include <cmath>
#include <cstdint>
#include <string>
#include <utility>
#include <vector>

#include <core/Assert.h>

#include "../libs/editor/src/MoonlightInput.h"
#include "../libs/moonlight/src/InputMessages.h"

using editor::Handed;
using editor::MoonlightInput;
using engine::Key;
using engine::PadButton;
using moonlight::Bytes;
using moonlight::Input;

namespace
{
    // As a phone sends it: how long the rest is, which kind it is, and that
    Bytes write(std::uint32_t kind, const Bytes& rest)
    {
        const std::uint32_t size = (std::uint32_t)rest.size() + 4;
        Bytes body = { (std::uint8_t)(size >> 24), (std::uint8_t)(size >> 16), (std::uint8_t)(size >> 8), (std::uint8_t)size };
        for (int i = 0; i < 4; i++)
        {
            body.push_back((std::uint8_t)(kind >> 8 * i));
        }
        body.insert(body.end(), rest.begin(), rest.end());
        return body;
    }

    template<typename T>
    T read(std::uint32_t kind, const Bytes& rest)
    {
        const std::optional<Input> input = moonlight::readInput(write(kind, rest));
        REQUIRE(input.has_value());
        REQUIRE(std::holds_alternative<T>(*input));
        return std::get<T>(*input);
    }

    Handed step(MoonlightInput& input, std::vector<Input> done = {}, bool isPlaying = true, bool isUsedHere = false, float dt = 0.016f)
    {
        input.hear(std::move(done));
        Handed handed;
        input.give(handed, { isPlaying, isUsedHere, dt });
        return handed;
    }

    std::string listKeys(const Handed& handed)
    {
        std::string keys;
        for (const Key key : handed.input.keys)
        {
            keys += std::to_string((int)key) + " ";
        }
        return keys;
    }

    std::string readLetters(const Handed& handed)
    {
        std::string text;
        for (const int letter : handed.input.letters)
        {
            text += letter < 128 ? std::string(1, (char)letter) : "<" + std::to_string(letter) + ">";
        }
        return text;
    }

    moonlight::KeyChange press(int key, bool isDown = true, std::uint8_t with = 0)
    {
        return { .key = key, .with = with, .isDown = isDown };
    }

    // A half, one and minus two
    const Bytes HALF = { 0, 0, 0, 0x3F };
    const Bytes ONE = { 0, 0, 0x80, 0x3F };
    const Bytes MINUS_TWO = { 0, 0, 0, 0xC0 };

    Bytes join(std::initializer_list<Bytes> parts)
    {
        Bytes all;
        for (const Bytes& part : parts)
        {
            all.insert(all.end(), part.begin(), part.end());
        }
        return all;
    }
}

TEST_CASE("what a phone says of its mouse and keys is read")
{
    const moonlight::MouseMove move = read<moonlight::MouseMove>(0x7, { 0xFF, 0xFE, 0x01, 0x00 });
    CHECK(move.x == -2.0f);
    CHECK(move.y == 256.0f);
    const moonlight::MousePlace place = read<moonlight::MousePlace>(0x5, { 0x02, 0x80, 0x00, 0xB4, 0, 0, 0x05, 0x00, 0x02, 0xD0 });
    CHECK(place.x == doctest::Approx(0.5f));
    CHECK(place.y == doctest::Approx(0.25f));
    CHECK(read<moonlight::MouseButton>(0x8, { 3 }).isDown);
    CHECK(read<moonlight::MouseButton>(0x9, { 3 }).number == 3);
    CHECK_FALSE(read<moonlight::MouseButton>(0x9, { 3 }).isDown);
    CHECK(read<moonlight::MouseWheel>(0xA, { 0xFF, 0x88, 0xFF, 0x88, 0, 0 }).up == -1.0f);
    CHECK(read<moonlight::MouseWheel>(0x55000001, { 0x00, 0xF0 }).across == 2.0f);
    const moonlight::KeyChange key = read<moonlight::KeyChange>(0x3, { 0, 0x57, 0x80, 1, 0, 0 });
    CHECK(key.key == 'W');
    CHECK(key.with == moonlight::KeyChange::SHIFT);
    CHECK(key.isDown);
    CHECK_FALSE(read<moonlight::KeyChange>(0x4, { 0, 0x57, 0x80, 0, 0, 0 }).isDown);
    CHECK(read<moonlight::Typing>(0x17, { 0xC3, 0xA9 }).text == "\xC3\xA9");
}

TEST_CASE("what a phone says of fingers, pens and controllers is read")
{
    using Kind = moonlight::FingerChange::Kind;
    const Bytes finger = join({ { 1, 0, 0, 0, 7, 0, 0, 0 }, HALF, ONE, ONE, ONE, ONE });
    const moonlight::FingerChange down = read<moonlight::FingerChange>(0x55000002, finger);
    CHECK(down.id == 7);
    CHECK(down.kind == Kind::HELD);
    CHECK(down.x == 0.5f);
    CHECK(down.y == 1.0f);
    Bytes other = finger;
    other[0] = 2;
    CHECK(read<moonlight::FingerChange>(0x55000002, other).kind == Kind::LIFTED);
    other[0] = 7;
    CHECK(read<moonlight::FingerChange>(0x55000002, other).kind == Kind::ALL_LIFTED);
    other[0] = 0;
    CHECK_FALSE(moonlight::readInput(write(0x55000002, other)).has_value());

    const Bytes pen = join({ { 3, 1, 1, 0 }, HALF, HALF, ONE, { 0, 0, 0, 0 }, ONE, ONE });
    CHECK(read<moonlight::PenChange>(0x55000003, pen).isDown);
    CHECK(read<moonlight::PenChange>(0x55000003, pen).hasButton);

    const Bytes pad = { 0x1A, 0, 1, 0, 3, 0, 0x14, 0, 0x10, 0x10, 0xFF, 0x00, 0xFF, 0x7F, 0x00, 0x80, 0, 0, 0, 0, 0x9C, 0, 0, 0, 0x55, 0 };
    const moonlight::PadChange change = read<moonlight::PadChange>(0xC, pad);
    CHECK(change.number == 1);
    CHECK_FALSE(change.isGone);
    CHECK(change.buttons == (moonlight::PadChange::A | moonlight::PadChange::START));
    CHECK(change.leftTrigger == 1.0f);
    CHECK(change.rightTrigger == 0.0f);
    CHECK(change.leftX == 1.0f);
    CHECK(change.leftY == -1.0f);
    Bytes gone = pad;
    gone[4] = 1;
    CHECK(read<moonlight::PadChange>(0xC, gone).isGone);

    const moonlight::PadArrival arrival = read<moonlight::PadArrival>(0x55000004, { 2, 2, 0x33, 0xFF, 0xFF, 0, 0 });
    CHECK(arrival.number == 2);
    CHECK(arrival.maker == moonlight::PadArrival::Maker::SONY);
    CHECK(arrival.canFeelMotion);
    const moonlight::PadMotion motion = read<moonlight::PadMotion>(0x55000006, join({ { 2, 2, 0, 0 }, HALF, ONE, MINUS_TWO }));
    CHECK(motion.isTurning);
    CHECK(motion.z == -2.0f);
}

TEST_CASE("nonsense from a phone does nothing")
{
    const Bytes whole = write(0x55000006, join({ { 2, 2, 0, 0 }, HALF, ONE, MINUS_TWO }));
    for (std::size_t size = 0; size < whole.size(); size++)
    {
        CHECK_FALSE(moonlight::readInput(moonlight::ByteView(whole).first(size)).has_value());
    }
    CHECK_FALSE(moonlight::readInput(write(0x5, { 0, 1, 0, 1, 0, 0, 0, 0, 0, 0 })).has_value()); // On a picture without a size
    CHECK_FALSE(moonlight::readInput(write(0x55000006, join({ { 2, 2, 0, 0 }, HALF, ONE, { 0, 0, 0xC0, 0x7F } }))).has_value()); // Not a number
    CHECK_FALSE(moonlight::readInput(write(0x55000004, { 200, 2, 0x33, 0, 0, 0, 0 })).has_value());
    CHECK_FALSE(moonlight::readInput(write(0x12345678, { 1, 2, 3 })).has_value());
    MoonlightInput input;
    const int failedBefore = core::getNumFailedAsserts();
    std::uint32_t random = 1;
    for (int i = 0; i < 20000; i++)
    {
        const auto next = [&random]() { return (std::uint8_t)((random = random * 1664525u + 1013904223u) >> 24); };
        constexpr std::uint32_t KINDS[] = { 3, 4, 5, 7, 8, 9, 0xA, 0xC, 0x17, 0x55000001, 0x55000002, 0x55000003, 0x55000004, 0x55000006 };
        Bytes rest(next() % 40);
        for (std::uint8_t& byte : rest)
        {
            byte = next();
        }
        const std::optional<Input> read = moonlight::readInput(write(KINDS[next() % std::size(KINDS)], rest));
        const Handed handed = step(input, read.has_value() ? std::vector<Input>{ *read } : std::vector<Input>());
        CHECK(handed.fingers.size() <= engine::Touch::MAX_FINGERS);
        CHECK((!handed.input.mouse.has_value() || std::isfinite(handed.input.mouse->moved.x)));
    }
    CHECK(core::getNumFailedAsserts() == failedBefore);
}

TEST_CASE("input that waits is joined where nothing is lost by it")
{
    std::vector<Input> waiting;
    moonlight::addInput(waiting, moonlight::MouseMove{ 1.0f, 2.0f });
    moonlight::addInput(waiting, moonlight::MouseMove{ 3.0f, -5.0f });
    REQUIRE(waiting.size() == 1);
    CHECK(std::get<moonlight::MouseMove>(waiting[0]).x == 4.0f);
    CHECK(std::get<moonlight::MouseMove>(waiting[0]).y == -3.0f);
    moonlight::addInput(waiting, moonlight::MouseButton{ 1, true });
    moonlight::addInput(waiting, moonlight::MouseButton{ 1, false });
    CHECK(waiting.size() == 3);
    moonlight::PadChange pad;
    moonlight::addInput(waiting, pad);
    pad.leftX = 1.0f;
    moonlight::addInput(waiting, pad);
    CHECK(waiting.size() == 4);
    CHECK(std::get<moonlight::PadChange>(waiting.back()).leftX == 1.0f);
    pad.buttons = moonlight::PadChange::A;
    moonlight::addInput(waiting, pad);
    CHECK(waiting.size() == 5);
    for (int i = 0; i < 5000; i++)
    {
        moonlight::addInput(waiting, press('A', i % 2 == 0));
    }
    CHECK(waiting.size() <= 4096);
    CHECK(std::holds_alternative<moonlight::AllLetGo>(waiting.front()));
}

TEST_CASE("a controller is asked to shake, and to say how it's moved")
{
    CHECK(moonlight::writeShake(1, 1.0f, 0.5f) == Bytes{ 0, 0, 0, 0, 1, 0, 0xFF, 0xFF, 0x00, 0x80 });
    CHECK(moonlight::writeMotionWish(2, true, 100) == Bytes{ 2, 0, 100, 0, 2 });
    CHECK(moonlight::writeMotionWish(2, false, 0) == Bytes{ 2, 0, 0, 0, 1 });
}

TEST_CASE("keys from a phone are held, repeated and typed")
{
    CHECK(editor::findKey(0x25) == Key::LEFT);
    CHECK(editor::findKey(0x69) == Key::KP_9);
    CHECK(editor::findKey(0x7B) == Key::F12);
    CHECK(editor::findKey(0xA1) == Key::RIGHT_SHIFT);
    CHECK(editor::findKey(0x07) == Key::NONE);

    MoonlightInput input;
    CHECK(listKeys(step(input, { press('W') })) == "87 ");
    CHECK(listKeys(step(input)) == "87 ");
    CHECK(listKeys(step(input, { press('W', false) })).empty());

    // Down and up before the next frame, twice
    Handed handed = step(input, { press('E'), press('E', false), press('E'), press('E', false) });
    CHECK(listKeys(handed) == "69 ");
    CHECK(readLetters(handed) == "e");
    CHECK(listKeys(step(input)).empty());
    CHECK(listKeys(step(input)) == "69 ");
    CHECK(listKeys(step(input)).empty());

    CHECK(readLetters(step(input, { press(0x10), press('A'), press('1'), press(0x10, false), press('B') })) == "A!");
    CHECK(readLetters(step(input)) == "b"); // As shift can't go down and up again in one frame
    CHECK(readLetters(step(input, { press('A', false), press('1', false), press('B', false) })).empty());
    CHECK(readLetters(step(input, { press(0x14), press('C') })) == "C");
    CHECK(readLetters(step(input, { press('C', false), press(0x14, false) })).empty());
    CHECK(readLetters(step(input, { press(0x14), press(0x14, false), press(0x11), press('V') })).empty()); // Not while it's a shortcut
    (void)step(input);
    CHECK(listKeys(step(input, { press(0x11, false), press('V', false) })).empty());
    handed = step(input, { press('Q', true, moonlight::KeyChange::SHIFT) }); // Phones only say that shift goes with it
    CHECK(listKeys(handed) == "81 340 ");
    CHECK(readLetters(handed) == "Q");
    int repeats = 0;
    for (int i = 0; i < 60; i++)
    {
        repeats += (int)step(input).input.repeats.size();
    }
    CHECK(repeats > 10);
    CHECK(repeats < 25);
    CHECK(listKeys(step(input, { press('Q', false) })).empty());

    handed = step(input, { moonlight::Typing{ "h\xC3\xA9\xF0\x9F\x92\xA9\n\xFF!" } });
    CHECK(readLetters(handed) == "h<233><128169>!");
    CHECK(readLetters(step(input, { moonlight::Typing{ std::string(40, 'x') } })).size() == engine::FarInput::MOST);
    CHECK(readLetters(step(input)).size() == engine::FarInput::MOST);
    CHECK(readLetters(step(input)).size() == 40 - 2 * engine::FarInput::MOST);

    (void)step(input, { press('W') });
    (void)step(input, {}, false); // Paused, which lets go of it
    CHECK(listKeys(step(input)).empty());
    (void)step(input, { press('S') });
    CHECK(listKeys(step(input, { moonlight::AllLetGo{} })).empty());
}

TEST_CASE("a phone's mouse is pressed where it was, and this computer's takes over again")
{
    MoonlightInput input;
    input.setPointing(editor::Pointing::MOUSE);
    CHECK_FALSE(step(input).input.mouse.has_value());
    Handed handed = step(input, { moonlight::MousePlace{ 0.2f, 0.3f }, moonlight::MouseButton{ 1, true }, moonlight::MouseButton{ 1, false }, moonlight::MousePlace{ 0.8f, 0.3f } });
    REQUIRE(handed.input.mouse.has_value());
    CHECK(handed.input.mouse->at->x == 0.2f);
    CHECK(handed.input.mouse->buttons[0]);
    CHECK_FALSE(handed.isForFingers);
    handed = step(input);
    CHECK_FALSE(handed.input.mouse->buttons[0]);
    CHECK_FALSE(handed.input.mouse->at.has_value()); // Still there
    handed = step(input);
    CHECK(handed.input.mouse->at->x == 0.8f);
    handed = step(input, { moonlight::MouseMove{ 3.0f, 4.0f }, moonlight::MouseWheel{ 0.0f, 1.0f }, moonlight::MouseMove{ 3.0f, 4.0f }, moonlight::MouseButton{ 3, true } });
    CHECK(handed.input.mouse->moved.y == 8.0f);
    CHECK(handed.input.mouse->wheel.y == 1.0f);
    CHECK(handed.input.mouse->buttons[(std::size_t)engine::MouseButton::RIGHT]);
    CHECK(step(input, {}, true, true).input.mouse.has_value()); // Something is still held there
    CHECK_FALSE(step(input, { moonlight::MouseButton{ 3, false } }, true, true).input.mouse.has_value());
    CHECK_FALSE(step(input).input.mouse.has_value());

    handed = step(input, { moonlight::PenChange{ .x = 0.5f, .y = 0.5f, .isDown = true, .isGone = false, .hasButton = false } });
    CHECK(handed.input.mouse->buttons[0]);
    CHECK(handed.input.mouse->at->x == 0.5f);
    CHECK_FALSE(step(input, { moonlight::PenChange{ .x = 0.0f, .y = 0.0f, .isDown = false, .isGone = true, .hasButton = false } }).input.mouse->buttons[0]);
}

TEST_CASE("a finger that comes as a mouse is a finger again")
{
    using moonlight::MouseButton;
    using moonlight::MousePlace;
    MoonlightInput input;
    Handed handed = step(input, { MousePlace{ 0.2f, 0.3f }, MouseButton{ 1, true } });
    REQUIRE(handed.fingers.size() == 1);
    CHECK(handed.isForFingers);
    CHECK_FALSE(handed.input.mouse.has_value());
    CHECK(handed.fingers[0].x == 0.2f);
    const int id = handed.fingers[0].id;
    handed = step(input, { MousePlace{ 0.2f, 0.1f }, MousePlace{ 0.3f, 0.1f }, MousePlace{ 0.4f, 0.1f }, MousePlace{ 0.5f, 0.1f } });
    REQUIRE(handed.fingers.size() == 1);
    CHECK(handed.fingers[0].x == 0.5f);
    CHECK(handed.fingers[0].id == id);
    handed = step(input, { MouseButton{ 1, false }, MouseButton{ 3, true } }); // As it stayed for long
    REQUIRE(handed.fingers.size() == 1);
    CHECK(handed.fingers[0].id == id);
    handed = step(input, { MouseButton{ 3, false } });
    CHECK(handed.fingers.empty());
    CHECK(handed.isForFingers);
    handed = step(input, { MousePlace{ 0.9f, 0.9f }, MouseButton{ 1, true }, MouseButton{ 1, false } }); // Too quick for a frame
    REQUIRE(handed.fingers.size() == 1);
    CHECK(handed.fingers[0].id != id);
    CHECK(step(input).fingers.empty());
    CHECK(input.describeHeard() == "mouse_places 6, buttons 6");
    CHECK_FALSE(input.isLost());
}

TEST_CASE("a real mouse stays one, unless someone says otherwise")
{
    using moonlight::MouseButton;
    using moonlight::MousePlace;
    MoonlightInput input;
    const std::vector<Input> moves = { MousePlace{ 0.2f, 0.3f }, MousePlace{ 0.3f, 0.3f }, MousePlace{ 0.4f, 0.3f }, MousePlace{ 0.5f, 0.3f } };
    CHECK(step(input, moves).input.mouse.has_value());
    Handed handed = step(input, { MousePlace{ 0.6f, 0.3f }, MouseButton{ 1, true } });
    REQUIRE(handed.input.mouse.has_value());
    CHECK(handed.input.mouse->buttons[0]);
    CHECK(handed.fingers.empty());
    CHECK_FALSE(handed.isForFingers);

    input.setPointing(editor::Pointing::FINGER);
    handed = step(input, moves);
    CHECK(handed.isForFingers);
    CHECK_FALSE(handed.input.mouse.has_value());
    CHECK(step(input, { MouseButton{ 1, true } }).fingers.size() == 1);
    input.setPointing(editor::Pointing::MOUSE);
    handed = step(input, { MousePlace{ 0.6f, 0.3f }, MouseButton{ 1, true } });
    CHECK(handed.fingers.empty());
    CHECK(handed.input.mouse.has_value());

    MoonlightInput pushed;
    CHECK(step(pushed, { moonlight::MouseMove{ 4.0f, 2.0f }, MouseButton{ 1, true } }).input.mouse.has_value());
    CHECK(pushed.isLost());
}

TEST_CASE("fingers on a phone are fingers in the game, and each of them a new one")
{
    using Kind = moonlight::FingerChange::Kind;
    MoonlightInput input;
    Handed handed = step(input, { moonlight::MouseMove{ 1.0f, 1.0f }, moonlight::FingerChange{ 5, Kind::HELD, 0.1f, 0.2f }, moonlight::FingerChange{ 6, Kind::HELD, 0.3f, 0.4f } });
    CHECK(handed.isForFingers);
    CHECK_FALSE(handed.input.mouse.has_value());
    REQUIRE(handed.fingers.size() == 2);
    const int first = handed.fingers[0].id;
    handed = step(input, { moonlight::FingerChange{ 5, Kind::HELD, 0.2f, 0.2f }, moonlight::FingerChange{ 6, Kind::LIFTED, 0.3f, 0.4f } });
    REQUIRE(handed.fingers.size() == 1);
    CHECK(handed.fingers[0].id == first);
    CHECK(handed.fingers[0].x == 0.2f);
    handed = step(input, { moonlight::FingerChange{ 5, Kind::LIFTED, 0.2f, 0.2f }, moonlight::FingerChange{ 5, Kind::HELD, 0.9f, 0.2f }, moonlight::FingerChange{ 5, Kind::LIFTED, 0.9f, 0.2f } });
    REQUIRE(handed.fingers.size() == 1); // A quick tap by the same one
    CHECK(handed.fingers[0].id != first);
    CHECK(step(input).fingers.empty());
    for (std::uint32_t i = 0; i < 20; i++)
    {
        handed = step(input, { moonlight::FingerChange{ i, Kind::HELD, 0.5f, 0.5f } });
    }
    CHECK(handed.fingers.size() == engine::Touch::MAX_FINGERS);
    CHECK(step(input, { moonlight::FingerChange{ 0, Kind::ALL_LIFTED, 0.0f, 0.0f } }).fingers.empty());
    CHECK_FALSE(step(input, { moonlight::MouseMove{ 1.0f, 1.0f } }).isForFingers);
}

TEST_CASE("a mouse that moves along with fingers doesn't lift them")
{
    using Kind = moonlight::FingerChange::Kind;
    MoonlightInput input;
    (void)step(input, { moonlight::FingerChange{ 5, Kind::HELD, 0.1f, 0.2f }, moonlight::FingerChange{ 6, Kind::HELD, 0.3f, 0.4f } });
    Handed handed = step(input, { moonlight::MousePlace{ 0.3f, 0.4f }, moonlight::MouseButton{ 1, true }, moonlight::MouseMove{ 3.0f, 1.0f }, moonlight::MouseButton{ 1, false } });
    CHECK(handed.fingers.size() == 2);
    CHECK(handed.isForFingers);
    CHECK_FALSE(handed.input.mouse.has_value());
    handed = step(input, { moonlight::FingerChange{ 0, Kind::ALL_LIFTED, 0.0f, 0.0f }, moonlight::MouseMove{ 3.0f, 1.0f } });
    CHECK(handed.fingers.empty());
    CHECK(handed.input.mouse.has_value());
}

TEST_CASE("controllers at a phone come, are used, and go")
{
    using moonlight::PadChange;
    MoonlightInput input;
    Handed handed = step(input, { moonlight::PadArrival{ 0, moonlight::PadArrival::Maker::SONY, true }, PadChange{ .number = 2 }, PadChange{ .number = 9 } });
    CHECK(input.countPads() == 2);
    CHECK(handed.input.pads[0].vendor == 0x054C);
    CHECK(handed.input.pads[0].canFeelMotion);
    CHECK_FALSE(handed.input.pads[2].canFeelMotion);

    PadChange pressed{ .number = 0, .buttons = PadChange::A | PadChange::UP, .leftTrigger = 0.8f, .leftX = 0.5f, .leftY = 1.0f };
    const PadChange still{ .number = 0 };
    handed = step(input, { pressed, still });
    const engine::PadState& state = handed.input.pads[0].state;
    CHECK(state.isDown(PadButton::FACE_DOWN));
    CHECK(state.isDown(PadButton::DPAD_UP));
    CHECK(state.isDown(PadButton::LEFT_TRIGGER));
    CHECK_FALSE(state.isDown(PadButton::RIGHT_TRIGGER));
    CHECK(state.leftStick.y == -1.0f); // Down is up there
    CHECK_FALSE(step(input).input.pads[0].state.isDown(PadButton::FACE_DOWN));

    handed = step(input, { moonlight::PadMotion{ 0, true, 90.0f, 0.0f, 0.0f }, moonlight::PadMotion{ 0, true, 270.0f, 0.0f, 0.0f }, moonlight::PadMotion{ 0, false, 0.0f, 9.8f, 0.0f } });
    CHECK(handed.input.pads[0].motion.turning.x == doctest::Approx(3.14159f));
    CHECK(handed.input.pads[0].motion.pull.y == 9.8f);
    CHECK(step(input).input.pads[0].motion.turning.x == doctest::Approx(3.14159f)); // Until it says something else
    CHECK(step(input, {}, true, false, 0.5f).input.pads[0].motion.turning.x == 0.0f);

    pressed.isGone = true;
    CHECK_FALSE(step(input, { pressed }).input.pads[0].state.isConnected);
    CHECK(input.countPads() == 1);
}
