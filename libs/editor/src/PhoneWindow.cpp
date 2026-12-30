#include "PhoneWindow.h"

#include <algorithm>
#include <cmath>
#include <string_view>

#include <IconsFontAwesome6.h>
#include <imgui.h>

#include <core/Assert.h>
#include <engine/Tools.h>

#include "GameWindow.h"
#include "Look.h"
#include "editor/Editor.h"

namespace editor
{
    namespace
    {
        struct Detail
        {
            std::string_view name;
            const char* pLabel;
            const char* pHelp;
            int rows; // Along the shorter side
            int quality;
            int bitsPerSecond; // Of video, at the usual rate
        };

        constexpr std::array<Detail, 3> DETAILS = { {
            { "smooth", "Smoothest", "The most pictures a second, for a slow network or computer", 540, 60, 8000000 },
            { "balanced", "Balanced", "Sharp enough for most games", 720, 72, 16000000 },
            { "sharp", "Sharpest", "For reading small words, on a quick network", 1080, 85, 30000000 },
        } };

        struct WayChoice
        {
            std::string_view name;
            const char* pLabel;
            const char* pHelp;
            VideoMaker::Way way; // NONE is whatever's best, or for the last of these no video
        };

        constexpr std::array<WayChoice, 4> WAYS = { {
            { "auto", "Whatever's best", "Video where the phone can show it at once, and separate pictures otherwise, as those are quicker there", VideoMaker::Way::NONE },
            { "card", "Video, by the graphics card", "Takes the least of the network, and hardly slows down the game", VideoMaker::Way::CARD },
            { "system", "Video, by Windows", "As above, for graphics cards that can't make it from the game's picture directly", VideoMaker::Way::SYSTEM },
            { "pictures", "Separate pictures", "For every phone, but it takes more of the network and the processor", VideoMaker::Way::NONE },
        } };
        constexpr std::size_t PICTURES = WAYS.size() - 1;

        const char* describeWay(VideoMaker::Way way)
        {
            return way == VideoMaker::Way::CARD ? "video by the graphics card" : way == VideoMaker::Way::SYSTEM ? "video by the system" : "separate pictures";
        }

        std::size_t findWayChoice(std::string_view name)
        {
            const auto it = std::find_if(WAYS.begin(), WAYS.end(), [name](const WayChoice& choice) { return choice.name == name; });
            return (std::size_t)(it - WAYS.begin());
        }

        constexpr std::uint32_t MOST_WAITING = 4; // Pictures that the phone hasn't shown yet, with those still being made
        constexpr int USUAL_RATE = 60; // Of screens, in a second
        constexpr float LONGEST = 2.6f; // Of its longer side, for each of the shorter
        constexpr int QUIET = 4; // Dots left light around a code, or cameras don't find it
        constexpr const char* PRESS_PLAY = "Press Play in the editor.";
        constexpr const char* MOONLIGHT_HAS_IT = "The game is shown in Moonlight right now.";

        std::size_t findDetail(std::string_view name)
        {
            const auto it = std::find_if(DETAILS.begin(), DETAILS.end(), [name](const Detail& detail) { return detail.name == name; });
            return (std::size_t)(it - DETAILS.begin());
        }

        // As large as there's room for, in whole pixels
        void drawCode(const QrCode& code)
        {
            const int dots = code.getSize() + QUIET * 2;
            const float room = std::min(ImGui::GetContentRegionAvail().x, 300.0f);
            const float dot = std::max(3.0f, std::floor(room / (float)dots));
            const ImVec2 corner = ImGui::GetCursorScreenPos();
            const ImVec2 start = { std::floor(corner.x), std::floor(corner.y) };
            const float side = dot * (float)dots;
            ImDrawList* pDrawList = ImGui::GetWindowDrawList();
            CORE_ASSERT(code.getSize() > 0);
            CORE_ASSERT(dot > 0.0f);
            pDrawList->AddRectFilled(start, { start.x + side, start.y + side }, IM_COL32_WHITE);
            for (int y = 0; y < code.getSize(); y++)
            {
                for (int x = 0; x < code.getSize(); x++)
                {
                    const ImVec2 from = { start.x + (float)(x + QUIET) * dot, start.y + (float)(y + QUIET) * dot };
                    if (code.isDark(x, y))
                    {
                        pDrawList->AddRectFilled(from, { from.x + dot, from.y + dot }, IM_COL32_BLACK);
                    }
                }
            }
            ImGui::Dummy({ side, side });
        }
    }

