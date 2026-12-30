#include "net/PageServer.h"

#include <algorithm>
#include <array>
#include <chrono>
#include <deque>
#include <type_traits>
#include <utility>
#include <vector>

#include <asio.hpp>

#include "PageWire.h"
#include "core/Assert.h"

namespace net
{
    using asio::ip::tcp;
    using Clock = std::chrono::steady_clock;

    namespace
    {
        constexpr std::size_t MOST_REQUEST = 8192;
        constexpr std::size_t MOST_CALLERS = 16; // Browsers open a few at once, and may never use some
        constexpr std::size_t MOST_WAITING = 256; // Messages that nobody has taken yet
        constexpr std::chrono::seconds PATIENCE(5); // For someone to ask, and to take the answer
        constexpr int MOST_READS = 16; // In one go
        constexpr int ROOM = 512 * 1024; // For a whole picture to be handed over at once
        // Only there does it take this to use a port again right away. On Windows it would let two programs have the same one.
        constexpr bool IS_UNIX = std::is_same_v<tcp::socket::native_handle_type, int>;
        constexpr std::string_view NOTHING = "Nothing here. The address ends in a key, which is new each time the editor starts.";

        void configure(tcp::socket& socket)
        {
            asio::error_code error;
            socket.non_blocking(true, error);
            socket.set_option(tcp::no_delay(true), error);
            socket.set_option(asio::socket_base::send_buffer_size(ROOM), error);
        }

        // Whether it's still there
        [[nodiscard]] bool readInto(tcp::socket& socket, std::string& received, std::size_t mostBytes)
        {
            std::array<char, 4096> part{};
            asio::error_code error;
            CORE_ASSERT(mostBytes > 0);
            for (int i = 0; i < MOST_READS && received.size() < mostBytes; i++)
            {
                const std::size_t count = socket.read_some(asio::buffer(part), error);
                if (error)
                {
                    return error == asio::error::would_block;
                }
                CORE_ASSERT(count <= part.size());
                received.append(part.data(), count);
            }
            return true;
        }

        template<typename Bytes> [[nodiscard]] bool writeFrom(tcp::socket& socket, const Bytes& bytes, std::size_t& sent)
        {
            asio::error_code error;
            CORE_ASSERT(sent <= bytes.size());
            // Bounded: sends at least a byte each time, or stops
            while (sent < bytes.size())
            {
                const std::size_t count = socket.write_some(asio::buffer(bytes) + sent, error);
                if (error)
                {
                    return error == asio::error::would_block;
                }
                if (!CORE_ASSERT(count > 0))
                {
                    return false;
                }
                sent += count;
            }
            return true;
        }
    }

    // Someone who may ask for the page
    struct PageServer::Caller
    {
        explicit Caller(asio::io_context& context) : socket(context) {}

        tcp::socket socket;
        std::string received;
        std::string reply;
        std::size_t sent = 0;
        Clock::time_point end = Clock::now() + PATIENCE;
        bool isDone = false;
    };

    struct PageServer::Impl
    {
        asio::io_context context;
        tcp::acceptor acceptor{ context };
        std::vector<std::unique_ptr<Caller>> callers;
        tcp::socket page{ context };
        std::string received; // From the page, not a whole message yet
        std::vector<std::uint8_t> outgoing;
        std::size_t sent = 0; // Of that
        std::deque<std::string> heard;
        Clock::time_point heardAt{};
        std::string text;
        std::string key;
        int connections = 0;
    };

    PageServer::PageServer() : mpImpl(std::make_unique<Impl>())
    {
    }

    PageServer::~PageServer()
    {
        close();
    }

