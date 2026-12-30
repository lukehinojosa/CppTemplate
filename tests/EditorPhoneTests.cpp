#include <doctest/doctest.h>

#include <chrono>
#include <cstdlib>
#include <future>
#include <mutex>
#include <string>
#include <thread>

#include <raylib.h>

#include <engine/Display.h>
#include <engine/Touch.h>

#include "../libs/editor/src/GameWindow.h"
#include "../libs/editor/src/PhoneLink.h"
#include "../libs/editor/src/PhoneWindow.h"
#include "../libs/editor/src/PictureSqueezer.h"
#include "../libs/editor/src/QrCode.h"
#include "../libs/editor/src/SystemVideo.h"
#include "EditorTester.h"
#include "MoonlightStandIn.h"
#include "MoonlightViewer.h"

using editor::FarFinger;
using editor::FarFingers;
using editor::FingerKeeper;
using editor::HandedInput;
using editor::PhoneNews;
using editor::PhoneWindow;
using editor::PictureSqueezer;
using editor::QrCode;
using editor::SystemVideo;

namespace
{
    constexpr const char* PHONE_START = "\xef\x8f\x8f Start"; // As on its button, with a picture

    FarFingers hold(std::initializer_list<FarFinger> fingers)
    {
        FarFingers held;
        for (const FarFinger& finger : fingers)
        {
            CHECK(held.push(finger));
        }
        return held;
    }

    bool hasMouse(const engine::GameArea& area)
    {
        return area.pFar != nullptr && area.pFar->mouse.has_value();
    }

    std::string listIds(const FarFingers& fingers)
    {
        std::string ids;
        for (const FarFinger& finger : fingers)
        {
            ids += std::to_string(finger.id) + " ";
        }
        return ids;
    }
}

TEST_CASE("what a phone's page says is understood, and nonsense changes nothing")
{
    PhoneNews news;
    CHECK(editor::hearPhone("t 7 3 5000 2500 4 10000 0", news));
    CHECK(news.touchNumber == 7);
    REQUIRE(news.fingers.size() == 2);
    CHECK(news.fingers[0].id == 3);
    CHECK(news.fingers[0].x == doctest::Approx(0.5f));
    CHECK(news.fingers[0].y == doctest::Approx(0.25f));
    CHECK(news.fingers[1].x == doctest::Approx(1.0f));
    CHECK(editor::hearPhone("s 12", news));
    CHECK(news.shownFrame == 12);
    CHECK(editor::hearPhone("z 2532 1170", news));
    CHECK(news.width == 2532);
    CHECK(editor::hearPhone("m 60 45 80", news));
    CHECK(news.worstDelay == 80);
    CHECK_FALSE(news.takesVideo);
    CHECK(editor::hearPhone("v 1", news));
    CHECK(news.takesVideo);
    CHECK_FALSE(news.isVideoQuick);
    CHECK(editor::hearPhone("v 2", news));
    CHECK(news.isVideoQuick);
    CHECK(editor::hearPhone("w 4", news));
    CHECK(news.wholesWanted == 4);
    CHECK(editor::hearPhone("r 120", news));
    CHECK(news.screenRate == 120);
    CHECK(editor::hearPhone("r 1", news)); // As a page nobody looks at would say
    CHECK(news.screenRate == 30);

    for (const char* pLine : { "", "t", "t ", "x 1", "s", "s one", "s -1", "s 1 2", "z 5", "m 1 2", "v", "w 1 2", "t 8 1 2", "t 8 1 2 3x", "t  8", "s 99999999999" })
    {
        CHECK_FALSE(editor::hearPhone(pLine, news));
    }
    std::string many = "t 9";
    for (int i = 0; i < 11; i++)
    {
        many += " 1 2 3";
    }
    CHECK_FALSE(editor::hearPhone(many, news));
    CHECK(news.touchNumber == 7);
    CHECK(news.fingers.size() == 2);
    CHECK(editor::hearPhone("t 10 1 99999 0", news)); // Never past the edge
    CHECK(news.fingers[0].x == doctest::Approx(1.0f));
}

