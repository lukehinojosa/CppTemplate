#include <doctest/doctest.h>

#include <chrono>
#include <cmath>
#include <functional>
#include <future>
#include <string>
#include <thread>
#include <vector>

#include <engine/SoundTap.h>
#include <moonlight/Host.h>

#include "../libs/editor/src/MoonlightInput.h"
#include "../libs/moonlight/src/Crypto.h"
#include "../libs/moonlight/src/ErrorCorrection.h"
#include "../libs/moonlight/src/SoundPackets.h"
#include "../libs/moonlight/src/StreamMessage.h"
#include "../libs/moonlight/src/VideoPackets.h"
#include "MoonlightStandIn.h"
#include "MoonlightViewer.h"

using moonlight::Bytes;
using moonlight::ByteView;
using moonlight::Host;
using moonlight::StreamMessage;
using moonlight::VideoPackets;

namespace
{
    constexpr std::uint16_t PORT = 48489; // Away from a real one, and from the other tests

    Bytes makePicture(std::size_t size, int seed)
    {
        Bytes bytes(size);
        for (std::size_t i = 0; i < size; i++)
        {
            bytes[i] = (std::uint8_t)((i * 31 + i / 251 + (std::size_t)seed * 17) & 0xFF);
        }
        return bytes;
    }

    bool waitFor(MoonlightViewer& viewer, const std::function<bool()>& condition)
    {
        const auto end = std::chrono::steady_clock::now() + std::chrono::seconds(10);
        while (!condition() && std::chrono::steady_clock::now() < end)
        {
            viewer.update();
        }
        return condition();
    }
}

TEST_CASE("extra pieces are what others work out too")
{
    // By hand, with one of each kind: twice one over two, and two extras of a single one
    const Bytes one = { 1, 2, 0x80, 0xFF };
    Bytes extra(4);
    moonlight::makeExtras(one, extra, 4);
    CHECK(extra == one);
    const Bytes two = { 1, 0, 0, 0, 0, 1, 2, 4 };
    moonlight::makeExtras(two, extra, 4);
    CHECK(extra == Bytes{ 1, 0x8E, 1, 2 });
    Bytes odd(3);
    moonlight::makeExtras(Bytes{ 9, 8, 7 }, odd, 3);
    CHECK(odd == Bytes{ 9, 8, 7 });
}

TEST_CASE("a picture comes out of its packets as it was, also when some are lost")
{
    VideoPackets packets;
    packets.start({ .size = 1024, .leastExtras = 2 });
    PictureReader reader;
    int seed = 0;
    std::uint32_t next = 0;
    for (const std::size_t size : { 1, 999, 1000, 1001, 5000, 90 * 1008 - 8, 90 * 1008 - 7, 200000, 700000 })
    {
        const Bytes picture = makePicture(size, ++seed);
        REQUIRE(packets.pack(picture, seed == 1));
        const std::size_t needed = (size + 8 + 1007) / 1008;
        const bool isHuge = needed > 600; // So there's only room for fewer extra ones
        CHECK(packets.getCount() >= needed + std::max<std::size_t>(2, needed / (isHuge ? 12 : 5)));
        std::optional<PictureReader::Picture> found;
        for (std::size_t i = 0; i < packets.getCount(); i++)
        {
            const ByteView packet = packets.get(i);
            REQUIRE(packet.size() == 1040);
            CHECK((packet[2] << 8 | packet[3]) == (int)(next++ & 0xFFFF));
            const std::optional<PictureReader::Picture> done = i % (isHuge ? 13 : 7) != 0 ? reader.take(Bytes(packet.begin(), packet.end())) : std::nullopt;
            found = done.has_value() ? done : found;
        }
        REQUIRE(found.has_value());
        CHECK(found->number == (std::uint32_t)seed);
        CHECK(found->isWhole == (seed == 1));
        CHECK(found->madeUp > 0);
        CHECK(found->bytes == picture);
    }
    CHECK(reader.isRight());
    CHECK_FALSE(packets.pack(makePicture(1000000, 1), true));
    CHECK(packets.getCount() == 0);
}

