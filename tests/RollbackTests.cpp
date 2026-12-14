#include <doctest/doctest.h>

#include <algorithm>
#include <cstdint>
#include <cstdlib>
#include <memory>
#include <random>
#include <vector>

#include <net/RollbackLink.h>
#include <net/RollbackSession.h>
#include <net/Serialize.h>
#include <net/StateVisitor.h>

namespace
{
    // The smallest game rollback can run: everyone runs about, and presses add up
    struct TagGame
    {
        struct Input
        {
            int move = 0; // -1, 0 or 1
            bool held = false;
            bool pressed = false;

            bool operator==(const Input&) const = default;
            Input repeated() const { return { move, held, false }; }

            template<net::IsStream Stream>
            bool serialize(Stream& stream)
            {
                return net::serializeInt(stream, move, -1, 1) && net::serializeBool(stream, held) && net::serializeBool(stream, pressed);
            }
        };

        std::vector<std::uint32_t> state;

        explicit TagGame(int players) : state((std::size_t)players * 2, 1u) {}

        void tick(const std::vector<Input>& inputs)
        {
            for (std::size_t player = 0; player < inputs.size(); ++player)
            {
                state[player * 2] = state[player * 2] * 31u + (std::uint32_t)(inputs[player].move + 1) + (inputs[player].held ? 7u : 0u);
                state[player * 2 + 1] += inputs[player].pressed ? 1u : 0u;
            }
        }

        template<typename Visitor>
        void visitState(Visitor& v)
        {
            v.list(state);
        }

        std::uint32_t checksum() const { return net::checksumState(*this); }
        std::vector<std::uint8_t> saveState() const { return net::saveState(*this); }
        bool loadState(const std::vector<std::uint8_t>& bytes) { return net::loadState(*this, bytes); }
    };

    using Session = net::RollbackSession<TagGame>;
    using Link = net::RollbackLink<TagGame>;

    // Each player mashes a different pattern, so there is plenty for predictions to get wrong
    TagGame::Input scripted(int frame, int player)
    {
        unsigned seed = (unsigned)(frame / 5) * 2654435761u + (unsigned)player * 40503u;
        seed ^= seed >> 13;
        const bool held = (seed >> 4) % 2 == 0;
        return { (int)(seed % 3) - 1, held, held && frame % 5 == 0 };
    }

    // One direction of a connection: packets arrive late, out of order, or not at all
    struct Wire
    {
        struct Packet
        {
            std::uint32_t arrive = 0;
            int to = 0;
            std::vector<std::uint8_t> bytes;
        };

        std::uint32_t latencyMs = 0;
        std::uint32_t jitterMs = 0;
        int lossPercent = 0;
        std::mt19937 random;
        std::vector<Packet> inFlight;

        void send(int to, std::vector<std::uint8_t> bytes, std::uint32_t now)
        {
            if ((int)(random() % 100) < lossPercent)
            {
                return;
            }
            const std::uint32_t jitter = jitterMs > 0 ? (std::uint32_t)random() % jitterMs : 0;
            inFlight.push_back({ now + latencyMs + jitter, to, std::move(bytes) });
        }

        std::vector<Packet> receive(std::uint32_t now)
        {
            std::vector<Packet> arrived;
            std::vector<Packet> waiting;
            for (Packet& packet : inFlight)
            {
                (packet.arrive <= now ? arrived : waiting).push_back(std::move(packet));
            }
            inFlight = std::move(waiting);
            return arrived;
        }
    };

    struct Machine
    {
        std::unique_ptr<Session> pSession;
        std::unique_ptr<Link> pLink;
        Wire out;
        int snapshotsWanted = 0;
    };

    struct Match
    {
        std::vector<Machine> machines; // 0 is the host
        std::uint32_t nowMs = 0;

        Match(int players, const std::vector<std::vector<int>>& locals, std::uint32_t latencyMs, std::uint32_t jitterMs, int lossPercent)
        {
            machines.resize(locals.size());
            for (std::size_t index = 0; index < locals.size(); ++index)
            {
                Session::Config config;
                config.players = players;
                config.local = locals[index];
                config.host = index == 0;
                Machine& machine = machines[index];
                machine.pSession = std::make_unique<Session>(TagGame(players), config);
                machine.pLink = std::make_unique<Link>(*machine.pSession, 62.5);
                machine.out.latencyMs = latencyMs;
                machine.out.jitterMs = jitterMs;
                machine.out.lossPercent = lossPercent;
                machine.out.random.seed(11 + (unsigned)index);
            }
            for (std::size_t guest = 1; guest < locals.size(); ++guest)
            {
                machines[0].pLink->addGuest(locals[guest]);
            }
        }