TEST_CASE("a finger that's lifted before the next frame still counts once")
{
    FingerKeeper keeper;
    keeper.hear(hold({ { 1, 0.5f, 0.5f } }));
    keeper.hear({});
    CHECK(listIds(keeper.take()) == "1 ");
    CHECK(listIds(keeper.take()).empty());

    keeper.hear(hold({ { 2, 0.5f, 0.5f } }));
    CHECK(listIds(keeper.take()) == "2 ");
    keeper.hear(hold({ { 3, 0.1f, 0.1f } })); // The other was seen already
    CHECK(listIds(keeper.take()) == "3 ");
    keeper.hear(hold({ { 3, 0.2f, 0.1f }, { 4, 0.5f, 0.5f } }));
    keeper.hear(hold({ { 3, 0.3f, 0.1f } }));
    const FarFingers fingers = keeper.take();
    CHECK(listIds(fingers) == "3 4 ");
    CHECK(fingers[0].x == doctest::Approx(0.3f));
}

TEST_CASE("fingers from elsewhere are the game's mouse until they're let go of")
{
    HandedInput handed;
    engine::GameArea area;
    area.width = 1560;
    area.height = 720;
    FarFingers fingers;
    engine::touch().setPrimary(false);
    handed.update(area, true, 0.016f);
    CHECK_FALSE(hasMouse(area));

    class Source : public editor::InputSource
    {
    public:
        explicit Source(const FarFingers& there) : mThere(there) {}

        void give(editor::Handed& given, const Moment&) override
        {
            given.isForFingers = true;
            given.fingers = mThere;
        }

    private:
        const FarFingers& mThere;
    };
    Source source(fingers);
    Source other(fingers);
    handed.use(source);
    fingers = hold({ { 1, 0.25f, 0.75f } });
    bool wasDown = false;
    for (int i = 0; i < 30; i++)
    {
        handed.update(area, true, 0.016f);
        REQUIRE(hasMouse(area));
        CHECK(area.pFar->mouse->at->x == doctest::Approx(0.25f));
        CHECK(area.pFar->mouse->at->y == doctest::Approx(0.75f));
        wasDown = area.pFar->mouse->buttons[0];
    }
    CHECK(wasDown);
    fingers.clear();
    handed.update(area, true, 0.016f);
    REQUIRE(hasMouse(area)); // Let go of where it was
    CHECK_FALSE(area.pFar->mouse->buttons[0]);
    handed.update(area, true, 0.016f);
    CHECK_FALSE(hasMouse(area));

    fingers = hold({ { 2, 0.5f, 0.5f } });
    handed.update(area, false, 0.016f); // While it's paused
    CHECK_FALSE(hasMouse(area));
    handed.letGo(other); // Which isn't the one in use
    CHECK(handed.hasSource());
    CHECK(engine::touch().isPrimary());
    handed.letGo(source);
    CHECK_FALSE(handed.hasSource());
    CHECK_FALSE(engine::touch().isPrimary());
    CHECK(engine::touch().getFingers().empty());
}

TEST_CASE("the game's picture takes a phone's shape")
{
    using Size = std::array<int, 2>;
    CHECK(PhoneWindow::fitScreen(2532, 1170, 720) == Size{ 1558, 720 });
    CHECK(PhoneWindow::fitScreen(1170, 2532, 720) == Size{ 720, 1558 });
    CHECK(PhoneWindow::fitScreen(800, 361, 720) == Size{ 798, 360 }); // Never larger than the screen
    CHECK(PhoneWindow::fitScreen(4000, 500, 500)[0] == 1300); // Nor as long as a ribbon
    CHECK(PhoneWindow::fitScreen(0, 0, 720) == Size{ 0, 0 });
    CHECK(PhoneWindow::fitScreen(1000, 1000, 540) == Size{ 540, 540 });

    editor::EditorTester tester;
    editor::GameWindow& game = static_cast<editor::GameWindow&>(*tester.editor.find("Game"));
    tester.frame(3); // Until the windows have their places
    const int before = game.getArea().width;
    game.setAskedSize(720, 1558);
    CHECK(game.getArea().height == 1558);
    tester.frame();
    CHECK(game.getArea().width == 720);
    CHECK(game.getArea().scale > 1.0f); // As there isn't room
    game.setAskedSize(0, 0);
    tester.frame();
    CHECK(game.getArea().width == before);
}

