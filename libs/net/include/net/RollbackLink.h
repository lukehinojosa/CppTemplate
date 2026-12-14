#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <vector>

#include "RollbackSession.h"

namespace net
{
    // The input packets of an online match, one each way per step. Each repeats everything not yet acknowledged, so a
    // lost one costs nothing, and carries what a guest needs to stay level with the host. Send them unreliably.
    template<RollbackGame Game>
    class RollbackLink
    {
    public:
        static constexpr int MAX_FRAMES_PER_PACKET = 40;
        static constexpr int MAX_FRAME = 1 << 30;
        static constexpr float MAX_CATCH_UP_MS = 1000.0f;
        static constexpr std::uint8_t GUEST_PACKET = 1;
        static constexpr std::uint8_t HOST_PACKET = 2;

        // stepHz is the rate the game steps at, to tell where the host should be by now
        RollbackLink(RollbackSession<Game>& session, double stepHz) : mSession(session), mPeers(1), mStepHz(stepHz) {}

        // Guest
        std::vector<std::uint8_t> makeGuestPacket(std::uint32_t nowMs);
        bool readHostPacket(const std::uint8_t* pData, std::size_t size, std::uint32_t nowMs);
        int ticksThisFrame(std::uint32_t nowMs) const; // 0 to wait for the host, 1, or 2 to catch up
        bool takeSnapshotWanted(); // True once when a checksum from the host didn't match ours
        float getPingMs() const { return getPingMs(0); }

        // Host: each guest and the players it controls; guests are numbered from 1
        int addGuest(const std::vector<int>& players);
        std::vector<std::uint8_t> makeHostPacket(int guest, std::uint32_t nowMs);
        bool readGuestPacket(int guest, const std::uint8_t* pData, std::size_t size, std::uint32_t nowMs);
        float getPingMs(int guest) const;

        // When a packet last came in, for timeouts (a guest's index 0 is the host)
        std::uint32_t getLastHeardMs(int guest = 0) const;
        bool hasHeard(int guest = 0) const;

    private:
        using Input = typename Game::Input;
        using FrameInputs = typename RollbackSession<Game>::FrameInputs;

        struct Peer
        {
            std::vector<int> players;
            int ack = 0; // The first frame they're missing from us
            std::uint32_t theirStamp = 0; // Their latest time stamp, and when it came, to echo back
            std::uint32_t theirStampAt = 0;
            bool heard = false;
            std::uint32_t lastHeardMs = 0;
            float pingMs = 0.0f;
        };

        void notePing(Peer& peer, std::uint32_t echo, std::uint16_t held, std::uint32_t nowMs);

        RollbackSession<Game>& mSession;
        std::vector<Peer> mPeers; // A guest's first is the host; the host's first is unused
        double mStepHz;
        int mHostFrame = 0;
        std::uint32_t mHostFrameAt = 0;
        bool mSnapshotWanted = false;
        int mSnapshotAskedFrame = -1000;
    };

    template<RollbackGame Game>
    void RollbackLink<Game>::notePing(Peer& peer, std::uint32_t echo, std::uint16_t held, std::uint32_t nowMs)
    {
        if (echo == 0)
        {
            return;
        }
        float sample = (float)(std::uint32_t)(nowMs - echo) - (float)held; // Minus how long they sat on our stamp
        sample = std::max(0.0f, std::min(sample, 5000.0f));
        peer.pingMs = peer.pingMs <= 0.0f ? sample : peer.pingMs * 0.85f + sample * 0.15f;
    }

    template<RollbackGame Game>
    std::vector<std::uint8_t> RollbackLink<Game>::makeGuestPacket(std::uint32_t nowMs)
    {
        Peer& host = mPeers[0];
        const auto& local = mSession.getConfig().local;
        int end = mSession.getLocalEnd();
        int first = std::clamp(host.ack, std::max(0, end - RollbackSession<Game>::INPUT_RING / 2), end);
        int count = std::min(MAX_FRAMES_PER_PACKET, end - first);

        BitWriter out;
        out.writeBits(GUEST_PACKET, 8);
        out.writeBits((std::uint32_t)mSession.getConfirmedEnd(), 32);
        out.writeBits((std::uint32_t)first, 32);
        out.writeBits((std::uint8_t)count, 8);
        out.writeBits((std::uint8_t)local.size(), 8);
        for (int frame = first; frame < first + count; ++frame)
        {
            for (int index = 0; index < (int)local.size(); ++index)
            {
                mSession.getLocalInput(index, frame).serialize(out);
            }
        }
        out.writeBits(std::max(1u, nowMs), 32);
        out.writeBits(host.theirStamp, 32);
        out.writeBits((std::uint16_t)std::min<std::uint32_t>(65535, host.heard ? nowMs - host.theirStampAt : 0), 16);
        out.flush();
        return out.buffer();
    }

