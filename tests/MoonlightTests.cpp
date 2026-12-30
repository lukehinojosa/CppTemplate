#include <doctest/doctest.h>

#include <algorithm>
#include <array>
#include <chrono>
#include <functional>
#include <future>
#include <optional>
#include <string>
#include <thread>
#include <vector>

#include <asio.hpp>
#include <mbedtls/ctr_drbg.h>
#include <mbedtls/entropy.h>
#include <mbedtls/ssl.h>

#include <moonlight/Host.h>
#include <moonlight/Pairing.h>

#include "../libs/moonlight/src/Announcer.h"
#include "../libs/moonlight/src/Crypto.h"
#include "../libs/moonlight/src/DnsMessage.h"
#include "../libs/moonlight/src/Request.h"
#include "MoonlightStandIn.h"

using moonlight::Announcement;
using moonlight::Bytes;
using moonlight::ByteView;
using moonlight::Certificate;
using moonlight::Host;
using moonlight::HostNews;
using moonlight::Identity;
using moonlight::Kept;
using moonlight::Pairing;

namespace
{
    constexpr std::uint16_t PORT = 48689; // Away from a real one on this computer

    // They take a while to make, so all tests share two
    Identity& getComputer()
    {
        static Identity identity;
        if (!identity.isReady())
        {
            REQUIRE(identity.make());
        }
        return identity;
    }

    Identity& getPhone()
    {
        static Identity identity;
        if (!identity.isReady())
        {
            REQUIRE(identity.make());
        }
        return identity;
    }

    // As the editor made them at first, with nothing said in it
    std::string writeOldCertificate(const Identity& identity)
    {
        std::array<unsigned char, 4096> text{};
        mbedtls_entropy_context entropy;
        mbedtls_ctr_drbg_context random;
        mbedtls_pk_context key;
        mbedtls_x509write_cert writer;
        mbedtls_entropy_init(&entropy);
        mbedtls_ctr_drbg_init(&random);
        mbedtls_pk_init(&key);
        mbedtls_x509write_crt_init(&writer);
        std::array<unsigned char, 2> number = { 0x41, 0x42 };
        const std::string& secret = identity.getKey();
        CHECK(mbedtls_ctr_drbg_seed(&random, mbedtls_entropy_func, &entropy, nullptr, 0) == 0);
        CHECK(mbedtls_pk_parse_key(&key, (const unsigned char*)secret.c_str(), secret.size() + 1, nullptr, 0, mbedtls_ctr_drbg_random, &random) == 0);
        mbedtls_x509write_crt_set_version(&writer, MBEDTLS_X509_CRT_VERSION_3);
        mbedtls_x509write_crt_set_md_alg(&writer, MBEDTLS_MD_SHA256);
        mbedtls_x509write_crt_set_subject_key(&writer, &key);
        mbedtls_x509write_crt_set_issuer_key(&writer, &key);
        CHECK(mbedtls_x509write_crt_set_serial_raw(&writer, number.data(), number.size()) == 0);
        CHECK(mbedtls_x509write_crt_set_validity(&writer, "20200101000000", "20460101000000") == 0);
        CHECK(mbedtls_x509write_crt_set_subject_name(&writer, "CN=Old") == 0);
        CHECK(mbedtls_x509write_crt_set_issuer_name(&writer, "CN=Old") == 0);
        CHECK(mbedtls_x509write_crt_pem(&writer, text.data(), text.size(), mbedtls_ctr_drbg_random, &random) == 0);
        mbedtls_x509write_crt_free(&writer);
        mbedtls_pk_free(&key);
        mbedtls_ctr_drbg_free(&random);
        mbedtls_entropy_free(&entropy);
        return (const char*)text.data();
    }