TEST_CASE("the system makes video of pictures, where it can")
{
    constexpr int WIDTH = 322; // Not in whole blocks
    constexpr int HEIGHT = 178;
    constexpr int ROW = 336;
    constexpr int ROWS = 192;
    constexpr int PICTURES = 20;
    constexpr int SECOND_WHOLE = 12;
    if (!SystemVideo::isPossible())
    {
        return;
    }
    for (const SystemVideo::Maker maker : { SystemVideo::Maker::BEST, SystemVideo::Maker::PROGRAM })
    {
        SystemVideo video({ WIDTH, HEIGHT, 60, 4000000 }, maker);
        int given = 0;
        int taken = 0;
        for (int tries = 0; tries < 10000 && taken < PICTURES && !video.hasFailed(); tries++)
        {
            if (given < PICTURES && !video.isFull())
            {
                SystemVideo::Bytes planes((std::size_t)(ROW * ROWS * 3 / 2), 128);
                for (int y = 0; y < HEIGHT; y++)
                {
                    std::fill_n(planes.begin() + (std::ptrdiff_t)(y * ROW + given * 8), 60, (std::uint8_t)(60 + y));
                }
                video.give(planes, given == 0 || given == SECOND_WHOLE);
                given++;
            }
            SystemVideo::Bytes bytes;
            bool isWhole = false;
            if (video.take(bytes, isWhole))
            {
                CHECK_FALSE(bytes.empty());
                CHECK(isWhole == (taken == 0 || taken == SECOND_WHOLE));
                taken++;
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
        }
        CHECK((taken == PICTURES || video.hasFailed())); // Some editions of Windows have none
        MESSAGE("made " << taken);
    }
}

TEST_CASE("a picture comes out of its strips as it was, the right way up")
{
    std::mutex mutex;
    PictureSqueezer::Strips strips;
    int count = 0;
    PictureSqueezer squeezer([&](const PictureSqueezer::Strips& given)
    {
        const std::lock_guard<std::mutex> lock(mutex);
        strips = given;
        count++;
    });
    const auto waitFor = [&](int number)
    {
        for (int i = 0; i < 2000 && squeezer.isBusy(); i++)
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
        }
        const std::lock_guard<std::mutex> lock(mutex);
        return count == number && !squeezer.isBusy();
    };
    int number = 0;
    for (const int height : { 200, 40, 7, 722 })
    {
        for (const bool isUpright : { true, false })
        {
            editor::TakenPicture picture{ .pixels = {}, .width = 90, .height = height, .isUpright = isUpright, .mark = 5 };
            for (int row = 0; row < height; row++)
            {
                const int y = isUpright ? row : height - 1 - row;
                picture.pixels.insert(picture.pixels.end(), 90, engine::Color{ (unsigned char)(y * 200 / height), 40, 90, 255 });
            }
            squeezer.give(picture, (std::uint32_t)++number, 90);
            REQUIRE(waitFor(number));
            int next = 0;
            for (const PictureSqueezer::Bytes& strip : strips)
            {
                CHECK(strip[0] == number);
                CHECK(strip[4] == 90);
                CHECK(strip[6] + strip[7] * 256 == height);
                CHECK(strip[8] + strip[9] * 256 == next);
                CHECK(strip[10] == strips.size());
                CHECK(strip[12] == 5);
                const Image image = LoadImageFromMemory(".jpg", strip.data() + PictureSqueezer::HEAD_BYTES, (int)(strip.size() - PictureSqueezer::HEAD_BYTES));
                REQUIRE(image.data != nullptr);
                CHECK(image.width == 90);
                for (int y = 0; y < image.height; y++)
                {
                    const Color color = GetImageColor(image, 45, y);
                    CHECK(std::abs((int)color.r - (next + y) * 200 / height) < 14);
                }
                next += image.height;
                UnloadImage(image);
            }
            CHECK(next == height);
        }
    }
}

