#include "Streamer.h"

#include <algorithm>
#include <array>
#include <charconv>
#include <optional>
#include <thread>

#include "Crypto.h"
#include "HostParts.h"
#include "InputMessages.h"
#include "core/Assert.h"

namespace moonlight
{
    namespace
    {
        constexpr std::chrono::seconds PATIENCE(15); // Until it begins
        constexpr std::chrono::milliseconds GOODBYE(600);
        constexpr int LEAST_SIDE = 128;
        constexpr int MOST_SIDE = 4096; // Of H.264
        constexpr int MOST_RATE = 240;
        constexpr int LEAST_BITS = 500000;
        constexpr int USUAL_KILOBITS = 15000;
        constexpr int MOST_KILOBITS = 500000;
        constexpr int H264 = 0;
        constexpr int ENCRYPTED_SOUND = 0x20;

        constexpr std::uint16_t WHOLE_PLEASE = 0x0302;
        constexpr std::uint16_t LOST_SOME = 0x0301;
        constexpr std::uint16_t INPUT = 0x0206;
        constexpr std::uint16_t ENDED = 0x0109;
        constexpr std::array<std::uint8_t, 4> BY_CHOICE = { 0x80, 0x03, 0x00, 0x23 };

        std::string fail(int status, std::string_view message)
        {
            CORE_ASSERT(!message.empty());
            return XmlWriter(status, message).finish();
        }

        // As in "1280x720x60"
        [[nodiscard]] bool readMode(std::string_view text, StreamWish& wish)
        {
            std::array<int, 3> numbers{};
            const char* pFrom = text.data();
            const char* pEnd = text.data() + text.size();
            for (int& number : numbers)
            {
                const std::from_chars_result result = std::from_chars(pFrom, pEnd, number);
                if (result.ec != std::errc())
                {
                    return false;
                }
                pFrom = result.ptr != pEnd ? result.ptr + 1 : pEnd;
            }
            wish.width = numbers[0];
            wish.height = numbers[1];
            wish.rate = std::min(numbers[2], MOST_RATE);
            const auto fits = [](int side) { return side >= LEAST_SIDE && side <= MOST_SIDE; };
            CORE_ASSERT(pFrom <= pEnd);
            return fits(wish.width) && fits(wish.height) && wish.rate > 0;
        }

        // Which some send as one below nought
        std::uint32_t readWhole(std::string_view text)
        {
            std::int64_t number = 0;
            const std::from_chars_result result = std::from_chars(text.data(), text.data() + text.size(), number);
            return result.ec == std::errc() ? (std::uint32_t)number : 0;
        }

        // What's left for the video of what the phone allows for all of it
        int findBits(int kilobits)
        {
            constexpr int EXTRAS = 20; // Percent
            constexpr int REST = 500; // For everything around it
            const int most = std::clamp(kilobits, 1, MOST_KILOBITS) * (100 - EXTRAS) / 100;
            const int bits = (most - std::min(REST, most / 10)) * 1000;
            CORE_ASSERT(bits > 0 || kilobits < 10);
            return std::max(bits, LEAST_BITS);
        }
    }

    Streamer::~Streamer()
    {
        if (mStep != Step::NONE)
        {
            constexpr int ROUNDS = 20;
            constexpr std::uint32_t EACH = 10; // Milliseconds
            sayGoodbye();
            for (int i = 0; i < ROUNDS && mControl.isConnected(); i++)
            {
                mControl.update(EACH);
            }
            end();
        }
    }

    std::string Streamer::read(const Request& request, ByteView certificate, StreamWish& wish, SoundPackets::Shape& sound) const
    {
        if (!readMode(request.get("mode"), wish))
        {
            return "The editor can't show games at that size.";
        }
        sound.key = readHex(request.get("rikey")).value_or(Bytes());
        sound.number = readWhole(request.get("rikeyid"));
        wish.isHeardHere = request.get("localAudioPlayMode") == "1";
        if (sound.key.size() != KEY_SIZE)
        {
            return "This version of Moonlight is too old for the editor.";
        }
        const std::lock_guard<std::mutex> lock(mShared.mutex);
        if (!mShared.trouble.empty())
        {
            return mShared.trouble;
        }
        const std::string_view id = request.get("appid");
        const auto it = std::find_if(mShared.games.begin(), mShared.games.end(), [id](const Game& game) { return id.empty() || std::to_string(game.id) == id; });
        if (it == mShared.games.end())
        {
            return "That game isn't open in the editor any more.";
        }
        wish.game = it->id;
        const Phone* pPhone = findPhone(mShared.kept.phones, certificate);
        wish.phone = pPhone != nullptr ? pPhone->name : std::string();
        CORE_ASSERT(wish.game > 0);
        return {};
    }