    bool waitFor(const std::function<bool()>& condition)
    {
        const auto end = std::chrono::steady_clock::now() + std::chrono::seconds(10);
        while (!condition() && std::chrono::steady_clock::now() < end)
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(2));
        }
        return condition();
    }

    std::string writeText(const std::string& text)
    {
        return moonlight::writeHex(moonlight::view(text));
    }

    std::string findValue(const std::string& answer, const std::string& name)
    {
        const std::size_t start = answer.find("<" + name + ">");
        const std::size_t end = answer.find("</" + name + ">");
        return start == std::string::npos || end == std::string::npos ? "" : answer.substr(start + name.size() + 2, end - start - name.size() - 2);
    }

    // What the app does, going by what's known of it
    struct StandIn
    {
        using Ask = std::function<std::string(const std::string&)>; // Something like "clientchallenge=12", for what's in the answer

        explicit StandIn(Identity& own) : identity(own) {}

        Identity& identity;
        Bytes salt = identity.makeSecret(16);
        Bytes challenge = identity.makeSecret(16);
        Bytes secret = identity.makeSecret(16);
        std::string known; // The computer's certificate

        std::string begin() const
        {
            return "salt=" + moonlight::writeHex(salt) + "&clientcert=" + writeText(identity.getCertificate());
        }

        // Whether both have the same PIN and are who they say they are, as the app finds it
        bool goOn(const std::string& given, const std::string& pin, const Ask& ask)
        {
            const std::optional<Bytes> text = moonlight::readHex(given);
            Certificate computer;
            if (!text.has_value() || !computer.read(std::string(text->begin(), text->end())))
            {
                return false;
            }
            known.assign(text->begin(), text->end());
            Bytes key = moonlight::hash({ salt, moonlight::view(pin) });
            key.resize(16);
            const std::optional<Bytes> response = moonlight::readHex(ask("clientchallenge=" + moonlight::writeHex(moonlight::encryptBlocks(key, challenge))));
            if (!response.has_value() || response->size() != 48)
            {
                return false;
            }
            const Bytes plain = moonlight::decryptBlocks(key, *response);
            const Bytes own = moonlight::hash({ ByteView(plain).subspan(32), Certificates(identity).getSignature(), secret });
            const std::optional<Bytes> shown = moonlight::readHex(ask("serverchallengeresp=" + moonlight::writeHex(moonlight::encryptBlocks(key, own))));
            if (!shown.has_value() || shown->size() != 272)
            {
                return false;
            }
            const ByteView theirs = ByteView(*shown).first(16);
            const bool isComputer = computer.hasSigned(theirs, ByteView(*shown).subspan(16));
            const bool isSamePin = moonlight::isSame(moonlight::hash({ challenge, computer.getSignature(), theirs }), ByteView(plain).first(32));
            return isComputer && isSamePin;
        }

        std::string finish() const
        {
            Bytes both = secret;
            const Bytes signature = identity.sign(secret);
            both.insert(both.end(), signature.begin(), signature.end());
            return "clientpairingsecret=" + moonlight::writeHex(both);
        }

        struct Certificates
        {
            explicit Certificates(const Identity& of) { REQUIRE(certificate.read(of.getCertificate())); }
            ByteView getSignature() const { return certificate.getSignature(); }
            Certificate certificate;
        };
    };

    std::string ask(std::uint16_t port, const std::string& target)
    {
        asio::io_context context;
        asio::ip::tcp::socket socket(context);
        asio::error_code error;
        socket.connect({ asio::ip::address_v4::loopback(), port }, error);
        std::string answer;
        if (!error)
        {
            asio::write(socket, asio::buffer("GET " + target + " HTTP/1.1\r\nHost: test\r\n\r\n"), error);
            asio::read(socket, asio::dynamic_buffer(answer), error);
        }
        return answer;
    }

    int sendBytes(void* pSocket, const unsigned char* pBytes, std::size_t size)
    {
        asio::error_code error;
        return (int)((asio::ip::tcp::socket*)pSocket)->write_some(asio::buffer(pBytes, size), error);
    }

    int receiveBytes(void* pSocket, unsigned char* pRoom, std::size_t size)
    {
        asio::error_code error;
        const std::size_t count = ((asio::ip::tcp::socket*)pSocket)->read_some(asio::buffer(pRoom, size), error);
        return error ? MBEDTLS_ERR_SSL_CONN_EOF : (int)count;
    }

    // Encrypted, showing a certificate if there's one. Also gives the one the computer showed.
    std::string askSecurely(std::uint16_t port, const std::string& target, const Identity* pIdentity, Bytes& shown, bool isStrict = false)
    {
        asio::io_context context;
        asio::ip::tcp::socket socket(context);
        asio::error_code error;
        socket.connect({ asio::ip::address_v4::loopback(), port }, error);
        mbedtls_entropy_context entropy;
        mbedtls_ctr_drbg_context random;
        mbedtls_ssl_config config;
        mbedtls_ssl_context secure;
        mbedtls_x509_crt certificate;
        mbedtls_pk_context key;
        mbedtls_entropy_init(&entropy);
        mbedtls_ctr_drbg_init(&random);
        mbedtls_ssl_config_init(&config);
        mbedtls_ssl_init(&secure);
        mbedtls_x509_crt_init(&certificate);
        mbedtls_pk_init(&key);
        CHECK(mbedtls_ctr_drbg_seed(&random, mbedtls_entropy_func, &entropy, nullptr, 0) == 0);
        CHECK(mbedtls_ssl_config_defaults(&config, MBEDTLS_SSL_IS_CLIENT, MBEDTLS_SSL_TRANSPORT_STREAM, MBEDTLS_SSL_PRESET_DEFAULT) == 0);
        mbedtls_ssl_conf_rng(&config, mbedtls_ctr_drbg_random, &random);
        mbedtls_ssl_conf_authmode(&config, isStrict ? MBEDTLS_SSL_VERIFY_REQUIRED : MBEDTLS_SSL_VERIFY_OPTIONAL);
        mbedtls_ssl_conf_max_tls_version(&config, MBEDTLS_SSL_VERSION_TLS1_2);
        if (pIdentity != nullptr)
        {
            const std::string& own = pIdentity->getCertificate();
            const std::string& secret = pIdentity->getKey();
            CHECK(mbedtls_x509_crt_parse(&certificate, (const unsigned char*)own.c_str(), own.size() + 1) == 0);
            CHECK(mbedtls_pk_parse_key(&key, (const unsigned char*)secret.c_str(), secret.size() + 1, nullptr, 0, mbedtls_ctr_drbg_random, &random) == 0);
            CHECK(mbedtls_ssl_conf_own_cert(&config, &certificate, &key) == 0);
            mbedtls_ssl_conf_ca_chain(&config, &certificate, nullptr);
        }
        CHECK(mbedtls_ssl_setup(&secure, &config) == 0);
        CHECK(mbedtls_ssl_set_hostname(&secure, nullptr) == 0);
        mbedtls_ssl_set_bio(&secure, &socket, sendBytes, receiveBytes, nullptr);
        std::string answer;
        if (!error && mbedtls_ssl_handshake(&secure) == 0)
        {
            const mbedtls_x509_crt* pShown = mbedtls_ssl_get_peer_cert(&secure);
            shown.assign(pShown->raw.p, pShown->raw.p + pShown->raw.len);
            const std::string request = "GET " + target + " HTTP/1.1\r\nHost: test\r\n\r\n";
            CHECK(mbedtls_ssl_write(&secure, (const unsigned char*)request.data(), request.size()) == (int)request.size());
            std::array<unsigned char, 4096> part{};
            for (int count = mbedtls_ssl_read(&secure, part.data(), part.size()); count > 0; count = mbedtls_ssl_read(&secure, part.data(), part.size()))
            {
                answer.append((const char*)part.data(), (std::size_t)count);
            }
        }
        else if (!error) // Leaving at once could lose the reason it gave
        {
            std::string rest;
            asio::read(socket, asio::dynamic_buffer(rest), error);
        }
        mbedtls_pk_free(&key);
        mbedtls_x509_crt_free(&certificate);
        mbedtls_ssl_free(&secure);
        mbedtls_ssl_config_free(&config);
        mbedtls_ctr_drbg_free(&random);
        mbedtls_entropy_free(&entropy);
        return answer;
    }

    bool askToPair(std::uint16_t port, StandIn& phone, const std::string& shownPin)
    {
        const std::string start = "/pair?uniqueid=0123456789ABCDEF&devicename=roth&updateState=1&";
        const auto askNext = [port, &start](const std::string& given)
        {
            return findValue(ask(port, start + given), given.starts_with("clientchallenge") ? "challengeresponse" : "pairingsecret");
        };
        const std::string begun = ask(port, start + "phrase=getservercert&" + phone.begin());
        if (!phone.goOn(findValue(begun, "plaincert"), shownPin, askNext))
        {
            ask(port, "/unpair?uniqueid=0123456789ABCDEF");
            return false;
        }
        return findValue(ask(port, start + phone.finish()), "paired") == "1";
    }

    // All the steps over the network, with whoever is at the computer typing that PIN
    bool pair(Host& host, StandIn& phone, const std::string& shownPin, const std::string& typedPin, const std::string& name)
    {
        const std::uint16_t port = host.getPort();
        std::future<bool> isPaired = std::async(std::launch::async, [port, &phone, &shownPin]() { return askToPair(port, phone, shownPin); });
        CHECK(waitFor([&host]() { return !host.getNews().asker.empty(); }));
        CHECK(host.getNews().asker == "127.0.0.1");
        CHECK_FALSE(host.givePin("12", name));
        CHECK(host.givePin(typedPin, name));
        return isPaired.get();
    }

    Announcement makeAnnouncement()
    {
        return { "Editor on DESK.1", "editor-12ab", 47989, { 192, 168, 1, 5 } };
    }

    Bytes makeQuestion(const std::vector<std::string>& name, std::uint8_t type)
    {
        Bytes message = { 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0 };
        for (const std::string& part : name)
        {
            message.push_back((std::uint8_t)part.size());
            message.insert(message.end(), part.begin(), part.end());
        }
        message.insert(message.end(), { 0, 0, type, 0, 1 });
        return message;
    }
}