    PhoneWindow::PhoneWindow() : Window("Phone", "Phone", "Shows the game on a phone, to play it there with your fingers.")
    {
        mBeside = "Game";
    }

    PhoneWindow::~PhoneWindow()
    {
        if (mLink.isOn())
        {
            letGo();
        }
        mTaker.letGo();
        mVideo.letGo();
        mMoonlight.close();
    }

    void PhoneWindow::onSave(core::Data& data) const
    {
        data.set("picture", std::string(DETAILS[mDetail].name));
        data.set("way", std::string(WAYS[mWayChoice].name));
        data.set("fits", mIsFitted);
        data.set("network", mIsForNetwork);
        mMoonlight.save(data);
    }

    void PhoneWindow::onLoad(const core::Data& data)
    {
        const std::size_t detail = findDetail(data.get("picture").getText());
        mDetail = detail < DETAILS.size() ? detail : 1;
        const std::size_t way = findWayChoice(data.get("way").getText());
        mWayChoice = way < WAYS.size() ? way : 0;
        mIsFitted = data.get("fits").getFlag(true);
        mIsForNetwork = data.get("network").getFlag(true);
        mMoonlight.load(data);
        CORE_ASSERT(mDetail < DETAILS.size());
    }

    void PhoneWindow::onCommands(Commands& commands)
    {
        const auto begin = [this](const core::Data& given) { return start(given.get("network").getFlag(false) ? net::Reach::NETWORK : net::Reach::THIS_COMPUTER); };
        const auto stop = [this](const core::Data&) -> Outcome
        {
            letGo();
            return core::Data("Stopped");
        };
        const auto isOn = [this]() { return mLink.isOn(); };
        commands.add({ .name = "phone start",
                       .help = "Lets a phone's browser show the game that plays here, and be used to play it. Says which address to open there.",
                       .run = begin,
                       .arguments = { { "network", "yes for phones on the networks this computer is in, or only for a browser on this computer unless given", false, Argument::Kind::FLAG } } });
        commands.add({ .name = "phone stop", .help = "Lets go of the phone", .run = stop, .canRun = isOn });
        commands.add({ .name = "phone status", .help = "Says where the page is, whether a phone has it open, and how quickly the game's pictures get there", .run = [this](const core::Data&) -> Outcome { return describe(); } });
        addPictureCommands(commands);
        mMoonlight.onCommands(commands, getEditor());
        CORE_ASSERT(commands.find("phone start") != nullptr);
        CORE_ASSERT(!mLink.isOn());
    }

    void PhoneWindow::addPictureCommands(Commands& commands)
    {
        const auto set = [this](const core::Data& given) -> Outcome
        {
            const std::size_t detail = findDetail(given.get("detail").getText());
            if (detail >= DETAILS.size())
            {
                return Outcome::failure("it can be smooth, balanced or sharp");
            }
            mDetail = detail;
            return core::Data(std::string(DETAILS[detail].name));
        };
        const auto setWay = [this](const core::Data& given) -> Outcome
        {
            const std::size_t way = findWayChoice(given.get("way").getText());
            if (way >= WAYS.size())
            {
                return Outcome::failure("it can be auto, card, system or pictures");
            }
            if (WAYS[way].way != VideoMaker::Way::NONE && !mVideo.canUse(WAYS[way].way))
            {
                return Outcome::failure("this computer can't make video that way");
            }
            mWayChoice = way;
            return core::Data(std::string(WAYS[way].name));
        };
        const auto fit = [this](const core::Data& given) -> Outcome { return core::Data(mIsFitted = given.get("on").getFlag(!mIsFitted)); };
        commands.add({ .name = "phone set_picture", .help = "Sets whether the phone's picture is quick or sharp", .run = set, .arguments = { { "detail", "smooth, balanced or sharp" } } });
        commands.add({ .name = "phone set_way", .help = "Sets how the game's pictures get to the phone", .run = setWay, .arguments = { { "way", "auto for whatever's best, card for video by the graphics card, system for video by Windows, or pictures for separate ones" } } });
        commands.add({ .name = "phone fit", .help = "Gives the game's picture the phone's shape while one is connected, or leaves it as the Game window has it", .run = fit, .arguments = { { "on", "yes or no, or the other way round from now unless given", false, Argument::Kind::FLAG } } });
        CORE_ASSERT(commands.find("phone fit") != nullptr);
        CORE_ASSERT(findDetail("balanced") == 1);
    }