    std::string Streamer::launch(const Caller& caller, const Request& request)
    {
        CORE_ASSERT(caller.isSecure());
        StreamWish wish;
        SoundPackets::Shape sound;
        const bool isBusy = mStep != Step::NONE && mStep != Step::LEAVING && !isSame(mCertificate, caller.getCertificate());
        const std::string trouble = isBusy ? "Another phone is playing right now." : read(request, caller.getCertificate(), wish, sound);
        if (!trouble.empty())
        {
            return fail(503, trouble);
        }
        end();
        mPhone = caller.getAddress();
        mCertificate.assign(caller.getCertificate().begin(), caller.getCertificate().end());
        mSecret = writeHex(mIdentity.makeSecret(8));
        const Bytes number = mIdentity.makeSecret(4);
        mControlNumber = (std::uint32_t)(number[0] | number[1] << 8 | number[2] << 16 | (number[3] & 0x7F) << 24) | 1u;
        const bool isOpen = mControl.open(mPlace.controlPort, mPlace.reach, { mPhone, mControlNumber, sound.key }) && mSender.open(mPlace.videoPort, mPlace.reach, { mPhone, mSecret }) &&
                            mSoundSender.open(mPlace.soundPort, mPlace.reach, { mPhone, mSecret });
        if (!isOpen)
        {
            end();
            return fail(503, "The editor couldn't open its ports for the stream.");
        }
        mSound = std::move(sound);
        mWish = wish;
        mWish.address = mPhone;
        mWish.number = ++mNumber;
        mStep = Step::LAUNCHED;
        mEnd = Clock::now() + PATIENCE;
        tell();
        XmlWriter writer;
        writer.add("sessionUrl0", "rtsp://" + caller.getOwnAddress() + ":" + std::to_string(mPlace.talkPort));
        writer.add(request.path == "/resume" ? "resume" : "gamesession", 1);
        CORE_ASSERT(mSecret.size() == 16);
        return writer.finish();
    }

    std::string Streamer::cancel(const Caller& caller)
    {
        const bool isOther = mStep != Step::NONE && !isSame(mCertificate, caller.getCertificate());
        CORE_ASSERT(caller.isSecure());
        if (isOther)
        {
            return fail(503, "Another phone is playing right now.");
        }
        if (mStep != Step::NONE)
        {
            sayGoodbye();
        }
        XmlWriter writer;
        writer.add("cancel", 1);
        return writer.finish();
    }

    void Streamer::hear(Caller& caller)
    {
        if (!isWholeMessage(caller.getReceived()))
        {
            return;
        }
        const std::optional<StreamMessage> message = readMessage(caller.takeReceived());
        const bool isPhone = (mStep == Step::LAUNCHED || mStep == Step::AGREED) && caller.getAddress() == mPhone;
        if (!message.has_value() || !isPhone)
        {
            caller.answer(writeRefusal(message.has_value() ? message->number : 0, "400 Bad Request"));
            return;
        }
        caller.answer(answer(*message));
        CORE_ASSERT(!mPhone.empty());
    }

    std::string Streamer::answer(const StreamMessage& message)
    {
        CORE_ASSERT(mStep != Step::NONE);
        CORE_ASSERT(!message.command.empty());
        if (message.command == "OPTIONS" || message.command == "PLAY" || message.command == "TEARDOWN")
        {
            return writeReply(message.number);
        }
        if (message.command == "DESCRIBE")
        {
            // Two channels of sound in one stream, and fingers and pens as such, not only as a mouse
            return writeReply(message.number, {}, "a=fmtp:97 surround-params=21101\r\na=x-ss-general.featureFlags: 3\r\n");
        }
        if (message.command == "SETUP")
        {
            return setUp(message);
        }
        return message.command == "ANNOUNCE" ? agree(message) : writeRefusal(message.number, "404 Not Found");
    }

    std::string Streamer::setUp(const StreamMessage& message) const
    {
        const std::string session = "DEADBEEFCAFE;timeout = 90"; // Moonlight wants one, whichever it is
        const auto isFor = [&message](std::string_view part) { return message.target.find(part) != std::string::npos; };
        const auto place = [](std::uint16_t port) { return "server_port=" + std::to_string(port); };
        CORE_ASSERT(mSender.isOpen());
        CORE_ASSERT(mControl.isOpen());
        if (isFor("=control"))
        {
            return writeReply(message.number, { { "Session", session }, { "Transport", place(mControl.getPort()) }, { "X-SS-Connect-Data", std::to_string(mControlNumber) } });
        }
        if (isFor("=video") || isFor("=audio"))
        {
            const std::uint16_t port = isFor("=video") ? mSender.getPort() : mSoundSender.getPort();
            return writeReply(message.number, { { "Session", session }, { "Transport", place(port) }, { "X-SS-Ping-Payload", mSecret } });
        }
        return writeRefusal(message.number, "404 Not Found");
    }