    template<RollbackGame Game>
    bool RollbackLink<Game>::readHostPacket(const std::uint8_t* pData, std::size_t size, std::uint32_t nowMs)
    {
        Peer& host = mPeers[0];
        BitReader in(pData, size);
        if (in.readBits(8) != HOST_PACKET)
        {
            return false;
        }
        int hostFrame = (int)in.readBits(32);
        int ack = (int)in.readBits(32);
        int first = (int)in.readBits(32);
        int count = (int)in.readBits(8);
        int players = (int)in.readBits(8);
        if (players != mSession.getConfig().players)
        {
            return false;
        }
        std::vector<FrameInputs> frames((std::size_t)count);
        for (auto& frame : frames)
        {
            for (int player = 0; player < players; ++player)
            {
                if (!frame[player].serialize(in))
                {
                    return false;
                }
            }
        }
        int checkFrame = (int)in.readBits(32);
        std::uint32_t checksum = in.readBits(32);
        std::uint32_t stamp = in.readBits(32);
        std::uint32_t echo = in.readBits(32);
        std::uint16_t held = (std::uint16_t)in.readBits(16);
        if (in.hasOverflowed() || first < 0 || first > MAX_FRAME)
        {
            return false;
        }

        host.heard = true;
        host.lastHeardMs = nowMs;
        host.ack = std::max(host.ack, ack);
        if (hostFrame >= mHostFrame)
        {
            mHostFrame = hostFrame;
            mHostFrameAt = nowMs;
        }
        if (stamp != 0)
        {
            host.theirStamp = stamp;
            host.theirStampAt = nowMs;
        }
        notePing(host, echo, held, nowMs);
        mSession.receiveConfirmed(first, frames);

        std::uint32_t ours = 0;
        if (checkFrame != -1 && mSession.getChecksum(checkFrame, ours) && ours != checksum && checkFrame > mSnapshotAskedFrame)
        {
            mSnapshotWanted = true;
            mSnapshotAskedFrame = mSession.getFrame(); // Don't ask again until the snapshot has had time to land
        }
        return true;
    }

    template<RollbackGame Game>
    int RollbackLink<Game>::ticksThisFrame(std::uint32_t nowMs) const
    {
        if (!mPeers[0].heard)
        {
            return mSession.canAdvance() ? 1 : 0;
        }
        // Where the host should be by now: its last frame count, plus the time since, plus half a round trip
        float elapsed = (float)(std::uint32_t)(nowMs - mHostFrameAt) + mPeers[0].pingMs / 2.0f;
        float estimate = (float)mHostFrame + std::min(elapsed, MAX_CATCH_UP_MS) * (float)(mStepHz / 1000.0);
        float drift = (float)mSession.getFrame() - estimate;
        bool frozen = mSession.isFrozen();
        int ticks = 1;
        if (drift > 1.5f && (frozen || drift > 4.0f))
        {
            ticks = 0;
        }
        else if (drift < -1.5f && (frozen || drift < -4.0f))
        {
            ticks = 2;
        }
        return mSession.canAdvance() ? ticks : 0;
    }

    template<RollbackGame Game>
    bool RollbackLink<Game>::takeSnapshotWanted()
    {
        bool wanted = mSnapshotWanted;
        mSnapshotWanted = false;
        return wanted;
    }

    template<RollbackGame Game>
    int RollbackLink<Game>::addGuest(const std::vector<int>& players)
    {
        Peer peer;
        peer.players = players;
        peer.ack = mSession.getConfig().inputDelay;
        mPeers.push_back(peer);
        return (int)mPeers.size() - 1;
    }

