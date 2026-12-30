#include "moonlight/Host.h"

#include <algorithm>
#include <atomic>
#include <chrono>
#include <list>
#include <mutex>
#include <thread>

#include "HostParts.h"
#include "core/Assert.h"

namespace moonlight
{
    using asio::ip::tcp;

    namespace
    {
        constexpr std::chrono::milliseconds NAP(4);
        constexpr int PORTS = 5;
        constexpr int BETWEEN_PORTS = 100; // As each takes a few
        constexpr int SECURE_PORT = -5; // From the first one, where every host has it
        constexpr std::size_t MOST_CALLERS = 32;
    }

    struct Host::Impl
    {
        asio::io_context context;
        tcp::acceptor plain{ context };
        tcp::acceptor secure{ context };
        std::thread thread;
        std::atomic<bool> isStopping = false;
        Settings settings;
        std::uint16_t port = 0;
        Shared shared;

        void run();
        void accept(tcp::acceptor& acceptor, std::list<Caller>& callers, const SecureSetup* pSetup);
    };

    Host::Host() : mpImpl(std::make_unique<Impl>())
    {
    }

    Host::~Host()
    {
        stop();
    }

    bool Host::start(const Settings& settings, Kept kept)
    {
        stop();
        Impl& impl = *mpImpl;
        impl.settings = settings;
        CORE_ASSERT(!settings.name.empty());
        for (int i = 0; i < PORTS && impl.port == 0; i++)
        {
            const std::uint16_t port = (std::uint16_t)(settings.port + i * BETWEEN_PORTS);
            const bool isOpen = listen(impl.plain, port, settings.reach) && listen(impl.secure, (std::uint16_t)(port + SECURE_PORT), settings.reach);
            impl.port = isOpen ? port : (std::uint16_t)0;
        }
        if (impl.port == 0)
        {
            stop();
            return false;
        }
        impl.shared.kept = std::move(kept);
        impl.shared.news = {};
        impl.isStopping = false;
        impl.thread = std::thread([&impl]() { impl.run(); });
        return CORE_ASSERT(isOn());
    }

    void Host::stop()
    {
        Impl& impl = *mpImpl;
        asio::error_code error;
        impl.isStopping = true;
        if (impl.thread.joinable())
        {
            impl.thread.join();
        }
        impl.plain.close(error);
        impl.secure.close(error);
        impl.port = 0;
        CORE_ASSERT(!isOn());
        CORE_ASSERT(!impl.plain.is_open());
    }

    bool Host::isOn() const
    {
        return mpImpl->thread.joinable();
    }

    std::uint16_t Host::getPort() const
    {
        return mpImpl->port;
    }

    void Host::setGames(std::vector<Game> games)
    {
        const std::lock_guard<std::mutex> lock(mpImpl->shared.mutex);
        mpImpl->shared.games = std::move(games);
    }

    HostNews Host::getNews() const
    {
        const std::lock_guard<std::mutex> lock(mpImpl->shared.mutex);
        HostNews news = mpImpl->shared.news;
        for (const Phone& phone : mpImpl->shared.kept.phones)
        {
            news.phones.push_back(phone.name);
        }
        return news;
    }

    std::optional<Kept> Host::takeKept()
    {
        const std::lock_guard<std::mutex> lock(mpImpl->shared.mutex);
        const bool hasChanged = mpImpl->shared.hasChanged;
        mpImpl->shared.hasChanged = false;
        return hasChanged ? std::optional<Kept>(mpImpl->shared.kept) : std::nullopt;
    }

    bool Host::givePin(std::string_view pin, std::string_view name)
    {
        Shared& shared = mpImpl->shared;
        const std::lock_guard<std::mutex> lock(shared.mutex);
        if (shared.news.asker.empty() || !Pairing::isPin(pin))
        {
            return false;
        }
        shared.pin = pin;
        shared.phoneName = name.empty() ? "Phone at " + shared.news.asker : std::string(name);
        CORE_ASSERT(isOn());
        return CORE_ASSERT(!shared.phoneName.empty());
    }

    void Host::refuse()
    {
        const std::lock_guard<std::mutex> lock(mpImpl->shared.mutex);
        mpImpl->shared.isRefused = !mpImpl->shared.news.asker.empty();
    }

    bool Host::forget(std::string_view name)
    {
        Shared& shared = mpImpl->shared;
        const std::lock_guard<std::mutex> lock(shared.mutex);
        const std::size_t gone = std::erase_if(shared.kept.phones, [name](const Phone& phone) { return phone.name == name; });
        shared.hasChanged = shared.hasChanged || gone > 0;
        return gone > 0;
    }

    void Host::Impl::accept(tcp::acceptor& acceptor, std::list<Caller>& callers, const SecureSetup* pSetup)
    {
        asio::error_code error;
        for (std::size_t i = callers.size(); i < MOST_CALLERS && !error; i++)
        {
            tcp::socket socket(context);
            acceptor.accept(socket, error);
            if (!error)
            {
                callers.emplace_back(std::move(socket), pSetup);
            }
        }
        CORE_ASSERT(callers.size() <= MOST_CALLERS);
        CORE_ASSERT(acceptor.is_open());
    }

    void Host::Impl::run()
    {
        Identity identity;
        if (!prepare(identity, shared, isStopping))
        {
            return;
        }
        const SecureSetup setup(identity);
        std::list<Caller> callers;
        Answerer answerer(identity, shared, { settings.name, port, (std::uint16_t)(port + SECURE_PORT) });
        Presence presence(settings.name, shared.kept.id, port);
        // Bounded: until it's stopped
        while (!isStopping && CORE_ASSERT(setup.isReady()))
        {
            accept(plain, callers, nullptr);
            accept(secure, callers, &setup);
            for (Caller& caller : callers)
            {
                caller.update();
                answerer.hear(caller);
                if (caller.isGone())
                {
                    answerer.letGo(caller);
                }
            }
            callers.remove_if([](const Caller& caller) { return caller.isGone(); });
            answerer.update();
            if (settings.reach == net::Reach::NETWORK)
            {
                presence.update();
            }
            std::this_thread::sleep_for(NAP);
        }
    }
}