std::string askAsPhone(std::uint16_t port, const std::string& target, bool isOther)
{
    Bytes shown;
    return askSecurely(port, target, isOther ? &getComputer() : &getPhone(), shown);
}

Kept makeKeptWithPhone(const std::string& name)
{
    return { "0011223344556677", getComputer().getCertificate(), getComputer().getKey(), { { name, getPhone().getCertificate() }, { "Other", getComputer().getCertificate() } } };
}

bool askToPair(std::uint16_t port, const std::string& shownPin)
{
    StandIn phone(getPhone());
    return askToPair(port, phone, shownPin);
}

TEST_CASE("a Moonlight identity is the same after it was kept, and only its key signs for it")
{
    Identity& computer = getComputer();
    Identity again;
    CHECK_FALSE(again.isReady());
    REQUIRE(again.read(computer.getCertificate(), computer.getKey()));
    CHECK(moonlight::isSame(again.getSignature(), computer.getSignature()));

    Certificate certificate;
    CHECK(certificate.getBytes().empty());
    REQUIRE(certificate.read(computer.getCertificate()));
    const Bytes message = { 1, 2, 3 };
    const Bytes other = { 1, 2, 4 };
    const Bytes signature = again.sign(message);
    CHECK(certificate.hasSigned(message, signature));
    CHECK_FALSE(certificate.hasSigned(other, signature));
    CHECK_FALSE(certificate.hasSigned(message, getPhone().sign(message)));
    CHECK_FALSE(certificate.hasSigned(message, {}));

    CHECK_FALSE(again.read(computer.getCertificate(), getPhone().getKey()));
    CHECK_FALSE(again.isReady());
    CHECK_FALSE(again.read("", ""));
    CHECK_FALSE(certificate.read("-----BEGIN CERTIFICATE-----\nAAAA\n-----END CERTIFICATE-----\n"));
    CHECK(certificate.getBytes().empty());
    CHECK(computer.makeSecret(16) != computer.makeSecret(16));
}

