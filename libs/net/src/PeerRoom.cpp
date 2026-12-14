#include "net/PeerRoom.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstring>

#include "core/Assert.h"
#include "net/Json.h"

#include "Platform.h"

namespace net
{
    namespace
    {
        using json = nlohmann::json;
        const double kOfferEvery = 2.5;
        const double kGiveUpAfter = 30.0;
        const double kLinkTimeout = 25.0;
        const double kDirectWait = 10.0; // How long a direct link gets to open before the relays carry the game instead
        const double kRelayTimeout = 30.0; // To open a relayed link, once one side has switched
        const double kRelaySilence = 10.0; // An open relayed link quiet this long is gone
        const double kFlushEvery = 1.0 / 30.0;
        const double kResendAfter = 0.4;
        const double kHelloEvery = 1.0;
        const double kKeepaliveEvery = 1.0;
        const std::size_t kMaxSurePerFlush = 16;
        const std::uint32_t kMaxEarly = 4096; // How far ahead a sure message may come
        const int kMaxEvents = 4096; // Handled in one update; the rest wait for the next

        const char kBase64[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";

        std::string toBase64(const std::vector<std::uint8_t>& data)
        {
            static_assert(sizeof(kBase64) == 65, "64 digits and the end mark");
            std::string out;
            out.reserve((data.size() + 2) / 3 * 4);
            for (std::size_t index = 0; index < data.size(); index += 3)
            {
                std::uint32_t chunk = (std::uint32_t)data[index] << 16;
                if (index + 1 < data.size())
                {
                    chunk |= (std::uint32_t)data[index + 1] << 8;
                }
                if (index + 2 < data.size())
                {
                    chunk |= data[index + 2];
                }
                out += kBase64[(chunk >> 18) & 63];
                out += kBase64[(chunk >> 12) & 63];
                out += index + 1 < data.size() ? kBase64[(chunk >> 6) & 63] : '=';
                out += index + 2 < data.size() ? kBase64[chunk & 63] : '=';
            }
            CORE_ASSERT(out.size() == (data.size() + 2) / 3 * 4);
            return out;
        }

        std::vector<std::uint8_t> fromBase64(const std::string& text)
        {
            std::vector<std::uint8_t> out;
            std::uint32_t chunk = 0;
            int bits = 0;
            for (char letter : text)
            {
                const char* pFound = letter == '\0' ? nullptr : std::strchr(kBase64, letter);
                if (pFound == nullptr)
                {
                    continue; // Padding, or anything else that isn't a digit
                }
                chunk = (chunk << 6) | (std::uint32_t)(pFound - kBase64);
                bits += 6;
                if (bits >= 8)
                {
                    bits -= 8;
                    out.push_back((std::uint8_t)((chunk >> bits) & 0xFF));
                }
            }
            CORE_ASSERT(bits < 8);
            CORE_ASSERT(out.size() <= text.size());
            return out;
        }

    }

    struct PeerRoom::RelayMessage
    {
        json body;
    };

    PeerRoom::PeerRoom(const std::string& gameName, int maxGuests) : mRendezvous(gameName), mMaxGuests(maxGuests)
    {
        CORE_ASSERT(maxGuests > 0);
    }

    PeerRoom::~PeerRoom()
    {
        close();
    }

    std::string PeerRoom::normalizeCode(const std::string& typed)
    {
        std::string code;
        for (char letter : typed)
        {
            char upper = (char)std::toupper((unsigned char)letter);
            if (std::string(Rendezvous::CODE_LETTERS).find(upper) != std::string::npos)
            {
                code += upper;
            }
        }
        CORE_ASSERT(code.size() <= typed.size());
        return code.substr(0, CODE_LENGTH);
    }

