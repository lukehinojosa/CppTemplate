#include "ControlChannel.h"

#include <array>
#include <utility>

#include <asio.hpp>
#include <enet/enet.h>

#include "core/Assert.h"

namespace moonlight
{
    namespace
    {
        constexpr std::size_t MOST_GUESTS = 4; // Those who may not come are sent away again
        constexpr int MOST_EVENTS = 256; // At once
        constexpr std::size_t HEAD_SIZE = 4; // Of a kind and a size
        constexpr std::size_t NUMBER_SIZE = 4;
        constexpr std::size_t MOST_MESSAGES = 4096;
        constexpr std::uint16_t ENCRYPTED = 0x0001;

        // Which begins once for the whole program
        struct Library
        {
            Library() : isReady(enet_initialize() == 0) {}
            ~Library()
            {
                if (isReady)
                {
                    enet_deinitialize();
                }
            }
            Library(const Library&) = delete;
            Library& operator=(const Library&) = delete;

            bool isReady;
        };

        struct HostClose
        {
            void operator()(ENetHost* pHost) const { enet_host_destroy(pHost); }
        };

        struct PacketClose
        {
            void operator()(ENetPacket* pPacket) const { enet_packet_destroy(pPacket); }
        };

        std::uint16_t readShort(ByteView bytes, std::size_t at)
        {
            CORE_ASSERT(at + 2 <= bytes.size());
            return (std::uint16_t)(bytes[at] | bytes[at + 1] << 8);
        }

        void addShort(Bytes& bytes, std::size_t number)
        {
            CORE_ASSERT(number <= 0xFFFF);
            bytes.push_back((std::uint8_t)number);
            bytes.push_back((std::uint8_t)(number >> 8));
        }

        std::string readAddress(const ENetAddress& address)
        {
            asio::ip::udp::endpoint place;
            const std::size_t size = std::min((std::size_t)address.addressLength, place.capacity());
            std::memcpy(place.data(), &address.address, size);
            return address.address.ss_family == AF_INET ? place.address().to_string() : std::string();
        }

        // Only the lowest byte of the number counts, as Moonlight has it
        std::array<std::uint8_t, SEAL_SIZE> makeNumber(std::uint8_t lowest)
        {
            return { lowest };
        }
    }

    struct ControlChannel::Impl
    {
        std::unique_ptr<ENetHost, HostClose> pHost;
        ENetPeer* pPeer = nullptr; // The phone, which the host has
        Guest guest;
        std::vector<Message> messages;
        std::uint32_t sent = 0;
        std::uint16_t port = 0;
        bool hasLeft = false;

        void hear(const ENetEvent& event);
        void welcome(ENetPeer& peer, std::uint32_t number);
        void read(ByteView packet);
    };

    ControlChannel::ControlChannel() : mpImpl(std::make_unique<Impl>())
    {
    }

    ControlChannel::~ControlChannel() = default;

    bool ControlChannel::open(std::uint16_t port, net::Reach reach, Guest guest)
    {
        static const Library library;
        close();
        CORE_ASSERT(guest.key.size() == KEY_SIZE);
        CORE_ASSERT(!guest.address.empty());
        ENetAddress address{};
        const char* pOwn = reach == net::Reach::NETWORK ? "0.0.0.0" : "127.0.0.1";
        if (!library.isReady || enet_address_set_host(&address, pOwn) != 0)
        {
            return false;
        }
        for (const std::uint16_t place : { port, (std::uint16_t)0 })
        {
            if (mpImpl->pHost == nullptr)
            {
                enet_address_set_port(&address, place);
                mpImpl->pHost.reset(enet_host_create(AF_INET, &address, MOST_GUESTS, 0, 0, 0));
            }
        }
        ENetAddress own{};
        if (mpImpl->pHost == nullptr || enet_socket_get_address(mpImpl->pHost->socket, &own) != 0)
        {
            close();
            return false;
        }
        sockaddr_in found{};
        std::memcpy(&found, &own.address, sizeof(found));
        mpImpl->port = ntohs(found.sin_port);
        mpImpl->guest = std::move(guest);
        return CORE_ASSERT(mpImpl->port != 0);
    }

    void ControlChannel::close()
    {
        if (mpImpl->pPeer != nullptr)
        {
            enet_peer_disconnect_now(mpImpl->pPeer, 0);
        }
        *mpImpl = {};
        CORE_ASSERT(!isOpen());
        CORE_ASSERT(!isConnected());
    }

    bool ControlChannel::isOpen() const
    {
        return mpImpl->pHost != nullptr;
    }

    std::uint16_t ControlChannel::getPort() const
    {
        return mpImpl->port;
    }

