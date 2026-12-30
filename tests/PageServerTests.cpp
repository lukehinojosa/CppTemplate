#include <doctest/doctest.h>

#ifdef TEMPLATE_HAS_SOCKETS
#include <chrono>
#include <functional>
#include <string>
#include <thread>
#include <vector>

#include <asio.hpp>

#include <net/OwnAddresses.h>
#include <net/PageServer.h>

#include "../libs/net/src/PageWire.h"

using asio::ip::tcp;

namespace
{
    constexpr const char* KEY = "abcd2345";
    constexpr const char* PAGE = "<!doctype html><p>Hello";

    // Someone's browser, talking to a server on this computer
    struct Browser
    {
        asio::io_context context;
        tcp::socket socket{ context };
        net::PageServer& server;
        std::string received;
        bool isClosed = false;

        explicit Browser(net::PageServer& of) : server(of)
        {
            asio::error_code error;
            socket.connect(tcp::endpoint(asio::ip::address_v4::loopback(), server.getLocalPort()), error);
            REQUIRE(!error);
            socket.non_blocking(true, error);
        }

        void say(const std::string& text)
        {
            asio::error_code error;
            asio::write(socket, asio::buffer(text), error);
        }

        // Both sides, until it holds or two seconds pass
        bool waitFor(const std::function<bool()>& condition)
        {
            const std::chrono::steady_clock::time_point end = std::chrono::steady_clock::now() + std::chrono::seconds(2);
            while (!condition() && std::chrono::steady_clock::now() < end)
            {
                server.update();
                std::array<char, 65536> part{};
                asio::error_code error;
                const std::size_t count = socket.read_some(asio::buffer(part), error);
                received.append(part.data(), count);
                isClosed = isClosed || (error && error != asio::error::would_block);
                std::this_thread::sleep_for(std::chrono::milliseconds(1));
            }
            return condition();
        }

        std::string ask(const std::string& path)
        {
            say("GET " + path + " HTTP/1.1\r\nHost: 127.0.0.1\r\n\r\n");
            CHECK(waitFor([this]() { return isClosed; }));
            return received;
        }

        void open(const std::string& path, const std::string& origin = "http://127.0.0.1:7410")
        {
            say("GET " + path + " HTTP/1.1\r\nhost: 127.0.0.1:7410\r\nUpgrade: websocket\r\nOrigin: " + origin + "\r\nSec-WebSocket-Key: dGhlIHNhbXBsZSBub25jZQ==\r\n\r\n");
            CHECK(waitFor([this]() { return received.find("\r\n\r\n") != std::string::npos; }));
        }

        // As a browser sends it, hidden behind four bytes
        void tell(const std::string& text, int kind = 1)
        {
            const std::string mask = "\x11\x22\x33\x44";
            std::string frame = { (char)(0x80 | kind) };
            frame += text.size() < 126 ? std::string(1, (char)(0x80 | text.size())) : "\xFE" + std::string{ (char)(text.size() >> 8), (char)text.size() };
            frame += mask;
            for (std::size_t i = 0; i < text.size(); i++)
            {
                frame += (char)(text[i] ^ mask[i % 4]);
            }
            say(frame);
        }
    };

    struct Started
    {
        net::PageServer server;
        Started() { REQUIRE(server.open(PAGE, KEY, 0, net::Reach::THIS_COMPUTER)); }
    };
}

TEST_CASE("a page is only given to someone who has its key")
{
    Started started;
    const std::string page = Browser(started.server).ask("/abcd2345");
    CHECK(page.starts_with("HTTP/1.1 200 OK"));
    CHECK(page.ends_with(PAGE));
    for (const char* pPath : { "/", "/abcd2346", "/abcd2345/", "/abcd2345x", "/abcd2345/live" })
    {
        const std::string refused = Browser(started.server).ask(pPath);
        CHECK(refused.starts_with("HTTP/1.1 404"));
        CHECK(refused.find("Hello") == std::string::npos);
        CHECK(refused.find("abcd") == std::string::npos);
    }
    CHECK_FALSE(started.server.isConnected());
}