    void PeerRoom::host()
    {
        if (!CORE_ASSERT(mMaxGuests > 0))
        {
            return;
        }
        close();
        mHost = true;
        mActive = true;
        mAccepting = true;
        mCode = mRendezvous.makeCode(CODE_LENGTH);
        mMyId = "host";
        mNextDevice = 1;
        CORE_ASSERT(mCode.size() == (std::size_t)CODE_LENGTH);
        CORE_ASSERT(mLinks.empty());
        mRendezvous.listen(mCode, mMyId);
    }

    void PeerRoom::join(const std::string& code)
    {
        CORE_ASSERT(code.size() == (std::size_t)CODE_LENGTH);
        close();
        mHost = false;
        mActive = true;
        mCode = code;
        mMyId = mRendezvous.makeId();
        mAnswered = false;
        mStartedAt = -1.0;
        mLastOfferAt = -100.0;
        mRendezvous.listen(mCode, mMyId);
        Link link;
        link.id = "host";
        link.pLink = std::make_unique<PeerLink>();
        link.pLink->createOffer();
        mLinks.push_back(std::move(link));
        CORE_ASSERT(!mMyId.empty());
    }

    void PeerRoom::close()
    {
        for (Link& link : mLinks)
        {
            sayGoodbye(link);
            link.pLink->close();
        }
        mLinks.clear();
        mRendezvous.close();
        CORE_ASSERT(mLinks.empty());
        CORE_ASSERT(mRendezvous.getRelayCount() == 0);
        mEvents.clear();
        mActive = false;
        mOffer.clear();
    }

    void PeerRoom::drop(int device)
    {
        if (!CORE_ASSERT(device >= 0))
        {
            return;
        }
        for (std::size_t i = 0; i < mLinks.size(); i++)
        {
            if (mLinks[i].device == device && (mHost || device == 0))
            {
                sayGoodbye(mLinks[i]);
                mLinks[i].pLink->close();
                mLinks.erase(mLinks.begin() + (std::ptrdiff_t)i);
                return;
            }
        }
    }

    // Through the relays; a direct link closing says it by itself
    void PeerRoom::sayGoodbye(const Link& link)
    {
        if (link.relayed)
        {
            mRendezvous.send(link.id, writeMessage(json{ { "t", "bye" } }));
        }
    }

    void PeerRoom::addMessage(int device, std::vector<std::uint8_t> data, Delivery delivery)
    {
        CORE_ASSERT(mActive);
        CORE_ASSERT(device >= 0);
        Event event;
        event.type = EventType::MESSAGE;
        event.device = device;
        event.data = std::move(data);
        event.reliable = delivery == Delivery::RELIABLE;
        mEvents.push_back(std::move(event));
    }

    void PeerRoom::setAccepting(bool accepting, const std::string& reason)
    {
        mAccepting = accepting;
        mRefusal = reason;
    }

    bool PeerRoom::isGuestConnected() const
    {
        return !mHost && !mLinks.empty() && mLinks[0].open;
    }

    bool PeerRoom::isRelayed() const
    {
        return std::any_of(mLinks.begin(), mLinks.end(), [](const Link& link) { return link.open && link.relayed; });
    }

    void PeerRoom::openLink(Link& link)
    {
        if (!CORE_ASSERT(!link.id.empty()))
        {
            return;
        }
        if (!CORE_ASSERT(link.pLink != nullptr))
        {
            return;
        }
        if (link.open)
        {
            return;
        }
        link.open = true;
        link.device = 0;
        if (mHost)
        {
            link.device = mNextDevice;
            mNextDevice++;
        }
        Event joined;
        joined.type = EventType::JOINED;
        joined.device = link.device;
        mEvents.push_back(std::move(joined));
    }

    void PeerRoom::startRelay(Link& link)
    {
        if (!CORE_ASSERT(mActive))
        {
            return;
        }
        if (!CORE_ASSERT(link.pLink != nullptr) || !CORE_ASSERT(!link.id.empty()))
        {
            return;
        }
        if (link.relayed)
        {
            return;
        }
        link.relayed = true;
        link.relayedAt = mNow;
        link.lastHeard = mNow;
        link.lastFlush = mNow;
        link.pLink->close();
        sendHello(link);
    }

