#include "PhoneLink.h"

#include <algorithm>
#include <array>
#include <charconv>
#include <chrono>
#include <random>
#include <span>
#include <utility>

#include <core/Assert.h>

#include "files/phone_page.h"

namespace editor
{
    namespace
    {
        constexpr std::chrono::milliseconds NAP(1);
        constexpr int PORTS = 8;
        constexpr int MOST_LINES = 256; // Heard in one go
        constexpr int WHOLE = 10000; // What the page counts a whole side of the picture as
        constexpr int LARGEST_SCREEN = 16384;
        constexpr std::size_t FINGERS = FarFingers::capacity();

        // Easy to type, without those that look alike
        std::string makeShortKey()
        {
            constexpr std::string_view LETTERS = "abcdefghjkmnpqrstuvwxyz23456789";
            constexpr std::size_t LENGTH = 10;
            std::random_device random;
            std::uniform_int_distribution<std::size_t> pick(0, LETTERS.size() - 1);
            std::string key;
            for (std::size_t i = 0; i < LENGTH; i++)
            {
                key += LETTERS[pick(random)];
            }
            CORE_ASSERT(key.size() == LENGTH);
            return key;
        }

        using Numbers = core::FixedVector<std::uint32_t, 1 + FINGERS * 3>;

        // All there are, or false if one of them isn't
        [[nodiscard]] bool readNumbers(std::string_view text, Numbers& numbers)
        {
            const char* pAt = text.data();
            const char* pEnd = pAt + text.size();
            // Bounded: each number takes at least a letter
            while (pAt != pEnd)
            {
                std::uint32_t number = 0;
                const std::from_chars_result read = std::from_chars(pAt, pEnd, number);
                if (read.ec != std::errc() || numbers.isFull() || !numbers.push(number) || (read.ptr != pEnd && *read.ptr != ' '))
                {
                    return false;
                }
                pAt = read.ptr != pEnd ? read.ptr + 1 : pEnd;
            }
            CORE_ASSERT(numbers.size() <= text.size());
            return !numbers.empty();
        }

        [[nodiscard]] bool readFingers(const Numbers& numbers, PhoneNews& news)
        {
            if (numbers.size() % 3 != 1)
            {
                return false;
            }
            CORE_ASSERT(numbers.size() <= Numbers::capacity());
            news.touchNumber = numbers[0];
            news.fingers.clear();
            for (std::size_t i = 1; i < numbers.size(); i += 3)
            {
                const auto share = [](std::uint32_t given) { return (float)std::min(given, (std::uint32_t)WHOLE) / (float)WHOLE; };
                const bool isAdded = news.fingers.push({ (int)(numbers[i] & 0x7FFFFFFF), share(numbers[i + 1]), share(numbers[i + 2]) });
                CORE_ASSERT(isAdded);
            }
            return true;
        }
    }

    // "t <count> [<finger> <x> <y>]..." for all fingers at once, "s <frame>" once that's shown, "z <width> <height>" for the
    // screen, "m <pictures a second> <milliseconds> <at worst>", "v <0, 1 or 2>" for no video, or some, or quickly, "w <count>" for
    // a picture that can be shown without those before it, and "r <times a second>" for how often its screen shows something new
    bool hearPhone(std::string_view line, PhoneNews& news)
    {
        Numbers numbers;
        if (line.size() < 3 || line[1] != ' ' || !readNumbers(line.substr(2), numbers))
        {
            return false;
        }
        CORE_ASSERT(!numbers.empty());
        const auto limit = [&numbers](std::size_t which, int most) { return (int)std::min(numbers[which], (std::uint32_t)most); };
        if (line[0] == 't')
        {
            return readFingers(numbers, news);
        }
        if (line[0] == 's' && numbers.size() == 1)
        {
            news.shownFrame = numbers[0];
            return true;
        }
        if (line[0] == 'v' && numbers.size() == 1)
        {
            news.takesVideo = numbers[0] != 0;
            news.isVideoQuick = numbers[0] == 2;
            return true;
        }
        if (line[0] == 'w' && numbers.size() == 1)
        {
            news.wholesWanted = numbers[0];
            return true;
        }
        if (line[0] == 'r' && numbers.size() == 1)
        {
            constexpr int LEAST = 30;
            constexpr int MOST = 120;
            news.screenRate = std::max(limit(0, MOST), LEAST);
            return true;
        }
        if (line[0] == 'z' && numbers.size() == 2)
        {
            news.width = limit(0, LARGEST_SCREEN);
            news.height = limit(1, LARGEST_SCREEN);
            return true;
        }
        if (line[0] == 'm' && numbers.size() == 3)
        {
            constexpr int MOST = 99999;
            news.rate = limit(0, MOST);
            news.delay = limit(1, MOST);
            news.worstDelay = limit(2, MOST);
            return true;
        }
        return false;
    }

