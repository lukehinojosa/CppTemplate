#include "MoonlightPanel.h"

#include <algorithm>
#include <array>
#include <filesystem>

#include <IconsFontAwesome6.h>
#include <imgui.h>
#include <misc/cpp/imgui_stdlib.h>

#include <core/Assert.h>
#include <engine/Storage.h>
#include <engine/Tools.h>
#include <moonlight/Pairing.h>

#include "Look.h"
#include "editor/Commands.h"
#include "editor/Editor.h"

namespace editor
{
    namespace
    {
        using moonlight::HostNews;

        // The same each time for the same game, as Moonlight keeps its picture by it
        struct PointingName
        {
            Pointing pointing;
            const char* word;
            const char* shown;
        };

        constexpr std::array<PointingName, 3> POINTINGS = { { { Pointing::AUTOMATIC, "automatic", "Automatic" }, { Pointing::FINGER, "finger", "A finger" }, { Pointing::MOUSE, "mouse", "A mouse" } } };

        int makeNumber(const std::string& text)
        {
            std::uint32_t number = 2166136261u;
            for (const char letter : text)
            {
                number = (number ^ (std::uint8_t)letter) * 16777619u;
            }
            return (int)(number >> 1) | 1;
        }

        moonlight::Kept readKept(const std::string& path)
        {
            const core::Result<core::Data> read = engine::readData(path);
            moonlight::Kept kept;
            if (!read.isOk())
            {
                return kept;
            }
            const core::Data& data = read.getValue();
            kept.id = data.get("id").getText();
            kept.certificate = data.get("certificate").getText();
            kept.key = data.get("key").getText();
            const core::Data& phones = data.get("phones");
            for (std::size_t i = 0; i < phones.getCount(); i++)
            {
                kept.phones.push_back({ phones.at(i).get("name").getText(), phones.at(i).get("certificate").getText() });
            }
            CORE_ASSERT(kept.phones.size() == phones.getCount());
            return kept;
        }

        [[nodiscard]] bool writeKept(const std::string& path, const moonlight::Kept& kept)
        {
            core::Data data = core::Data::makeGroup();
            data.set("id", kept.id);
            data.set("certificate", kept.certificate);
            data.set("key", kept.key);
            core::Data phones = core::Data::makeList();
            for (const moonlight::Phone& phone : kept.phones)
            {
                core::Data one = core::Data::makeGroup();
                one.set("name", phone.name);
                one.set("certificate", phone.certificate);
                phones.add(std::move(one));
            }
            data.set("phones", std::move(phones));
            CORE_ASSERT(!path.empty());
            CORE_ASSERT(!kept.key.empty());
            if (!engine::writeText(path, data.write()))
            {
                return false;
            }
            std::error_code error;
            std::filesystem::permissions(path, std::filesystem::perms::owner_read | std::filesystem::perms::owner_write, error); // Nobody else here is to have the key
            return !error;
        }

        const char* describeOutcome(HostNews::Outcome outcome)
        {
            return outcome == HostNews::Outcome::PAIRED ? "paired" : outcome == HostNews::Outcome::WRONG_PIN ? "wrong pin" : outcome == HostNews::Outcome::GAVE_UP ? "given up" : "";
        }
    }

    void MoonlightPanel::save(core::Data& data) const
    {
        data.set("moonlight_network", mIsForNetwork);
    }

    void MoonlightPanel::load(const core::Data& data)
    {
        mIsForNetwork = data.get("moonlight_network").getFlag(true);
    }

    bool MoonlightPanel::takeAsked()
    {
        const bool hasAsked = mHasAsked;
        mHasAsked = false;
        return hasAsked;
    }

