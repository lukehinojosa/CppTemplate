#include "editor/Listener.h"

#include <algorithm>
#include <chrono>
#include <utility>

#include <core/Assert.h>
#include <core/Threads.h>
#include <engine/Tools.h>

namespace editor
{
    namespace
    {
        constexpr std::chrono::milliseconds NAP(5);
        constexpr double BUSY_SECONDS = 0.5; // Without a frame
        constexpr double SECONDS_TO_ANSWER = 1.0; // For another editor that may be open
        constexpr double SECONDS_TO_LEAVE = 1.0; // For the last answers to be sent

        double getSeconds()
        {
            return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count();
        }

        core::Data makeAnswer(int code, core::Data value)
        {
            core::Data answer = core::Data::makeGroup();
            answer.set("code", code);
            answer.set(code == Listener::OK ? "value" : "error", std::move(value));
            CORE_ASSERT(answer.getCount() == 2);
            return answer;
        }

        bool isStatus(const std::vector<std::string>& words)
        {
            return words.size() == 2 && words[0] == "editor" && words[1] == "status";
        }

        core::Data makeStatusQuestion()
        {
            core::Data question = core::Data::makeGroup();
            question["words"].add("editor");
            question["words"].add("status");
            CORE_ASSERT(question.get("words").getCount() == 2);
            return question;
        }
    }

    Listener::~Listener()
    {
        CORE_ASSERT(!isOn());
    }

    void Listener::start(const std::string& folder)
    {
        if (!CORE_ASSERT(!isOn()) || !CORE_ASSERT(!folder.empty()))
        {
            return;
        }
        mFolder = folder;
        mIsStopping = false;
        mStatusTime = getSeconds();
        mThread = std::thread([this]() { run(); });
    }

    void Listener::stop()
    {
        if (!isOn())
        {
            return;
        }
        mIsStopping = true;
        mThread.join();
        mRequests.clear();
        mReplies.clear();
        CORE_ASSERT(mCallers.empty());
        CORE_ASSERT(!isOn());
    }

    std::vector<Listener::Request> Listener::take()
    {
        CORE_ASSERT(core::isMainThread());
        const std::lock_guard<std::mutex> lock(mMutex);
        return std::exchange(mRequests, {});
    }

    void Listener::answer(int id, int code, core::Data value)
    {
        CORE_ASSERT(id > 0);
        CORE_ASSERT(code >= OK && code <= MISTYPED);
        const std::lock_guard<std::mutex> lock(mMutex);
        mReplies.push_back({ id, makeAnswer(code, std::move(value)) });
    }

    void Listener::setStatus(core::Data status)
    {
        CORE_ASSERT(status.isGroup());
        const std::lock_guard<std::mutex> lock(mMutex);
        mStatus = std::move(status);
        mStatusTime = getSeconds();
        CORE_ASSERT(mStatusTime > 0.0);
    }

    core::Data Listener::describeStatus()
    {
        const std::lock_guard<std::mutex> lock(mMutex);
        const double seconds = getSeconds() - mStatusTime;
        core::Data status = mStatus;
        CORE_ASSERT(status.isGroup());
        CORE_ASSERT(seconds >= 0.0);
        status.set("busy", seconds > BUSY_SECONDS);
        if (seconds > BUSY_SECONDS)
        {
            status.set("busy_seconds", (double)(int)(seconds * 10.0) / 10.0);
        }
        return status;
    }

    bool Listener::open(net::TcpListener& listener)
    {
        const core::Result<Door> other = readDoor(mFolder);
        if (other.isOk() && ask(other.getValue(), makeStatusQuestion(), SECONDS_TO_ANSWER).trouble == Trouble::NONE)
        {
            engine::logInfo("EDITOR: another one is open here, so that's the one the engine command talks to");
            return false;
        }
        const bool isOpen = listener.open(0, net::Reach::THIS_COMPUTER);
        mDoor = { listener.getLocalPort(), makeKey() };
        if (!isOpen || !writeDoor(mFolder, mDoor))
        {
            engine::logWarning("EDITOR: couldn't listen, so the engine command can't be used");
            listener.close();
            return false;
        }
        CORE_ASSERT(listener.isOpen());
        CORE_ASSERT(mDoor.port != 0);
        return true;
    }

    void Listener::run()
    {
        net::TcpListener listener;
        if (!open(listener))
        {
            return;
        }
        // Bounded: ends when the editor closes
        while (!mIsStopping)
        {
            if (mCallers.size() < MOST_CALLERS)
            {
                if (std::unique_ptr<net::TcpConnection> pConnection = listener.accept())
                {
                    mCallers.push_back({ std::move(pConnection), 0 });
                }
            }
            for (Caller& caller : mCallers)
            {
                hear(caller);
            }
            sendReplies();
            std::erase_if(mCallers, [](const Caller& caller) { return !caller.pConnection->isConnected(); });
            std::this_thread::sleep_for(NAP);
        }
        removeDoor(mFolder, mDoor);
        sendReplies();
        const double end = getSeconds() + SECONDS_TO_LEAVE;
        const auto isSending = [](const Caller& caller) { return caller.pConnection->isConnected() && caller.pConnection->getPendingSendBytes() > 0; };
        // Bounded: by the time to leave
        while (std::any_of(mCallers.begin(), mCallers.end(), isSending) && getSeconds() < end)
        {
            for (Caller& caller : mCallers)
            {
                (void)caller.pConnection->receive(); // Which sends what's left
            }
            std::this_thread::sleep_for(NAP);
        }
        mCallers.clear();
        CORE_ASSERT(mIsStopping);
        CORE_ASSERT(mCallers.empty());
    }

    void Listener::hear(Caller& caller)
    {
        CORE_ASSERT(caller.pConnection != nullptr);
        const std::optional<core::Data> question = receiveData(*caller.pConnection);
        if (!question.has_value() || caller.id != 0) // It can only ask one thing
        {
            return;
        }
        if (question->get("key").getText() != mDoor.key)
        {
            caller.pConnection->disconnect();
            return;
        }
        Request request;
        request.id = ++mLastId;
        request.folder = question->get("folder").getText();
        request.isForProgram = question->get("json").getFlag();
        request.isWaiting = question->get("wait").getFlag(true);
        const core::Data& words = question->get("words");
        for (std::size_t i = 0; i < words.getCount(); i++)
        {
            request.words.push_back(words.at(i).getText());
        }
        caller.id = request.id;
        CORE_ASSERT(caller.id > 0);
        if (isStatus(request.words))
        {
            answer(request.id, OK, describeStatus());
            return;
        }
        const std::lock_guard<std::mutex> lock(mMutex);
        mRequests.push_back(std::move(request));
    }

    void Listener::sendReplies()
    {
        std::vector<Reply> replies;
        {
            const std::lock_guard<std::mutex> lock(mMutex);
            replies.swap(mReplies);
        }
        for (const Reply& reply : replies)
        {
            const auto it = std::find_if(mCallers.begin(), mCallers.end(), [&reply](const Caller& caller) { return caller.id == reply.id; });
            if (it == mCallers.end()) // It didn't wait
            {
                continue;
            }
            CORE_ASSERT(reply.data.has("code"));
            CORE_ASSERT(it->pConnection != nullptr);
            if (!sendData(*it->pConnection, reply.data) && it->pConnection->isConnected())
            {
                (void)sendData(*it->pConnection, makeAnswer(FAILED, "there's too much to send at once, so ask for less"));
            }
        }
    }
}
