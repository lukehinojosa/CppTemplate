#pragma once

#include <cstddef>
#include <functional>
#include <string>
#include <vector>

#include <objects/EventHistory.h>

namespace editor
{
    // A row for each event with what came of it right then. The same several times over is only one row.
    struct HistoryRow
    {
        std::size_t start = 0; // The entry of the last time, among all of the history's
        std::size_t count = 1; // How many entries that is
        int times = 1;
        bool isLater = false; // Than what's shown
    };

    // Those with something of the text in them, or all of them
    std::vector<HistoryRow> listHistoryRows(const objects::EventHistory& history, const std::string& search);

    // All that came of it, such as "Rules; Door does turnOff"
    std::string describeOutcome(const objects::EventHistory& history, const HistoryRow& row);
}
