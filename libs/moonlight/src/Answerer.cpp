#include <algorithm>
#include <array>
#include <utility>

#include "Crypto.h"
#include "HostParts.h"
#include "Streamer.h"
#include "core/Assert.h"

namespace moonlight
{
    namespace
    {
        // Those of a computer with an NVIDIA card, which Moonlight takes them for
        constexpr std::string_view SERVER_VERSION = "7.1.431.-1";
        constexpr std::string_view EXPERIENCE_VERSION = "3.23.0.74";
        constexpr int H264 = 1;
        constexpr std::chrono::seconds PATIENCE(15); // For each step of pairing after the PIN
        constexpr std::string_view PAIRED = "paired";

        struct Mode
        {
            int width;
            int height;
            int rate;
        };

        constexpr std::array<Mode, 4> MODES = { { { 1280, 720, 60 }, { 1920, 1080, 60 }, { 1920, 1080, 120 }, { 2560, 1440, 60 } } };

        std::string fail(int status, std::string_view message)
        {
            return XmlWriter(status, message).finish();
        }

        std::string failPairing(std::string_view message)
        {
            XmlWriter writer(400, message);
            CORE_ASSERT(!message.empty());
            writer.add(PAIRED, 0);
            return writer.finish();
        }

        std::string agree(std::string_view name = {}, std::string_view value = {})
        {
            XmlWriter writer;
            writer.add(PAIRED, 1);
            if (!name.empty())
            {
                CORE_ASSERT(!value.empty());
                writer.add(name, value);
            }
            return writer.finish();
        }
    }

    void Answerer::hear(Caller& caller)
    {
        const std::optional<Request> request = caller.takeRequest();
        if (!request.has_value())
        {
            return;
        }
        std::string text = answer(caller, *request);
        if (text.empty()) // It's for later
        {
            CORE_ASSERT(mpWaiting == &caller);
            caller.bePatient();
            return;
        }
        caller.answer(std::move(text));
    }

    std::string Answerer::answer(Caller& caller, const Request& request)
    {
        CORE_ASSERT(!request.path.empty());
        const bool isPaired = caller.isSecure() && isKnown(caller.getCertificate());
        const bool isStranger = caller.isSecure() && !isPaired;
        CORE_ASSERT(!isPaired || !isStranger);
        const std::string_view how = isStranger ? " asked, encrypted but not paired, for " : isPaired ? " asked, encrypted, for " : " asked for ";
        mShared.note(caller.getAddress() + std::string(how) + request.path.substr(0, 40), isStranger);
        if (!caller.isSecure())
        {
            return answerPlain(caller, request);
        }
        return isPaired ? answerPhone(caller, request) : fail(401, "This phone isn't paired with the editor.");
    }

    std::string Answerer::answerPlain(Caller& caller, const Request& request)
    {
        CORE_ASSERT(!caller.isSecure());
        if (request.path == "/serverinfo")
        {
            return describe(caller, false);
        }
        if (request.path == "/pair" && request.has("salt"))
        {
            return beginPairing(caller, request);
        }
        if (request.path == "/pair")
        {
            return caller.getAddress() == mPhone ? goOnPairing(request) : failPairing("Pairing has to begin again.");
        }
        if (request.path == "/unpair") // Anyone could ask this, so it only ends what they've begun
        {
            if (caller.getAddress() == mPhone)
            {
                endPairing(mPairing.getStep() == Pairing::Step::PIN ? HostNews::Outcome::GAVE_UP : HostNews::Outcome::WRONG_PIN);
            }
            return XmlWriter().finish();
        }
        return writeAnswer("404 Not Found", "text/plain; charset=utf-8", "Open this in the Moonlight app.");
    }

    std::string Answerer::answerPhone(const Caller& caller, const Request& request)
    {
        CORE_ASSERT(caller.isSecure());
        if (request.path == "/serverinfo")
        {
            return describe(caller, true);
        }
        if (request.path == "/pair")
        {
            return agree();
        }
        if (request.path == "/applist")
        {
            return listGames();
        }
        if (request.path == "/appasset")
        {
            return showGame(request.get("appid"));
        }
        if (request.path == "/cancel")
        {
            return mStreamer.cancel(caller);
        }
        if (request.path == "/launch" || request.path == "/resume")
        {
            return mStreamer.launch(caller, request);
        }
        return writeAnswer("404 Not Found", "text/plain; charset=utf-8", "There's nothing by that name.");
    }

