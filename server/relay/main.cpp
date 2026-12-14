// Lobby and relay server for net::RelayClient: pairs a host with one guest, then forwards their messages
#include <csignal>
#include <cstdio>
#include <cstdlib>
#include <memory>
#include <mutex>
#include <random>
#include <string>
#include <unordered_map>
#include <unordered_set>

#include <asio.hpp>
#include <rtc/rtc.hpp>

#include <net/Json.h>

#include "core/Assert.h"

namespace
{
    using json = nlohmann::json;
    constexpr int MAX_CODE_TRIES = 100;

    using SocketPtr = std::shared_ptr<rtc::WebSocket>;

    struct Lobby
    {
        SocketPtr host;
        std::string hostName;
        int playerCount = 1;
    };

    std::mutex gMutex;
    std::unordered_map<std::string, Lobby> gLobbies;
    std::unordered_map<rtc::WebSocket*, SocketPtr> gPartners; // Each paired socket maps to the other
    std::unordered_set<SocketPtr> gPending; // Keeps sockets alive before they host or join

    std::string makeCode()
    {
        static const char CHARS[] = "ABCDEFGHJKLMNPQRSTUVWXYZ23456789"; // No 0/O or 1/I to misread
        static std::mt19937 rng{ std::random_device{}() };
        static std::uniform_int_distribution<int> dist(0, (int)sizeof(CHARS) - 2);

        static_assert(sizeof(CHARS) == 33, "32 letters and the end mark");
        std::string code(6, ' ');
        for (char& c : code)
        {
            c = CHARS[dist(rng)];
        }
        return code;
    }

    // False when the other side is gone, which libdatachannel throws for if it happens just as we send
    bool trySend(const SocketPtr& pSocket, rtc::message_variant message)
    {
        if (!CORE_ASSERT(std::holds_alternative<std::string>(message) || std::holds_alternative<rtc::binary>(message)))
        {
            return false;
        }
        if (!CORE_ASSERT(pSocket != nullptr))
        {
            return false;
        }
        try
        {
            return pSocket->send(std::move(message));
        }
        catch (const std::exception& e)
        {
            std::printf("[relay] couldn't send: %s\n", e.what());
            return false;
        }
    }

    // A client that can't be answered is closed, and handleClosed() clears up after it
    void answer(const SocketPtr& pSocket, const json& message)
    {
        if (!CORE_ASSERT(pSocket != nullptr))
        {
            return;
        }
        CORE_ASSERT(message.contains("type"));
        if (!trySend(pSocket, net::writeMessage(message)))
        {
            pSocket->close();
        }
    }

    void refuse(const SocketPtr& pSocket, const char* pReason)
    {
        if (!CORE_ASSERT(pSocket != nullptr))
        {
            return;
        }
        CORE_ASSERT(pReason != nullptr);
        answer(pSocket, json{ { "type", "error" }, { "msg", pReason } });
        pSocket->close();
    }

    // Empty when every one it tried was taken
    std::string openLobby(const SocketPtr& pHost, const std::string& hostName)
    {
        if (!CORE_ASSERT(pHost != nullptr))
        {
            return "";
        }

        const std::lock_guard<std::mutex> lock(gMutex);
        for (int i = 0; i < MAX_CODE_TRIES; i++)
        {
            const std::string code = makeCode();
            if (gLobbies.count(code) == 0)
            {
                gLobbies[code] = Lobby{ pHost, hostName, 1 };
                gPending.erase(pHost);
                CORE_ASSERT(gLobbies.size() > 0);
                return code;
            }
        }
        return "";
    }

    void handleHost(const SocketPtr& pSocket, const json& message)
    {
        if (!CORE_ASSERT(pSocket != nullptr) || !CORE_ASSERT(message.is_object()))
        {
            return;
        }
        const std::string code = openLobby(pSocket, net::readText(message, "username", "Unknown"));
        if (code.empty())
        {
            refuse(pSocket, "server full");
            return;
        }
        answer(pSocket, json{ { "type", "code" }, { "code", code } });
        std::printf("[relay] lobby %s opened\n", code.c_str());
    }

