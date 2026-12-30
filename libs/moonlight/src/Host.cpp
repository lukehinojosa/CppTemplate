#include "moonlight/Host.h"

#include <algorithm>
#include <atomic>
#include <chrono>
#include <list>
#include <mutex>
#include <thread>
#include <utility>

#include "HostParts.h"
#include "InputMessages.h"
#include "SoundSender.h"
#include "Streamer.h"
#include "core/Assert.h"

namespace moonlight
{
    using asio::ip::tcp;

    namespace
    {
        constexpr std::chrono::milliseconds NAP(4);
        constexpr int PORTS = 5;
        constexpr int BETWEEN_PORTS = 100; // As each takes a few
        constexpr int SECURE_PORT = -5; // From the first one, where every host has it, as with the rest
        constexpr int TALK_PORT = 21;
        constexpr int VIDEO_PORT = 9;
        constexpr int CONTROL_PORT = 10;
        constexpr int SOUND_PORT = 11;
        constexpr std::size_t MOST_CALLERS = 32;
    }

    struct Host::Impl
    {
        asio::io_context context;
        tcp::acceptor plain{ context };
        tcp::acceptor secure{ context };
        tcp::acceptor talk{ context }; // About streams
        std::thread thread;
        std::atomic<bool> isStopping = false;
        Settings settings;
        std::uint16_t port = 0;
        Shared shared;
        VideoSender sender;
        SoundSender soundSender;

        void run();
        void serve(Streamer& streamer, std::list<Caller>& callers);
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
        // Phones are told where that one is, so anywhere will do
        const bool isTalkOpen = impl.port != 0 && (listen(impl.talk, (std::uint16_t)(impl.port + TALK_PORT), settings.reach) || listen(impl.talk, 0, settings.reach));
        if (!isTalkOpen)
        {
            stop();
            return false;
        }
        impl.shared.kept = std::move(kept);
        impl.shared.news = {};
        impl.shared.stream.reset();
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
        impl.talk.close(error);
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

    void Host::setTrouble(std::string trouble)
    {
        const std::lock_guard<std::mutex> lock(mpImpl->shared.mutex);
        mpImpl->shared.trouble = std::move(trouble);
    }

    std::optional<StreamWish> Host::getStream() const
    {
        const std::lock_guard<std::mutex> lock(mpImpl->shared.mutex);
        return mpImpl->shared.stream;
    }

    void Host::sendPicture(std::vector<std::uint8_t> picture, bool isWhole)
    {
        CORE_ASSERT(!picture.empty());
        mpImpl->sender.give(std::move(picture), isWhole);
    }

    void Host::sendSound(std::span<const float> sound)
    {
        mpImpl->soundSender.give(sound);
    }

    void Host::endStream()
    {
        const std::lock_guard<std::mutex> lock(mpImpl->shared.mutex);
        mpImpl->shared.isEndWanted = mpImpl->shared.stream.has_value();
    }

    std::vector<Input> Host::takeInput()
    {
        const std::lock_guard<std::mutex> lock(mpImpl->shared.mutex);
        return std::exchange(mpImpl->shared.input, {});
    }

    void Host::shake(int pad, float heavy, float light)
    {
        CORE_ASSERT(heavy >= 0.0f && light >= 0.0f);
        mpImpl->shared.say(SHAKE, writeShake(pad, heavy, light));
    }

    void Host::wantMotion(int pad, bool isWanted)
    {
        constexpr int OFTEN = 100; // Times a second
        CORE_ASSERT(pad >= 0);
        for (const bool isTurning : { true, false })
        {
            mpImpl->shared.say(FEEL_MOTION, writeMotionWish(pad, isTurning, isWanted ? OFTEN : 0));
        }
    }

    std::vector<std::string> Host::takeTroubles()
    {
        const std::lock_guard<std::mutex> lock(mpImpl->shared.mutex);
        return std::exchange(mpImpl->shared.troubles, {});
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
        shared.isEndWanted = shared.isEndWanted || (gone > 0 && shared.stream.has_value() && shared.stream->phone == name);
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

    // Whoever talks about a stream
    void Host::Impl::serve(Streamer& streamer, std::list<Caller>& callers)
    {
        accept(talk, callers, nullptr);
        for (Caller& caller : callers)
        {
            caller.update();
            streamer.hear(caller);
        }
        callers.remove_if([](const Caller& caller) { return caller.isGone(); });
        CORE_ASSERT(callers.size() <= MOST_CALLERS);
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
        std::list<Caller> talkers;
        asio::error_code error;
        const auto place = [this](int from) { return (std::uint16_t)(port + from); };
        Streamer streamer(identity, shared, sender, soundSender, { settings.reach, talk.local_endpoint(error).port(), place(VIDEO_PORT), place(CONTROL_PORT), place(SOUND_PORT) });
        Answerer answerer(identity, shared, streamer, { settings.name, port, place(SECURE_PORT) });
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
            serve(streamer, talkers);
            streamer.update(NAP);
        }
    }
}