TEST_CASE("an address becomes a code for a phone's camera")
{
    QrCode code;
    REQUIRE(code.make("http://192.168.1.23:7410/abcdefghjk"));
    CHECK(code.getSize() == 29);
    const std::array<const char*, 7> corner = { "#######.", "#.....#.", "#.###.#.", "#.###.#.", "#.###.#.", "#.....#.", "#######." };
    for (int y = 0; y < 7; y++)
    {
        for (int x = 0; x < 8; x++)
        {
            const bool isDark = corner[(std::size_t)y][x] == '#';
            CHECK(code.isDark(x, y) == isDark);
            CHECK(code.isDark(28 - x, y) == isDark);
            CHECK(code.isDark(x, 28 - y) == isDark);
        }
    }
    CHECK_FALSE(code.isDark(-1, 0));
    CHECK_FALSE(code.isDark(0, 29));
    CHECK(code.make(std::string(QrCode::MOST_LETTERS, 'a')));
    CHECK(code.getSize() == QrCode::LARGEST);
    CHECK_FALSE(code.make(std::string(QrCode::MOST_LETTERS + 1, 'a')));

    if (const char* pFolder = std::getenv("QR_FOLDER")) // To have another program read them
    {
        const std::array<std::string, 6> texts = { "http://a.b/c", "http://10.0.0.2:7410/abcdefghjk", "http://192.168.100.200:7417/abcdefghjk", std::string(60, 'x') + "/?&=%", std::string(100, 'Q') + "123456", "z" };
        for (std::size_t i = 0; i < texts.size(); i++)
        {
            REQUIRE(code.make(texts[i]));
            const int side = (code.getSize() + 8) * 6;
            Image image = GenImageColor(side, side, WHITE);
            for (int y = 0; y < code.getSize(); y++)
            {
                for (int x = 0; x < code.getSize(); x++)
                {
                    ImageDrawRectangle(&image, (x + 4) * 6, (y + 4) * 6, 6, 6, code.isDark(x, y) ? BLACK : WHITE);
                }
            }
            CHECK(ExportImage(image, (std::string(pFolder) + "/qr" + std::to_string(i) + ".png").c_str()));
            UnloadImage(image);
        }
    }
}

TEST_CASE("the Phone window starts on this computer only, and lets go again")
{
    editor::EditorTester tester;
    CHECK_FALSE(tester.ask("phone status").get("on").getFlag());
    tester.ask("window open", { { "title", std::string("Phone") } });
    tester.frame(2);
    const core::Data started = tester.ask("phone start");
    REQUIRE(started.get("places").getCount() == 1);
    CHECK(started.get("places").at(0).get("address").getText().starts_with("http://127.0.0.1:74"));
    CHECK_FALSE(started.get("connected").getFlag());
    tester.editor.find("Phone")->onUpdate(0.016f);
    tester.frame(2);
    CHECK_FALSE(tester.editor.getHandedInput().hasSource());
    CHECK(tester.ask("phone set_picture", { { "detail", std::string("sharp") } }).getText() == "sharp");
    CHECK_FALSE(tester.tryTo("phone set_picture", { { "detail", std::string("huge") } }).isOk());
    tester.ask("phone stop");
    CHECK_FALSE(tester.ask("phone status").get("on").getFlag());
}

