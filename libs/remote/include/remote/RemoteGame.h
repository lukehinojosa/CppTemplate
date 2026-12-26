#pragma once

#include <cstdint>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

#include <core/Data.h>
#include <engine/FrameCosts.h>
#include <engine/LogListener.h>
#include <objects/EventHistory.h>
#include <objects/HandAct.h>
#include <objects/HandChange.h>

#include "Messages.h"
#include "Wire.h"
#include "WorldMirror.h"

namespace remote
{
    // In the editor: a game that runs by itself somewhere, such as in a headset. Its objects are here as well, and what's
    // changed here can be told to it. An Answerer in the game does the rest.
    class RemoteGame
    {
    public:
        enum class State
        {
            CLOSED,
            WAITING, // For the game to connect
            CONNECTED
        };

        struct Line
        {
            engine::LogLevel level = engine::LogLevel::INFO;
            std::string text;
        };

        RemoteGame();
        ~RemoteGame();
        RemoteGame(const RemoteGame&) = delete;
        RemoteGame& operator=(const RemoteGame&) = delete;

        // Waits for a game. False when nothing can listen here.
        [[nodiscard]] bool open();
        void close();
        // For the file that the game looks for; see getDoorName()
        const Door& getDoor() const { return mDoor; }
        // Once a frame
        void update();

        State getState() const { return mState; }
        // Why it closed by itself, or empty
        const std::string& getTrouble() const { return mTrouble; }
        // Whether everything that's in the game is here
        [[nodiscard]] bool isWhole() const { return mIsWhole; }
        // Whether the game hasn't done all it was asked yet
        [[nodiscard]] bool isBusy() const { return mState == State::CONNECTED && (mDone < mSent || mStatus.stepsDue > 0); }

        const Status& getStatus() const { return mStatus; }
        const engine::FrameCosts& getCosts() const { return mCosts; }
        [[nodiscard]] bool isMeasuring() const { return mIsMeasuring; }
        objects::World* getWorld() const { return mLevel.getWorld(); }
        objects::World* getGlobalWorld() const { return mGlobal.getWorld(); }
        // What the game has logged since the last time
        std::vector<Line> takeLines();

        void setHeld(bool isHeld);
        void step(int count);
        void setMeasuring(bool isMeasuring);
        void setValue(const std::string& name, const core::Data& value);
        // What was done by hand to the objects here, for the game to do as well
        void change(bool isGlobal, const std::vector<objects::HandChange>& changes);
        // Those to hear of sooner than the others, as someone is looking at them
        void watch(const std::vector<objects::Id>& ids);
        // What has happened in it since it was connected
        const objects::EventHistory& getHistory() const { return mHistory; }
        // It holds itself at any of those
        void setStops(const std::vector<objects::EventHistory::Stop>& stops);
        // It says in its log what couldn't be done
        void act(const objects::HandAct& act);

    private:
        void send(core::Data message);
        void greet();
        void read(const core::Data& message);
        void readValues();
        void readEvents(const core::Data& message);
        void fail(const std::string& trouble);

        State mState = State::CLOSED;
        Door mDoor;
        net::TcpListener mListener;
        std::unique_ptr<net::TcpConnection> mpConnection; // Not known to be the game until it's connected
        WorldMirror mGlobal;
        WorldMirror mLevel;
        Status mStatus;
        engine::FrameCosts mCosts;
        objects::EventHistory mHistory;
        std::string mTrouble;
        std::vector<Line> mLines;
        std::vector<objects::Id> mWatched;
        std::unordered_map<std::uint64_t, std::int64_t> mChanged; // The number of the last change to each that isn't done yet
        std::int64_t mSent = 0;
        std::int64_t mDone = 0;
        bool mIsWhole = false;
        bool mIsMeasuring = false;
    };
}
