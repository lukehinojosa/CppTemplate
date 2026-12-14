#include "net/RelayClient.h"

#include "net/Json.h"
#include "core/Assert.h"

namespace net
{
    using json = nlohmann::json;

    namespace
    {
        constexpr int MAX_EVENTS = 1024; // Handled in one poll; the rest wait for the next
    }

    void RelayClient::host(const std::string& serverUrl, const std::string& playerName)
    {
        if (!CORE_ASSERT(!serverUrl.empty()))
        {
            return;
        }
        close();
        mPendingHello = writeMessage(json{ { "type", "host" }, { "username", playerName } });
        mSocket.open(serverUrl);
    }

    void RelayClient::join(const std::string& serverUrl, const std::string& code)
    {
        if (!CORE_ASSERT(!serverUrl.empty()) || !CORE_ASSERT(!code.empty()))
        {
            return;
        }
        close();
        mPendingHello = writeMessage(json{ { "type", "join" }, { "code", code } });
        mSocket.open(serverUrl);
    }

    void RelayClient::requestLobbyList(const std::string& serverUrl)
    {
        if (!CORE_ASSERT(!serverUrl.empty()))
        {
            return;
        }
        mListSocket.open(serverUrl);
    }

    bool RelayClient::send(const std::uint8_t* data, std::size_t size)
    {
        if (!CORE_ASSERT(data != nullptr || size == 0))
        {
            return false;
        }
        if (!mPeerConnected)
        {
            return false;
        }
        return mSocket.sendBinary(data, size);
    }

    void RelayClient::sendKeepalive()
    {
        (void)mSocket.sendText(R"({"type":"keepalive"})"); // A line that's gone says so through poll()
    }

    void RelayClient::close()
    {
        mSocket.close();
        mPendingHello.clear();
        mPeerConnected = false;
    }

    void RelayClient::poll()
    {
        SocketEvent event;
        for (int i = 0; i < MAX_EVENTS && mSocket.pollEvent(event); i++)
        {
            switch (event.type)
            {
            case SocketEventType::OPENED:
                CORE_ASSERT(!mPendingHello.empty());
                if (!mSocket.sendText(mPendingHello) && onError)
                {
                    onError("Couldn't talk to the server");
                }
                break;
            case SocketEventType::TEXT:
                handleControlMessage(event.text);
                break;
            case SocketEventType::BINARY:
                if (onMessage)
                {
                    onMessage(std::span<const std::uint8_t>(event.binary));
                }
                break;
            case SocketEventType::FAILED:
                if (onError)
                {
                    onError(event.text);
                }
                break;
            case SocketEventType::CLOSED:
                mPeerConnected = false;
                if (onDisconnected)
                {
                    onDisconnected();
                }
                break;
            }
        }

        pollLobbyList();
    }

    void RelayClient::handleControlMessage(const std::string& text)
    {
        // Anything that isn't one of these has no type, so it's ignored
        const json message = parseMessage(text);
        const std::string type = readText(message, "type");
        if (type == "code" && onLobbyCode)
        {
            onLobbyCode(readText(message, "code"));
        }
        else if (type == "guest_ready" || type == "ready")
        {
            mPeerConnected = true;
            if (onPeerConnected)
            {
                onPeerConnected();
            }
        }
        else if (type == "error" && onError)
        {
            onError(readText(message, "msg", "unknown server error"));
        }
    }

    void RelayClient::pollLobbyList()
    {
        SocketEvent event;
        for (int i = 0; i < MAX_EVENTS && mListSocket.pollEvent(event); i++)
        {
            if (event.type == SocketEventType::OPENED && !mListSocket.sendText(R"({"type":"list"})") && onError)
            {
                onError("Couldn't talk to the server");
            }
            else if (event.type == SocketEventType::TEXT)
            {
                handleLobbyList(event.text);
            }
            else if (event.type == SocketEventType::FAILED && onError)
            {
                onError(event.text);
            }
        }
    }

    void RelayClient::handleLobbyList(const std::string& text)
    {
        const json message = parseMessage(text);
        if (readText(message, "type") != "list")
        {
            return;
        }

        std::vector<LobbyInfo> lobbies;
        for (const json& lobby : readList(message, "lobbies"))
        {
            lobbies.push_back({ readText(lobby, "code"), readText(lobby, "host"), (int)readNumber(lobby, "players", 1) });
        }
        mListSocket.close();
        if (onLobbyList)
        {
            onLobbyList(lobbies);
        }
    }
}