    template<RollbackGame Game>
    std::vector<std::uint8_t> RollbackLink<Game>::makeHostPacket(int guest, std::uint32_t nowMs)
    {
        if (guest < 1 || guest >= (int)mPeers.size())
        {
            return {};
        }
        Peer& peer = mPeers[guest];
        int end = mSession.getConfirmedEnd();
        int first = std::clamp(peer.ack, std::max(0, end - RollbackSession<Game>::INPUT_RING / 2), end);
        int count = std::min(MAX_FRAMES_PER_PACKET, end - first);
        int ack = MAX_FRAME;
        for (int player : peer.players)
        {
            ack = std::min(ack, mSession.getReceivedEnd(player));
        }
        int players = mSession.getConfig().players;
        int checkFrame = mSession.getLatestCheckedFrame();
        std::uint32_t checksum = 0;
        if (!mSession.getChecksum(checkFrame, checksum))
        {
            checkFrame = -1;
        }

        BitWriter out;
        out.writeBits(HOST_PACKET, 8);
        out.writeBits((std::uint32_t)mSession.getFrame(), 32);
        out.writeBits((std::uint32_t)(peer.players.empty() ? 0 : ack), 32);
        out.writeBits((std::uint32_t)first, 32);
        out.writeBits((std::uint8_t)count, 8);
        out.writeBits((std::uint8_t)players, 8);
        for (int frame = first; frame < first + count; ++frame)
        {
            FrameInputs inputs = mSession.getConfirmedInputs(frame);
            for (int player = 0; player < players; ++player)
            {
                inputs[player].serialize(out);
            }
        }
        out.writeBits((std::uint32_t)checkFrame, 32);
        out.writeBits(checksum, 32);
        out.writeBits(std::max(1u, nowMs), 32);
        out.writeBits(peer.theirStamp, 32);
        out.writeBits((std::uint16_t)std::min<std::uint32_t>(65535, peer.heard ? nowMs - peer.theirStampAt : 0), 16);
        out.flush();
        return out.buffer();
    }

    template<RollbackGame Game>
    bool RollbackLink<Game>::readGuestPacket(int guest, const std::uint8_t* pData, std::size_t size, std::uint32_t nowMs)
    {
        if (guest < 1 || guest >= (int)mPeers.size())
        {
            return false;
        }
        Peer& peer = mPeers[guest];
        BitReader in(pData, size);
        if (in.readBits(8) != GUEST_PACKET)
        {
            return false;
        }
        int ack = (int)in.readBits(32);
        int first = (int)in.readBits(32);
        int count = (int)in.readBits(8);
        int locals = (int)in.readBits(8);
        if (locals != (int)peer.players.size())
        {
            return false;
        }
        std::vector<std::vector<Input>> inputs((std::size_t)locals, std::vector<Input>((std::size_t)count));
        for (int frame = 0; frame < count; ++frame)
        {
            for (int index = 0; index < locals; ++index)
            {
                if (!inputs[index][frame].serialize(in))
                {
                    return false;
                }
            }
        }
        std::uint32_t stamp = in.readBits(32);
        std::uint32_t echo = in.readBits(32);
        std::uint16_t held = (std::uint16_t)in.readBits(16);
        if (in.hasOverflowed() || first < 0 || first > MAX_FRAME)
        {
            return false;
        }
        peer.heard = true;
        peer.lastHeardMs = nowMs;
        peer.ack = std::max(peer.ack, ack);
        if (stamp != 0)
        {
            peer.theirStamp = stamp;
            peer.theirStampAt = nowMs;
        }
        notePing(peer, echo, held, nowMs);
        for (int index = 0; index < locals; ++index)
        {
            mSession.receivePlayerInputs(peer.players[index], first, inputs[index]);
        }
        return true;
    }

    template<RollbackGame Game>
    float RollbackLink<Game>::getPingMs(int guest) const
    {
        return guest >= 0 && guest < (int)mPeers.size() ? mPeers[guest].pingMs : 0.0f;
    }

    template<RollbackGame Game>
    std::uint32_t RollbackLink<Game>::getLastHeardMs(int guest) const
    {
        return guest >= 0 && guest < (int)mPeers.size() ? mPeers[guest].lastHeardMs : 0;
    }

    template<RollbackGame Game>
    bool RollbackLink<Game>::hasHeard(int guest) const
    {
        return guest >= 0 && guest < (int)mPeers.size() && mPeers[guest].heard;
    }
}