TEST_CASE("the editor starts Moonlight's part, and keeps who it is out of the project")
{
    editor::EditorTester tester;
    const auto waitUntilReady = [&tester]()
    {
        for (int i = 0; i < 5000 && !tester.ask("moonlight status").get("ready").getFlag(); i++)
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(2));
        }
        return tester.ask("moonlight status").get("ready").getFlag();
    };
    CHECK_FALSE(tester.ask("moonlight status").get("on").getFlag());
    CHECK_FALSE(tester.tryTo("moonlight pair", { { "pin", std::string("1234") } }).isOk());
    tester.ask("window open", { { "title", std::string("Phone") } });
    tester.frame(2);
    CHECK(tester.ask("moonlight start").get("name").getText().starts_with("Editor on "));
    CHECK(waitUntilReady());
    tester.editor.find("Phone")->onUpdate(0.016f);
    tester.frame(2);
    const core::Data status = tester.ask("moonlight status");
    CHECK(status.get("places").at(0).get("address").getText().starts_with("127.0.0.1"));
    const std::string file = tester.editor.getWorkplace().personalFolder + "moonlight.json";
    const std::string first = engine::readText(file);
    CHECK(first.find("PRIVATE KEY") != std::string::npos);
    tester.ask("moonlight stop");
    tester.ask("moonlight start");
    CHECK(waitUntilReady());
    tester.ask("moonlight stop");
    CHECK(engine::readText(file) == first);
}

TEST_CASE("a phone is paired in the Phone window with the mouse and the keyboard")
{
    editor::EditorTester tester;
    std::error_code error;
    std::filesystem::remove(tester.editor.getWorkplace().personalFolder + "moonlight.json", error); // Those that earlier runs paired
    const std::vector<std::string> tab = { "##ways", "With Moonlight" };
    const auto findIn = [&tester, &tab](const char* pName)
    {
        std::vector<std::string> names = tab;
        names.emplace_back(pName);
        return tester.find("Phone", names);
    };
    const auto waitFor = [&tester](const char* pName, const std::string& wanted)
    {
        for (int i = 0; i < 5000 && tester.ask("moonlight status").get(pName).getText() != wanted; i++)
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(2));
        }
        tester.editor.find("Phone")->onUpdate(0.016f);
        tester.frame(3);
        return tester.ask("moonlight status").get(pName).getText() == wanted;
    };
    tester.ask("window open", { { "title", std::string("Phone") } });
    tester.frame(3);
    tester.click(tester.find("Phone", tab));
    tester.click(findIn("Only Moonlight on this computer"));
    tester.click(findIn(PHONE_START));
    const core::Data started = tester.ask("moonlight status");
    REQUIRE(started.get("on").getFlag());
    const std::string address = started.get("places").at(0).get("address").getText();
    const std::size_t colon = address.find(':');
    const std::uint16_t port = colon == std::string::npos ? moonlight::Host::PORT : (std::uint16_t)std::strtol(address.c_str() + colon + 1, nullptr, 10);

    std::future<bool> isPaired = std::async(std::launch::async, [port]() { return askToPair(port, "0427"); });
    REQUIRE(waitFor("asks", "127.0.0.1"));
    tester.type("0427"); // Nothing has to be clicked for it
    tester.click(findIn("Name"));
    tester.type("My phone");
    tester.click(findIn("Pair"));
    CHECK(isPaired.get());
    CHECK(waitFor("last_pairing", "paired"));
    CHECK(tester.ask("moonlight status").get("paired").at(0).getText() == "My phone");
    MoonlightViewer viewer; // Nothing is drawn in tests, so there's no video either
    CHECK(viewer.start(port, "", "1280x720x60").starts_with("This computer can't make video"));
    CHECK_FALSE(tester.ask("moonlight status").get("shows_a_game").getFlag());
    CHECK_FALSE(tester.tryTo("moonlight end").isOk());

    isPaired = std::async(std::launch::async, [port]() { return askToPair(port, "0427"); });
    REQUIRE(waitFor("asks", "127.0.0.1"));
    tester.type("0428");
    tester.key(ImGuiKey_Enter);
    CHECK_FALSE(isPaired.get());
    CHECK(waitFor("last_pairing", "wrong pin"));

    isPaired = std::async(std::launch::async, [port]() { return askToPair(port, "0427"); });
    REQUIRE(waitFor("asks", "127.0.0.1"));
    tester.click(findIn("Refuse"));
    CHECK_FALSE(isPaired.get());
    CHECK(waitFor("asks", ""));
    tester.click(findIn("Stop"));
    CHECK_FALSE(tester.ask("moonlight status").get("on").getFlag());
}
