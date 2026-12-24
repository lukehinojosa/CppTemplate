#include "net/TcpSocket.h"

#include <algorithm>
#include <chrono>

#include <asio.hpp>

#include "core/Assert.h"

namespace net
{
    using asio::ip::tcp;

    namespace
    {
        constexpr std::size_t HEADER_SIZE = 4; // Big-endian message length
        constexpr int MAX_READS = 256; // In one go, so a fast sender can't hold up the frame

        void configure(tcp::socket& socket)
        {
            asio::error_code error;
            socket.non_blocking(true, error);
            socket.set_option(tcp::no_delay(true), error); // Games send small messages that shouldn't wait to be batched
            socket.set_option(asio::socket_base::keep_alive(true), error); // Lets the OS notice a peer that vanished
        }
    }

    struct TcpConnection::Impl
    {
        asio::io_context context;
        tcp::socket socket{ context };
        std::vector<std::uint8_t> outgoing;
        std::vector<std::uint8_t> incoming;
        bool connected = false;
    };

    TcpConnection::TcpConnection() : mpImpl(std::make_unique<Impl>())
    {
    }

    TcpConnection::~TcpConnection()
    {
        disconnect();
    }

    bool TcpConnection::connect(const Address& to, double mostSeconds)
    {
        if (!CORE_ASSERT(to.port != 0) || !CORE_ASSERT(!to.host.empty()) || !CORE_ASSERT(mostSeconds > 0.0))
        {
            return false;
        }

        disconnect();

        asio::error_code error;
        tcp::resolver resolver(mpImpl->context);
        asio::ip::tcp::resolver::results_type endpoints = resolver.resolve(to.host, std::to_string(to.port), error);
        if (error)
        {
            return false;
        }

        error = asio::error::timed_out;
        asio::async_connect(mpImpl->socket, endpoints, [&error](const asio::error_code& outcome, const tcp::endpoint&) { error = outcome; });
        mpImpl->context.restart();
        mpImpl->context.run_for(std::chrono::duration_cast<std::chrono::steady_clock::duration>(std::chrono::duration<double>(mostSeconds)));
        if (error)
        {
            asio::error_code ignored;
            mpImpl->socket.close(ignored);
            mpImpl->context.restart();
            mpImpl->context.run(); // So nothing is left to finish once this has returned
            return false;
        }

        configure(mpImpl->socket);
        CORE_ASSERT(mpImpl->outgoing.empty());
        CORE_ASSERT(mpImpl->incoming.empty());
        mpImpl->connected = true;
        return true;
    }

    void TcpConnection::disconnect()
    {
        if (!CORE_ASSERT(mpImpl != nullptr))
        {
            return;
        }
        if (mpImpl->socket.is_open())
        {
            pump();
            asio::error_code error;
            mpImpl->socket.shutdown(tcp::socket::shutdown_both, error);
            mpImpl->socket.close(error);
        }
        mpImpl->connected = false;
        mpImpl->outgoing.clear();
        mpImpl->incoming.clear();
        CORE_ASSERT(!mpImpl->socket.is_open());
    }

    bool TcpConnection::isConnected() const
    {
        return mpImpl->connected;
    }

    bool TcpConnection::send(const std::uint8_t* data, std::size_t size)
    {
        if (!CORE_ASSERT(data != nullptr || size == 0) || !CORE_ASSERT(size <= kMaxMessageSize))
        {
            return false;
        }
        if (!mpImpl->connected)
        {
            return false;
        }

        std::vector<std::uint8_t>& out = mpImpl->outgoing;
        out.push_back((std::uint8_t)(size >> 24));
        out.push_back((std::uint8_t)(size >> 16));
        out.push_back((std::uint8_t)(size >> 8));
        out.push_back((std::uint8_t)size);
        out.insert(out.end(), data, data + size);
        pump();
        return true;
    }

    std::optional<std::vector<std::uint8_t>> TcpConnection::receive()
    {
        if (!CORE_ASSERT(mpImpl != nullptr))
        {
            return std::nullopt;
        }

        pump();

        std::vector<std::uint8_t>& in = mpImpl->incoming;
        if (in.size() < HEADER_SIZE)
        {
            return std::nullopt;
        }

        std::size_t size = ((std::size_t)in[0] << 24) | ((std::size_t)in[1] << 16) | ((std::size_t)in[2] << 8) | in[3];
        if (size > kMaxMessageSize)
        {
            // The other side isn't speaking this protocol, so nothing after this can be trusted
            disconnect();
            return std::nullopt;
        }
        if (in.size() < HEADER_SIZE + size)
        {
            return std::nullopt;
        }

        std::vector<std::uint8_t> message(in.begin() + HEADER_SIZE, in.begin() + HEADER_SIZE + size);
        in.erase(in.begin(), in.begin() + HEADER_SIZE + size);
        CORE_ASSERT(message.size() == size);
        return message;
    }