    PhoneWindow::Outcome PhoneWindow::start(net::Reach reach)
    {
        letGo();
        if (!mLink.start(reach))
        {
            return Outcome::failure("couldn't listen, as other programs on this computer use ports " + std::to_string(PhoneLink::PORT) + " and those after it");
        }
        mpSqueezer = std::make_unique<PictureSqueezer>([this](const PictureSqueezer::Strips& strips) { mLink.send(strips); });
        mPlaces = mLink.listPlaces();
        mPlace = 0;
        const bool isShort = mCode.make(mPlaces.front().host);
        CORE_ASSERT(isShort);
        CORE_ASSERT(mLink.isOn());
        return describe();
    }

    void PhoneWindow::letGo()
    {
        if (!mLink.isOn())
        {
            return;
        }
        followConnection(false, {});
        mpSqueezer.reset(); // Before what it gives them to
        mLink.stop();
        mTaker.letGo();
        mVideo.letGo();
        mPlaces.clear();
        CORE_ASSERT(!mLink.isOn());
        CORE_ASSERT(!mWasConnected);
    }

    std::array<int, 2> PhoneWindow::fitScreen(int width, int height, int rows)
    {
        if (width <= 0 || height <= 0 || !CORE_ASSERT(rows > 0))
        {
            return { 0, 0 };
        }
        const int less = std::min({ width, height, rows }) / 2 * 2;
        const float ratio = std::min((float)std::max(width, height) / (float)std::min(width, height), LONGEST);
        const int more = (int)std::lround((float)less * ratio / 2.0f) * 2;
        CORE_ASSERT(more >= less);
        return width > height ? std::array<int, 2>{ more, less } : std::array<int, 2>{ less, more };
    }

    void PhoneWindow::Fingers::give(Handed& handed, const Moment& moment)
    {
        CORE_ASSERT(moment.dt >= 0.0f);
        handed.isForFingers = true;
        handed.fingers = mLink.takeFingers(touchNumber);
    }

    void PhoneWindow::followConnection(bool isConnected, const PhoneNews& news)
    {
        GameWindow& game = static_cast<GameWindow&>(*getEditor().find("Game"));
        const std::array<int, 2> size = isConnected && mIsFitted ? fitScreen(news.width, news.height, DETAILS[mDetail].rows) : std::array<int, 2>{ 0, 0 };
        game.setAskedSize(size[0], size[1]);
        if (isConnected != mWasConnected)
        {
            mWasConnected = isConnected;
            HandedInput& handed = getEditor().getHandedInput();
            isConnected ? handed.use(mFingers) : handed.letGo(mFingers);
            CORE_ASSERT(handed.hasSource() || !isConnected);
        }
        if (news.connections != mConnections)
        {
            mConnections = news.connections;
            mFrame = 0;
            mFingers.touchNumber = 0;
            mWholesWanted = 0;
            mSaid.clear();
            mVideo.letGo(); // Whoever's new hasn't seen what came before
        }
        CORE_ASSERT(mWasConnected == isConnected);
    }