TEST_CASE("a page and its server talk both ways")
{
    Started started;
    Browser browser(started.server);
    browser.open("/abcd2345/live");
    CHECK(browser.received.find("Sec-WebSocket-Accept: s3pPLMBiTxaQ9kYGzzhZRbK+xOo=") != std::string::npos); // The standard's own example
    REQUIRE(started.server.isConnected());
    CHECK(started.server.getConnections() == 1);

    const std::string longer(300, 'x');
    browser.tell("one");
    browser.tell(longer);
    std::vector<std::string> heard;
    CHECK(browser.waitFor([&]()
    {
        while (std::optional<std::string> message = started.server.receive())
        {
            heard.push_back(*message);
        }
        return heard.size() == 2;
    }));
    CHECK(heard == std::vector<std::string>{ "one", longer });

    browser.received.clear();
    const std::vector<std::uint8_t> picture(300000, 7); // More than is taken at once
    CHECK(started.server.sendText("hi"));
    CHECK(started.server.send(picture));
    CHECK(browser.waitFor([&]() { return browser.received.size() == 4 + 10 + picture.size(); }));
    CHECK(browser.received.substr(0, 4) == "\x81\x02hi");
    CHECK(browser.received.substr(4, 2) == "\x82\x7F");
    CHECK((unsigned char)browser.received.back() == 7);
    CHECK(started.server.getPendingSendBytes() == 0);
}

TEST_CASE("other pages in the browser can't talk to it, and the newest one of its own takes over")
{
    Started started;
    Browser stranger(started.server);
    stranger.open("/abcd2345/live", "http://elsewhere.example");
    CHECK(stranger.received.starts_with("HTTP/1.1 404"));
    CHECK_FALSE(started.server.isConnected());

    Browser first(started.server);
    first.open("/abcd2345/live");
    Browser second(started.server);
    second.open("/abcd2345/live");
    CHECK(started.server.getConnections() == 2);
    CHECK(first.waitFor([&]() { return first.isClosed; }));
    CHECK(started.server.isConnected());
    second.tell("", 8); // Closing
    CHECK(second.waitFor([&]() { return !started.server.isConnected(); }));
    CHECK_FALSE(started.server.sendText("nobody"));
}

TEST_CASE("nonsense is let go of, and those who say nothing hold up nobody")
{
    Started started;
    std::vector<std::unique_ptr<Browser>> silent;
    for (int i = 0; i < 5; i++)
    {
        silent.push_back(std::make_unique<Browser>(started.server));
    }
    CHECK(Browser(started.server).ask("/abcd2345").ends_with(PAGE));

    Browser endless(started.server);
    endless.say("GET /" + std::string(9000, 'a'));
    CHECK(endless.waitFor([&]() { return endless.isClosed; }));

    Browser unmasked(started.server);
    unmasked.open("/abcd2345/live");
    unmasked.say("\x81\x02hi");
    CHECK(unmasked.waitFor([&]() { return !started.server.isConnected(); }));

    Browser large(started.server);
    large.open("/abcd2345/live");
    large.tell(std::string(net::PageServer::MOST_HEARD + 1, 'x'));
    CHECK(large.waitFor([&]() { return !started.server.isConnected(); }));

    CHECK_FALSE(net::readRequest("POST /abcd HTTP/1.1\r\n\r\n").has_value());
    CHECK_FALSE(net::readRequest("GET abcd HTTP/1.1\r\n\r\n").has_value());
    CHECK_FALSE(net::readRequest("GET /abcd\r\n\r\n").has_value());
}

TEST_CASE("a port that's taken is said to be, and is free again afterwards")
{
    Started started;
    const std::uint16_t port = started.server.getLocalPort();
    net::PageServer other;
    CHECK_FALSE(other.open(PAGE, KEY, port, net::Reach::THIS_COMPUTER));
    CHECK_FALSE(other.isOpen());
    CHECK(Browser(started.server).ask("/abcd2345").ends_with(PAGE));
    started.server.close();
    CHECK(other.open(PAGE, KEY, port, net::Reach::THIS_COMPUTER));
}

TEST_CASE("this computer's own addresses are ones to be found by")
{
    bool isLikely = true;
    for (const net::OwnAddress& own : net::listOwnAddresses())
    {
        asio::error_code error;
        const asio::ip::address_v4 address = asio::ip::make_address_v4(own.host, error);
        CHECK(!error);
        CHECK_FALSE(address.is_loopback());
        CHECK_FALSE(own.name.empty());
        CHECK((isLikely || !own.isLikely)); // Those come first
        isLikely = own.isLikely;
    }
}
#endif