    PhoneLink::PhoneLink() : mKey(makeShortKey())
    {
    }

    PhoneLink::~PhoneLink()
    {
        stop();
    }

    bool PhoneLink::start(net::Reach reach)
    {
        stop();
        const std::string page((const char*)files::PHONE_PAGE, sizeof(files::PHONE_PAGE));
        bool isOpen = false;
        for (int i = 0; i < PORTS && !isOpen; i++)
        {
            isOpen = mServer.open(page, mKey, (std::uint16_t)(PORT + i), reach);
        }
        if (!isOpen)
        {
            return false;
        }
        mReach = reach;
        mPort = mServer.getLocalPort();
        mIsStopping = false;
        mThread = std::thread([this]() { run(); });
        CORE_ASSERT(mPort >= PORT);
        CORE_ASSERT(isOn());
        return true;
    }

    void PhoneLink::stop()
    {
        if (!isOn())
        {
            return;
        }
        mIsStopping = true;
        mThread.join();
        mServer.close();
        mIsConnected = false;
        const std::lock_guard<std::mutex> lock(mMutex);
        mFingers.clear();
        mOutgoing.clear();
        mHasWords = false;
        CORE_ASSERT(!isOn());
        CORE_ASSERT(!mServer.isOpen());
    }

    std::vector<net::OwnAddress> PhoneLink::listPlaces() const
    {
        std::vector<net::OwnAddress> places;
        if (!isOn())
        {
            return places;
        }
        if (mReach == net::Reach::NETWORK)
        {
            places = net::listOwnAddresses();
        }
        places.push_back({ "This computer", "127.0.0.1", true });
        for (net::OwnAddress& place : places)
        {
            place.host = "http://" + place.host + ":" + std::to_string(mPort) + "/" + mKey;
        }
        CORE_ASSERT(mPort != 0);
        CORE_ASSERT(!places.empty());
        return places;
    }

    PhoneNews PhoneLink::getNews() const
    {
        const std::lock_guard<std::mutex> lock(mMutex);
        return mNews;
    }

    FarFingers PhoneLink::takeFingers(std::uint32_t& touchNumber)
    {
        const std::lock_guard<std::mutex> lock(mMutex);
        touchNumber = mNews.touchNumber;
        return mFingers.take();
    }

    void PhoneLink::send(const PictureSqueezer::Strips& strips)
    {
        const std::lock_guard<std::mutex> lock(mMutex);
        mOutgoing.insert(mOutgoing.end(), strips.begin(), strips.end());
    }

    void PhoneLink::say(std::string_view text)
    {
        const std::lock_guard<std::mutex> lock(mMutex);
        mWords = text;
        mHasWords = true;
    }

    void PhoneLink::run()
    {
        PictureSqueezer::Strips strips;
        std::string words;
        // Bounded: ends when it's stopped
        while (!mIsStopping)
        {
            bool hasWords = false;
            {
                const std::lock_guard<std::mutex> lock(mMutex);
                strips.swap(mOutgoing);
                mOutgoing.clear();
                hasWords = std::exchange(mHasWords, false);
                words = hasWords ? mWords : words;
            }
            // What nobody is there for is only left out
            for (const PictureSqueezer::Bytes& strip : strips)
            {
                (void)mServer.send(strip);
            }
            if (hasWords)
            {
                (void)mServer.sendText(words);
            }
            strips.clear();
            mServer.update();
            hear();
            std::this_thread::sleep_for(NAP);
        }
        CORE_ASSERT(mServer.isOpen());
        CORE_ASSERT(mIsStopping);
    }

    void PhoneLink::hear()
    {
        const std::lock_guard<std::mutex> lock(mMutex);
        const int connections = mServer.getConnections();
        const bool isConnected = mServer.isConnected();
        CORE_ASSERT(connections >= mNews.connections);
        if (connections != mNews.connections || (mIsConnected && !isConnected))
        {
            mNews = {};
            mNews.connections = connections;
            mFingers.clear();
        }
        mIsConnected = isConnected;
        for (int i = 0; i < MOST_LINES; i++)
        {
            const std::optional<std::string> line = mServer.receive();
            if (!line.has_value())
            {
                return;
            }
            if (hearPhone(*line, mNews) && line->front() == 't')
            {
                mFingers.hear(mNews.fingers);
            }
        }
        CORE_ASSERT(isConnected);
    }
}
