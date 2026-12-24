#pragma once

#include <atomic>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

#include <core/Data.h>

#include "Connection.h"

namespace editor
{
    // Takes what the engine command asks of the editor, on a thread of its own, so it can say how things are even while the
    // editor is busy loading a game. Only programs on this computer that can read the editor's folder are listened to.
    class Listener
    {
    public:
        struct Request
        {
            int id = 0;
            std::vector<std::string> words; // Such as "layout", "save" and "Mine"
            std::string folder; // The one they were typed in
            bool isForProgram = false; // Which would rather have lists than text
            bool isWaiting = true; // For the end of what takes a while, rather than its start
        };

        static constexpr std::size_t MOST_CALLERS = 32; // At a time
        static constexpr int OK = 0;
        static constexpr int FAILED = 1;
        static constexpr int MISTYPED = 2; // So nothing was done

        Listener() = default;
        ~Listener();
        Listener(const Listener&) = delete;
        Listener& operator=(const Listener&) = delete;

        // With the folder to leave the way in
        void start(const std::string& folder);
        // Once everything answered so far has been sent
        void stop();
        [[nodiscard]] bool isOn() const { return mThread.joinable(); }

        // Those that came since the last time. Each has to be answered once.
        std::vector<Request> take();
        void answer(int id, int code, core::Data value);
        // Once a frame, for "editor status". It's also how this knows whether the editor is busy.
        void setStatus(core::Data status);

    private:
        struct Caller
        {
            std::unique_ptr<net::TcpConnection> pConnection;
            int id = 0; // Of what it asked, or 0 before that
        };
        struct Reply
        {
            int id = 0;
            core::Data data;
        };

        void run();
        // False when an editor is open already, which is the one that's listened to then
        [[nodiscard]] bool open(net::TcpListener& listener);
        void hear(Caller& caller);
        void sendReplies();
        core::Data describeStatus();

        std::thread mThread;
        std::atomic<bool> mIsStopping = false;
        std::string mFolder;
        Door mDoor;
        std::vector<Caller> mCallers; // Only for the thread
        int mLastId = 0;

        std::mutex mMutex; // For everything below
        std::vector<Request> mRequests;
        std::vector<Reply> mReplies;
        core::Data mStatus = core::Data::makeGroup();
        double mStatusTime = 0.0;
    };
}