    void PeerRoom::sendHello(Link& link)
    {
        CORE_ASSERT(link.relayed);
        link.lastHello = mNow;
        link.lastSent = mNow;
        mRendezvous.send(link.id, writeMessage(json{ { "t", "relay" }, { "h", link.heardRelay } }));
    }

    void PeerRoom::relayHeard(Link& link, const RelayMessage& relayed)
    {
        if (!CORE_ASSERT(!mLinks.empty()))
        {
            return;
        }

        CORE_ASSERT(relayed.body.is_object());
        const std::string type = readText(relayed.body, "t");
        if (type == "bye")
        {
            link.byeHeard = true;
            return;
        }
        if (type != "relay" && type != "d")
        {
            return;
        }

        noteSwitched(link, relayed);
        openLink(link);
        if (type != "d")
        {
            return;
        }
        const std::uint32_t ack = (std::uint32_t)readNumber(relayed.body, "a");
        // Bounded: takes one off each time
        while (!link.unacked.empty() && link.unacked.front().seq < ack)
        {
            link.unacked.pop_front();
        }
        readSure(link, relayed);
        readFast(link, relayed);
    }

    void PeerRoom::noteSwitched(Link& link, const RelayMessage& relayed)
    {
        CORE_ASSERT(link.pLink != nullptr);
        const bool wasRelayed = link.relayed;
        const bool wasHeard = link.heardRelay;
        link.heardRelay = true; // Either message means they have switched to the relays
        link.lastHeard = mNow;
        if (!wasRelayed)
        {
            startRelay(link); // Our hello already says we heard them
        }
        else if (readText(relayed.body, "t") == "relay" && !readFlag(relayed.body, "h"))
        {
            sendHello(link); // They haven't heard us yet
        }
        if (!wasHeard)
        {
            link.lastFlush = mNow;
        }
        CORE_ASSERT(link.relayed);
    }

    void PeerRoom::readSure(Link& link, const RelayMessage& relayed)
    {
        if (!CORE_ASSERT(link.relayed) || !CORE_ASSERT(relayed.body.is_object()))
        {
            return;
        }

        const json& sure = readList(relayed.body, "r");
        link.ackOwed = link.ackOwed || !sure.empty();
        for (const json& entry : sure)
        {
            if (!entry.is_array() || entry.size() != 2 || !entry[0].is_number_unsigned() || !entry[1].is_string())
            {
                continue;
            }
            const std::uint64_t seq = entry[0].get<std::uint64_t>();
            if (seq >= link.nextReceiveSeq && seq < (std::uint64_t)link.nextReceiveSeq + kMaxEarly)
            {
                link.early.emplace((std::uint32_t)seq, fromBase64(entry[1].get<std::string>()));
            }
        }
        CORE_ASSERT(link.early.size() <= kMaxEarly);

        // Everything that's now in order
        for (std::uint32_t i = 0; i < kMaxEarly; i++)
        {
            const std::map<std::uint32_t, std::vector<std::uint8_t>>::iterator next = link.early.find(link.nextReceiveSeq);
            if (next == link.early.end())
            {
                return;
            }
            addMessage(link.device, std::move(next->second), Delivery::RELIABLE);
            link.early.erase(next);
            ++link.nextReceiveSeq;
        }
    }

    void PeerRoom::readFast(const Link& link, const RelayMessage& relayed)
    {
        if (!CORE_ASSERT(link.relayed) || !CORE_ASSERT(relayed.body.is_object()))
        {
            return;
        }
        for (const json& entry : readList(relayed.body, "u"))
        {
            if (entry.is_string())
            {
                addMessage(link.device, fromBase64(entry.get<std::string>()), Delivery::UNRELIABLE);
            }
        }
    }