TEST_CASE("sound comes out of its packets as it was, also when two of each six are lost")
{
    const Bytes key = moonlight::hash({ makePicture(20, 3) });
    const Bytes half(key.begin(), key.begin() + 16);
    moonlight::SoundPackets packets;
    packets.start({ .key = half, .number = 0xFFFFFFF0 });
    const Bytes sound = makePicture(80, 1);
    std::uint32_t number = 0;
    for (; number < 65536; number++) // Until they're counted from the start again
    {
        const std::size_t count = packets.pack(sound).size();
        if (count != (number % 4 == 3 ? 3 : 1))
        {
            FAIL("packet " << number << " came as " << count);
        }
    }
    const std::vector<Bytes> first = packets.pack(sound);
    CHECK(Bytes(first[0].begin(), first[0].begin() + 12) == Bytes{ 0x80, 97, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 });
    CHECK(first[0].size() == 12 + 96); // Whole blocks, and one that says how much was added
    packets.start({ .key = half, .number = 0xFFFFFFF0 });
    CHECK(packets.pack(sound) == first); // So the phone can go by the number alone

    packets.start({ .key = {}, .number = 0, .milliseconds = 10, .isEncrypted = false });
    CHECK(packets.pack(sound)[0].size() == 12 + 80);
    CHECK(packets.pack(sound)[0][7] == 10);
    CHECK(packets.pack(makePicture(70, 1)).size() == 1);
    CHECK(packets.pack(sound).size() == 1); // Nothing can make up for some that aren't as large
    CHECK(packets.pack(sound).size() == 1);
}

TEST_CASE("a phone hears what's played here, each ear its own")
{
    Host host;
    REQUIRE(host.start({ .name = "Computer", .port = PORT }, makeKeptWithPhone("Mine")));
    host.setGames({ { 77, "Playground", "" } });
    MoonlightViewer viewer;
    REQUIRE(waitFor(viewer, [&host]() { return host.getNews().isReady; }));
    const std::vector<float> early(960, 0.5f);
    host.sendSound(early); // Nobody is there yet
    REQUIRE(viewer.start(host.getPort(), "77", "640x360x60&localAudioPlayMode=1").empty());
    REQUIRE(waitFor(viewer, [&host]() { return host.getStream().has_value() && host.getStream()->isReady; }));
    CHECK(host.getStream()->isHeardHere);
    CHECK(host.getStream()->address == "127.0.0.1");
    CHECK(host.getStream()->delay < 500); // On the same computer
    viewer.setLoss(4); // One in four, which is at most two of six
    for (int i = 0; i < 20; i++)
    {
        viewer.update();
    }
    constexpr int PIECE = 441; // Frames, which isn't how many go in a packet
    constexpr int PIECES = 100;
    double phase = 0.0;
    for (int i = 0; i < PIECES; i++)
    {
        std::vector<float> piece;
        for (int j = 0; j < PIECE; j++)
        {
            phase += 440.0 * 6.283185307 / 48000.0;
            piece.push_back((float)std::sin(phase) * 0.5f);
            piece.push_back(0.0f);
        }
        host.sendSound(piece);
        viewer.update();
        std::this_thread::sleep_for(std::chrono::milliseconds(2));
    }
    for (int i = 0; i < 40; i++)
    {
        viewer.update();
        std::this_thread::sleep_for(std::chrono::milliseconds(2));
    }
    const std::vector<float> heard = viewer.hear();
    CHECK(viewer.isRight());
    CHECK(viewer.countMadeUpSound() > 20);
    REQUIRE(heard.size() > (std::size_t)(PIECE * (PIECES - 5) * 2));
    double left = 0.0;
    double right = 0.0;
    int crossings = 0;
    const std::size_t from = 9600;
    const std::size_t to = heard.size() - 9600;
    for (std::size_t i = from; i < to; i += 2)
    {
        left += (double)heard[i] * heard[i];
        right += (double)heard[i + 1] * heard[i + 1];
        crossings += heard[i] < 0.0f && heard[i + 2] >= 0.0f ? 1 : 0;
    }
    const double seconds = (double)(to - from) / 2.0 / 48000.0;
    CHECK(std::sqrt(left / (seconds * 48000.0)) == doctest::Approx(0.3536).epsilon(0.03));
    CHECK(std::sqrt(right / (seconds * 48000.0)) < 0.01);
    CHECK((double)crossings / seconds == doctest::Approx(440.0).epsilon(0.02));
    viewer.leave();
    host.stop();
}