    bool ControlChannel::isConnected() const
    {
        return mpImpl->pPeer != nullptr;
    }

    bool ControlChannel::hasLeft() const
    {
        return mpImpl->hasLeft;
    }

    int ControlChannel::getDelay() const
    {
        return isConnected() ? (int)mpImpl->pPeer->roundTripTime : 0;
    }

    std::vector<ControlChannel::Message> ControlChannel::takeMessages()
    {
        return std::exchange(mpImpl->messages, {});
    }

    void ControlChannel::update(std::uint32_t milliseconds)
    {
        CORE_ASSERT(isOpen());
        ENetEvent event{};
        for (int i = 0; i < MOST_EVENTS && enet_host_service(mpImpl->pHost.get(), &event, i == 0 ? milliseconds : 0) > 0; i++)
        {
            mpImpl->hear(event);
        }
        CORE_ASSERT(mpImpl->messages.size() <= MOST_MESSAGES);
    }

    void ControlChannel::Impl::hear(const ENetEvent& event)
    {
        CORE_ASSERT(event.peer != nullptr);
        if (event.type == ENET_EVENT_TYPE_CONNECT)
        {
            welcome(*event.peer, event.data);
        }
        if (event.type == ENET_EVENT_TYPE_DISCONNECT && event.peer == pPeer)
        {
            pPeer = nullptr;
            hasLeft = true;
        }
        if (event.type == ENET_EVENT_TYPE_RECEIVE)
        {
            const std::unique_ptr<ENetPacket, PacketClose> pPacket(event.packet);
            CORE_ASSERT(pPacket != nullptr);
            if (event.peer == pPeer)
            {
                read({ pPacket->data, pPacket->dataLength });
            }
        }
    }

    void ControlChannel::Impl::welcome(ENetPeer& peer, std::uint32_t number)
    {
        const bool isGuest = number == guest.number || (number == 0 && readAddress(peer.address) == guest.address);
        if (!isGuest || pPeer != nullptr)
        {
            enet_peer_disconnect_now(&peer, 0);
            return;
        }
        pPeer = &peer;
        hasLeft = false;
        CORE_ASSERT(pPeer != nullptr);
    }

    // Anyone could have sent it, so nothing in it is taken for granted
    void ControlChannel::Impl::read(ByteView packet)
    {
        CORE_ASSERT(pPeer != nullptr);
        if (packet.size() <= HEAD_SIZE + NUMBER_SIZE || readShort(packet, 0) != ENCRYPTED || (std::size_t)readShort(packet, 2) + HEAD_SIZE != packet.size())
        {
            return;
        }
        const std::optional<Bytes> plain = unseal(guest.key, makeNumber(packet[HEAD_SIZE]), packet.subspan(HEAD_SIZE + NUMBER_SIZE));
        if (!plain.has_value() || plain->size() < HEAD_SIZE || messages.size() >= MOST_MESSAGES)
        {
            return;
        }
        messages.push_back({ readShort(*plain, 0), Bytes(plain->begin() + HEAD_SIZE, plain->end()) });
        CORE_ASSERT(!messages.empty());
    }

    void ControlChannel::send(std::uint16_t kind, ByteView body)
    {
        if (!CORE_ASSERT(isConnected()))
        {
            return;
        }
        Bytes plain;
        addShort(plain, kind);
        addShort(plain, body.size());
        plain.insert(plain.end(), body.begin(), body.end());
        const std::uint32_t number = mpImpl->sent++;
        const Bytes sealed = seal(mpImpl->guest.key, makeNumber((std::uint8_t)number), plain);
        Bytes packet;
        addShort(packet, ENCRYPTED);
        addShort(packet, NUMBER_SIZE + sealed.size());
        for (int i = 0; i < 4; i++)
        {
            packet.push_back((std::uint8_t)(number >> (i * 8)));
        }
        packet.insert(packet.end(), sealed.begin(), sealed.end());
        ENetPacket* pPacket = enet_packet_create(packet.data(), packet.size(), ENET_PACKET_FLAG_RELIABLE);
        if (pPacket != nullptr && enet_peer_send(mpImpl->pPeer, 0, pPacket) != 0)
        {
            enet_packet_destroy(pPacket); // Otherwise it's ENet's now
        }
        enet_host_flush(mpImpl->pHost.get());
        CORE_ASSERT(!sealed.empty());
    }

    void ControlChannel::sayGoodbye()
    {
        if (isConnected())
        {
            enet_peer_disconnect_later(mpImpl->pPeer, 0);
            enet_host_flush(mpImpl->pHost.get());
        }
    }
}
