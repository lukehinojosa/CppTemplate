#include "PhonePort.h"

#include <array>
#include <chrono>
#include <string_view>
#include <thread>
#include <utility>

#include "core/Assert.h"

namespace moonlight
{
    using asio::ip::udp;

    namespace
    {
        constexpr std::chrono::milliseconds BETWEEN(1);
        constexpr int ROOM = 4 * 1024 * 1024; // Bytes on their way out
        constexpr int MOST_PINGS = 64; // At once
        constexpr int TRIES = 20;
        constexpr std::size_t OLD_PING = 4; // Bytes, without a secret

        bool isFull(const asio::error_code& error)
        {
            return error == asio::error::would_block || error == asio::error::try_again;
        }
    }

    bool PhonePort::open(std::uint16_t port, net::Reach reach, Target target)
    {
        CORE_ASSERT(!target.address.empty());
        CORE_ASSERT(!target.secret.empty());
        close();
        const asio::ip::address_v4 own = reach == net::Reach::NETWORK ? asio::ip::address_v4::any() : asio::ip::address_v4::loopback();
        asio::error_code error;
        for (const std::uint16_t place : { port, (std::uint16_t)0 })
        {
            if (place != 0 || error)
            {
                mSocket.close(error);
                mSocket.open(udp::v4(), error);
                mSocket.bind(udp::endpoint(own, place), error);
            }
        }
        if (!error)
        {
            mSocket.non_blocking(true, error);
        }
        const udp::endpoint found = error ? udp::endpoint() : mSocket.local_endpoint(error);
        if (error)
        {
            close();
            return false;
        }
        asio::error_code ignored;
        mSocket.set_option(asio::socket_base::send_buffer_size(ROOM), ignored); // It works with less
        mNumber = found.port();
        mTarget = std::move(target);
        return true;
    }

    void PhonePort::close()
    {
        asio::error_code error;
        mSocket.close(error);
        mNumber = 0;
        mPlace = {};
        mIsFound = false;
        CORE_ASSERT(!isOpen());
        CORE_ASSERT(!isFound());
    }

    void PhonePort::listen()
    {
        std::array<char, 256> room{};
        udp::endpoint from;
        asio::error_code error;
        CORE_ASSERT(isOpen());
        for (int i = 0; i < MOST_PINGS; i++)
        {
            const std::size_t size = mSocket.receive_from(asio::buffer(room), from, 0, error);
            if (isFull(error))
            {
                return;
            }
            const bool isOld = size == OLD_PING && from.address().to_string() == mTarget.address;
            if (!error && (isOld || std::string_view(room.data(), size).starts_with(mTarget.secret)))
            {
                mPlace = from;
                mIsFound = true;
            }
            CORE_ASSERT(size <= room.size());
        }
    }

    bool PhonePort::send(ByteView packet)
    {
        asio::error_code error = asio::error::would_block;
        CORE_ASSERT(!packet.empty());
        CORE_ASSERT(isFound());
        for (int i = 0; i < TRIES && isFull(error); i++)
        {
            if (i > 0)
            {
                std::this_thread::sleep_for(BETWEEN);
            }
            mSocket.send_to(asio::buffer(packet.data(), packet.size()), mPlace, 0, error);
        }
        return !error;
    }
}