    std::string Answerer::describe(const Caller& caller, bool isPaired) const
    {
        XmlWriter writer;
        int game = 0; // That's shown on a phone right now
        writer.add("hostname", mPlace.name);
        writer.add("appversion", SERVER_VERSION);
        writer.add("GfeVersion", EXPERIENCE_VERSION);
        {
            const std::lock_guard<std::mutex> lock(mShared.mutex);
            CORE_ASSERT(!mShared.kept.id.empty());
            writer.add("uniqueid", mShared.kept.id);
            game = mShared.stream.has_value() ? mShared.stream->game : 0;
        }
        writer.add("HttpsPort", mPlace.securePort);
        writer.add("ExternalPort", mPlace.port);
        writer.add("MaxLumaPixelsHEVC", 0);
        writer.add("ServerCodecModeSupport", H264);
        writer.add("mac", "00:00:00:00:00:00"); // As it can't be woken up
        writer.add("LocalIP", caller.getOwnAddress());
        writer.open("SupportedDisplayMode");
        for (const Mode& mode : MODES)
        {
            writer.open("DisplayMode");
            writer.add("Width", mode.width);
            writer.add("Height", mode.height);
            writer.add("RefreshRate", mode.rate);
            writer.close("DisplayMode");
        }
        writer.close("SupportedDisplayMode");
        writer.add("PairStatus", isPaired ? 1 : 0);
        writer.add("currentgame", game);
        writer.add("state", game == 0 ? "SUNSHINE_SERVER_FREE" : "SUNSHINE_SERVER_BUSY");
        CORE_ASSERT(isPaired == caller.isSecure());
        return writer.finish();
    }

    std::string Answerer::listGames() const
    {
        const std::lock_guard<std::mutex> lock(mShared.mutex);
        XmlWriter writer;
        for (const Game& game : mShared.games)
        {
            CORE_ASSERT(game.id > 0);
            writer.open("App");
            writer.add("IsHdrSupported", 0);
            writer.add("AppTitle", game.title);
            writer.add("ID", game.id);
            writer.close("App");
        }
        return writer.finish();
    }

    std::string Answerer::showGame(std::string_view id) const
    {
        const std::lock_guard<std::mutex> lock(mShared.mutex);
        const auto it = std::find_if(mShared.games.begin(), mShared.games.end(), [id](const Game& game) { return std::to_string(game.id) == id; });
        const bool hasPicture = it != mShared.games.end() && !it->picture.empty();
        return hasPicture ? writeAnswer("200 OK", "image/png", it->picture) : writeAnswer("404 Not Found", "text/plain; charset=utf-8", "It has no picture.");
    }

    bool Answerer::isKnown(ByteView certificate) const
    {
        const std::lock_guard<std::mutex> lock(mShared.mutex);
        return !certificate.empty() && findPhone(mShared.kept.phones, certificate) != nullptr;
    }

    std::string Answerer::beginPairing(Caller& caller, const Request& request)
    {
        const bool isBusy = mpWaiting != nullptr && caller.getAddress() != mPhone;
        if (isBusy)
        {
            return failPairing("Another phone is being paired.");
        }
        if (mpWaiting != nullptr)
        {
            mpWaiting->answer(failPairing("It began again."));
            mpWaiting = nullptr;
        }
        if (!mPairing.begin(request.get("salt"), request.get("clientcert")))
        {
            endPairing(HostNews::Outcome::GAVE_UP);
            return failPairing("That's no way to pair.");
        }
        mpWaiting = &caller;
        mPhone = caller.getAddress();
        const std::lock_guard<std::mutex> lock(mShared.mutex);
        mShared.pin.clear();
        mShared.isRefused = false;
        mShared.news.asker = mPhone;
        mShared.news.outcome = HostNews::Outcome::NONE;
        CORE_ASSERT(mPairing.getStep() == Pairing::Step::PIN);
        CORE_ASSERT(!mPhone.empty());
        return {};
    }

