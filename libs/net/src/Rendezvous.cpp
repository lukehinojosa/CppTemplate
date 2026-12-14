#include "net/Rendezvous.h"

#include <cctype>
#include <cmath>

#include "net/Json.h"
#include "core/Assert.h"

namespace net
{
    namespace
    {
        using json = nlohmann::json;

        const char* const kBrokers[] = {
            "wss://broker.emqx.io:8084/mqtt",
            "wss://broker.hivemq.com:8884/mqtt",
            "wss://test.mosquitto.org:8081/mqtt",
        };
        const double kRetrySeconds = 5.0;
        const std::size_t kMaxQueued = 32;
        const std::size_t kMaxPacket = 1024 * 1024; // Longer than any message of ours
        const std::size_t kMaxSeen = 4096;
        const int kMaxEvents = 1024; // Handled in one update; the rest wait for the next
    }

    // One public service messages can travel through
    struct Rendezvous::Relay
    {
        virtual ~Relay() = default;
        virtual void listen(const std::string& code, const std::string& id, const std::string& token) = 0;
        virtual void send(const std::string& to, const std::string& envelope) = 0;
        virtual void update(double now, std::vector<std::string>& outEnvelopes) = 0;
        virtual bool isConnected() const = 0;
        virtual void close() = 0;
    };

    namespace
    {
        // Just enough MQTT 3.1.1 over a WebSocket: connect, subscribe to our own topic, publish to others' topics
        class MqttRelay : public Rendezvous::Relay
        {
        public:
            MqttRelay(std::string url, const std::string& gameName) : mUrl(std::move(url)), mTopicRoot(gameName + "/v1/") {}

            void listen(const std::string& code, const std::string& id, const std::string& token) override
            {
                mCode = code;
                mId = id;
                mClientId = "ct" + token;
                mRetryAt = 0.0;
                mGivenUp = false;
                connect();
            }

            void send(const std::string& to, const std::string& envelope) override
            {
                if (!CORE_ASSERT(!mCode.empty()) || !CORE_ASSERT(!to.empty()))
                {
                    return;
                }
                std::string topic = mTopicRoot + mCode + "/" + to;
                if (!mSubscribed)
                {
                    if (mQueue.size() < kMaxQueued)
                    {
                        mQueue.push_back({ topic, envelope });
                    }
                    return;
                }
                publish(topic, envelope);
            }

            void update(double now, std::vector<std::string>& outEnvelopes) override
            {
                if (!CORE_ASSERT(std::isfinite(now)))
                {
                    return;
                }

                mNow = now;
                SocketEvent event;
                for (int i = 0; i < kMaxEvents && mSocket.pollEvent(event); i++)
                {
                    if (event.type == SocketEventType::OPENED)
                    {
                        sendConnect();
                    }
                    else if (event.type == SocketEventType::BINARY)
                    {
                        mBuffer.insert(mBuffer.end(), event.binary.begin(), event.binary.end());
                        readPackets(outEnvelopes);
                    }
                    else if (event.type == SocketEventType::CLOSED || event.type == SocketEventType::FAILED)
                    {
                        dropped();
                    }
                }
                if (!mCode.empty() && !mConnecting && !mSubscribed && !mGivenUp && now >= mRetryAt)
                {
                    connect();
                }
                if (mSubscribed && now - mLastPing > 20.0)
                {
                    mLastPing = now;
                    const std::uint8_t ping[] = { 0xC0, 0x00 };
                    if (!mSocket.sendBinary(ping, sizeof(ping)))
                    {
                        dropped();
                    }
                }
            }

            bool isConnected() const override { return mSubscribed; }

            void close() override
            {
                if (mSocket.isOpen())
                {
                    const std::uint8_t disconnect[] = { 0xE0, 0x00 };
                    (void)mSocket.sendBinary(disconnect, sizeof(disconnect)); // Only polite; the socket closes either way
                }
                mSocket.close();
                mCode.clear();
                mSubscribed = false;
                mConnecting = false;
                mQueue.clear();
                mBuffer.clear();
                CORE_ASSERT(!mSocket.isOpen());
            }

