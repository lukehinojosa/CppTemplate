#pragma once

#include <functional>
#include <set>
#include <string>
#include <net/PeerRoom.h>
#include <net/RelayClient.h>

#include "Feature.h"

// Two ways for players to find each other online, both sharing the reset button: a lobby on our own relay server, and
// one that needs no server
class OnlineDemo : public Feature
{
public:
    explicit OnlineDemo(const FeatureHost& host);
    void onUpdate() override;
    void onGui() override;
    void onPlayerReset() override;

private:
    void listenToRelay();
    void pollPeers();
    void handlePeerEvent(const net::PeerRoom::Event& event);
    void handleReset();
    void drawRelay();
    void drawPeers();
    void joinPeers();

    std::function<void()> mResetScene;
    int mPeerResets = 0;

    net::RelayClient mRelay;
    char mRelayUrl[128] = "";
    char mJoinCode[16] = "";
    std::string mRelayStatus = "Not connected";
    std::string mLobbyCode;

    net::PeerRoom mPeers{ "cpptemplate-sandbox" };
    std::set<int> mPeerDevices;
    char mPeerCode[16] = "";
    std::string mPeerStatus = "Not connected";
};
