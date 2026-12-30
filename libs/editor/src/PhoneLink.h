#pragma once

#include <atomic>
#include <cstdint>
#include <mutex>
#include <string>
#include <string_view>
#include <thread>
#include <vector>

#include <net/OwnAddresses.h>
#include <net/PageServer.h>

#include "PictureSqueezer.h"
#include "editor/HandedInput.h"

namespace editor
{
    // What a phone's page says about itself; see page/phone.html
    struct PhoneNews
    {
        std::uint32_t touchNumber = 0; // The page's count of what it told
        std::uint32_t shownFrame = 0; // The last one that's on its screen
        int width = 0; // Of its screen, in its own pixels
        int height = 0;
        int rate = 0; // Pictures shown in the last second
        int delay = 0; // Milliseconds from a touch until a picture that knows of it, as usual
        int worstDelay = 0;
        int screenRate = 60; // How often its screen shows something new, in a second
        bool takesVideo = false;
        bool isVideoQuick = false; // Whether it shows each picture of video as soon as it's there
        std::uint32_t wholesWanted = 0; // How often it asked for a picture that can be shown without those before it
        int connections = 0; // How many phones there have been, this one included

        FarFingers fingers;
    };

    // One line of what it says, such as "t 5 1 5000 2500". False when that makes no sense.
    [[nodiscard]] bool hearPhone(std::string_view line, PhoneNews& news);

    // Talks to a page in a phone's browser, on a thread of its own
    class PhoneLink
    {
    public:
        static constexpr std::uint16_t PORT = 7410; // And a few after it, if something else has that

        PhoneLink();
        ~PhoneLink();
        PhoneLink(const PhoneLink&) = delete;
        PhoneLink& operator=(const PhoneLink&) = delete;

        // For this computer's networks as well, or only for itself. False when nothing can listen here.
        [[nodiscard]] bool start(net::Reach reach);
        void stop();
        [[nodiscard]] bool isOn() const { return mThread.joinable(); }
        [[nodiscard]] bool isConnected() const { return mIsConnected; }
        net::Reach getReach() const { return mReach; }

        // Where the page is, each with the name of the way there
        std::vector<net::OwnAddress> listPlaces() const;

        PhoneNews getNews() const;
        // The fingers since the last time, and which of the page's counts that was
        FarFingers takeFingers(std::uint32_t& touchNumber);

        void send(const PictureSqueezer::Strips& strips);
        // Shown on the page instead of a picture, until the next one
        void say(std::string_view text);

    private:
        void run();
        void hear();

        net::PageServer mServer; // Only for the thread while it runs
        std::thread mThread;
        std::atomic<bool> mIsStopping = false;
        std::atomic<bool> mIsConnected = false;
        net::Reach mReach = net::Reach::THIS_COMPUTER;
        std::uint16_t mPort = 0;
        std::string mKey; // The same as long as the editor is open, so the page finds its way back
        mutable std::mutex mMutex; // For what's below
        PhoneNews mNews;
        FingerKeeper mFingers;
        PictureSqueezer::Strips mOutgoing;
        std::string mWords;
        bool mHasWords = false;
    };
}