    void PhoneWindow::onUpdate(float dt)
    {
        mMoonlight.update(getEditor(), dt);
        if (mMoonlight.takeAsked()) // As there's a PIN to type now
        {
            mIsMoonlightWanted = true;
            getEditor().show(*this);
        }
        if (!mLink.isOn())
        {
            return;
        }
        CORE_ASSERT(mpSqueezer != nullptr);
        const PhoneNews news = mLink.getNews();
        const Player& player = getEditor().getPlayer();
        if (mMoonlight.isStreaming()) // As the picture has that one's size, and only one can have it
        {
            if (mWasConnected)
            {
                followConnection(false, news);
            }
            say(MOONLIGHT_HAS_IT);
            return;
        }
        followConnection(mLink.isConnected(), news);
        if (!mWasConnected)
        {
            return;
        }
        const bool isShown = player.isPlaying() && player.getState() != Player::State::STARTING && !player.isRemote();
        isShown ? sendPictures(player, news, dt) : say(!player.isPlaying() ? PRESS_PLAY : player.isRemote() ? "This game draws on its own screen." : "Starting...");
        CORE_ASSERT(mLink.isOn());
    }

    void PhoneWindow::sendPictures(const Player& player, const PhoneNews& news, float dt)
    {
        const VideoMaker::Way way = findWay(news);
        const std::uint32_t sent = mFrame - std::min(news.shownFrame, mFrame);
        mSaid.clear();
        CORE_ASSERT(player.isPlaying());
        CORE_ASSERT(sent <= mFrame);
        if (way != mWay)
        {
            mTaker.letGo();
            mVideo.letGo();
            mWay = way;
        }
        const float each = 1.0f / (float)news.screenRate;
        mUntilNext = std::max(mUntilNext - dt, -each);
        const std::uint32_t waiting = sent + mVideo.countWaiting() + mTaker.countWaiting();
        const bool wantsMore = waiting < MOST_WAITING && mUntilNext < dt * 0.5f;
        if (way == VideoMaker::Way::NONE ? sendStill(player, wantsMore) : sendVideo(player, news, wantsMore))
        {
            mUntilNext += each;
        }
    }

    VideoMaker::Way PhoneWindow::findWay(const PhoneNews& news) const
    {
        CORE_ASSERT(mWayChoice < WAYS.size());
        const VideoMaker::Way wanted = WAYS[mWayChoice].way;
        const bool isBest = wanted == VideoMaker::Way::NONE ? mWayChoice != PICTURES && news.isVideoQuick : news.takesVideo;
        return isBest ? mVideo.findWay(wanted) : VideoMaker::Way::NONE;
    }

    bool PhoneWindow::sendVideo(const Player& player, const PhoneNews& news, bool wantsMore)
    {
        VideoMaker::Piece piece;
        CORE_ASSERT(mWay != VideoMaker::Way::NONE);
        CORE_ASSERT(mpSqueezer != nullptr);
        if (news.wholesWanted != mWholesWanted)
        {
            mWholesWanted = news.wholesWanted;
            mVideo.askForWhole();
        }
        if (mVideo.take(piece) && !mpSqueezer->isBusy())
        {
            PictureSqueezer::Bytes bytes;
            PictureSqueezer::write(bytes, { ++mFrame, piece.width, piece.height, piece.isWhole ? 1 : 0, 0, piece.mark });
            bytes.insert(bytes.end(), piece.bytes.begin(), piece.bytes.end());
            mLink.send({ std::move(bytes) });
        }
        const int bits = news.screenRate > USUAL_RATE ? DETAILS[mDetail].bitsPerSecond / 2 * 3 : DETAILS[mDetail].bitsPerSecond; // The nearer in time, the less changes
        return wantsMore && mVideo.ask(player.getGame().getPicture(), mWay, mFingers.touchNumber, news.screenRate, bits);
    }

    bool PhoneWindow::sendStill(const Player& player, bool wantsMore)
    {
        CORE_ASSERT(mpSqueezer != nullptr);
        CORE_ASSERT(mWay == VideoMaker::Way::NONE);
        if (!mpSqueezer->isBusy() && mTaker.take(mPicture))
        {
            mpSqueezer->give(mPicture, ++mFrame, DETAILS[mDetail].quality);
        }
        return wantsMore && mTaker.ask(player.getGame(), mFingers.touchNumber);
    }

