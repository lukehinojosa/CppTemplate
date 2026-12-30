#include "Announcer.h"

#include <array>

#include "core/Assert.h"

namespace moonlight
{
    using asio::ip::udp;

    namespace
    {
        constexpr std::chrono::seconds BETWEEN(1);
        constexpr int TIMES_UNASKED = 3; // As one of them can get lost
        constexpr int MOST_HEARD = 64; // In one go
        constexpr int FARTHEST = 255; // Which the standard asks for, though it never leaves the network

        asio::ip::address_v4 getEveryone()
        {
            return asio::ip::address_v4({ 224, 0, 0, 251 });
        }
    }

    Announcer::~Announcer()
    {
        stop();
    }

    bool Announcer::open(Place& place, std::uint16_t port)
    {
        asio::error_code error;
        const asio::ip::address_v4 own(place.own.address);
        CORE_ASSERT(port != 0);
        CORE_ASSERT(!place.socket.is_open());
        place.socket.open(udp::v4(), error);
        if (!error)
        {
            place.socket.set_option(udp::socket::reuse_address(true), error); // The system itself has it, and others too
        }
        if (!error)
        {
            place.socket.bind(udp::endpoint(asio::ip::address_v4::any(), port), error);
        }
        if (!error)
        {
            place.socket.set_option(asio::ip::multicast::join_group(getEveryone(), own), error);
        }
        if (!error)
        {
            place.socket.set_option(asio::ip::multicast::outbound_interface(own), error);
        }
        if (!error)
        {
            place.socket.set_option(asio::ip::multicast::hops(FARTHEST), error);
        }
        if (!error)
        {
            place.socket.non_blocking(true, error);
        }
        return !error;
    }

    std::size_t Announcer::start(const Announcement& own, const std::vector<std::string>& addresses, std::uint16_t port)
    {
        stop();
        mPort = port;
        for (const std::string& address : addresses)
        {
            asio::error_code error;
            std::unique_ptr<Place> pPlace = std::make_unique<Place>(mContext);
            pPlace->own = own;
            pPlace->own.address = asio::ip::make_address_v4(address, error).to_bytes();
            if (!error && open(*pPlace, port))
            {
                mPlaces.push_back(std::move(pPlace));
            }
        }
        CORE_ASSERT(mPlaces.size() <= addresses.size());
        CORE_ASSERT(!own.name.empty());
        return mPlaces.size();
    }

    void Announcer::stop()
    {
        for (const std::unique_ptr<Place>& pPlace : mPlaces)
        {
            tell(*pPlace, writeAnnouncement(pPlace->own, true));
        }
        mPlaces.clear();
    }

    void Announcer::tell(Place& place, const Bytes& message) const
    {
        asio::error_code error;
        CORE_ASSERT(!message.empty());
        CORE_ASSERT(place.socket.is_open());
        place.socket.send_to(asio::buffer(message), udp::endpoint(getEveryone(), mPort), 0, error); // Whoever missed it asks again
    }

    void Announcer::hear(Place& place)
    {
        std::array<std::uint8_t, 2048> room{};
        udp::endpoint from;
        asio::error_code error;
        for (int i = 0; i < MOST_HEARD; i++)
        {
            const std::size_t size = place.socket.receive_from(asio::buffer(room), from, 0, error);
            if (error == asio::error::would_block)
            {
                return;
            }
            CORE_ASSERT(size <= room.size());
            const DnsQuestion wanted = error ? DnsQuestion() : readQuestion(ByteView(room).first(size), place.own);
            place.isWanted = place.isWanted || wanted.isForUs;
            place.isKindWanted = place.isKindWanted || wanted.isForKinds;
        }
        CORE_ASSERT(place.socket.is_open());
    }

    void Announcer::update()
    {
        const Clock::time_point now = Clock::now();
        for (const std::unique_ptr<Place>& pPlace : mPlaces)
        {
            Place& place = *pPlace;
            hear(place);
            if (now < place.next || (!place.isWanted && !place.isKindWanted && place.unasked >= TIMES_UNASKED))
            {
                continue;
            }
            if (place.isKindWanted)
            {
                tell(place, writeKind());
            }
            tell(place, writeAnnouncement(place.own, false));
            place.unasked++;
            place.next = now + BETWEEN;
            place.isWanted = false;
            place.isKindWanted = false;
        }
    }
}