    // The lobby's host, or null with why not
    SocketPtr joinLobby(const SocketPtr& pGuest, const std::string& code, const char*& pWhyNot)
    {
        if (!CORE_ASSERT(pGuest != nullptr))
        {
            return nullptr;
        }

        const std::lock_guard<std::mutex> lock(gMutex);
        const std::unordered_map<std::string, Lobby>::iterator it = gLobbies.find(code);
        if (it == gLobbies.end() || it->second.playerCount >= 2)
        {
            pWhyNot = it == gLobbies.end() ? "bad code" : "lobby full";
            return nullptr;
        }
        const SocketPtr pHost = it->second.host;
        CORE_ASSERT(pHost != nullptr);
        it->second.playerCount = 2;
        gPartners[pHost.get()] = pGuest;
        gPartners[pGuest.get()] = pHost;
        gPending.erase(pGuest);
        return pHost;
    }

    void handleJoin(const SocketPtr& pSocket, const json& message)
    {
        if (!CORE_ASSERT(pSocket != nullptr) || !CORE_ASSERT(message.is_object()))
        {
            return;
        }

        const std::string code = net::readText(message, "code");
        const char* pWhyNot = "";
        const SocketPtr pHost = joinLobby(pSocket, code, pWhyNot);
        if (pHost == nullptr)
        {
            refuse(pSocket, pWhyNot);
            return;
        }
        answer(pHost, json{ { "type", "guest_ready" } });
        answer(pSocket, json{ { "type", "ready" } });
        std::printf("[relay] lobby %s paired\n", code.c_str());
    }

    void handleList(const SocketPtr& pSocket)
    {
        if (!CORE_ASSERT(pSocket != nullptr))
        {
            return;
        }
        json lobbies = json::array();
        {
            const std::lock_guard<std::mutex> lock(gMutex);
            for (const std::pair<const std::string, Lobby>& entry : gLobbies)
            {
                const Lobby& lobby = entry.second;
                lobbies.push_back({ { "code", entry.first }, { "host", lobby.hostName }, { "players", lobby.playerCount } });
            }
        }
        CORE_ASSERT(lobbies.is_array());
        answer(pSocket, json{ { "type", "list" }, { "lobbies", lobbies } });
    }

    // Null until it's paired
    SocketPtr findPartner(const SocketPtr& pSocket)
    {
        if (!CORE_ASSERT(pSocket != nullptr))
        {
            return nullptr;
        }
        const std::lock_guard<std::mutex> lock(gMutex);
        const std::unordered_map<rtc::WebSocket*, SocketPtr>::iterator it = gPartners.find(pSocket.get());
        return it != gPartners.end() ? it->second : nullptr;
    }

    void handleMessage(const SocketPtr& pSocket, rtc::message_variant data)
    {
        if (!CORE_ASSERT(pSocket != nullptr) || !CORE_ASSERT(!data.valueless_by_exception()))
        {
            return;
        }

        // Paired sockets: forward everything untouched
        const SocketPtr pPartner = findPartner(pSocket);
        if (pPartner != nullptr)
        {
            if (!trySend(pPartner, std::move(data)))
            {
                pPartner->close();
            }
            return;
        }
        if (!std::holds_alternative<std::string>(data))
        {
            return;
        }

        // Anyone can send us anything, and what isn't one of these has no type
        const json message = net::parseMessage(std::get<std::string>(data));
        const std::string type = net::readText(message, "type");
        if (type == "host")
        {
            handleHost(pSocket, message);
        }
        else if (type == "join")
        {
            handleJoin(pSocket, message);
        }
        else if (type == "list")
        {
            handleList(pSocket);
        }
        else if (type == "keepalive")
        {
            answer(pSocket, message);
        }
    }

    // Takes the client out of everything, and returns whoever it was playing with
    SocketPtr forget(const SocketPtr& pSocket)
    {
        const std::lock_guard<std::mutex> lock(gMutex);
        gPending.erase(pSocket);
        std::erase_if(gLobbies, [&pSocket](const std::pair<const std::string, Lobby>& entry) { return entry.second.host == pSocket; });
        const std::unordered_map<rtc::WebSocket*, SocketPtr>::iterator it = gPartners.find(pSocket.get());
        if (it == gPartners.end())
        {
            return nullptr;
        }
        const SocketPtr pPartner = it->second;
        CORE_ASSERT(pPartner != pSocket);
        gPartners.erase(it);
        const std::size_t erased = gPartners.erase(pPartner.get());
        CORE_ASSERT(erased == 1);
        return pPartner;
    }