    // In place of a picture
    void PhoneWindow::say(const std::string& words)
    {
        CORE_ASSERT(!words.empty());
        if (mSaid == words || !mLink.isConnected() || mpSqueezer->isBusy()) // Its picture would come after them
        {
            return;
        }
        mTaker.letGo();
        mVideo.letGo();
        mLink.say(words);
        mSaid = words;
        CORE_ASSERT(!mSaid.empty());
    }

    core::Data PhoneWindow::describe() const
    {
        core::Data data = core::Data::makeGroup();
        data.set("on", mLink.isOn());
        if (!mLink.isOn())
        {
            return data;
        }
        data.set("connected", mLink.isConnected());
        core::Data places = core::Data::makeList();
        for (const net::OwnAddress& place : mPlaces)
        {
            core::Data one = core::Data::makeGroup();
            one.set("way", place.name);
            one.set("address", place.host);
            places.add(std::move(one));
        }
        data.set("places", std::move(places));
        if (mLink.isConnected())
        {
            const PhoneNews news = mLink.getNews();
            const engine::GameArea& area = static_cast<const GameWindow*>(getEditor().find("Game"))->getArea();
            data.set("screen", engine::format("%dx%d", news.width, news.height));
            data.set("picture", engine::format("%dx%d", area.width, area.height));
            data.set("way", describeWay(mWay));
            data.set("pictures_a_second", news.rate);
            data.set("milliseconds_after_a_touch", news.delay);
            data.set("milliseconds_at_worst", news.worstDelay);
        }
        CORE_ASSERT(data.has("connected"));
        CORE_ASSERT(!mPlaces.empty());
        return data;
    }

    void PhoneWindow::onDraw()
    {
        if (!ImGui::BeginTabBar("##ways", ImGuiTabBarFlags_DrawSelectedOverline))
        {
            return;
        }
        if (ImGui::BeginTabItem("In its browser"))
        {
            ImGui::Spacing();
            drawBrowser();
            ImGui::EndTabItem();
        }
        if (ImGui::BeginTabItem("With Moonlight", nullptr, mIsMoonlightWanted ? ImGuiTabItemFlags_SetSelected : ImGuiTabItemFlags_None))
        {
            ImGui::Spacing();
            mMoonlight.draw(getEditor());
            ImGui::EndTabItem();
        }
        mIsMoonlightWanted = false;
        ImGui::EndTabBar();
    }

    void PhoneWindow::drawBrowser()
    {
        CORE_ASSERT(mDetail < DETAILS.size());
        CORE_ASSERT(mLink.isOn() == (mpSqueezer != nullptr));
        if (!mLink.isOn())
        {
            drawStart();
            return;
        }
        mLink.isConnected() ? drawConnected() : drawPlaces();
        ImGui::Spacing();
        if (ImGui::Button("Stop"))
        {
            getEditor().use("phone stop");
        }
    }

    void PhoneWindow::drawStart()
    {
        CORE_ASSERT(!mLink.isOn());
        ImGui::TextWrapped("Play the game on a phone, with your fingers. It opens in the phone's browser, so nothing has to be installed there.");
        ImGui::Spacing();
        int network = mIsForNetwork ? 1 : 0;
        ImGui::RadioButton("A phone on the same Wi-Fi, or on a cable that shares its network", &network, 1);
        ImGui::SetItemTooltip("%s", "Whoever is on this computer's networks and has the address can play. The system may ask once whether to let the editor be reached.");
        ImGui::RadioButton("Only a browser on this computer", &network, 0);
        mIsForNetwork = network == 1;
        ImGui::Spacing();
        if (ImGui::Button(ICON_FA_MOBILE_SCREEN " Start"))
        {
            core::Data given = core::Data::makeGroup();
            given.set("network", mIsForNetwork);
            getEditor().use("phone start", given);
        }
        CORE_ASSERT(network == 0 || network == 1);
    }