    bool PageServer::open(std::string page, std::string key, std::uint16_t port, Reach reach)
    {
        if (!CORE_ASSERT(!page.empty()) || !CORE_ASSERT(!key.empty()))
        {
            return false;
        }
        close();
        mpImpl->text = std::move(page);
        mpImpl->key = std::move(key);
        tcp::acceptor& acceptor = mpImpl->acceptor;
        const asio::ip::address_v4 from = reach == Reach::NETWORK ? asio::ip::address_v4::any() : asio::ip::address_v4::loopback();
        asio::error_code error;
        acceptor.open(tcp::v4(), error);
        if (!error && IS_UNIX)
        {
            acceptor.set_option(tcp::acceptor::reuse_address(true), error);
        }
        if (!error)
        {
            acceptor.bind(tcp::endpoint(from, port), error);
        }
        if (!error)
        {
            acceptor.listen(asio::socket_base::max_listen_connections, error);
        }
        if (!error)
        {
            acceptor.non_blocking(true, error);
        }
        if (error)
        {
            close();
            return false;
        }
        return CORE_ASSERT(isOpen());
    }

    void PageServer::close()
    {
        asio::error_code error;
        CORE_ASSERT(mpImpl != nullptr);
        letGo();
        mpImpl->callers.clear();
        mpImpl->acceptor.close(error);
        CORE_ASSERT(!isOpen());
    }

    bool PageServer::isOpen() const
    {
        return mpImpl->acceptor.is_open();
    }

    std::uint16_t PageServer::getLocalPort() const
    {
        asio::error_code error;
        const tcp::endpoint local = mpImpl->acceptor.local_endpoint(error);
        return error ? 0 : local.port();
    }

    void PageServer::update()
    {
        if (!isOpen())
        {
            return;
        }
        accept();
        for (const std::unique_ptr<Caller>& pCaller : mpImpl->callers)
        {
            hear(*pCaller);
        }
        const Clock::time_point now = Clock::now();
        std::erase_if(mpImpl->callers, [now](const std::unique_ptr<Caller>& pCaller) { return pCaller->isDone || now > pCaller->end; });
        CORE_ASSERT(mpImpl->callers.size() <= MOST_CALLERS);
        if (isConnected())
        {
            readPage();
        }
        if (isConnected())
        {
            writePage();
        }
        CORE_ASSERT(isConnected() || mpImpl->outgoing.empty());
    }

    void PageServer::accept()
    {
        std::vector<std::unique_ptr<Caller>>& callers = mpImpl->callers;
        asio::error_code error;
        for (std::size_t i = callers.size(); i < MOST_CALLERS && !error; i++)
        {
            std::unique_ptr<Caller> pCaller = std::make_unique<Caller>(mpImpl->context);
            mpImpl->acceptor.accept(pCaller->socket, error);
            if (!error)
            {
                configure(pCaller->socket);
                CORE_ASSERT(pCaller->socket.is_open());
                callers.push_back(std::move(pCaller));
            }
        }
        CORE_ASSERT(callers.size() <= MOST_CALLERS);
    }

    void PageServer::hear(Caller& caller)
    {
        CORE_ASSERT(!caller.isDone);
        CORE_ASSERT(caller.sent <= caller.reply.size());
        if (!readInto(caller.socket, caller.received, MOST_REQUEST))
        {
            caller.isDone = true;
            return;
        }
        if (caller.reply.empty())
        {
            if (!isWholeRequest(caller.received))
            {
                caller.isDone = caller.received.size() >= MOST_REQUEST;
                return;
            }
            answer(caller);
        }
        if (caller.isDone || caller.sent == caller.reply.size()) // It's for them to leave now, or some of it could be lost
        {
            return;
        }
        caller.isDone = !writeFrom(caller.socket, caller.reply, caller.sent);
        if (caller.sent == caller.reply.size())
        {
            asio::error_code error;
            caller.socket.shutdown(tcp::socket::shutdown_send, error);
        }
    }

    void PageServer::answer(Caller& caller)
    {
        const std::optional<PageRequest> request = readRequest(caller.received);
        const std::string path = "/" + mpImpl->key;
        CORE_ASSERT(caller.reply.empty());
        CORE_ASSERT(path.size() > 1);
        if (request.has_value() && request->path == path)
        {
            caller.reply = writeAnswer("200 OK", "text/html; charset=utf-8", mpImpl->text);
            return;
        }
        // Other pages in the same browser may not talk to it
        const bool isOurs = request.has_value() && !request->host.empty() && request->origin == "http://" + request->host;
        if (isOurs && request->path == path + "/live" && !request->socketKey.empty())
        {
            welcome(caller, request->socketKey);
            return;
        }
        caller.reply = writeAnswer("404 Not Found", "text/plain; charset=utf-8", NOTHING);
    }

