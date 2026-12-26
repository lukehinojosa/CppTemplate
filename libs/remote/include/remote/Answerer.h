#pragma once

#include <chrono>
#include <cstdint>
#include <memory>
#include <mutex>
#include <string>
#include <vector>

#include <core/Data.h>
#include <engine/GameWatcher.h>
#include <engine/LogListener.h>
#include <net/TcpSocket.h>
#include <objects/EventHistory.h>

#include "WorldTeller.h"

namespace remote
{
    // The file that has a running game connect to the editor, in the folder that engine::getSharedFolder() gives there
    std::string getDoorName(const std::string& target);

    // In a game that runs by itself: connects to the editor once a file for it says where that is, which only a developer can
    // put there. Then it tells the editor of its objects and does what's asked. Until then it only looks for that file.
    class Answerer : public engine::GameWatcher, public engine::LogListener
    {
    public:
        // The game's target in the build, such as "yard"
        explicit Answerer(const std::string& target);
        ~Answerer() override;

        void onFrame(engine::RunningGame& game) override;
        void onEnd() override;
        // From any thread
        void onLine(engine::LogLevel level, const char* pText) override;

        [[nodiscard]] bool isConnected() const { return mpConnection != nullptr; }

    private:
        using Clock = std::chrono::steady_clock;

        struct Line
        {
            engine::LogLevel level = engine::LogLevel::INFO;
            std::string text;
        };

        void lookForEditor(engine::RunningGame& game);
        void leave();
        // Whether it's the editor that the file was from
        [[nodiscard]] bool isAnswer(const core::Data& data) const;
        void take(engine::RunningGame& game, const core::Data& data);
        void change(engine::RunningGame& game, const core::Data& entry);
        // What someone at the editor asks for: where to stop, and things to do
        void takeEvents(engine::RunningGame& game, const core::Data& data);
        void tell(engine::RunningGame& game);
        void addEvents(core::Data& message);
        void addLog(core::Data& message);
        void addStatus(const engine::RunningGame& game, core::Data& message);

        std::string mName;
        std::unique_ptr<net::TcpConnection> mpConnection;
        std::string mKey; // The last one that was found
        int mTries = 0; // With that
        bool mIsTrusted = false;
        WorldTeller mLevel;
        WorldTeller mGlobal;
        WorldTeller::Ids mWatched;
        objects::EventHistory mHistory; // While it's connected
        std::uint64_t mToldEvents = 0; // The number of the last one that was sent
        core::Data mFailed; // What couldn't be added, in each world
        std::int64_t mDone = 0; // The number of the last thing that was asked
        Clock::time_point mNextLook{};
        Clock::time_point mNextTell{};
        Clock::time_point mNextStatus{};
        double mSeconds = 0.0; // Of the frames since the last status
        int mFrames = 0;
        int mCosts = 0; // The number of the last summary that was sent
        bool mWasStepping = false;

        std::mutex mMutex;
        std::vector<Line> mLines; // Not sent yet
    };

    // Has this program's game answer, for as long as it's there. Nothing else has to know of it.
    class Answering
    {
    public:
        explicit Answering(const char* pTarget);
        ~Answering();
        Answering(const Answering&) = delete;
        Answering& operator=(const Answering&) = delete;

    private:
        Answerer mAnswerer;
    };
}