    void PhoneWindow::drawPlaces()
    {
        const bool isForPhones = mLink.getReach() == net::Reach::NETWORK;
        CORE_ASSERT(!mPlaces.empty());
        CORE_ASSERT(mPlace < mPlaces.size());
        ImGui::TextWrapped("%s", isForPhones ? "Point the phone's camera at this, or type the address into its browser." : "Open this in a browser on this computer.");
        for (std::size_t i = 0; i < mPlaces.size(); i++)
        {
            const net::OwnAddress& place = mPlaces[i];
            ImGui::PushID((int)i);
            if (ImGui::RadioButton(place.name.c_str(), mPlace == i))
            {
                mPlace = i;
                const bool isShort = mCode.make(place.host);
                CORE_ASSERT(isShort);
            }
            ImGui::PopID();
        }
        const std::string& address = mPlaces[mPlace].host;
        ImGui::Spacing();
        if (isForPhones)
        {
            drawCode(mCode);
        }
        ImGui::AlignTextToFramePadding();
        ImGui::TextUnformatted(address.c_str());
        ImGui::SameLine();
        if (ImGui::SmallButton(ICON_FA_COPY "##copy"))
        {
            ImGui::SetClipboardText(address.c_str());
        }
        ImGui::SetItemTooltip("Copy the address");
        if (isForPhones)
        {
            ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled));
            ImGui::TextWrapped("If the phone can't find it, try another of the networks above, and check that the firewall lets the editor through.");
            ImGui::PopStyleColor();
        }
    }

    void PhoneWindow::drawConnected()
    {
        const PhoneNews news = mLink.getNews();
        CORE_ASSERT(news.connections > 0 || !mLink.isConnected());
        CORE_ASSERT(news.rate >= 0);
        ImGui::TextColored(PLAYING_COLOR, "%s", ICON_FA_MOBILE_SCREEN " A phone is connected");
        if (!getEditor().getPlayer().isPlaying())
        {
            ImGui::TextUnformatted("Press Play to start the game there.");
        }
        else if (news.rate > 0)
        {
            ImGui::Text("%d pictures a second, sent as %s", news.rate, describeWay(mWay));
        }
        if (news.delay > 0)
        {
            ImGui::TextDisabled("%d ms from a touch until it's seen, %d at worst", news.delay, news.worstDelay);
        }
        ImGui::Spacing();
        drawPictureChoices();
    }

    void PhoneWindow::drawPictureChoices()
    {
        ImGui::SetNextItemWidth(170.0f);
        CORE_ASSERT(mDetail < DETAILS.size());
        if (ImGui::BeginCombo("Picture", DETAILS[mDetail].pLabel))
        {
            for (std::size_t i = 0; i < DETAILS.size(); i++)
            {
                if (ImGui::Selectable(DETAILS[i].pLabel, i == mDetail))
                {
                    mDetail = i;
                }
                ImGui::SetItemTooltip("%s", DETAILS[i].pHelp);
            }
            ImGui::EndCombo();
        }
        drawWays();
        ImGui::Checkbox("Give the game the phone's shape", &mIsFitted);
        ImGui::SetItemTooltip("%s", "Also when the phone is turned. Otherwise it has the shape chosen in the Game window.");
        CORE_ASSERT(mDetail < DETAILS.size());
    }

    void PhoneWindow::drawWays()
    {
        ImGui::SetNextItemWidth(170.0f);
        CORE_ASSERT(mWayChoice < WAYS.size());
        if (ImGui::BeginCombo("Sent as", WAYS[mWayChoice].pLabel))
        {
            for (std::size_t i = 0; i < WAYS.size(); i++)
            {
                if (WAYS[i].way != VideoMaker::Way::NONE && !mVideo.canUse(WAYS[i].way)) // Not on this computer
                {
                    continue;
                }
                if (ImGui::Selectable(WAYS[i].pLabel, i == mWayChoice))
                {
                    mWayChoice = i;
                }
                ImGui::SetItemTooltip("%s", WAYS[i].pHelp);
            }
            ImGui::EndCombo();
        }
        CORE_ASSERT(mWayChoice < WAYS.size());
    }
}
