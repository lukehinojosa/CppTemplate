#include "net/WebSocket.h"

#include <chrono>
#include <deque>
#include <mutex>

#include <rtc/rtc.hpp>

#include "core/Assert.h"

namespace net
{
    namespace
    {
        constexpr std::size_t MAX_WAITING = 100000; // More means nobody is calling pollEvent()
    }

    struct WebSocket::Impl
    {
        std::shared_ptr<rtc::WebSocket> socket;
        std::mutex mutex;
        std::deque<SocketEvent> events;

        void push(SocketEvent event)
        {
            std::lock_guard<std::mutex> lock(mutex);
            events.push_back(std::move(event));
        }
    };

    namespace
    {
        SocketEvent toEvent(rtc::message_variant data)
        {
            SocketEvent event;
            if (std::holds_alternative<std::string>(data))
            {
                event.type = SocketEventType::TEXT;
                event.text = std::move(std::get<std::string>(data));
                return event;
            }
            if (!CORE_ASSERT(std::holds_alternative<rtc::binary>(data)))
            {
                return event;
            }
            const rtc::binary& bytes = std::get<rtc::binary>(data);
            event.type = SocketEventType::BINARY;
            event.binary.resize(bytes.size());
            for (std::size_t i = 0; i < bytes.size(); i++)
            {
                event.binary[i] = static_cast<std::uint8_t>(bytes[i]);
            }
            return event;
        }

        // Weak captures: libdatachannel calls these from its own thread, possibly after we are gone
        void watch(rtc::WebSocket& socket, const std::weak_ptr<WebSocket::Impl>& weakImpl)
        {
            CORE_ASSERT(!weakImpl.expired());
            CORE_ASSERT(!socket.isOpen());
            socket.onOpen([weakImpl]()
            {
                if (const std::shared_ptr<WebSocket::Impl> pImpl = weakImpl.lock())
                {
                    pImpl->push(SocketEvent{ SocketEventType::OPENED, {}, {} });
                }
            });
            socket.onMessage([weakImpl](rtc::message_variant data)
            {
                if (const std::shared_ptr<WebSocket::Impl> pImpl = weakImpl.lock())
                {
                    pImpl->push(toEvent(std::move(data)));
                }
            });
            socket.onError([weakImpl](std::string error)
            {
                if (const std::shared_ptr<WebSocket::Impl> pImpl = weakImpl.lock())
                {
                    pImpl->push(SocketEvent{ SocketEventType::FAILED, std::move(error), {} });
                }
            });
            socket.onClosed([weakImpl]()
            {
                if (const std::shared_ptr<WebSocket::Impl> pImpl = weakImpl.lock())
                {
                    pImpl->push(SocketEvent{ SocketEventType::CLOSED, {}, {} });
                }
            });
        }
    }

    WebSocket::WebSocket() : mpImpl(std::make_shared<Impl>())
    {
    }

    WebSocket::~WebSocket()
    {
        close();
    }

    void WebSocket::open(const std::string& url, const std::string& protocol)
    {
        if (!CORE_ASSERT(mpImpl != nullptr))
        {
            return;
        }
        if (!CORE_ASSERT(!url.empty()))
        {
            return;
        }

        close();
        rtc::WebSocket::Configuration config;
        if (!protocol.empty())
        {
            config.protocols = { protocol };
        }
        if (url.rfind("wss:", 0) == 0)
        {
            // Built with Mbed TLS, libdatachannel's own keepalive closes a secure socket that's been quiet for 10 seconds
            config.pingInterval = std::chrono::milliseconds::zero();
        }
        try
        {
            mpImpl->socket = std::make_shared<rtc::WebSocket>(config);
            watch(*mpImpl->socket, mpImpl);
            mpImpl->socket->open(url);
        }
        catch (const std::exception& e)
        {
            mpImpl->push(SocketEvent{ SocketEventType::FAILED, e.what(), {} });
        }
    }

    void WebSocket::close()
    {
        if (!CORE_ASSERT(mpImpl != nullptr))
        {
            return;
        }
        if (mpImpl->socket)
        {
            mpImpl->socket->resetCallbacks();
            mpImpl->socket->close();
            mpImpl->socket.reset();
        }
        std::lock_guard<std::mutex> lock(mpImpl->mutex);
        mpImpl->events.clear();
    }

    bool WebSocket::isOpen() const
    {
        return mpImpl->socket && mpImpl->socket->isOpen();
    }

    bool WebSocket::sendText(const std::string& text)
    {
        if (!CORE_ASSERT(mpImpl != nullptr))
        {
            return false;
        }

        CORE_ASSERT(!text.empty());
        if (!isOpen())
        {
            return false;
        }
        // Throws when the other side closes just as we send
        try
        {
            return mpImpl->socket->send(text);
        }
        catch (const std::exception&)
        {
            return false;
        }
    }

    bool WebSocket::sendBinary(const std::uint8_t* data, std::size_t size)
    {
        if (!CORE_ASSERT(mpImpl != nullptr))
        {
            return false;
        }
        if (!isOpen() || !CORE_ASSERT(data != nullptr))
        {
            return false;
        }
        try
        {
            return mpImpl->socket->send(reinterpret_cast<const std::byte*>(data), size);
        }
        catch (const std::exception&)
        {
            return false;
        }
    }

    bool WebSocket::pollEvent(SocketEvent& outEvent)
    {
        if (!CORE_ASSERT(mpImpl != nullptr))
        {
            return false;
        }
        std::lock_guard<std::mutex> lock(mpImpl->mutex);
        if (mpImpl->events.empty())
        {
            return false;
        }
        CORE_ASSERT(mpImpl->events.size() < MAX_WAITING);
        outEvent = std::move(mpImpl->events.front());
        mpImpl->events.pop_front();
        return true;
    }
}