    void MoonlightPanel::onCommands(Commands& commands, Editor& editor)
    {
        const auto begin = [this, &editor](const core::Data& given) { return start(given.get("network").getFlag(false) ? net::Reach::NETWORK : net::Reach::THIS_COMPUTER, editor); };
        const auto end = [this](const core::Data&) -> Outcome
        {
            stop();
            return core::Data("Stopped");
        };
        commands.add({ .name = "moonlight start",
                       .help = "Lets the Moonlight app find this computer, be paired with it, and show the game that plays here",
                       .run = begin,
                       .arguments = { { "network", "yes for the networks this computer is in, or only for Moonlight on this computer unless given", false, Argument::Kind::FLAG } } });
        commands.add({ .name = "moonlight stop", .help = "Isn't there for Moonlight any more. Whoever is paired stays so.", .run = end, .canRun = [this]() { return mHost.isOn(); } });
        commands.add({ .name = "moonlight status", .help = "Says what this computer is called in Moonlight, where it is, who is paired or wants to be, and how the game gets there", .run = [this](const core::Data&) -> Outcome { return describe(); } });
        const auto endStream = [this](const core::Data&) -> Outcome
        {
            mHost.endStream();
            return core::Data("Ended");
        };
        commands.add({ .name = "moonlight end", .help = "Takes the game off the phone that shows it. It plays on here.", .run = endStream, .canRun = [this]() { return mHost.getStream().has_value(); } });
        addPairingCommands(commands);
        CORE_ASSERT(commands.find("moonlight start") != nullptr);
        CORE_ASSERT(!mHost.isOn());
    }

    void MoonlightPanel::addPairingCommands(Commands& commands)
    {
        const auto pair = [this](const core::Data& given) -> Outcome
        {
            if (!moonlight::Pairing::isPin(given.get("pin").getText()))
            {
                return Outcome::failure("a PIN has four digits");
            }
            if (!mHost.givePin(given.get("pin").getText(), given.get("name").getText()))
            {
                return Outcome::failure("nobody asks to be paired right now");
            }
            return core::Data("Given");
        };
        const auto refuse = [this](const core::Data&) -> Outcome
        {
            mHost.refuse();
            return core::Data("Refused");
        };
        const auto forget = [this](const core::Data& given) -> Outcome
        {
            if (!mHost.forget(given.get("name").getText()))
            {
                return Outcome::failure("nobody by that name is paired");
            }
            keep();
            return core::Data("Forgotten");
        };
        const auto point = [this](const core::Data& given) -> Outcome
        {
            const auto it = std::find_if(POINTINGS.begin(), POINTINGS.end(), [how = given.get("how").getText()](const PointingName& name) { return how == name.word; });
            if (it == POINTINGS.end())
            {
                return Outcome::failure("it's a finger, a mouse, or automatic");
            }
            mStream.getInput().setPointing(it->pointing);
            return core::Data(it->shown);
        };
        const auto isOn = [this]() { return mHost.isOn(); };
        const auto isAsked = [this]() { return !mHost.getNews().asker.empty(); };
        commands.add({ .name = "moonlight pair",
                       .help = "Pairs with the phone that asks for it, if that's the PIN it shows",
                       .run = pair,
                       .arguments = { { "pin", "the four digits" }, { "name", "what to call the phone here", false } },
                       .canRun = isAsked });
        commands.add({ .name = "moonlight refuse", .help = "Doesn't pair with the phone that asks for it", .run = refuse, .canRun = isAsked });
        commands.add({ .name = "moonlight forget", .help = "Has a phone pair again before it can connect", .run = forget, .arguments = { { "name", "what it's called here" } }, .canRun = isOn });
        commands.add({ .name = "moonlight point",
                       .help = "Says what a mouse there is taken for, as most phones turn fingers into one",
                       .run = point,
                       .arguments = { { .name = "how", .help = "finger, mouse or automatic", .choices = { "automatic", "finger", "mouse" } } } });
        CORE_ASSERT(commands.find("moonlight pair") != nullptr);
        CORE_ASSERT(commands.find("moonlight forget") != nullptr);
    }