TEST_CASE("what pairing is made of matches the published examples")
{
    CHECK(moonlight::writeHex(moonlight::hash({ moonlight::view("a"), moonlight::view("bc") })) == "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad");
    const Bytes key = *moonlight::readHex("2b7e151628aed2a6abf7158809cf4f3c");
    const Bytes plain = *moonlight::readHex("6bc1bee22e409f96e93d7e117393172aae2d8a571e03ac9c9eb76fac45af8e51");
    const Bytes secret = moonlight::encryptBlocks(key, plain);
    CHECK(moonlight::writeHex(secret) == "3ad77bb40d7a3660a89ecaf32466ef97f5d3d58503b9699de785895a96fdbaaf");
    CHECK(moonlight::decryptBlocks(key, secret) == plain);
    CHECK(moonlight::encryptBlocks(key, ByteView(plain).first(15)).empty());
    CHECK_FALSE(moonlight::readHex("1").has_value());
    CHECK_FALSE(moonlight::readHex("1g").has_value());
    CHECK(moonlight::readHex("aF")->front() == 0xAF);
}

TEST_CASE("a phone is paired when the PIN is right, and only then")
{
    Pairing pairing(getComputer());
    StandIn phone(getPhone());
    const auto answer = [&pairing](const std::string& given)
    {
        const std::string value = given.substr(given.find('=') + 1);
        return (given.starts_with("clientchallenge") ? pairing.answerChallenge(value) : pairing.answerResponse(value)).value_or("");
    };
    const std::string salt = moonlight::writeHex(phone.salt);
    const std::string certificate = writeText(getPhone().getCertificate());
    const auto getSecret = [&phone]() { return phone.finish().substr(20); };

    REQUIRE(pairing.begin(salt, certificate));
    CHECK_FALSE(pairing.givePin("12a4").has_value());
    CHECK_FALSE(pairing.givePin("12345").has_value());
    CHECK(phone.goOn(pairing.givePin("1234").value_or(""), "1234", answer));
    CHECK(pairing.finish(getSecret()));
    CHECK(pairing.getStep() == Pairing::Step::DONE);
    CHECK(pairing.getCertificate() == getPhone().getCertificate());
    CHECK_FALSE(pairing.finish(getSecret())); // Once is enough

    REQUIRE(pairing.begin(salt, certificate));
    CHECK_FALSE(phone.goOn(pairing.givePin("1235").value_or(""), "1234", answer));
    CHECK_FALSE(pairing.finish(getSecret())); // Though the phone goes on

    REQUIRE(pairing.begin(salt, writeText(getComputer().getCertificate()))); // Someone else's certificate
    CHECK(phone.goOn(pairing.givePin("1234").value_or(""), "1234", answer));
    CHECK_FALSE(pairing.finish(getSecret()));
}

