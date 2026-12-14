#pragma once

#include <cstdint>
#include <memory>
#include <string>
#include <vector>
#include <net/LanDiscovery.h>
#include <net/Packet.h>
#include <net/TcpSocket.h>
#include <net/UdpSocket.h>

#include "Feature.h"

// Sockets talking to themselves on this machine: UDP pings, a TCP chat, and finding games on the local network
class LoopbackDemo : public Feature
{
public:
    explicit LoopbackDemo(const FeatureHost& host);
    void onUpdate() override;
    void onGui() override;

private:
    void answerPing(net::BitReader& reader);
    void sendPing();
    void pollChat();
    void pollPings(net::UdpSocket& socket, const net::PacketDispatcher& dispatcher);
    void sendChat();
    void drawLan();

    std::string mTitle;
    net::UdpSocket mServer;
    net::UdpSocket mClient;
    net::PacketDispatcher mServerDispatcher;
    net::PacketDispatcher mClientDispatcher;
    std::uint32_t mPingsSent = 0;
    std::uint32_t mPongsReceived = 0;
    double mLastRoundTripMS = 0.0;

    net::TcpListener mTcpListener;
    std::unique_ptr<net::TcpConnection> mpTcpServerSide;
    net::TcpConnection mTcpClient;
    char mChatInput[128] = "";
    std::vector<std::string> mChatLog;

    net::LanDiscovery mDiscovery;
    bool mHostOnLan = false;
};
