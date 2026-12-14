#pragma once

#include <cstdint>
#include <deque>
#include <map>
#include <memory>
#include <optional>
#include <string>
#include <vector>

#include "PeerLink.h"
#include "Rendezvous.h"

namespace net
{
    // An online lobby with no server to run: the host gets a code to share and others join with it, from desktop or the
    // web. Devices link directly, or through public relays when they can't; the host is device 0, guests count from 1.
    class PeerRoom
    {
    public:
        enum class EventType
        {
            JOINED, // Host: a guest's link opened. Guest: ours to the host did.
            LEFT, // A link closed or gave up
            MESSAGE,
            FAILED, // Guest: the lobby couldn't be reached, with why
            GUEST_FAILED // Host: someone's link never opened, with why
        };

        struct Event
        {
            EventType type = EventType::LEFT;
            int device = 0;
            std::vector<std::uint8_t> data;
            bool reliable = false;
            std::string reason;
        };

        // The game's name keeps its codes apart from other games'
        explicit PeerRoom(const std::string& gameName, int maxGuests = 3);
        ~PeerRoom();

        void host();
        void join(const std::string& code);
        void close();
        void drop(int device);

        // Host: while false, new guests are told the lobby is full or mid-match
        void setAccepting(bool accepting, const std::string& reason = "");

        // Every frame, with a steady clock in seconds
        void update(double now);
        [[nodiscard]] bool poll(Event& outEvent); // Returns false once there are none left

        // Reliable messages all arrive, in order. Unreliable ones are quicker but may not, and through the relays only the
        // newest starting with each first byte is sent, so begin them with their kind. False when nobody is there to get it.
        [[nodiscard]] bool send(int device, const std::vector<std::uint8_t>& data, Delivery delivery);

        [[nodiscard]] bool isHost() const { return mHost; }
        [[nodiscard]] bool isActive() const { return mActive; }
        const std::string& getCode() const { return mCode; }
        int getRelaysUp() const { return mRendezvous.getConnectedCount(); }
        int getRelayCount() const { return mRendezvous.getRelayCount(); }
        [[nodiscard]] bool isGuestConnected() const;
        [[nodiscard]] bool isRelayed() const; // Any open link going through the public relays because a direct one couldn't be made

        static std::string normalizeCode(const std::string& typed); // Upper case, with anything a code never holds dropped
        static constexpr int CODE_LENGTH = 6;

    private:
        struct Link
        {
            std::string id; // Their id on the relays
            std::unique_ptr<PeerLink> pLink;
            int device = 0;
            bool open = false;
            double startedAt = 0.0;
            std::string answer; // Host: sent again while their offers keep coming, in case a relay lost it
            double answeredAt = 0.0;
            std::optional<double> directSince; // When both descriptions were in hand, to give up on a direct link in time

            // A link that goes through the public relays: numbered sure messages are sent until acknowledged
            struct Unacked
            {
                std::uint32_t seq = 0;
                std::vector<std::uint8_t> data;
                double sentAt = -100.0;
            };
            bool relayed = false;
            bool heardRelay = false; // They have switched too
            double relayedAt = 0.0;
            double lastHello = -100.0;
            double lastFlush = 0.0;
            double lastSent = 0.0;
            double lastHeard = 0.0;
            std::uint32_t nextSendSeq = 0;
            std::uint32_t nextReceiveSeq = 0;
            std::deque<Unacked> unacked;
            std::map<std::uint32_t, std::vector<std::uint8_t>> early; // Sure messages that came before an earlier one
            std::map<std::uint8_t, std::vector<std::uint8_t>> latestFast; // Only the newest of each kind is worth sending
            bool ackOwed = false;
            bool byeHeard = false;
        };

        struct RelayMessage;

        [[nodiscard]] Link* findById(const std::string& id);
        void hostHeard(const std::string& from, const std::string& text);
        void guestHeard(const std::string& text);
        void fail(const std::string& reason);
        void openLink(Link& link);
        void startRelay(Link& link);
        void sendHello(Link& link);
        void relayHeard(Link& link, const RelayMessage& relayed);
        void noteSwitched(Link& link, const RelayMessage& relayed);
        void readSure(Link& link, const RelayMessage& relayed);
        void readFast(const Link& link, const RelayMessage& relayed);
        void flushRelay(Link& link);
        void addMessage(int device, std::vector<std::uint8_t> data, Delivery delivery);
        void sayGoodbye(const Link& link);
        void readRendezvous();
        // These are false once the link is gone, with why
        [[nodiscard]] bool updateLink(Link& link, std::string& outWhy);
        [[nodiscard]] bool checkRelayed(const Link& link, std::string& outWhy) const;
        [[nodiscard]] bool readLink(Link& link, std::string& outWhy);
        void noteDescription(Link& link, const std::string& description);
        // False when that ends the whole lobby, as it does for a guest
        [[nodiscard]] bool removeLink(std::size_t index, const std::string& why);
        void guestChecks();

        Rendezvous mRendezvous;
        int mMaxGuests;
        std::vector<Link> mLinks; // The host's guests, or the guest's one link to the host
        std::deque<Event> mEvents;
        std::string mCode;
        std::string mMyId;
        std::string mOffer;
        bool mHost = false;
        bool mActive = false;
        bool mAccepting = true;
        std::string mRefusal;
        bool mAnswered = false;
        double mNow = 0.0;
        double mStartedAt = -1.0;
        double mLastOfferAt = -100.0;
        int mNextDevice = 1;
    };
}
