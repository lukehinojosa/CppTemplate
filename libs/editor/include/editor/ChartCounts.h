#pragma once

#include <cstddef>
#include <cstdint>
#include <functional>
#include <map>
#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

#include <objects/EventHistory.h>

#include "EventChart.h"

namespace editor
{
    // How often each part of an EventChart had something to do while the game played, and when it did last
    class ChartCounts
    {
    public:
        struct Count
        {
            int times = 0;
            double last = 0.0; // In the game's seconds
            int held = 0; // How often a link did nothing instead
            double lastHeld = 0.0;
        };

        void forget();
        // Before counting for a chart. What has gone since still counts where it belonged before, unless it's there after all
        // and that chart only leaves it out.
        void note(const EventChart& chart, const std::function<bool(objects::Id)>& isThere);
        void count(const EventChart& chart, const objects::EventHistory& history);

        const Count& getBox(std::size_t box) const { return mBoxes[box]; }
        const Count& getLine(std::size_t line) const { return mLines[line]; }
        const Count& getOut(std::size_t box, std::size_t port) const { return mOuts[box][port]; }
        [[nodiscard]] bool isFor(const EventChart& chart) const { return mBoxes.size() == chart.getBoxes().size() && mLines.size() == chart.getLines().size(); }

        // From 1 right when it happened to 0 a moment later
        static float findGlow(const Count& count, double now);
        static float findHeldGlow(const Count& count, double now);
        // How far along its line it has come, or nothing once it's there
        static std::optional<float> findWay(const Count& count, double now);

    private:
        // Where an object was
        struct Home
        {
            std::string key;
            std::string kin;
        };

        std::unordered_map<std::uint64_t, Home> mHomes;
        std::unordered_map<std::uint64_t, std::string> mLinkHomes; // By line, in words
        std::vector<std::vector<objects::Id>> mObjects; // Of each box, with those that have gone
        std::vector<std::vector<objects::Id>> mLinks; // Of each line
        std::vector<Count> mBoxes;
        std::vector<Count> mLines;
        std::vector<std::vector<Count>> mOuts;
    };

    // Such as "Done 3 times, and held back 2 times", or empty when it was neither
    std::string describeCount(const ChartCounts::Count& count, const std::string& what);
}