TEST_CASE("steps of pairing that make no sense end it")
{
    Pairing pairing(getComputer());
    StandIn phone(getPhone());
    const std::string salt = moonlight::writeHex(phone.salt);
    const std::string certificate = writeText(getPhone().getCertificate());
    CHECK_FALSE(pairing.begin("12", certificate));
    CHECK_FALSE(pairing.begin(salt, "zz"));
    CHECK_FALSE(pairing.begin(salt, writeText("not one")));
    CHECK_FALSE(pairing.givePin("1234").has_value());
    CHECK_FALSE(pairing.finish(std::string(544, '0')));

    REQUIRE(pairing.begin(salt, certificate));
    CHECK_FALSE(pairing.answerChallenge(std::string(32, '0')).has_value()); // Before the PIN
    CHECK(pairing.getStep() == Pairing::Step::NONE);
    REQUIRE(pairing.begin(salt, certificate));
    REQUIRE(pairing.givePin("0000").has_value());
    CHECK_FALSE(pairing.answerChallenge(std::string(30, '0')).has_value());
    CHECK(pairing.getStep() == Pairing::Step::NONE);
    REQUIRE(pairing.begin(salt, certificate));
    REQUIRE(pairing.givePin("0000").has_value());
    REQUIRE(pairing.answerChallenge(std::string(32, '0')).has_value());
    CHECK_FALSE(pairing.finish(std::string(544, '0')));
    CHECK(pairing.getStep() == Pairing::Step::NONE);
    CHECK(pairing.getCertificate().empty());
}