    MoonlightPanel::Outcome MoonlightPanel::start(net::Reach reach, const Editor& editor)
    {
        stop();
        const std::string& folder = editor.getWorkplace().personalFolder;
        mFile = folder.empty() ? std::string() : folder + "moonlight.json";
        mName = "Editor on " + moonlight::getComputerName();
        if (!mHost.start({ .name = mName, .reach = reach }, readKept(mFile)))
        {
            return Outcome::failure("couldn't listen, as other programs on this computer use port " + std::to_string(moonlight::Host::PORT) + " and those after it");
        }
        mPlaces.clear();
        if (reach == net::Reach::NETWORK)
        {
            mPlaces = net::listOwnAddresses();
        }
        else
        {
            mPlaces.push_back({ "This computer", "127.0.0.1", true });
        }
        mOffered.clear();
        offerGames(editor);
        CORE_ASSERT(mHost.isOn());
        CORE_ASSERT(!mName.empty());
        return describe();
    }

    void MoonlightPanel::stop()
    {
        if (!mHost.isOn())
        {
            return;
        }
        mHost.stop();
        keep();
        mPlaces.clear();
        mAsker.clear();
        mPin.clear();
        CORE_ASSERT(!mHost.isOn());
        CORE_ASSERT(!mHasAsked || mPin.empty());
    }

    void MoonlightPanel::keep()
    {
        const std::optional<moonlight::Kept> kept = mHost.takeKept();
        if (kept.has_value() && (mFile.empty() || !writeKept(mFile, *kept)))
        {
            engine::logWarning("EDITOR: couldn't keep who is paired in %s, so they have to be again the next time", mFile.c_str());
        }
    }

    void MoonlightPanel::offerGames(const Editor& editor)
    {
        const Project* pProject = editor.getProject();
        const std::string target = pProject != nullptr ? pProject->target : std::string();
        if (target == mOffered)
        {
            return;
        }
        mOffered = target;
        std::vector<moonlight::Game> games;
        if (pProject != nullptr)
        {
            const std::string own = engine::readText(pProject->folder + "/assets/icon.png");
            games.push_back({ makeNumber(target), pProject->name, own.empty() ? engine::readText(editor.getWorkplace().folder + "/app/assets/icon.png") : own });
            CORE_ASSERT(games.back().id > 0);
        }
        mHost.setGames(std::move(games));
        CORE_ASSERT(mHost.isOn());
    }

    void MoonlightPanel::update(Editor& editor, float dt)
    {
        if (!mHost.isOn())
        {
            if (mStream.isOn())
            {
                mStream.letGo(editor);
            }
            return;
        }
        mStream.update(mHost, editor, dt);
        offerGames(editor);
        keep();
        for (const std::string& trouble : mHost.takeTroubles())
        {
            engine::logWarning("MOONLIGHT: %s", trouble.c_str());
        }
        const std::string asker = mHost.getNews().asker;
        if (asker != mAsker)
        {
            mAsker = asker;
            mHasAsked = !asker.empty();
            mPin.clear();
            mPhoneName.clear();
        }
        CORE_ASSERT(mHost.isOn());
        CORE_ASSERT(!mName.empty());
    }

    std::string MoonlightPanel::writeAddress(const net::OwnAddress& place) const
    {
        CORE_ASSERT(!place.host.empty());
        return mHost.getPort() == moonlight::Host::PORT ? place.host : place.host + ":" + std::to_string(mHost.getPort());
    }

    core::Data MoonlightPanel::describe() const
    {
        core::Data data = core::Data::makeGroup();
        data.set("on", mHost.isOn());
        if (!mHost.isOn())
        {
            return data;
        }
        const HostNews news = mHost.getNews();
        data.set("name", mName);
        data.set("ready", news.isReady);
        core::Data places = core::Data::makeList();
        for (const net::OwnAddress& place : mPlaces)
        {
            core::Data one = core::Data::makeGroup();
            one.set("way", place.name);
            one.set("address", writeAddress(place));
            places.add(std::move(one));
        }
        data.set("places", std::move(places));
        core::Data phones = core::Data::makeList();
        for (const std::string& phone : news.phones)
        {
            phones.add(phone);
        }
        data.set("paired", std::move(phones));
        data.set("asks", news.asker);
        data.set("last_pairing", std::string(describeOutcome(news.outcome)));
        core::Data heard = core::Data::makeList();
        for (const std::string& one : news.heard)
        {
            heard.add(one);
        }
        data.set("heard", std::move(heard));
        mStream.describe(data);
        CORE_ASSERT(data.has("places"));
        CORE_ASSERT(data.has("paired"));
        return data;
    }