    void handleClient(const SocketPtr& pSocket)
    {
        if (!CORE_ASSERT(pSocket != nullptr))
        {
            return;
        }
        {
            const std::lock_guard<std::mutex> lock(gMutex);
            CORE_ASSERT(gPending.insert(pSocket).second);
        }

        const std::weak_ptr<rtc::WebSocket> weakSocket = pSocket;
        pSocket->onMessage([weakSocket](rtc::message_variant data)
        {
            if (const SocketPtr pClient = weakSocket.lock())
            {
                handleMessage(pClient, std::move(data));
            }
        });
        pSocket->onClosed([weakSocket]()
        {
            const SocketPtr pClient = weakSocket.lock();
            const SocketPtr pPartner = pClient != nullptr ? forget(pClient) : nullptr;
            if (pPartner != nullptr)
            {
                pPartner->close(); // The other player can't keep playing alone
            }
        });
    }

    // Set TLS_CERT and TLS_KEY to serve wss://, which pages served over https require
    rtc::WebSocketServer::Configuration makeConfig(std::uint16_t port)
    {
        CORE_ASSERT(port != 0);
        rtc::WebSocketServer::Configuration config;
        config.port = port;
        const char* certFile = std::getenv("TLS_CERT");
        const char* keyFile = std::getenv("TLS_KEY");
        if (certFile != nullptr && keyFile != nullptr)
        {
            config.enableTls = true;
            config.certificatePemFile = certFile;
            config.keyPemFile = keyFile;
        }
        CORE_ASSERT(!config.enableTls || config.keyPemFile.has_value());
        return config;
    }

    // Null when it can't start, such as when something else has the port
    std::shared_ptr<rtc::WebSocketServer> startServer(const rtc::WebSocketServer::Configuration& config)
    {
        if (!CORE_ASSERT(config.port != 0) || !CORE_ASSERT(!config.enableTls || config.certificatePemFile.has_value()))
        {
            return nullptr;
        }
        try
        {
            return std::make_shared<rtc::WebSocketServer>(config);
        }
        catch (const std::exception& e)
        {
            std::printf("[relay] couldn't start: %s\n", e.what());
            return nullptr;
        }
    }

    // 0 when it isn't a port
    std::uint16_t readPort(const char* pText)
    {
        if (!CORE_ASSERT(pText != nullptr))
        {
            return 0;
        }
        char* pEnd = nullptr;
        const long port = std::strtol(pText, &pEnd, 10);
        return pEnd != pText && *pEnd == '\0' && port > 0 && port <= 65535 ? (std::uint16_t)port : (std::uint16_t)0;
    }
}

int main(int argc, char** argv)
{
    std::setvbuf(stdout, nullptr, _IONBF, 0); // Show logs as they happen, even when piped

    const std::uint16_t port = argc > 1 ? readPort(argv[1]) : (std::uint16_t)9000;
    if (port == 0)
    {
        std::printf("Usage: relay_server [port]\n");
        return 1;
    }
    const rtc::WebSocketServer::Configuration config = makeConfig(port);
    const std::shared_ptr<rtc::WebSocketServer> pServer = startServer(config);
    if (pServer == nullptr)
    {
        return 1;
    }
    pServer->onClient([](const SocketPtr& pSocket) { handleClient(pSocket); });
    std::printf("[relay] listening on %s://0.0.0.0:%u\n", config.enableTls ? "wss" : "ws", (unsigned)config.port);

    // Block the main thread until Ctrl+C
    asio::io_context context;
    asio::signal_set signals(context, SIGINT, SIGTERM);
    signals.async_wait([&pServer](const std::error_code& error, int)
    {
        if (!error)
        {
            std::printf("[relay] shutting down\n");
            pServer->stop();
        }
    });
    context.run();
    return 0;
}
