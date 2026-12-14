#include "LoopbackDemo.h"

#include <cstring>
#include <imgui.h>
#include <core/Assert.h>
#include <engine/Tools.h>
#include <net/Serialize.h>

namespace
{
    constexpr net::MessageType PING = 1;
    constexpr net::MessageType PONG = 2;
    constexpr int MAX_PER_FRAME = 256; // Messages read in one frame; the rest wait for the next
    constexpr std::size_t CHAT_LINES = 6;

    struct PingMessage
    {
        std::uint32_t sequence = 0;
        float sentAt = 0.0f;
    };

    template <net::IsStream Stream> [[nodiscard]] bool serializePing(Stream& stream, PingMessage& message)
    {
        bool ok = net::serializeInt(stream, message.sequence, 0, 0xFFFFFFFFll);
        ok = ok && net::serializeRawFloat(stream, message.sentAt);
        return ok;
    }

    std::vector<std::uint8_t> makePing(net::MessageType type, PingMessage ping)
    {
        return net::makePacket(type, [&ping](net::BitWriter& writer)
        {
            const bool isWritten = serializePing(writer, ping);
            CORE_ASSERT(isWritten);
        });
    }

    void sendHere(net::UdpSocket& from, const net::UdpSocket& to, const std::vector<std::uint8_t>& packet)
    {
        if (!from.sendTo(net::Address{ "127.0.0.1", to.getLocalPort() }, packet.data(), packet.size()))
        {
            engine::logWarning("UDP loopback: couldn't send");
        }
    }
}

LoopbackDemo::LoopbackDemo(const FeatureHost& host) : mTitle(host.title)
{
    CORE_ASSERT(!mServer.isOpen());
    CORE_ASSERT(!mClient.isOpen());
    if (!mServer.open() || !mClient.open())
    {
        engine::logWarning("UDP loopback: could not open sockets");
        return;
    }

    CORE_ASSERT(mServer.getLocalPort() != mClient.getLocalPort());

    // The server echoes every ping back as a pong
    mServerDispatcher.setHandler(PING, [this](net::BitReader& reader) { answerPing(reader); });
    mClientDispatcher.setHandler(PONG, [this](net::BitReader& reader)
    {
        PingMessage pong;
        if (serializePing(reader, pong))
        {
            mPongsReceived++;
            mLastRoundTripMS = (engine::getTime() - pong.sentAt) * 1000.0;
        }
    });
    host.callbacks.addRepeating(0.5, [this]() { sendPing(); });

    if (!mTcpListener.open() || !mTcpClient.connect(net::Address{ "127.0.0.1", mTcpListener.getLocalPort() }))
    {
        engine::logWarning("TCP loopback: could not connect");
    }
}

void LoopbackDemo::answerPing(net::BitReader& reader)
{
    PingMessage ping;
    if (serializePing(reader, ping))
    {
        sendHere(mServer, mClient, makePing(PONG, ping));
    }
}

void LoopbackDemo::sendPing()
{
    sendHere(mClient, mServer, makePing(PING, PingMessage{ mPingsSent, (float)engine::getTime() }));
    mPingsSent++;
}

void LoopbackDemo::pollChat()
{
    if (mpTcpServerSide == nullptr)
    {
        mpTcpServerSide = mTcpListener.accept();
    }
    for (int i = 0; i < MAX_PER_FRAME && mpTcpServerSide != nullptr; i++)
    {
        const std::optional<std::vector<std::uint8_t>> message = mpTcpServerSide->receive();
        if (!message)
        {
            break;
        }
        // The server side answers every chat line, standing in for a real chat server
        const std::string reply = "[Server]: got \"" + std::string(message->begin(), message->end()) + "\"";
        if (!mpTcpServerSide->send((const std::uint8_t*)reply.data(), reply.size()))
        {
            engine::logWarning("TCP loopback: couldn't answer");
        }
    }

    for (int i = 0; i < MAX_PER_FRAME; i++)
    {
        const std::optional<std::vector<std::uint8_t>> message = mTcpClient.receive();
        if (!message)
        {
            break;
        }
        mChatLog.emplace_back(message->begin(), message->end());
        if (mChatLog.size() > CHAT_LINES)
        {
            mChatLog.erase(mChatLog.begin());
        }
    }
    CORE_ASSERT(mChatLog.size() <= CHAT_LINES);
}

void LoopbackDemo::pollPings(net::UdpSocket& socket, const net::PacketDispatcher& dispatcher)
{
    if (!socket.isOpen())
    {
        return;
    }
    std::uint8_t buffer[1500];
    net::Address from;
    for (int i = 0; i < MAX_PER_FRAME; i++)
    {
        const std::optional<std::size_t> size = socket.receive(from, buffer, sizeof(buffer));
        if (!size)
        {
            return;
        }
        CORE_ASSERT(*size <= sizeof(buffer));
        if (!dispatcher.dispatch(buffer, *size))
        {
            engine::logWarning("UDP loopback: skipped a packet we don't know");
        }
    }
}

void LoopbackDemo::onUpdate()
{
    pollChat();
    mDiscovery.poll();
    pollPings(mServer, mServerDispatcher);
    pollPings(mClient, mClientDispatcher);
}

void LoopbackDemo::sendChat()
{
    CORE_ASSERT(std::strlen(mChatInput) < sizeof(mChatInput));
    if (mChatInput[0] == '\0')
    {
        return;
    }
    if (mTcpClient.send((const std::uint8_t*)mChatInput, std::strlen(mChatInput)))
    {
        mChatInput[0] = '\0';
    }
}

void LoopbackDemo::onGui()
{
    CORE_ASSERT(mChatLog.size() <= CHAT_LINES);
    CORE_ASSERT(mPongsReceived <= mPingsSent);
    ImGui::Separator();
    ImGui::Text("UDP loopback on port %u", (unsigned int)mServer.getLocalPort());
    ImGui::Text("Pings %u, pongs %u, last RTT %.2f ms", mPingsSent, mPongsReceived, mLastRoundTripMS);
    ImGui::Separator();
    ImGui::Text("TCP loopback chat: %s", mTcpClient.isConnected() ? "connected" : "disconnected");
    const bool isEntered = ImGui::InputText("##chat", mChatInput, sizeof(mChatInput), ImGuiInputTextFlags_EnterReturnsTrue);
    ImGui::SameLine();
    const bool isClicked = ImGui::Button("Send");
    if (isEntered || isClicked)
    {
        sendChat();
    }
    for (const std::string& line : mChatLog)
    {
        ImGui::TextUnformatted(line.c_str());
    }
    drawLan();
}

void LoopbackDemo::drawLan()
{
    CORE_ASSERT(mDiscovery.getServers().size() <= net::LanDiscovery::kMaxServers);
    CORE_ASSERT(!mHostOnLan || mDiscovery.isHosting());
    ImGui::Separator();
    if (ImGui::Checkbox("Host on LAN", &mHostOnLan))
    {
        if (mHostOnLan)
        {
            mHostOnLan = mDiscovery.host(mTitle + " tcp=" + std::to_string(mTcpListener.getLocalPort()));
        }
        else
        {
            mDiscovery.stopHosting();
        }
    }
    ImGui::SameLine();
    if (ImGui::Button("Search LAN"))
    {
        mDiscovery.clearServers();
        if (!mDiscovery.search())
        {
            engine::logWarning("LAN: couldn't search");
        }
    }
    for (const net::LanServer& server : mDiscovery.getServers())
    {
        ImGui::Text("%s:%u  %s", server.address.host.c_str(), (unsigned int)server.address.port, server.info.c_str());
    }
}