TEST_CASE("Moonlight's requests are read, and answers written")
{
    const std::string text = "GET /pair?salt=1f&name=My%20phone+2&empty=&odd=%zz HTTP/1.1\r\nHost: a\r\n\r\n";
    CHECK(moonlight::isWholeRequest(text));
    CHECK_FALSE(moonlight::isWholeRequest(text.substr(0, text.size() - 1)));
    const std::optional<moonlight::Request> request = moonlight::readRequest(text);
    REQUIRE(request.has_value());
    CHECK(request->path == "/pair");
    CHECK(request->get("salt") == "1f");
    CHECK(request->get("name") == "My phone 2");
    CHECK(request->get("odd") == "%zz");
    CHECK_FALSE(request->has("empty"));
    CHECK_FALSE(request->has("nothing"));
    CHECK(moonlight::readRequest("GET /serverinfo HTTP/1.1\r\n\r\n")->path == "/serverinfo");
    for (const char* pText : { "", "GET", "GET ", "GET  HTTP/1.1", "GET HTTP/1.1", "POST / HTTP/1.1", "GET a HTTP/1.1", "GET /a" })
    {
        CHECK_FALSE(moonlight::readRequest(pText).has_value());
    }

    moonlight::XmlWriter writer(400, "a \"b\"");
    writer.open("App");
    writer.add("AppTitle", "Cats & <dogs>");
    writer.close("App");
    const std::string answer = writer.finish();
    CHECK(answer.find("<root status_code=\"400\" status_message=\"a &quot;b&quot;\"><App><AppTitle>Cats &amp; &lt;dogs&gt;</AppTitle></App></root>") != std::string::npos);
    const std::size_t body = answer.find("\r\n\r\n") + 4;
    CHECK(answer.find("Content-Length: " + std::to_string(answer.size() - body)) != std::string::npos);
}

TEST_CASE("whoever looks for Moonlight computers on the network is told of this one")
{
    const Announcement own = makeAnnouncement();
    CHECK(moonlight::readQuestion(makeQuestion({ "_nvstream", "_tcp", "local" }, 12), own).isForUs);
    CHECK(moonlight::readQuestion(makeQuestion({ "_NvStream", "_TCP", "Local" }, 255), own).isForUs);
    CHECK(moonlight::readQuestion(makeQuestion({ "Editor on DESK.1", "_nvstream", "_tcp", "local" }, 33), own).isForUs);
    CHECK(moonlight::readQuestion(makeQuestion({ "editor-12ab", "local" }, 1), own).isForUs);
    CHECK_FALSE(moonlight::readQuestion(makeQuestion({ "editor-12ab", "local" }, 28), own).isForUs); // It has no such address
    CHECK_FALSE(moonlight::readQuestion(makeQuestion({ "_http", "_tcp", "local" }, 12), own).isForUs);
    CHECK(moonlight::readQuestion(makeQuestion({ "_services", "_dns-sd", "_udp", "local" }, 12), own).isForKinds);

    Bytes two = makeQuestion({ "_http", "_tcp", "local" }, 12); // The second one's name ends as the first's does
    two[5] = 2;
    for (const std::string part : { "_nvstream" })
    {
        two.push_back((std::uint8_t)part.size());
        two.insert(two.end(), part.begin(), part.end());
    }
    two.insert(two.end(), { 0xC0, 18, 0, 12, 0, 1 });
    CHECK(moonlight::readQuestion(two, own).isForUs);

    const Bytes answer = moonlight::writeAnnouncement(own, false);
    CHECK_FALSE(moonlight::readQuestion(answer, own).isForUs); // Or two of them would never stop
    CHECK(answer[7] == 4);
    const Bytes address = { 192, 168, 1, 5 };
    CHECK(Bytes(answer.end() - 4, answer.end()) == address);
    const Bytes leaving = moonlight::writeAnnouncement(own, true);
    CHECK(leaving.size() == answer.size());
    CHECK(leaving != answer);
}

TEST_CASE("nonsense from the network asks for nothing")
{
    const Announcement own = makeAnnouncement();
    const Bytes whole = makeQuestion({ "_nvstream", "_tcp", "local" }, 12);
    for (std::size_t i = 0; i < whole.size(); i++)
    {
        CHECK_FALSE(moonlight::readQuestion(ByteView(whole).first(i), own).isForUs);
    }
    Bytes around = { 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0xC0, 12, 0, 12, 0, 1 }; // A name that's inside itself
    CHECK_FALSE(moonlight::readQuestion(around, own).isForUs);
    std::uint32_t mixed = 7;
    for (int i = 0; i < 20000; i++)
    {
        Bytes noise = whole;
        for (int j = 0; j < 4; j++)
        {
            mixed = mixed * 1664525u + 1013904223u;
            noise[(mixed >> 8) % noise.size()] = (std::uint8_t)(mixed >> 24);
        }
        (void)moonlight::readQuestion(noise, own);
    }
}