    std::string Streamer::agree(const StreamMessage& message)
    {
        VideoPackets::Shape shape;
        shape.size = (std::size_t)std::max(message.get("x-nv-video[0].packetSize", (int)shape.size), 0);
        shape.leastExtras = (std::size_t)std::clamp(message.get("x-nv-vqos[0].fec.minRequiredFecPackets", (int)shape.leastExtras), 0, 16);
        const bool isPossible = shape.size >= VideoPackets::LEAST_SIZE && shape.size <= VideoPackets::MOST_SIZE;
        if (!isPossible || message.get("x-nv-vqos[0].bitStreamFormat", H264) != H264)
        {
            return writeRefusal(message.number, "400 Bad Request");
        }
        const int most = message.get("x-nv-vqos[0].bw.maximumBitrateKbps", USUAL_KILOBITS);
        mWish.bitsPerSecond = findBits(message.get("x-ml-video.configuredBitrateKbps", most));
        mSender.setShape(shape);
        const int milliseconds = message.get("x-nv-aqos.packetDuration", mSound.milliseconds);
        mSound.milliseconds = milliseconds == 10 || milliseconds == 20 ? milliseconds : 5; // Those there are
        mSound.isEncrypted = (message.get("x-nv-general.featureFlags", ENCRYPTED_SOUND) & ENCRYPTED_SOUND) != 0;
        mSoundSender.setShape(mSound);
        mStep = Step::AGREED;
        CORE_ASSERT(mWish.bitsPerSecond >= LEAST_BITS);
        CORE_ASSERT(mSender.isOpen());
        return writeReply(message.number);
    }

    void Streamer::hearControl()
    {
        for (const ControlChannel::Message& message : mControl.takeMessages())
        {
            CORE_ASSERT(mStep != Step::NONE);
            if (message.kind == WHOLE_PLEASE || message.kind == LOST_SOME)
            {
                mWish.wholesWanted++;
            }
            const std::optional<Input> input = message.kind == INPUT ? readInput(message.body) : std::nullopt;
            if (input.has_value())
            {
                const std::lock_guard<std::mutex> lock(mShared.mutex);
                addInput(mShared.input, *input);
            }
        }
        if (mSender.takeGap())
        {
            mWish.wholesWanted++;
        }
    }

    void Streamer::update(std::chrono::milliseconds most)
    {
        if (mStep == Step::NONE)
        {
            std::this_thread::sleep_for(most);
            return;
        }
        mControl.update((std::uint32_t)most.count());
        hearControl();
        const bool isStreaming = mStep == Step::AGREED && mControl.isConnected();
        if (isStreaming)
        {
            mEnd = Clock::now() + PATIENCE;
        }
        mWish.isReady = isStreaming && mSender.isFound();
        mWish.delay = mControl.getDelay();
        bool isEndWanted = false;
        std::vector<ControlChannel::Message> toSay;
        {
            const std::lock_guard<std::mutex> lock(mShared.mutex);
            isEndWanted = std::exchange(mShared.isEndWanted, false);
            toSay.swap(mShared.toSay);
        }
        for (const ControlChannel::Message& message : toSay)
        {
            isStreaming ? mControl.send(message.kind, message.body) : void();
        }
        if (mControl.hasLeft() || Clock::now() > mEnd)
        {
            end();
            return;
        }
        if (isEndWanted && mStep != Step::LEAVING)
        {
            sayGoodbye();
        }
        tell();
        CORE_ASSERT(mControl.isOpen());
        CORE_ASSERT(most.count() >= 0);
    }

    void Streamer::tell()
    {
        const std::lock_guard<std::mutex> lock(mShared.mutex);
        const bool isOn = mStep == Step::LAUNCHED || mStep == Step::AGREED;
        mShared.stream = isOn ? std::optional<StreamWish>(mWish) : std::nullopt;
        mShared.isEndWanted = mShared.isEndWanted && isOn;
        if (!isOn)
        {
            mShared.input.clear();
            mShared.toSay.clear();
        }
    }

    void Streamer::sayGoodbye()
    {
        CORE_ASSERT(mStep != Step::NONE);
        if (mControl.isConnected())
        {
            mControl.send(ENDED, BY_CHOICE);
            mControl.sayGoodbye();
        }
        mSender.close();
        mSoundSender.close();
        mStep = Step::LEAVING;
        mEnd = Clock::now() + GOODBYE;
        tell();
        CORE_ASSERT(!mSender.isOpen());
    }

    void Streamer::end()
    {
        mSender.close();
        mSoundSender.close();
        mControl.close();
        mStep = Step::NONE;
        mWish = {};
        mSound = {};
        mPhone.clear();
        tell();
        CORE_ASSERT(!mControl.isOpen());
        CORE_ASSERT(!mSender.isOpen());
    }
}