        static void tick(Machine& machine, int ticks)
        {
            Session& session = *machine.pSession;
            for (int i = 0; i < ticks && session.canAdvance(); ++i)
            {
                std::vector<TagGame::Input> inputs;
                for (int player : session.getConfig().local)
                {
                    inputs.push_back(scripted(session.getLocalEnd(), player));
                }
                session.setLocalInputs(inputs);
                session.advance();
            }
        }

        void run(int frames)
        {
            for (int i = 0; i < frames; ++i)
            {
                nowMs += 16;
                Machine& host = machines[0];
                for (std::size_t guest = 1; guest < machines.size(); ++guest)
                {
                    for (const Wire::Packet& packet : machines[guest].out.receive(nowMs))
                    {
                        CHECK(host.pLink->readGuestPacket((int)guest, packet.bytes.data(), packet.bytes.size(), nowMs));
                    }
                }
                tick(host, 1);
                for (std::size_t guest = 1; guest < machines.size(); ++guest)
                {
                    host.out.send((int)guest, host.pLink->makeHostPacket((int)guest, nowMs), nowMs);
                }
                for (const Wire::Packet& packet : host.out.receive(nowMs))
                {
                    Machine& guest = machines[(std::size_t)packet.to];
                    CHECK(guest.pLink->readHostPacket(packet.bytes.data(), packet.bytes.size(), nowMs));
                    guest.snapshotsWanted += guest.pLink->takeSnapshotWanted() ? 1 : 0;
                }
                for (std::size_t guest = 1; guest < machines.size(); ++guest)
                {
                    Machine& machine = machines[guest];
                    tick(machine, machine.pLink->ticksThisFrame(nowMs));
                    machine.out.send(0, machine.pLink->makeGuestPacket(nowMs), nowMs);
                }
            }
        }
    };

    // Every checksum both copies took from a frame on must agree; returns how many there were
    int compareChecksums(const Session& host, const Session& guest, int from = 0)
    {
        int compared = 0;
        for (int frame = (from + Session::CHECK_EVERY - 1) / Session::CHECK_EVERY * Session::CHECK_EVERY;
             frame <= std::min(host.getLatestCheckedFrame(), guest.getLatestCheckedFrame()); frame += Session::CHECK_EVERY)
        {
            std::uint32_t a = 0;
            std::uint32_t b = 0;
            if (host.getChecksum(frame, a) && guest.getChecksum(frame, b))
            {
                INFO("frame " << frame);
                CHECK(a == b);
                ++compared;
            }
        }
        return compared;
    }
}

TEST_CASE("Online copies of a match stay identical over a slow, lossy connection")
{
    Match match(2, { { 0 }, { 1 } }, 60, 30, 15);
    match.run(1500);
    const Session& host = *match.machines[0].pSession;
    const Session& guest = *match.machines[1].pSession;
    CHECK(host.getFrame() > 1400);
    CHECK(std::abs(host.getFrame() - guest.getFrame()) < 10);
    CHECK(guest.getRollbackFrames() > 0);
    CHECK(compareChecksums(host, guest) > 30);
    CHECK(match.machines[1].snapshotsWanted == 0);
    CHECK(match.machines[0].pLink->getPingMs(1) > 80.0f);
}

TEST_CASE("Four players on three devices stay in step, two of them on the host")
{
    Match match(4, { { 0, 2 }, { 1 }, { 3 } }, 40, 20, 10);
    match.run(1200);
    for (std::size_t guest = 1; guest < 3; ++guest)
    {
        INFO("guest " << guest);
        CHECK(compareChecksums(*match.machines[0].pSession, *match.machines[guest].pSession) > 20);
        CHECK(match.machines[guest].snapshotsWanted == 0);
    }
}