    void PeerRoom::flushRelay(Link& link)
    {
        if (!CORE_ASSERT(link.relayed) || !CORE_ASSERT(link.pLink != nullptr))
        {
            return;
        }
        if (!link.heardRelay)
        {
            if (mNow - link.lastHello > kHelloEvery)
            {
                sendHello(link);
            }
            return;
        }
        if (mNow - link.lastFlush < kFlushEvery)
        {
            return;
        }
        link.lastFlush = mNow;
        json sure = json::array();
        for (Link::Unacked& waiting : link.unacked)
        {
            if (sure.size() >= kMaxSurePerFlush)
            {
                break;
            }
            if (mNow - waiting.sentAt >= kResendAfter)
            {
                waiting.sentAt = mNow;
                sure.push_back(json::array({ waiting.seq, toBase64(waiting.data) }));
            }
        }
        json fast = json::array();
        for (const std::pair<const unsigned char, std::vector<std::uint8_t>>& entry : link.latestFast)
        {
            fast.push_back(toBase64(entry.second));
        }
        link.latestFast.clear();
        if (sure.empty() && fast.empty() && !link.ackOwed && mNow - link.lastSent < kKeepaliveEvery)
        {
            return;
        }
        json message{ { "t", "d" }, { "a", link.nextReceiveSeq } };
        if (!sure.empty())
        {
            message["r"] = std::move(sure);
        }
        if (!fast.empty())
        {
            message["u"] = std::move(fast);
        }
        mRendezvous.send(link.id, writeMessage(message));
        link.ackOwed = false;
        link.lastSent = mNow;
    }

    PeerRoom::Link* PeerRoom::findById(const std::string& id)
    {
        if (!CORE_ASSERT(!id.empty()))
        {
            return nullptr;
        }
        for (Link& link : mLinks)
        {
            if (link.id == id)
            {
                return &link;
            }
        }
        return nullptr;
    }

    void PeerRoom::fail(const std::string& reason)
    {
        CORE_ASSERT(!reason.empty());
        Event event;
        event.type = EventType::FAILED;
        event.reason = reason;
        close();
        mEvents.push_back(std::move(event));
    }

    void PeerRoom::hostHeard(const std::string& from, const std::string& text)
    {
        if (!CORE_ASSERT(!mCode.empty()))
        {
            return;
        }
        if (!CORE_ASSERT(mHost))
        {
            return;
        }

        const json message = parseMessage(text);
        if (!message.is_object() || from.empty() || from == "host")
        {
            return;
        }
        Link* pKnown = findById(from);
        if (pKnown != nullptr && readText(message, "t") != "offer")
        {
            relayHeard(*pKnown, RelayMessage{ message });
            return;
        }
        if (readText(message, "t") != "offer")
        {
            return;
        }
        if (pKnown != nullptr)
        {
            if (!pKnown->open && !pKnown->relayed && !pKnown->answer.empty() && mNow - pKnown->answeredAt > kOfferEvery)
            {
                pKnown->answeredAt = mNow; // Still offering, so our answer never reached them
                mRendezvous.send(from, writeMessage(json{ { "t", "answer" }, { "sdp", pKnown->answer } }));
            }
            return;
        }
        if (!mAccepting || (int)mLinks.size() >= mMaxGuests)
        {
            std::string reason = !mAccepting && !mRefusal.empty() ? mRefusal : "That lobby is full";
            mRendezvous.send(from, writeMessage(json{ { "t", "full" }, { "why", reason } }));
            return;
        }
        Link link;
        link.id = from;
        link.pLink = std::make_unique<PeerLink>();
        link.startedAt = mNow;
        link.pLink->acceptOffer(readText(message, "sdp"));
        mLinks.push_back(std::move(link));
    }