TEST_CASE("a phone finds the computer, pairs with it, and sees its games from then on")
{
    Host host;
    Kept kept = { "0011223344556677", getComputer().getCertificate(), getComputer().getKey(), {} };
    REQUIRE(host.start({ .name = "Editor on DESK", .port = PORT }, kept));
    host.setGames({ { 77, "Cats & Dogs", "\x89PNG-like" } });
    REQUIRE(waitFor([&host]() { return host.getNews().isReady; }));
    const std::uint16_t secure = (std::uint16_t)(host.getPort() - 5);
    const std::string info = ask(host.getPort(), "/serverinfo?uniqueid=1");
    CHECK(findValue(info, "hostname") == "Editor on DESK");
    CHECK(findValue(info, "uniqueid") == kept.id);
    CHECK(findValue(info, "HttpsPort") == std::to_string(secure));
    CHECK(findValue(info, "PairStatus") == "0");
    CHECK(ask(host.getPort(), "/applist").starts_with("HTTP/1.1 404"));

    Bytes shown;
    StandIn phone(getPhone());
    CHECK(askSecurely(secure, "/applist", &getPhone(), shown).find("status_code=\"401\"") != std::string::npos);
    CHECK_FALSE(host.givePin("1234", ""));
    CHECK_FALSE(pair(host, phone, "1234", "4321", "Mine"));
    CHECK(waitFor([&host]() { return host.getNews().outcome == HostNews::Outcome::WRONG_PIN; }));
    CHECK(host.getNews().phones.empty());
    CHECK_FALSE(host.takeKept().has_value());

    REQUIRE(pair(host, phone, "1234", "1234", "Mine"));
    CHECK(host.getNews().outcome == HostNews::Outcome::PAIRED);
    REQUIRE(host.getNews().phones == std::vector<std::string>{ "Mine" });
    CHECK(phone.known == getComputer().getCertificate());
    CHECK(findValue(askSecurely(secure, "/pair?phrase=pairchallenge", &getPhone(), shown), "paired") == "1");
    Certificate computer;
    REQUIRE(computer.read(phone.known));
    CHECK(moonlight::isSame(shown, computer.getBytes()));
    CHECK(findValue(askSecurely(secure, "/serverinfo", &getPhone(), shown), "PairStatus") == "1");
    const std::string games = askSecurely(secure, "/applist", &getPhone(), shown);
    CHECK(findValue(games, "AppTitle") == "Cats &amp; Dogs");
    CHECK(findValue(games, "ID") == "77");
    CHECK(askSecurely(secure, "/appasset?appid=77", &getPhone(), shown).ends_with("\r\n\r\n\x89PNG-like"));
    CHECK(askSecurely(secure, "/appasset?appid=78", &getPhone(), shown).starts_with("HTTP/1.1 404"));
    CHECK(askSecurely(secure, "/launch?appid=77", &getPhone(), shown).find("status_code=\"503\"") != std::string::npos);
    CHECK(askSecurely(secure, "/applist", nullptr, shown).find("status_code=\"401\"") != std::string::npos);
    CHECK(askSecurely(secure, "/applist", &getComputer(), shown).find("status_code=\"401\"") != std::string::npos);

    const std::optional<Kept> changed = host.takeKept(); // After starting again it's still paired
    REQUIRE(changed.has_value());
    host.stop();
    CHECK_FALSE(host.isOn());
    REQUIRE(host.start({ .name = "Editor on DESK", .port = PORT }, *changed));
    REQUIRE(waitFor([&host]() { return host.getNews().isReady; }));
    CHECK(findValue(askSecurely(secure, "/serverinfo", &getPhone(), shown), "PairStatus") == "1");
    CHECK_FALSE(host.forget("Yours"));
    CHECK(host.forget("Mine"));
    CHECK(askSecurely(secure, "/serverinfo", &getPhone(), shown).find("status_code=\"401\"") != std::string::npos);
}