    std::size_t TcpConnection::getPendingSendBytes() const
    {
        return mpImpl->outgoing.size();
    }

    Address TcpConnection::getRemoteAddress() const
    {
        asio::error_code error;
        tcp::endpoint remote = mpImpl->socket.remote_endpoint(error);
        if (error)
        {
            return Address{ "", 0 };
        }
        return Address{ remote.address().to_string(), remote.port() };
    }

    void TcpConnection::pump()
    {
        if (!CORE_ASSERT(mpImpl->socket.is_open() || !mpImpl->connected))
        {
            return;
        }
        if (!mpImpl->connected)
        {
            return;
        }

        asio::error_code error;
        std::vector<std::uint8_t>& out = mpImpl->outgoing;
        // Bounded: sends at least a byte each time, or stops
        while (!out.empty())
        {
            std::size_t written = mpImpl->socket.write_some(asio::buffer(out), error);
            if (error)
            {
                break;
            }
            if (!CORE_ASSERT(written > 0 && written <= out.size()))
            {
                break;
            }
            out.erase(out.begin(), out.begin() + (std::ptrdiff_t)written);
        }
        if (error && error != asio::error::would_block)
        {
            mpImpl->connected = false;
            return;
        }

        std::uint8_t buffer[16 * 1024];
        for (int i = 0; i < MAX_READS; i++)
        {
            std::size_t read = mpImpl->socket.read_some(asio::buffer(buffer), error);
            if (error)
            {
                break;
            }
            mpImpl->incoming.insert(mpImpl->incoming.end(), buffer, buffer + read);
        }

        // End of file or a reset means the peer is gone; messages already received can still be read
        if (error && error != asio::error::would_block)
        {
            mpImpl->connected = false;
        }
    }

    struct TcpListener::Impl
    {
        asio::io_context context;
        tcp::acceptor acceptor{ context };
    };

    TcpListener::TcpListener() : mpImpl(std::make_unique<Impl>())
    {
    }

    TcpListener::~TcpListener()
    {
        close();
    }

    bool TcpListener::open(std::uint16_t port, Reach reach)
    {
        if (!CORE_ASSERT(mpImpl != nullptr))
        {
            return false;
        }

        close();

        asio::error_code error;
        tcp::endpoint endpoint = reach == Reach::NETWORK ? tcp::endpoint(tcp::v4(), port) : tcp::endpoint(asio::ip::address_v4::loopback(), port);
        mpImpl->acceptor.open(endpoint.protocol(), error);
        if (!error)
        {
            mpImpl->acceptor.set_option(tcp::acceptor::reuse_address(true), error);
            mpImpl->acceptor.bind(endpoint, error);
        }
        if (!error)
        {
            mpImpl->acceptor.listen(asio::socket_base::max_listen_connections, error);
        }
        if (!error)
        {
            mpImpl->acceptor.non_blocking(true, error);
        }
        if (error)
        {
            close();
            return false;
        }
        return true;
    }

    void TcpListener::close()
    {
        if (mpImpl->acceptor.is_open())
        {
            asio::error_code error;
            mpImpl->acceptor.close(error);
        }
    }

    bool TcpListener::isOpen() const
    {
        return mpImpl->acceptor.is_open();
    }

    std::uint16_t TcpListener::getLocalPort() const
    {
        asio::error_code error;
        tcp::endpoint local = mpImpl->acceptor.local_endpoint(error);
        return error ? 0 : local.port();
    }

    std::unique_ptr<TcpConnection> TcpListener::accept()
    {
        if (!CORE_ASSERT(mpImpl != nullptr))
        {
            return nullptr;
        }
        if (!mpImpl->acceptor.is_open())
        {
            return nullptr;
        }

        std::unique_ptr<TcpConnection> pConnection = std::make_unique<TcpConnection>();
        asio::error_code error;
        mpImpl->acceptor.accept(pConnection->mpImpl->socket, error);
        if (error)
        {
            return nullptr;
        }

        configure(pConnection->mpImpl->socket);
        CORE_ASSERT(pConnection->mpImpl->socket.is_open());
        pConnection->mpImpl->connected = true;
        return pConnection;
    }
}