TEST_CASE("nothing can be heard without speakers")
{
    engine::SoundTap tap; // Tests never open any
    CHECK_FALSE(tap.start([](std::span<const float>) {}));
    CHECK_FALSE(tap.isOn());
    CHECK(engine::SoundTap::findRate() == 0);
    tap.stop();
}

TEST_CASE("what Moonlight says about a stream is read, and nonsense isn't")
{
    const std::string text = "ANNOUNCE streamid=control/13/0 RTSP/1.0\r\nCSeq: 6\r\nContent-length: 47\r\n\r\na=x-nv-video[0].maxFPS:60 \r\na=x-nv-general:hi\r\n";
    CHECK(moonlight::isWholeMessage(text));
    CHECK_FALSE(moonlight::isWholeMessage(text.substr(0, text.size() - 1)));
    CHECK_FALSE(moonlight::isWholeMessage("PLAY / RTSP/1.0\r\nCSeq: 7\r\n"));
    const std::optional<StreamMessage> message = moonlight::readMessage(text);
    REQUIRE(message.has_value());
    CHECK(message->command == "ANNOUNCE");
    CHECK(message->target == "streamid=control/13/0");
    CHECK(message->number == 6);
    CHECK(message->get("x-nv-video[0].maxFPS", 1) == 60);
    CHECK(message->get("x-nv-general", 5) == 5);
    CHECK(message->get("something", 7) == 7);
    CHECK(moonlight::writeReply(3, { { "Session", "1" } }, "a=b\r\n") == "RTSP/1.0 200 OK\r\nCSeq: 3\r\nSession: 1\r\n\r\na=b\r\n");
    CHECK(moonlight::writeRefusal(4, "404 Not Found") == "RTSP/1.0 404 Not Found\r\nCSeq: 4\r\n\r\n");
    for (std::size_t i = 0; i < text.size(); i++)
    {
        std::string broken = text;
        broken[i] = (char)(broken[i] ^ 0x55);
        (void)moonlight::isWholeMessage(broken);
        (void)moonlight::readMessage(broken);
        (void)moonlight::readMessage(text.substr(i));
    }
    for (const char* pText : { "", "\r\n\r\n", " / RTSP/1.0\r\n\r\n", "PLAY\r\n\r\n", "GET / HTTP/1.1\r\n\r\n" })
    {
        CHECK_FALSE(moonlight::readMessage(pText).has_value());
    }
}