TEST_CASE("A guest that can't hear the host waits instead of guessing forever, then catches up")
{
    Match match(2, { { 0 }, { 1 } }, 30, 0, 0);
    match.run(200);
    match.machines[0].out.lossPercent = 100;
    match.run(120);
    const Session& guest = *match.machines[1].pSession;
    CHECK(guest.getFrame() - guest.getConfirmedEnd() <= guest.getConfig().maxRollback);
    match.machines[0].out.lossPercent = 0;
    match.run(300);
    CHECK(std::abs(match.machines[0].pSession->getFrame() - guest.getFrame()) < 10);
    CHECK(compareChecksums(*match.machines[0].pSession, guest) > 10);
}

TEST_CASE("A guest whose copy drifted asks for a snapshot and matches again after loading it")
{
    Match match(2, { { 0 }, { 1 } }, 30, 0, 0);
    match.run(200);
    Session& host = *match.machines[0].pSession;
    Session& guest = *match.machines[1].pSession;
    guest.getGame().state[0] ^= 1u;
    match.run(120);
    REQUIRE(match.machines[1].snapshotsWanted >= 1);

    int frame = 0;
    const std::vector<std::uint8_t> snapshot = host.makeSnapshot(frame);
    REQUIRE_FALSE(snapshot.empty());
    REQUIRE(guest.loadSnapshot(frame, snapshot));
    match.run(200);
    CHECK(compareChecksums(host, guest, frame + Session::CHECK_EVERY) > 2);
}

TEST_CASE("Damaged match packets are turned away without changing anything")
{
    Match match(2, { { 0 }, { 1 } }, 0, 0, 0);
    match.run(50);
    Machine& host = match.machines[0];
    const std::vector<std::uint8_t> packet = match.machines[1].pLink->makeGuestPacket(match.nowMs);
    const int received = host.pSession->getReceivedEnd(1);
    for (std::size_t size = 0; size < packet.size(); ++size)
    {
        CHECK_FALSE(host.pLink->readGuestPacket(1, packet.data(), size, match.nowMs));
    }
    CHECK_FALSE(match.machines[1].pLink->readHostPacket(packet.data(), packet.size(), match.nowMs));
    CHECK(host.pSession->getReceivedEnd(1) == received);
}

namespace
{
    struct Bullet
    {
        float x = 0.0f;
        bool live = false;
    };

    struct Duel
    {
        int health = 100;
        double clock = 0.0;
        std::vector<Bullet> bullets;

        template<typename Visitor>
        void visitState(Visitor& v)
        {
            v.value(health);
            v.value(clock);
            v.list(bullets, [&v](Bullet& bullet)
            {
                v.value(bullet.x);
                v.value(bullet.live);
            });
        }
    };
}

TEST_CASE("One list of a game's state saves it, loads it and checksums it")
{
    const Duel game{ 42, 1.5, { { 3.0f, true }, { -2.0f, false } } };
    const std::vector<std::uint8_t> bytes = net::saveState(game);

    Duel loaded;
    REQUIRE(net::loadState(loaded, bytes));
    CHECK(loaded.health == 42);
    CHECK(loaded.clock == 1.5);
    REQUIRE(loaded.bullets.size() == 2);
    CHECK(loaded.bullets[0].live);
    CHECK(loaded.bullets[1].x == -2.0f);
    CHECK(net::checksumState(loaded) == net::checksumState(game));

    loaded.bullets[1].live = true;
    CHECK(net::checksumState(loaded) != net::checksumState(game));
}

TEST_CASE("Damaged saves are turned down")
{
    const Duel game{ 42, 1.5, { { 3.0f, true } } };
    std::vector<std::uint8_t> bytes = net::saveState(game);
    Duel loaded;

    std::vector<std::uint8_t> cut(bytes.begin(), bytes.end() - 1);
    CHECK_FALSE(net::loadState(loaded, cut));
    std::vector<std::uint8_t> longer = bytes;
    longer.push_back(0);
    CHECK_FALSE(net::loadState(loaded, longer));

    // A huge count where the list's length is
    std::vector<std::uint8_t> greedy = bytes;
    std::fill_n(greedy.begin() + sizeof(int) + sizeof(double), 4, (std::uint8_t)0xFF);
    CHECK_FALSE(net::loadState(loaded, greedy));
    CHECK(loaded.bullets.empty());
}