        private:
            void connect()
            {
                if (!CORE_ASSERT(!mUrl.empty()) || !CORE_ASSERT(!mClientId.empty()))
                {
                    return;
                }
                mConnecting = true;
                mSubscribed = false;
                mBuffer.clear();
                mSocket.open(mUrl, "mqtt");
            }

            void dropped()
            {
                CORE_ASSERT(mFailures >= 0);
                CORE_ASSERT(std::isfinite(mNow));
                mSocket.close();
                mConnecting = false;
                mSubscribed = false;
                mRetryAt = mNow + kRetrySeconds;
                mFailures++;
                mGivenUp = mFailures > 6; // A broker that keeps failing is left alone; the others carry on
            }

            static constexpr std::size_t MAX_LENGTH = 128 * 128 * 128 * 128;

            static void putLength(std::vector<std::uint8_t>& out, std::size_t length)
            {
                CORE_ASSERT(length < MAX_LENGTH);
                // Bounded: a length is 4 bytes at most, 7 bits in each
                for (int i = 0; i < 4 && (i == 0 || length > 0); i++)
                {
                    const std::uint8_t byte = (std::uint8_t)(length % 128);
                    length /= 128;
                    out.push_back(length > 0 ? (std::uint8_t)(byte | 0x80) : byte);
                }
                CORE_ASSERT(length == 0);
            }

            static void putString(std::vector<std::uint8_t>& out, const std::string& text)
            {
                CORE_ASSERT(text.size() <= 65535);
                out.push_back((std::uint8_t)((text.size() >> 8) & 0xFF));
                out.push_back((std::uint8_t)(text.size() & 0xFF));
                out.insert(out.end(), text.begin(), text.end());
            }

            void sendPacket(std::uint8_t header, const std::vector<std::uint8_t>& body)
            {
                CORE_ASSERT(header != 0);
                if (!CORE_ASSERT(body.size() <= kMaxPacket))
                {
                    return;
                }
                std::vector<std::uint8_t> packet{ header };
                putLength(packet, body.size());
                packet.insert(packet.end(), body.begin(), body.end());
                if (!mSocket.sendBinary(packet.data(), packet.size()))
                {
                    dropped();
                }
            }

            void sendConnect()
            {
                if (!CORE_ASSERT(mConnecting) || !CORE_ASSERT(!mClientId.empty()))
                {
                    return;
                }
                std::vector<std::uint8_t> body;
                putString(body, "MQTT");
                body.push_back(4); // Protocol level 3.1.1
                body.push_back(0x02); // Clean session
                body.push_back(0);
                body.push_back(60); // Keepalive seconds
                putString(body, mClientId);
                sendPacket(0x10, body);
            }

            void subscribe()
            {
                if (!CORE_ASSERT(!mCode.empty()) || !CORE_ASSERT(!mId.empty()))
                {
                    return;
                }
                std::vector<std::uint8_t> body{ 0x00, 0x01 };
                putString(body, mTopicRoot + mCode + "/" + mId);
                body.push_back(0); // At most once
                sendPacket(0x82, body);
            }

            void publish(const std::string& topic, const std::string& payload)
            {
                if (!CORE_ASSERT(!topic.empty()) || !CORE_ASSERT(mSubscribed))
                {
                    return;
                }
                std::vector<std::uint8_t> body;
                putString(body, topic);
                body.insert(body.end(), payload.begin(), payload.end());
                sendPacket(0x30, body);
            }