    void MoonlightPanel::draw(Editor& editor)
    {
        if (!mHost.isOn())
        {
            drawStart(editor);
            return;
        }
        const HostNews news = mHost.getNews();
        if (!news.isReady)
        {
            ImGui::TextUnformatted("Making a key for this computer...");
        }
        else if (!news.asker.empty())
        {
            drawAsker(editor, news);
        }
        else
        {
            const std::optional<moonlight::StreamWish> stream = mHost.getStream();
            stream.has_value() ? drawStream(editor, *stream) : drawPlaces();
            drawPhones(editor, news);
        }
        ImGui::Spacing();
        if (ImGui::Button("Stop"))
        {
            editor.use("moonlight stop");
        }
        CORE_ASSERT(!mName.empty());
    }

    void MoonlightPanel::drawStart(Editor& editor)
    {
        CORE_ASSERT(!mHost.isOn());
        ImGui::TextWrapped("Moonlight is a free app for phones, tablets, computers and televisions. It finds this computer by itself, is paired with it once, by a PIN, and shows the game that plays here.");
        ImGui::Spacing();
        ImGui::TextColored(WARNING_COLOR, "Its sound is still to come.");
        ImGui::Spacing();
        int network = mIsForNetwork ? 1 : 0;
        ImGui::RadioButton("Moonlight on the same network", &network, 1);
        ImGui::SetItemTooltip("%s", "Everyone on its networks sees that it's there, but only who you pair can connect.\nThe system may ask once whether to let the editor be reached.");
        ImGui::RadioButton("Only Moonlight on this computer", &network, 0);
        mIsForNetwork = network == 1;
        ImGui::Spacing();
        if (ImGui::Button(ICON_FA_MOBILE_SCREEN " Start"))
        {
            core::Data given = core::Data::makeGroup();
            given.set("network", mIsForNetwork);
            editor.use("moonlight start", given);
        }
        CORE_ASSERT(network == 0 || network == 1);
    }