    void PeerRoom::guestHeard(const std::string& text)
    {
        if (!CORE_ASSERT(!mCode.empty()))
        {
            return;
        }
        if (!CORE_ASSERT(!mHost))
        {
            return;
        }

        const json message = parseMessage(text);
        if (!message.is_object() || mLinks.empty())
        {
            return;
        }
        std::string type = readText(message, "t");
        if (type == "answer" && !mAnswered)
        {
            mAnswered = true;
            mLinks[0].directSince = platform::isRelayForced() ? mNow - kDirectWait : mNow;
            mLinks[0].pLink->acceptAnswer(readText(message, "sdp"));
        }
        else if (mAnswered && (type == "relay" || type == "d" || type == "bye"))
        {
            relayHeard(mLinks[0], RelayMessage{ message });
        }
        else if (type == "full" && !mAnswered)
        {
            fail(readText(message, "why", "That lobby is full"));
        }
    }

    void PeerRoom::readRendezvous()
    {
        CORE_ASSERT(!mCode.empty());
        CORE_ASSERT(mActive);
        Rendezvous::Message heard;
        for (int i = 0; i < kMaxEvents && mActive && mRendezvous.poll(heard); i++)
        {
            if (mHost)
            {
                hostHeard(heard.from, heard.text);
            }
            else
            {
                guestHeard(heard.text);
            }
        }
    }

    bool PeerRoom::checkRelayed(const Link& link, std::string& outWhy) const
    {
        CORE_ASSERT(link.relayedAt <= mNow);
        CORE_ASSERT(link.lastHeard <= mNow);
        CORE_ASSERT(link.relayed);
        if (link.byeHeard)
        {
            outWhy = "they left";
            return false;
        }
        if (link.open && mNow - link.lastHeard > kRelaySilence)
        {
            outWhy = "the relays went quiet";
            return false;
        }
        if (!link.open && mNow - link.relayedAt > kRelayTimeout)
        {
            outWhy = "neither a direct link nor the relays could connect you";
            return false;
        }
        return true;
    }

    void PeerRoom::noteDescription(Link& link, const std::string& description)
    {
        if (!CORE_ASSERT(!link.id.empty()) || !CORE_ASSERT(link.pLink != nullptr))
        {
            return;
        }
        CORE_ASSERT(!description.empty());
        if (!mHost)
        {
            mOffer = description;
            return;
        }
        link.answer = description;
        link.answeredAt = mNow;
        link.directSince = platform::isRelayForced() ? mNow - kDirectWait : mNow;
        mRendezvous.send(link.id, writeMessage(json{ { "t", "answer" }, { "sdp", description } }));
    }

    bool PeerRoom::readLink(Link& link, std::string& outWhy)
    {
        if (!CORE_ASSERT(link.pLink != nullptr) || !CORE_ASSERT(!link.relayed))
        {
            return false;
        }

        PeerEvent event;
        for (int i = 0; i < kMaxEvents && link.pLink->pollEvent(event); i++)
        {
            switch (event.type)
            {
            case PeerEventType::DESCRIPTION:
                noteDescription(link, event.text);
                break;
            case PeerEventType::OPENED:
                openLink(link);
                break;
            case PeerEventType::MESSAGE:
                if (link.open)
                {
                    addMessage(link.device, std::move(event.data), event.reliable ? Delivery::RELIABLE : Delivery::UNRELIABLE);
                }
                break;
            case PeerEventType::CLOSED:
            case PeerEventType::FAILED:
                if (link.open || (!mHost && !mAnswered))
                {
                    outWhy = event.text;
                    return false;
                }
                link.directSince = mNow - kDirectWait; // The relays can still carry it
                break;
            }
        }
        return true;
    }

    bool PeerRoom::updateLink(Link& link, std::string& outWhy)
    {
        if (!CORE_ASSERT(mActive))
        {
            return false;
        }
        if (!CORE_ASSERT(link.pLink != nullptr))
        {
            return false;
        }
        if (link.relayed)
        {
            flushRelay(link);
            return checkRelayed(link, outWhy);
        }
        if (!readLink(link, outWhy))
        {
            return false;
        }
        if (link.open)
        {
            return true;
        }

        if (link.directSince && mNow - *link.directSince >= kDirectWait)
        {
            startRelay(link);
            return true;
        }
        if (mHost && mNow - link.startedAt > kLinkTimeout)
        {
            outWhy = link.answer.empty() ? "no answer was made" : "the direct connection timed out";
            return false;
        }
        return true;
    }

