#include "OnlineDemo.h"

#include <cstdio>
#include <imgui.h>
#include <core/Assert.h>
#include <engine/Tools.h>

namespace
{
    constexpr std::uint8_t RESET_MESSAGE = 1;
    constexpr int MAX_EVENTS = 256; // Handled in one frame; the rest wait for the next
}

OnlineDemo::OnlineDemo(const FeatureHost& host) : mResetScene(host.resetScene)
{
    CORE_ASSERT(mResetScene != nullptr);
    CORE_ASSERT(host.relayUrl.size() < sizeof(mRelayUrl));
    std::snprintf(mRelayUrl, sizeof(mRelayUrl), "%s", host.relayUrl.c_str());
    listenToRelay();

    // Proxies drop idle WebSockets, so a waiting host pings the server
    host.callbacks.addRepeating(10.0, [this]() { mRelay.sendKeepalive(); });
}

void OnlineDemo::listenToRelay()
{
    CORE_ASSERT(mRelay.onMessage == nullptr);
    CORE_ASSERT(mRelay.onError == nullptr);
    mRelay.onLobbyCode = [this](const std::string& code)
    {
        mLobbyCode = code;
        mRelayStatus = "Hosting, waiting for a guest";
    };
    mRelay.onPeerConnected = [this]() { mRelayStatus = "Peer connected (press R to reset both scenes)"; };
    mRelay.onMessage = [this](std::span<const std::uint8_t> data)
    {
        if (!data.empty() && data[0] == RESET_MESSAGE)
        {
            handleReset();
        }
    };
    mRelay.onError = [this](const std::string& reason) { mRelayStatus = "Error: " + reason; };
    mRelay.onDisconnected = [this]()
    {
        mRelayStatus = "Disconnected";
        mLobbyCode.clear();
    };
}

void OnlineDemo::handleReset()
{
    mResetScene();
    mPeerResets++;
}

void OnlineDemo::onPlayerReset()
{
    CORE_ASSERT(mPeers.isActive() || mPeerDevices.empty());
    // So every scene restarts together
    if (mRelay.isPeerConnected() && !mRelay.send({ RESET_MESSAGE }))
    {
        mRelayStatus = "Couldn't send the reset";
    }
    for (const int device : mPeerDevices)
    {
        if (!mPeers.send(device, { RESET_MESSAGE }, net::Delivery::RELIABLE))
        {
            mPeerStatus = "Couldn't send the reset";
        }
    }
}

void OnlineDemo::onUpdate()
{
    mRelay.poll();
    pollPeers();
}

void OnlineDemo::pollPeers()
{
    CORE_ASSERT(mPeers.isActive() || mPeerDevices.empty());
    mPeers.update(engine::getTime());
    net::PeerRoom::Event event;
    for (int i = 0; i < MAX_EVENTS && mPeers.poll(event); i++)
    {
        handlePeerEvent(event);
    }
}

void OnlineDemo::handlePeerEvent(const net::PeerRoom::Event& event)
{
    CORE_ASSERT(event.device >= 0);
    switch (event.type)
    {
    case net::PeerRoom::EventType::JOINED:
        CORE_ASSERT(mPeerDevices.insert(event.device).second);
        mPeerStatus = "Connected (press R to reset every scene)";
        break;
    case net::PeerRoom::EventType::LEFT:
        mPeerDevices.erase(event.device);
        mPeerStatus = "A guest left";
        break;
    case net::PeerRoom::EventType::MESSAGE:
        if (!event.data.empty() && event.data[0] == RESET_MESSAGE)
        {
            handleReset();
        }
        break;
    case net::PeerRoom::EventType::FAILED:
        mPeerDevices.clear();
        mPeerStatus = event.reason;
        break;
    case net::PeerRoom::EventType::GUEST_FAILED:
        mPeerStatus = "Someone couldn't connect: " + event.reason;
        break;
    }
}

void OnlineDemo::onGui()
{
    drawRelay();
    drawPeers();
}

void OnlineDemo::drawRelay()
{
    CORE_ASSERT(mPeerResets >= 0);
    ImGui::Separator();
    ImGui::Text("Relay (run relay_server first)");
    ImGui::InputText("Server", mRelayUrl, sizeof(mRelayUrl));
    const bool hasUrl = mRelayUrl[0] != '\0';
    if (ImGui::Button("Host") && hasUrl)
    {
        mRelayStatus = "Connecting";
        mRelay.host(mRelayUrl, "Player");
    }
    ImGui::SameLine();
    ImGui::SetNextItemWidth(90.0f);
    ImGui::InputText("##code", mJoinCode, sizeof(mJoinCode), ImGuiInputTextFlags_CharsUppercase);
    ImGui::SameLine();
    if (ImGui::Button("Join") && hasUrl && mJoinCode[0] != '\0')
    {
        mRelayStatus = "Connecting";
        mRelay.join(mRelayUrl, mJoinCode);
    }
    if (!mLobbyCode.empty())
    {
        ImGui::Text("Lobby code: %s", mLobbyCode.c_str());
    }
    ImGui::TextWrapped("%s", mRelayStatus.c_str());
    ImGui::Text("Resets from peer: %d", mPeerResets);
}

void OnlineDemo::joinPeers()
{
    const std::string code = net::PeerRoom::normalizeCode(mPeerCode);
    if (code.size() != (std::size_t)net::PeerRoom::CODE_LENGTH)
    {
        mPeerStatus = "A code has 6 letters and numbers";
        return;
    }
    mPeerDevices.clear();
    mPeers.join(code);
    mPeerStatus = "Looking for the host";
}

void OnlineDemo::drawPeers()
{
    CORE_ASSERT(mPeers.isActive() || mPeerDevices.empty());
    ImGui::Separator();
    ImGui::Text("Online lobby (no server needed)");
    ImGui::PushID("peers");
    if (ImGui::Button("Host"))
    {
        mPeerDevices.clear();
        mPeers.host();
        mPeerStatus = "Hosting, share the code";
    }
    ImGui::SameLine();
    ImGui::SetNextItemWidth(90.0f);
    ImGui::InputText("##code", mPeerCode, sizeof(mPeerCode), ImGuiInputTextFlags_CharsUppercase);
    ImGui::SameLine();
    if (ImGui::Button("Join"))
    {
        joinPeers();
    }
    if (mPeers.isActive())
    {
        ImGui::SameLine();
        if (ImGui::Button("Leave"))
        {
            mPeerDevices.clear();
            mPeers.close();
            mPeerStatus = "Not connected";
        }
    }
    if (mPeers.isActive() && mPeers.isHost())
    {
        ImGui::Text("Code: %s  Guests: %d  Relays: %d of %d", mPeers.getCode().c_str(), (int)mPeerDevices.size(), mPeers.getRelaysUp(),
                    mPeers.getRelayCount());
    }
    ImGui::TextWrapped("%s%s", mPeerStatus.c_str(), mPeers.isRelayed() ? " (through a relay)" : "");
    ImGui::PopID();
}
