#pragma once

#include <atomic>
#include <chrono>
#include <mutex>

#include "Announcer.h"
#include "Caller.h"
#include "ControlChannel.h"
#include "moonlight/Host.h"
#include "moonlight/Pairing.h"

// What Host is made of. Only its thread uses it, but for what's shared.
namespace moonlight
{
    // Between that thread and the rest
    struct Shared
    {
        mutable std::mutex mutex; // For all of it
        Kept kept;
        bool hasChanged = false;
        std::vector<Game> games;
        HostNews news; // Without the phones, which are above
        std::string pin; // That was typed, until it's used
        std::string phoneName; // For the one that's being paired
        bool isRefused = false;
        std::string trouble; // See Host::setTrouble()
        std::optional<StreamWish> stream;
        bool isEndWanted = false; // Of that
        std::vector<Input> input; // From there, that nobody has taken yet
        std::vector<ControlChannel::Message> toSay; // To the phone
        std::vector<std::string> troubles; // Until they're taken

        void say(std::uint16_t kind, Bytes body);
        // Notes what was asked or went wrong. The same again counts once.
        void note(std::string text, bool isTrouble);
    };

    class Streamer;

    // Whether it's bound there and nothing else is, for this computer alone too
    [[nodiscard]] bool listen(asio::ip::tcp::acceptor& acceptor, std::uint16_t port, net::Reach reach);
    // Who this is, as it was kept or a new one. False when that failed or it's to stop.
    [[nodiscard]] bool prepare(Identity& identity, Shared& shared, const std::atomic<bool>& isStopping);

    // Whoever has that certificate, or null when it's none of them
    const Phone* findPhone(const std::vector<Phone>& phones, ByteView certificate);

    // Answers what Moonlight asks
    class Answerer
    {
    public:
        struct Place
        {
            std::string name;
            std::uint16_t port;
            std::uint16_t securePort;
        };

        Answerer(Identity& identity, Shared& shared, Streamer& streamer, Place place) : mPairing(identity), mShared(shared), mStreamer(streamer), mPlace(std::move(place)) {}

        // If they've asked for something by now
        void hear(Caller& caller);
        // Whoever waits for a PIN is told once it's there
        void update();
        // Before that one goes
        void letGo(const Caller& caller);

    private:
        using Clock = std::chrono::steady_clock;

        std::string answer(Caller& caller, const Request& request);
        std::string answerPlain(Caller& caller, const Request& request);
        std::string answerPhone(const Caller& caller, const Request& request);
        std::string describe(const Caller& caller, bool isPaired) const;
        std::string listGames() const;
        std::string showGame(std::string_view id) const;
        std::string beginPairing(Caller& caller, const Request& request);
        std::string goOnPairing(const Request& request);
        std::string finishPairing(std::string_view secret);
        void endPairing(HostNews::Outcome outcome);
        [[nodiscard]] bool isKnown(ByteView certificate) const;

        Pairing mPairing;
        Shared& mShared;
        Streamer& mStreamer;
        Place mPlace;
        Caller* mpWaiting = nullptr; // For a PIN
        std::string mPhone; // The address of the one that's being paired
        Clock::time_point mEnd{}; // Of that, once it has the PIN
    };

    // Has everyone on the networks this computer is in know that it's there, also as those change
    class Presence
    {
    public:
        Presence(std::string name, const std::string& id, std::uint16_t port);

        void update();

    private:
        using Clock = std::chrono::steady_clock;

        Announcer mAnnouncer;
        Announcement mOwn;
        std::vector<std::string> mAddresses;
        Clock::time_point mNext{};
    };
}