    void PageServer::welcome(Caller& caller, std::string_view socketKey)
    {
        letGo();
        Impl& impl = *mpImpl;
        impl.page = std::move(caller.socket);
        const std::string agreed = writeAgreement(socketKey);
        impl.outgoing.assign(agreed.begin(), agreed.end());
        impl.heardAt = Clock::now();
        impl.connections++;
        caller.isDone = true;
        CORE_ASSERT(isConnected());
        CORE_ASSERT(impl.connections > 0);
    }

    void PageServer::letGo()
    {
        Impl& impl = *mpImpl;
        asio::error_code error;
        impl.page.close(error);
        impl.received.clear();
        impl.outgoing.clear();
        impl.heard.clear();
        impl.sent = 0;
        CORE_ASSERT(!isConnected());
        CORE_ASSERT(getPendingSendBytes() == 0);
    }

    void PageServer::readPage()
    {
        Impl& impl = *mpImpl;
        CORE_ASSERT(isConnected());
        const Clock::time_point now = Clock::now();
        const std::size_t before = impl.received.size();
        const bool isThere = readInto(impl.page, impl.received, MOST_HEARD * 4);
        impl.heardAt = impl.received.size() > before ? now : impl.heardAt;
        bool isTrusted = isThere && now - impl.heardAt < std::chrono::duration<double>(MOST_SILENCE);
        std::size_t used = 0;
        for (std::size_t i = 0; i < MOST_WAITING && isTrusted; i++)
        {
            HeardFrame frame = readFrame(std::string_view(impl.received).substr(used), MOST_HEARD);
            used += frame.size;
            isTrusted = !frame.isWrong && frame.kind != (int)FrameKind::CLOSE;
            if (frame.size == 0)
            {
                break;
            }
            if (frame.kind == (int)FrameKind::TEXT && impl.heard.size() < MOST_WAITING)
            {
                impl.heard.push_back(std::move(frame.message));
            }
        }
        if (!isTrusted)
        {
            letGo();
            return;
        }
        impl.received.erase(0, used);
        CORE_ASSERT(impl.heard.size() <= MOST_WAITING);
    }

    void PageServer::writePage()
    {
        Impl& impl = *mpImpl;
        CORE_ASSERT(isConnected());
        CORE_ASSERT(impl.sent <= impl.outgoing.size());
        if (!writeFrom(impl.page, impl.outgoing, impl.sent))
        {
            letGo();
            return;
        }
        if (impl.sent == impl.outgoing.size())
        {
            impl.outgoing.clear();
            impl.sent = 0;
        }
    }

    bool PageServer::isConnected() const
    {
        return mpImpl->page.is_open();
    }

    int PageServer::getConnections() const
    {
        return mpImpl->connections;
    }

    bool PageServer::send(std::span<const std::uint8_t> message)
    {
        if (!isConnected())
        {
            return false;
        }
        addFrame(mpImpl->outgoing, FrameKind::BYTES, message);
        return true;
    }

    bool PageServer::sendText(std::string_view message)
    {
        if (!isConnected())
        {
            return false;
        }
        addFrame(mpImpl->outgoing, FrameKind::TEXT, std::span((const std::uint8_t*)message.data(), message.size()));
        return true;
    }

    std::optional<std::string> PageServer::receive()
    {
        if (mpImpl->heard.empty())
        {
            return std::nullopt;
        }
        std::string message = std::move(mpImpl->heard.front());
        mpImpl->heard.pop_front();
        CORE_ASSERT(message.size() <= MOST_HEARD);
        CORE_ASSERT(mpImpl->heard.size() < MOST_WAITING);
        return message;
    }

    std::size_t PageServer::getPendingSendBytes() const
    {
        return mpImpl->outgoing.size() - mpImpl->sent;
    }
}
