#pragma once

#include <array>
#include <cstdint>
#include <string>
#include <vector>

#include "editor/LogKeeper.h"
#include "editor/Window.h"

namespace editor
{
    // The log, which can be searched and narrowed down to what matters
    class ConsoleWindow : public Window
    {
    public:
        ConsoleWindow();

        void onDraw() override;
        void onUpdate(float dt) override;
        void onCommands(Commands& commands) override;
        void onSave(core::Data& data) const override;
        void onLoad(const core::Data& data) override;

    private:
        // A line that's shown, or several that say the same when they're put together
        struct Row
        {
            std::size_t line = 0;
            int count = 1;
        };

        void drawBar(LogKeeper& log);
        void drawLevel(LogKeeper& log, engine::LogLevel level);
        void drawRows(const LogKeeper& log);
        void drawRow(const LogKeeper& log, const Row& row);
        void drawChosen(const LogKeeper& log);
        // Works out what's shown again, once anything that decides it has changed
        void findRows(const LogKeeper& log);
        core::Data listLines(const core::Data& given) const;

        std::array<bool, LogKeeper::LEVELS> mShows = { false, true, true, true };
        std::string mSearch;
        std::vector<Row> mRows;
        int mSeenVersion = -1;
        std::int64_t mChosen = -1; // Counting those that were dropped, so it stays the same line
        bool mIsTogether = false;
        bool mClearsOnPlay = true;
        bool mWasPlaying = false;
        bool mNeedsRows = true;
    };
}