            // How long the first packet is, and where its body starts; false until enough has arrived to tell
            [[nodiscard]] bool readLength(std::size_t& outLength, std::size_t& outOffset) const
            {
                if (!CORE_ASSERT(mBuffer.size() >= 2))
                {
                    return false;
                }

                outLength = 0;
                for (std::size_t i = 0; i < 4 && i + 1 < mBuffer.size(); i++)
                {
                    const std::uint8_t byte = mBuffer[i + 1];
                    outLength |= (std::size_t)(byte & 0x7F) << (i * 7);
                    if ((byte & 0x80) == 0)
                    {
                        CORE_ASSERT(outLength < MAX_LENGTH);
                        outOffset = i + 2;
                        return true;
                    }
                }
                return false;
            }

            void readPackets(std::vector<std::string>& outEnvelopes)
            {

                // Bounded: takes a whole packet out each time, or stops
                while (mBuffer.size() >= 2)
                {
                    std::size_t length = 0;
                    std::size_t offset = 0;
                    const bool isComplete = readLength(length, offset);
                    const bool isMalformed = !isComplete && mBuffer.size() > 4; // A length is 4 bytes at most
                    if (isMalformed || length > kMaxPacket)
                    {
                        dropped();
                        return;
                    }
                    if (!isComplete || mBuffer.size() < offset + length)
                    {
                        CORE_ASSERT(mBuffer.size() <= kMaxPacket + 5);
                        return; // The rest is still on its way
                    }
                    readPacket(offset, length, outEnvelopes);
                    mBuffer.erase(mBuffer.begin(), mBuffer.begin() + (std::ptrdiff_t)(offset + length));
                }
            }

            void readPacket(std::size_t offset, std::size_t length, std::vector<std::string>& outEnvelopes)
            {
                if (!CORE_ASSERT(offset >= 2) || !CORE_ASSERT(offset + length <= mBuffer.size()))
                {
                    return;
                }
                const std::uint8_t type = mBuffer[0] >> 4;
                const std::uint8_t flags = mBuffer[0] & 0x0F;
                const std::uint8_t* pBody = mBuffer.data() + offset;
                if (type == 2 && length >= 2)
                {
                    if (pBody[1] == 0)
                    {
                        subscribe();
                    }
                    else
                    {
                        mGivenUp = true;
                    }
                }
                else if (type == 9)
                {
                    noteSubscribed();
                }
                else if (type == 3 && length >= 2)
                {
                    const std::size_t topicLength = ((std::size_t)pBody[0] << 8) | pBody[1];
                    const std::size_t start = 2 + topicLength + (((flags >> 1) & 3) > 0 ? 2 : 0);
                    if (start <= length)
                    {
                        outEnvelopes.emplace_back(reinterpret_cast<const char*>(pBody + start), length - start);
                    }
                }
            }

            void noteSubscribed()
            {
                if (!CORE_ASSERT(!mCode.empty()))
                {
                    return;
                }
                mConnecting = false;
                mSubscribed = true;
                mFailures = 0;
                mLastPing = mNow;
                CORE_ASSERT(mQueue.size() <= kMaxQueued);
                for (const std::pair<std::string, std::string>& queued : mQueue)
                {
                    publish(queued.first, queued.second);
                }
                mQueue.clear();
            }

            std::string mUrl;
            std::string mTopicRoot;
            std::string mCode;
            std::string mId;
            std::string mClientId;
            WebSocket mSocket;
            std::vector<std::uint8_t> mBuffer;
            std::vector<std::pair<std::string, std::string>> mQueue;
            bool mConnecting = false;
            bool mSubscribed = false;
            bool mGivenUp = false;
            int mFailures = 0;
            double mNow = 0.0;
            double mRetryAt = 0.0;
            double mLastPing = 0.0;
        };
    }

    const char* const Rendezvous::CODE_LETTERS = "ABCDEFGHJKLMNPQRSTUVWXYZ23456789";

    Rendezvous::Rendezvous(const std::string& gameName) : mRandom(std::random_device{}())
    {
        for (char letter : gameName)
        {
            if (std::isalnum((unsigned char)letter))
            {
                mGameName += (char)std::tolower((unsigned char)letter);
            }
        }
        if (mGameName.empty())
        {
            mGameName = "game";
        }
    }