TEST_CASE("what's sealed can only be opened as it was, with its key and number")
{
    // The published example for this way of encrypting (test case 2)
    const Bytes zeros(16);
    const Bytes known = moonlight::readHex("ab6e47d42cec13bdf53a67b21257bddf0388dace60b6a392f328c2b971b2fe78").value();
    CHECK(moonlight::seal(zeros, Bytes(12), zeros) == known);
    CHECK(moonlight::unseal(zeros, Bytes(12), known) == zeros);
    for (std::size_t i = 0; i < known.size(); i++)
    {
        Bytes broken = known;
        broken[i] ^= 1;
        CHECK_FALSE(moonlight::unseal(zeros, Bytes(12), broken).has_value());
        CHECK_FALSE(moonlight::unseal(zeros, Bytes(12), ByteView(known).first(i)).has_value());
    }
    CHECK_FALSE(moonlight::unseal(zeros, Bytes{ 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, known).has_value());
}

TEST_CASE("a paired phone is shown a game, asks for whole pictures, leaves and comes back")
{
    Host host;
    REQUIRE(host.start({ .name = "Editor", .port = PORT }, makeKeptWithPhone("Mine")));
    host.setGames({ { 77, "Cats", "" } });
    MoonlightViewer viewer;
    REQUIRE(waitFor(viewer, [&host]() { return host.getNews().isReady; }));
    const std::uint16_t port = host.getPort();
    CHECK_FALSE(host.getStream().has_value());
    host.setTrouble("No video here.");
    CHECK(viewer.start(port, "77", "640x360x60") == "No video here.");
    host.setTrouble("");
    CHECK(viewer.start(port, "78", "640x360x60") == "That game isn't open in the editor any more.");
    CHECK(viewer.start(port, "77", "64000x360x60") == "The editor can't show games at that size.");
    CHECK(viewer.start(port, "77", "nonsense") == "The editor can't show games at that size.");
    CHECK_FALSE(host.getStream().has_value());

    REQUIRE(viewer.start(port, "77", "640x360x60").empty());
    REQUIRE(waitFor(viewer, [&host]() { return host.getStream().has_value() && host.getStream()->isReady; }));
    const moonlight::StreamWish wish = *host.getStream();
    CHECK(wish.phone == "Mine");
    CHECK(wish.game == 77);
    CHECK(wish.width == 640);
    CHECK(wish.height == 360);
    CHECK(wish.rate == 60);
    CHECK(wish.bitsPerSecond == 7500000);
    CHECK(askAsPhone((std::uint16_t)(port - 5), "/serverinfo").find("<currentgame>77<") != std::string::npos);

    CHECK(askAsPhone((std::uint16_t)(port - 5), "/launch?appid=77&mode=640x360x60&rikey=00112233445566778899AABBCCDDEEFF&rikeyid=1", true).find("Another phone is playing") != std::string::npos);
    CHECK(askAsPhone((std::uint16_t)(port - 5), "/cancel", true).find("Another phone is playing") != std::string::npos);

    viewer.setLoss(9);
    for (int i = 0; i < 20; i++)
    {
        const Bytes picture = makePicture(i == 0 ? 150000 : 9000, i);
        host.sendPicture(picture, i == 0);
        std::vector<PictureReader::Picture> pictures;
        REQUIRE(waitFor(viewer, [&]() { pictures = pictures.empty() ? viewer.takePictures() : pictures; return !pictures.empty(); }));
        CHECK(pictures.front().bytes == picture);
        CHECK(pictures.front().isWhole == (i == 0));
    }
    CHECK(viewer.isRight());
    CHECK(viewer.isConnected());

    for (int i = 0; i < 300; i++) // More than the number that's encrypted with can count to
    {
        viewer.tell(0x0302, { 0, 0 });
        viewer.tell(0x0200, { 4, 0, 0, 0, 0, 0, 0, 0 });
        viewer.update();
    }
    CHECK(waitFor(viewer, [&host]() { return host.getStream()->wholesWanted == 300; }));

    CHECK(host.takeInput().empty());
    viewer.tell(0x0206, { 0, 0, 0, 5, 8, 0, 0, 0, 1 }); // The left button
    viewer.tell(0x0206, { 0, 0, 0, 5, 8, 0, 0 }); // Not all of it
    viewer.tell(0x0206, { 0, 0, 0, 5, 9, 0, 0, 0, 1 });
    std::vector<moonlight::Input> inputs;
    CHECK(waitFor(viewer, [&]()
    {
        const std::vector<moonlight::Input> more = host.takeInput();
        inputs.insert(inputs.end(), more.begin(), more.end());
        return inputs.size() == 2;
    }));
    CHECK(std::get<moonlight::MouseButton>(inputs.front()).isDown);
    CHECK_FALSE(std::get<moonlight::MouseButton>(inputs.back()).isDown);
    host.shake(1, 1.0f, 0.0f);
    host.wantMotion(0, true);
    std::vector<Bytes> messages;
    CHECK(waitFor(viewer, [&]()
    {
        const std::vector<Bytes> more = viewer.takeMessages();
        messages.insert(messages.end(), more.begin(), more.end());
        return messages.size() == 3;
    }));
    CHECK(messages[0] == Bytes{ 0x0B, 0x01, 10, 0, 0, 0, 0, 0, 1, 0, 0xFF, 0xFF, 0, 0 });
    CHECK(messages[1] == Bytes{ 0x01, 0x55, 5, 0, 0, 0, 100, 0, 2 });
    CHECK(messages[2] == Bytes{ 0x01, 0x55, 5, 0, 0, 0, 100, 0, 1 });
    viewer.tell(0x0206, { 0, 0, 0, 5, 8, 0, 0, 0, 1 });

    viewer.leave();
    REQUIRE(waitFor(viewer, [&host]() { return !host.getStream().has_value(); }));
    CHECK(askAsPhone((std::uint16_t)(port - 5), "/serverinfo").find("<currentgame>0<") != std::string::npos);
    REQUIRE(viewer.start(port, "77", "1280x720x30", "resume").empty());
    REQUIRE(waitFor(viewer, [&host]() { return host.getStream().has_value() && host.getStream()->isReady; }));
    CHECK(host.getStream()->number != wish.number);
    CHECK(host.takeInput().empty()); // That was the last one's
    host.endStream();
    CHECK(waitFor(viewer, [&viewer]() { return viewer.isEnded() && !viewer.isConnected(); }));
    CHECK(viewer.isRight());
    CHECK(waitFor(viewer, [&host]() { return !host.getStream().has_value(); }));

    REQUIRE(viewer.start(port, "77", "1280x720x30").empty());
    REQUIRE(waitFor(viewer, [&host]() { return host.getStream().has_value() && host.getStream()->isReady; }));
    CHECK(askAsPhone((std::uint16_t)(port - 5), "/cancel").find("<cancel>1<") != std::string::npos);
    CHECK(waitFor(viewer, [&host]() { return !host.getStream().has_value(); }));
    REQUIRE(viewer.start(port, "77", "1280x720x30").empty());
    CHECK(host.forget("Other"));
    REQUIRE(waitFor(viewer, [&host]() { return host.getStream().has_value() && host.getStream()->isReady; }));
    REQUIRE(viewer.start(port, "77", "1280x720x30").empty());
    REQUIRE(waitFor(viewer, [&host]() { return host.getStream().has_value() && host.getStream()->isReady; }));
    const std::future<void> stopped = std::async(std::launch::async, [&host]() { host.stop(); });
    CHECK(waitFor(viewer, [&viewer]() { return viewer.isEnded(); }));
    stopped.wait();
    CHECK_FALSE(host.getStream().has_value());
}

TEST_CASE("a controller at a phone is told what the game wants of it, and only once")
{
    Host host;
    REQUIRE(host.start({ .name = "Editor", .port = PORT }, makeKeptWithPhone("Mine")));
    host.setGames({ { 77, "Cats", "" } });
    MoonlightViewer viewer;
    REQUIRE(waitFor(viewer, [&host]() { return host.getNews().isReady; }));
    REQUIRE(viewer.start(host.getPort(), "77", "640x360x60").empty());
    REQUIRE(waitFor(viewer, [&host]() { return host.getStream().has_value() && host.getStream()->isReady; }));
    editor::MoonlightInput input;
    input.setHost(&host);
    engine::FarWishes wishes;
    wishes.shakes[0] = { 1.0f, 0.0f };
    wishes.isMotionWanted = true;
    input.tell(host, wishes); // To nobody yet
    viewer.tell(0x0206, { 0, 0, 0, 11, 4, 0, 0, 0x55, 0, 2, 0x33, 0xFF, 0xFF, 0, 0 });
    viewer.tell(0x0206, { 0, 0, 0, 11, 4, 0, 0, 0x55, 1, 1, 0x03, 0xFF, 0xFF, 0, 0 }); // Which can't feel
    CHECK(waitFor(viewer, [&input]()
    {
        editor::Handed handed;
        input.give(handed, { .isPlaying = true });
        return input.countPads() == 2;
    }));
    CHECK(input.getHeard() == 2);
    std::vector<Bytes> messages;
    const auto hear = [&](std::size_t count)
    {
        return waitFor(viewer, [&]()
        {
            const std::vector<Bytes> more = viewer.takeMessages();
            messages.insert(messages.end(), more.begin(), more.end());
            return messages.size() >= count;
        });
    };
    for (int i = 0; i < 5; i++)
    {
        input.tell(host, wishes);
    }
    CHECK(hear(3));
    input.tell(host, {});
    CHECK(hear(6));
    REQUIRE(messages.size() == 6);
    CHECK(messages[0] == Bytes{ 0x0B, 0x01, 10, 0, 0, 0, 0, 0, 0, 0, 0xFF, 0xFF, 0, 0 });
    CHECK(messages[1] == Bytes{ 0x01, 0x55, 5, 0, 0, 0, 100, 0, 2 });
    CHECK(messages[3] == Bytes{ 0x0B, 0x01, 10, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 });
    CHECK(messages[4] == Bytes{ 0x01, 0x55, 5, 0, 0, 0, 0, 0, 2 });
}