    bool PeerRoom::removeLink(std::size_t index, const std::string& why)
    {
        CORE_ASSERT(mLinks[index].pLink != nullptr);
        if (!CORE_ASSERT(index < mLinks.size()))
        {
            return true;
        }
        const bool wasOpen = mLinks[index].open;
        const int device = mLinks[index].device;
        mLinks[index].pLink->close();
        mLinks.erase(mLinks.begin() + (std::ptrdiff_t)index);
        if (!mHost)
        {
            fail(wasOpen ? "Lost the connection to the host" : "Couldn't connect to the host. " + why);
            return false;
        }

        Event event;
        event.type = wasOpen ? EventType::LEFT : EventType::GUEST_FAILED;
        if (wasOpen)
        {
            event.device = device;
        }
        else
        {
            event.reason = why;
        }
        mEvents.push_back(std::move(event));
        return true;
    }

    void PeerRoom::guestChecks()
    {
        CORE_ASSERT(!mHost);
        CORE_ASSERT(mStartedAt >= 0.0);
        if (isGuestConnected())
        {
            if (!mLinks[0].relayed && mRendezvous.getRelayCount() > 0)
            {
                mRendezvous.close(); // The link is up; the relays are no longer needed
            }
            return;
        }

        if (mAnswered)
        {
            if (mNow - mStartedAt > kGiveUpAfter + kDirectWait + kRelayTimeout)
            {
                fail("The host answered, but neither a direct link nor the relays could connect you");
            }
            return;
        }
        if (!mOffer.empty() && mNow - mLastOfferAt > kOfferEvery)
        {
            mLastOfferAt = mNow;
            mRendezvous.send("host", writeMessage(json{ { "t", "offer" }, { "sdp", mOffer } }));
        }
        if (mNow - mStartedAt > kGiveUpAfter)
        {
            fail(mRendezvous.getConnectedCount() == 0 ? "Couldn't reach any relay. Check the internet connection."
                                                      : "No lobby with that code answered");
        }
    }

    void PeerRoom::update(double now)
    {
        if (!CORE_ASSERT(std::isfinite(now)) || !CORE_ASSERT(now >= 0.0))
        {
            return;
        }
        mNow = now;
        if (!mActive)
        {
            return;
        }
        if (mStartedAt < 0.0)
        {
            mStartedAt = now;
        }
        mRendezvous.update(now);
        readRendezvous();

        const std::size_t links = mActive ? mLinks.size() : 0;
        std::size_t index = 0;
        for (std::size_t i = 0; i < links; i++)
        {
            std::string why;
            if (updateLink(mLinks[index], why))
            {
                index++;
            }
            else if (!removeLink(index, why))
            {
                return;
            }
        }
        if (mActive && !mHost)
        {
            guestChecks();
        }
    }

    bool PeerRoom::poll(Event& outEvent)
    {
        if (mEvents.empty())
        {
            return false;
        }
        outEvent = std::move(mEvents.front());
        mEvents.pop_front();
        return true;
    }

    bool PeerRoom::send(int device, const std::vector<std::uint8_t>& data, Delivery delivery)
    {
        if (!CORE_ASSERT(device >= 0) || !CORE_ASSERT(!data.empty()))
        {
            return false;
        }
        for (Link& link : mLinks)
        {
            if (!link.open || link.device != device)
            {
                continue;
            }
            if (!link.relayed)
            {
                return link.pLink->send(data, delivery);
            }
            if (delivery == Delivery::RELIABLE)
            {
                link.unacked.push_back(Link::Unacked{ link.nextSendSeq, data });
                link.nextSendSeq++;
            }
            else
            {
                link.latestFast[data[0]] = data; // Each kind repeats what wasn't acknowledged, so only the newest matters
            }
            return true;
        }
        return false;
    }
}