    Rendezvous::~Rendezvous()
    {
        close();
    }

    std::string Rendezvous::makeId()
    {
        static const char kLetters[] = "abcdefghijklmnopqrstuvwxyz0123456789";
        std::uniform_int_distribution<int> pick(0, (int)sizeof(kLetters) - 2);
        std::string id(12, ' ');
        for (char& letter : id)
        {
            letter = kLetters[pick(mRandom)];
        }
        CORE_ASSERT(id.find(' ') == std::string::npos);
        return id;
    }

    std::string Rendezvous::makeCode(int length)
    {
        if (!CORE_ASSERT(length > 0) || !CORE_ASSERT(length <= 64))
        {
            return {};
        }
        std::uniform_int_distribution<int> pick(0, 31);
        std::string code((std::size_t)length, ' ');
        for (char& letter : code)
        {
            letter = CODE_LETTERS[pick(mRandom)];
        }
        return code;
    }

    void Rendezvous::listen(const std::string& code, const std::string& id)
    {
        if (!CORE_ASSERT(!code.empty()) || !CORE_ASSERT(!id.empty()))
        {
            return;
        }
        close();
        mId = id;
        for (const char* broker : kBrokers)
        {
            mRelays.push_back(std::make_unique<MqttRelay>(broker, mGameName));
        }
        for (std::unique_ptr<Relay>& pRelay : mRelays)
        {
            pRelay->listen(code, id, makeId());
        }
    }

    void Rendezvous::send(const std::string& to, const std::string& text)
    {
        if (!CORE_ASSERT(!to.empty()) || !CORE_ASSERT(!mId.empty()))
        {
            return;
        }
        const std::string envelope = writeMessage(json{ { "m", makeId() }, { "f", mId }, { "t", to }, { "b", text } });
        for (std::unique_ptr<Relay>& pRelay : mRelays)
        {
            pRelay->send(to, envelope);
        }
    }

    void Rendezvous::close()
    {
        for (std::unique_ptr<Relay>& pRelay : mRelays)
        {
            pRelay->close();
        }
        mRelays.clear();
        mInbox.clear();
    }

    void Rendezvous::update(double now)
    {
        if (!CORE_ASSERT(std::isfinite(now)))
        {
            return;
        }
        std::vector<std::string> envelopes;
        for (std::unique_ptr<Relay>& pRelay : mRelays)
        {
            pRelay->update(now, envelopes);
        }
        for (const std::string& envelope : envelopes)
        {
            deliver(envelope);
        }
    }

    void Rendezvous::deliver(const std::string& envelope)
    {
        // Anyone on a public broker could have sent this, so it may be any shape at all
        const json message = parseMessage(envelope);
        if (readText(message, "t") != mId)
        {
            return;
        }
        const std::string key = readText(message, "m");
        if (key.empty() || !mSeen.insert(key).second)
        {
            return; // The same message by another relay
        }
        mSeenOrder.push_back(key);
        if (mSeenOrder.size() > kMaxSeen)
        {
            mSeen.erase(mSeenOrder.front());
            mSeenOrder.pop_front();
        }
        CORE_ASSERT(mSeen.size() == mSeenOrder.size());
        mInbox.push_back(Message{ readText(message, "f"), readText(message, "b") });
    }

    bool Rendezvous::poll(Message& outMessage)
    {
        if (mInbox.empty())
        {
            return false;
        }
        CORE_ASSERT(mInbox.size() <= kMaxSeen);
        outMessage = std::move(mInbox.front());
        mInbox.pop_front();
        return true;
    }

    int Rendezvous::getConnectedCount() const
    {
        int count = 0;
        for (const std::unique_ptr<Relay>& pRelay : mRelays)
        {
            count += pRelay->isConnected() ? 1 : 0;
        }
        return count;
    }

    int Rendezvous::getRelayCount() const
    {
        return (int)mRelays.size();
    }
}