TEST_CASE("a computer's certificate has no empty list in it, and one that has is made again")
{
    Certificate read;
    REQUIRE(read.read(getComputer().getCertificate()));
    const Bytes empty = { 0xA3, 0x02, 0x30, 0x00 };
    const Bytes bytes(read.getBytes().begin(), read.getBytes().end());
    CHECK(std::search(bytes.begin(), bytes.end(), empty.begin(), empty.end()) == bytes.end());

    const std::string old = writeOldCertificate(getComputer());
    REQUIRE(read.read(old)); // Whatever a phone shows is still fine
    const Bytes before(read.getBytes().begin(), read.getBytes().end());
    CHECK(std::search(before.begin(), before.end(), empty.begin(), empty.end()) != before.end());
    Host host;
    REQUIRE(host.start({ .name = "One", .port = PORT }, { "0011223344556677", old, getComputer().getKey(), { { "Mine", getPhone().getCertificate() } } }));
    REQUIRE(waitFor([&host]() { return host.getNews().isReady; }));
    const std::optional<Kept> kept = host.takeKept();
    REQUIRE(kept.has_value());
    CHECK(kept->certificate != old);
    CHECK(kept->phones.empty());
    Identity made;
    CHECK(made.read(kept->certificate, kept->key));
}

TEST_CASE("it's said why a phone couldn't connect encrypted, once")
{
    Host host;
    REQUIRE(host.start({ .name = "One", .port = PORT }, { "0011223344556677", getComputer().getCertificate(), getComputer().getKey(), {} }));
    REQUIRE(waitFor([&host]() { return host.getNews().isReady; }));
    const std::uint16_t secure = (std::uint16_t)(host.getPort() - 5);
    Bytes shown;
    for (int i = 0; i < 2; i++)
    {
        CHECK(askSecurely(secure, "/pair", &getPhone(), shown, true).empty()); // As it knows nobody who vouches for the computer
        CHECK(waitFor([&host]() { return !host.getNews().heard.empty(); }));
    }
    std::vector<std::string> troubles = host.takeTroubles();
    REQUIRE(troubles.size() == 1);
    INFO(troubles.front());
    CHECK(troubles.front().starts_with("127.0.0.1 couldn't connect encrypted: it didn't accept this computer (alert"));
    CHECK_FALSE(askSecurely(secure, "/applist", &getPhone(), shown).empty());
    troubles = host.takeTroubles();
    REQUIRE(troubles.size() == 1);
    CHECK(troubles.front() == "127.0.0.1 asked, encrypted but not paired, for /applist");
    CHECK(host.getNews().heard.size() == 2);
}

TEST_CASE("asking to be paired ends when it's refused or the phone leaves")
{
    Host host;
    Host second;
    const Kept kept = { "0011223344556677", getComputer().getCertificate(), getComputer().getKey(), {} };
    REQUIRE(host.start({ .name = "One", .port = PORT }, kept));
    REQUIRE(second.start({ .name = "Two", .port = PORT }, kept));
    CHECK(second.getPort() == host.getPort() + 100);
    second.stop();
    REQUIRE(waitFor([&host]() { return host.getNews().isReady; }));

    const StandIn phone(getPhone());
    const std::uint16_t port = host.getPort();
    std::future<std::string> answer = std::async(std::launch::async, [port, &phone]() { return ask(port, "/pair?" + phone.begin()); });
    REQUIRE(waitFor([&host]() { return !host.getNews().asker.empty(); }));
    host.refuse();
    CHECK(findValue(answer.get(), "paired") == "0");
    CHECK(waitFor([&host]() { return host.getNews().asker.empty() && host.getNews().outcome == HostNews::Outcome::GAVE_UP; }));

    {
        asio::io_context context;
        asio::ip::tcp::socket socket(context);
        socket.connect({ asio::ip::address_v4::loopback(), port });
        asio::write(socket, asio::buffer("GET /pair?" + phone.begin() + " HTTP/1.1\r\n\r\n"));
        REQUIRE(waitFor([&host]() { return !host.getNews().asker.empty(); }));
    }
    CHECK(waitFor([&host]() { return host.getNews().asker.empty(); }));
    CHECK_FALSE(host.givePin("1234", ""));
    CHECK(findValue(ask(port, "/pair?clientchallenge=00"), "paired") == "0");
    CHECK(findValue(ask(port, "/pair?salt=00&clientcert=00"), "paired") == "0");
}
