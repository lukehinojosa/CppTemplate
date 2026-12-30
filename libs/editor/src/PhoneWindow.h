#pragma once

#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

#include <core/Data.h>
#include <core/Result.h>
#include <net/OwnAddresses.h>

#include "MoonlightPanel.h"
#include "PhoneLink.h"
#include "PictureSqueezer.h"
#include "PictureTaker.h"
#include "QrCode.h"
#include "VideoMaker.h"
#include "editor/Window.h"

namespace editor
{
    class Player;

    // The game that plays here on a phone as well, in its browser, played with fingers there. The game's picture has the
    // phone's shape meanwhile, unless that's turned off. MoonlightPanel is the part for that app.
    class PhoneWindow : public Window
    {
    public:
        PhoneWindow();
        ~PhoneWindow() override;

        void onUpdate(float dt) override;
        void onDraw() override;
        void onCommands(Commands& commands) override;
        void onSave(core::Data& data) const override;
        void onLoad(const core::Data& data) override;

        // How large the game's picture is for a screen, with that many pixels along its shorter side at most
        static std::array<int, 2> fitScreen(int width, int height, int rows);

    private:
        using Outcome = core::Result<core::Data>;

        void addPictureCommands(Commands& commands);
        Outcome start(net::Reach reach);
        void letGo();
        void followConnection(bool isConnected, const PhoneNews& news);
        void sendPictures(const Player& player, const PhoneNews& news, float dt);
        // Each says whether it asked for one
        [[nodiscard]] bool sendStill(const Player& player, bool wantsMore);
        [[nodiscard]] bool sendVideo(const Player& player, const PhoneNews& news, bool wantsMore);
        // How the pictures go there now. NONE is as separate ones.
        VideoMaker::Way findWay(const PhoneNews& news) const;
        void say(const std::string& words);
        core::Data describe() const;
        void drawBrowser();
        void drawStart();
        void drawPlaces();
        void drawConnected();
        void drawPictureChoices();
        void drawWays();

        // What the browser's page there says of fingers
        class Fingers : public InputSource
        {
        public:
            explicit Fingers(PhoneLink& link) : mLink(link) {}

            void give(Handed& handed, const Moment& moment) override;

            std::uint32_t touchNumber = 0; // The last the game knows of

        private:
            PhoneLink& mLink;
        };

        MoonlightPanel mMoonlight;
        bool mIsMoonlightWanted = false; // In front
        PhoneLink mLink;
        Fingers mFingers{ mLink };
        std::unique_ptr<PictureSqueezer> mpSqueezer; // While it's on, as it has threads
        PictureTaker mTaker;
        TakenPicture mPicture;
        VideoMaker mVideo;
        VideoMaker::Way mWay = VideoMaker::Way::NONE; // The one that was used last
        std::uint32_t mWholesWanted = 0; // What was heeded of that
        QrCode mCode;
        std::vector<net::OwnAddress> mPlaces;
        std::size_t mPlace = 0; // The one that's shown to a camera
        std::uint32_t mFrame = 0; // Of those sent to this phone
        float mUntilNext = 0.0f; // Seconds, until the phone's screen has use for another
        int mConnections = 0;
        std::string mSaid; // On the phone, in place of a picture
        std::size_t mDetail = 1; // Of those in the .cpp
        std::size_t mWayChoice = 0; // As above
        bool mIsFitted = true;
        bool mIsForNetwork = true;
        bool mWasConnected = false;
    };
}