    void MoonlightPanel::drawPlaces()
    {
        ImGui::TextWrapped("Open Moonlight and choose \"%s\". It shows a PIN then, to type into this window.", mName.c_str());
        ImGui::Spacing();
        ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled));
        ImGui::TextWrapped("If it isn't there, add it with its address:");
        ImGui::PopStyleColor();
        for (std::size_t i = 0; i < mPlaces.size(); i++)
        {
            const std::string address = writeAddress(mPlaces[i]);
            ImGui::PushID((int)i);
            ImGui::AlignTextToFramePadding();
            ImGui::TextUnformatted(address.c_str());
            ImGui::SameLine();
            if (ImGui::SmallButton(ICON_FA_COPY "##copy"))
            {
                ImGui::SetClipboardText(address.c_str());
            }
            ImGui::SetItemTooltip("Copy the address");
            ImGui::SameLine();
            ImGui::TextDisabled("%s", mPlaces[i].name.c_str());
            ImGui::PopID();
        }
        CORE_ASSERT(mHost.getPort() != 0);
        CORE_ASSERT(!mName.empty());
    }

    void MoonlightPanel::drawStream(Editor& editor, const moonlight::StreamWish& stream) const
    {
        ImGui::TextColored(PLAYING_COLOR, ICON_FA_MOBILE_SCREEN " %s shows the game", stream.phone.c_str());
        ImGui::TextUnformatted(mStream.isShown() ? mStream.describePicture().c_str() : "Connecting...");
        ImGui::Spacing();
        const Pointing now = mStream.getInput().getPointing();
        const auto it = std::find_if(POINTINGS.begin(), POINTINGS.end(), [now](const PointingName& name) { return name.pointing == now; });
        ImGui::SetNextItemWidth(ImGui::GetFontSize() * 12.0f);
        if (ImGui::BeginCombo("Pointing there is", it != POINTINGS.end() ? it->shown : ""))
        {
            for (const PointingName& name : POINTINGS)
            {
                if (ImGui::Selectable(name.shown, name.pointing == now))
                {
                    editor.use(std::string("moonlight point ") + name.word);
                }
            }
            ImGui::EndCombo();
        }
        ImGui::SetItemTooltip("Most phones turn a finger into a mouse. This turns it back, so the game shows its controls for fingers.");
        if (mStream.getInput().isLost())
        {
            ImGui::TextWrapped("Fingers only push a mouse around there. For the game's own touch controls, choose Touchscreen as the touch mode in Moonlight's settings.");
        }
        ImGui::Spacing();
        if (ImGui::Button("End"))
        {
            editor.use("moonlight end");
        }
        ImGui::SetItemTooltip("Moonlight goes back to its list of games. The game plays on here.");
        CORE_ASSERT(mHost.isOn());
        CORE_ASSERT(stream.number != 0);
    }

    void MoonlightPanel::drawAsker(Editor& editor, const HostNews& news)
    {
        CORE_ASSERT(!news.asker.empty());
        ImGui::TextColored(PLAYING_COLOR, ICON_FA_MOBILE_SCREEN " %s wants to be paired", news.asker.c_str());
        ImGui::TextWrapped("Type the PIN that it shows. If that isn't yours, refuse it.");
        ImGui::Spacing();
        if (ImGui::IsWindowAppearing() || (mPin.empty() && !ImGui::IsAnyItemActive()))
        {
            ImGui::SetKeyboardFocusHere();
        }
        ImGui::SetNextItemWidth(90.0f);
        const bool isEntered = ImGui::InputTextWithHint("PIN", "0000", &mPin, ImGuiInputTextFlags_CharsDecimal | ImGuiInputTextFlags_EnterReturnsTrue);
        ImGui::SetNextItemWidth(200.0f);
        ImGui::InputTextWithHint("Name", "such as My phone", &mPhoneName);
        ImGui::Spacing();
        ImGui::BeginDisabled(!moonlight::Pairing::isPin(mPin));
        if (ImGui::Button("Pair") || (isEntered && moonlight::Pairing::isPin(mPin)))
        {
            core::Data given = core::Data::makeGroup();
            given.set("pin", mPin);
            given.set("name", mPhoneName);
            editor.use("moonlight pair", given);
        }
        ImGui::EndDisabled();
        ImGui::SameLine();
        if (ImGui::Button("Refuse"))
        {
            editor.use("moonlight refuse");
        }
        CORE_ASSERT(mHost.isOn());
    }

    void MoonlightPanel::drawPhones(Editor& editor, const HostNews& news) const
    {
        ImGui::Spacing();
        if (news.outcome == HostNews::Outcome::WRONG_PIN)
        {
            ImGui::PushTextWrapPos(0.0f);
            ImGui::TextColored(FAILURE_COLOR, "%s", "The phone and this computer didn't agree on the PIN. Begin again there, even if you typed the right one: Moonlight itself gets it wrong now and then.");
            ImGui::PopTextWrapPos();
        }
        if (news.outcome == HostNews::Outcome::PAIRED && !news.phones.empty() && !mStream.isOn())
        {
            ImGui::TextColored(HAPPENED_COLOR, "%s is paired now.", news.phones.back().c_str());
        }
        if (news.phones.empty())
        {
            return;
        }
        ImGui::SeparatorText("Paired");
        for (std::size_t i = 0; i < news.phones.size(); i++)
        {
            ImGui::PushID((int)i);
            ImGui::AlignTextToFramePadding();
            ImGui::TextUnformatted(news.phones[i].c_str());
            ImGui::SameLine();
            if (ImGui::SmallButton("Forget"))
            {
                core::Data given = core::Data::makeGroup();
                given.set("name", news.phones[i]);
                editor.use("moonlight forget", given);
            }
            ImGui::SetItemTooltip("It has to be paired again before it can connect");
            ImGui::PopID();
        }
        CORE_ASSERT(mHost.isOn());
    }
}