    std::string Answerer::goOnPairing(const Request& request)
    {
        mEnd = Clock::now() + PATIENCE;
        CORE_ASSERT(!mPhone.empty());
        if (request.has("clientpairingsecret"))
        {
            return finishPairing(request.get("clientpairingsecret"));
        }
        const bool isChallenge = request.has("clientchallenge");
        const std::optional<std::string> answer = isChallenge ? mPairing.answerChallenge(request.get("clientchallenge")) : mPairing.answerResponse(request.get("serverchallengeresp"));
        if (!answer.has_value())
        {
            endPairing(HostNews::Outcome::GAVE_UP);
            return failPairing("That's not the next step of pairing.");
        }
        CORE_ASSERT(!answer->empty());
        return agree(isChallenge ? "challengeresponse" : "pairingsecret", *answer);
    }

    std::string Answerer::finishPairing(std::string_view secret)
    {
        if (!mPairing.finish(secret))
        {
            endPairing(HostNews::Outcome::WRONG_PIN);
            return failPairing("The PIN wasn't right.");
        }
        {
            const std::lock_guard<std::mutex> lock(mShared.mutex);
            std::vector<Phone>& phones = mShared.kept.phones;
            const auto isTaken = [&phones](const std::string& name) { return std::any_of(phones.begin(), phones.end(), [&name](const Phone& phone) { return phone.name == name; }); };
            std::erase_if(phones, [this](const Phone& phone) { return phone.certificate == mPairing.getCertificate(); });
            std::string name = mShared.phoneName;
            for (std::size_t i = 2; isTaken(name) && i <= phones.size() + 2; i++)
            {
                name = mShared.phoneName + " " + std::to_string(i);
            }
            phones.push_back({ name, mPairing.getCertificate() });
            mShared.hasChanged = true;
            CORE_ASSERT(!name.empty());
        }
        CORE_ASSERT(mPairing.getStep() == Pairing::Step::DONE);
        endPairing(HostNews::Outcome::PAIRED);
        return agree();
    }

    void Answerer::endPairing(HostNews::Outcome outcome)
    {
        if (mpWaiting != nullptr)
        {
            mpWaiting->answer(failPairing("It was refused."));
            mpWaiting = nullptr;
        }
        mPairing.stop();
        mPhone.clear();
        const std::lock_guard<std::mutex> lock(mShared.mutex);
        mShared.news.asker.clear();
        mShared.news.outcome = outcome;
        mShared.pin.clear();
        mShared.isRefused = false;
        CORE_ASSERT(mpWaiting == nullptr);
        CORE_ASSERT(outcome != HostNews::Outcome::NONE);
    }

    void Answerer::update()
    {
        if (mPhone.empty())
        {
            return;
        }
        std::string pin;
        bool isRefused = false;
        {
            const std::lock_guard<std::mutex> lock(mShared.mutex);
            pin = std::exchange(mShared.pin, {});
            isRefused = mShared.isRefused;
        }
        if (mpWaiting != nullptr && !pin.empty() && !isRefused)
        {
            const std::optional<std::string> certificate = mPairing.givePin(pin);
            CORE_ASSERT(certificate.has_value());
            mpWaiting->answer(agree("plaincert", certificate.value_or("")));
            mpWaiting = nullptr;
            mEnd = Clock::now() + PATIENCE;
            const std::lock_guard<std::mutex> lock(mShared.mutex);
            mShared.news.asker.clear();
        }
        const bool isLate = mpWaiting == nullptr && Clock::now() > mEnd;
        if (isRefused || isLate)
        {
            endPairing(isRefused ? HostNews::Outcome::GAVE_UP : HostNews::Outcome::WRONG_PIN); // Phones leave without a word then
        }
        CORE_ASSERT(mpWaiting == nullptr || !mPhone.empty());
    }

    void Answerer::letGo(const Caller& caller)
    {
        if (!caller.getTrouble().empty())
        {
            mShared.note(caller.getAddress() + " couldn't connect encrypted: " + caller.getTrouble(), true);
        }
        if (mpWaiting == &caller)
        {
            mpWaiting = nullptr;
            endPairing(HostNews::Outcome::GAVE_UP);
        }
        CORE_ASSERT(mpWaiting != &caller);
    }
}
