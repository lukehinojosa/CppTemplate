#include "net/PeerLink.h"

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

    struct PeerLink::Impl
    {
        std::shared_ptr<rtc::PeerConnection> connection;
        std::shared_ptr<rtc::DataChannel> fast;
        std::shared_ptr<rtc::DataChannel> sure;
        std::mutex mutex;
        std::deque<PeerEvent> events;
        bool openSent = false;
        bool descriptionSent = false;

        void push(PeerEvent event)
        {
            std::lock_guard<std::mutex> lock(mutex);
            events.push_back(std::move(event));
        }

        // Called on libdatachannel's thread whenever a channel opens
        void checkOpen()
        {
            std::lock_guard<std::mutex> lock(mutex);
            if (!openSent && fast && sure && fast->isOpen() && sure->isOpen())
            {
                openSent = true;
                events.push_back(PeerEvent{ PeerEventType::OPENED, {}, {}, false });
            }
        }
    };

    namespace
    {
        rtc::Configuration makeConfig()
        {
            rtc::Configuration config;
            config.iceServers.emplace_back("stun:stun.l.google.com:19302");
            config.iceServers.emplace_back("stun:stun.cloudflare.com:3478");
            return config;
        }

        void watchChannel(const std::shared_ptr<rtc::DataChannel>& channel, const std::weak_ptr<PeerLink::Impl>& weakImpl,
                          Delivery delivery)
        {
            if (!CORE_ASSERT(channel != nullptr) || !CORE_ASSERT(!weakImpl.expired()))
            {
                return;
            }

            channel->onOpen([weakImpl]()
            {
                if (std::shared_ptr<PeerLink::Impl> pImpl = weakImpl.lock())
                {
                    pImpl->checkOpen();
                }
            });
            channel->onClosed([weakImpl]()
            {
                if (std::shared_ptr<PeerLink::Impl> pImpl = weakImpl.lock())
                {
                    pImpl->push(PeerEvent{ PeerEventType::CLOSED, {}, {}, false });
                }
            });
            channel->onMessage([weakImpl, delivery](rtc::message_variant message)
            {
                std::shared_ptr<PeerLink::Impl> pImpl = weakImpl.lock();
                if (!pImpl || !std::holds_alternative<rtc::binary>(message))
                {
                    return;
                }
                const rtc::binary& bytes = std::get<rtc::binary>(message);
                PeerEvent event{ PeerEventType::MESSAGE, {}, {}, delivery == Delivery::RELIABLE };
                event.data.resize(bytes.size());
                for (std::size_t index = 0; index < bytes.size(); ++index)
                {
                    event.data[index] = static_cast<std::uint8_t>(bytes[index]);
                }
                pImpl->push(std::move(event));
            });
        }

        void sendDescription(PeerLink::Impl& impl)
        {
            if (!CORE_ASSERT(impl.connection != nullptr))
            {
                return;
            }

            const std::optional<rtc::Description> description = impl.connection->localDescription();
            if (!description || impl.descriptionSent)
            {
                return;
            }
            impl.descriptionSent = true;

            // Our encryption can't read a browser's opening message, which comes in pieces, so we always open
            const std::string either = "a=setup:actpass";
            std::string text = std::string(*description);
            for (std::size_t at = text.find(either); at != std::string::npos; at = text.find(either, at))
            {
                text.replace(at, either.size(), "a=setup:active");
            }
            impl.push(PeerEvent{ PeerEventType::DESCRIPTION, text, {}, false });
            CORE_ASSERT(!text.empty());
        }

        void start(const std::shared_ptr<PeerLink::Impl>& pImpl)
        {
            if (!CORE_ASSERT(pImpl != nullptr) || !CORE_ASSERT(pImpl->connection == nullptr))
            {
                return;
            }

            pImpl->connection = std::make_shared<rtc::PeerConnection>(makeConfig());
            std::weak_ptr<PeerLink::Impl> weakImpl = pImpl;
            // The description goes out once gathering is done, so it already lists every way to reach us
            pImpl->connection->onGatheringStateChange([weakImpl](rtc::PeerConnection::GatheringState state)
            {
                const std::shared_ptr<PeerLink::Impl> pLocked = weakImpl.lock();
                if (pLocked && state == rtc::PeerConnection::GatheringState::Complete)
                {
                    sendDescription(*pLocked);
                }
            });
            pImpl->connection->onStateChange([weakImpl](rtc::PeerConnection::State state)
            {
                std::shared_ptr<PeerLink::Impl> pLocked = weakImpl.lock();
                if (!pLocked)
                {
                    return;
                }
                if (state == rtc::PeerConnection::State::Failed)
                {
                    pLocked->push(PeerEvent{ PeerEventType::FAILED, "Couldn't reach the other player", {}, false });
                }
                else if (state == rtc::PeerConnection::State::Closed || state == rtc::PeerConnection::State::Disconnected)
                {
                    pLocked->push(PeerEvent{ PeerEventType::CLOSED, {}, {}, false });
                }
            });
            pImpl->connection->onDataChannel([weakImpl](const std::shared_ptr<rtc::DataChannel>& channel)
            {
                std::shared_ptr<PeerLink::Impl> pLocked = weakImpl.lock();
                if (!pLocked)
                {
                    return;
                }
                const Delivery delivery = channel->label() == "sure" ? Delivery::RELIABLE : Delivery::UNRELIABLE;
                {
                    std::lock_guard<std::mutex> lock(pLocked->mutex);
                    (delivery == Delivery::RELIABLE ? pLocked->sure : pLocked->fast) = channel;
                }
                watchChannel(channel, weakImpl, delivery);
                pLocked->checkOpen();
            });
        }
    }

    PeerLink::PeerLink() : mpImpl(std::make_shared<Impl>())
    {
    }

    PeerLink::~PeerLink()
    {
        close();
    }

    void PeerLink::createOffer()
    {
        close();
        try
        {
            start(mpImpl);
            rtc::DataChannelInit fastInit;
            fastInit.reliability.unordered = true;
            fastInit.reliability.maxRetransmits = 0;
            mpImpl->fast = mpImpl->connection->createDataChannel("fast", fastInit);
            mpImpl->sure = mpImpl->connection->createDataChannel("sure");
            CORE_ASSERT(mpImpl->fast != nullptr);
            CORE_ASSERT(mpImpl->sure != nullptr);
            watchChannel(mpImpl->fast, mpImpl, Delivery::UNRELIABLE);
            watchChannel(mpImpl->sure, mpImpl, Delivery::RELIABLE);
        }
        catch (const std::exception& e)
        {
            mpImpl->push(PeerEvent{ PeerEventType::FAILED, e.what(), {}, false });
        }
    }

    void PeerLink::acceptOffer(const std::string& offer)
    {
        if (!CORE_ASSERT(mpImpl != nullptr))
        {
            return;
        }
        close();
        try
        {
            start(mpImpl);
            mpImpl->connection->setRemoteDescription(rtc::Description(offer, rtc::Description::Type::Offer));
        }
        catch (const std::exception& e)
        {
            mpImpl->push(PeerEvent{ PeerEventType::FAILED, e.what(), {}, false });
        }
    }

    void PeerLink::acceptAnswer(const std::string& answer)
    {
        if (!CORE_ASSERT(mpImpl != nullptr))
        {
            return;
        }
        if (!mpImpl->connection)
        {
            return;
        }
        try
        {
            mpImpl->connection->setRemoteDescription(rtc::Description(answer, rtc::Description::Type::Answer));
        }
        catch (const std::exception& e)
        {
            mpImpl->push(PeerEvent{ PeerEventType::FAILED, e.what(), {}, false });
        }
    }

    bool PeerLink::isOpen() const
    {
        std::lock_guard<std::mutex> lock(mpImpl->mutex);
        return mpImpl->openSent;
    }

    bool PeerLink::send(const std::uint8_t* data, std::size_t size, Delivery delivery)
    {
        if (!CORE_ASSERT(mpImpl != nullptr))
        {
            return false;
        }
        if (!CORE_ASSERT(data != nullptr || size == 0))
        {
            return false;
        }

        std::shared_ptr<rtc::DataChannel> channel;
        {
            std::lock_guard<std::mutex> lock(mpImpl->mutex);
            channel = delivery == Delivery::RELIABLE ? mpImpl->sure : mpImpl->fast;
        }
        if (!channel || !channel->isOpen())
        {
            return false;
        }
        try
        {
            return channel->send(reinterpret_cast<const std::byte*>(data), size);
        }
        catch (const std::exception&)
        {
            return false;
        }
    }

    void PeerLink::close()
    {
        if (!CORE_ASSERT(mpImpl != nullptr))
        {
            return;
        }

        std::shared_ptr<rtc::PeerConnection> connection;
        std::shared_ptr<rtc::DataChannel> fast;
        std::shared_ptr<rtc::DataChannel> sure;
        {
            std::lock_guard<std::mutex> lock(mpImpl->mutex);
            connection = std::move(mpImpl->connection);
            fast = std::move(mpImpl->fast);
            sure = std::move(mpImpl->sure);
            mpImpl->events.clear();
            mpImpl->openSent = false;
            mpImpl->descriptionSent = false;
        }
        for (const std::shared_ptr<rtc::DataChannel>& channel : { fast, sure })
        {
            if (channel)
            {
                channel->resetCallbacks();
                channel->close();
            }
        }
        if (connection)
        {
            connection->resetCallbacks();
            connection->close();
        }
    }

    bool PeerLink::pollEvent(PeerEvent& outEvent)
    {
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
