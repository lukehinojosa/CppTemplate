#include "HistoryRows.h"

#include <algorithm>
#include <map>

#include <core/Assert.h>

#include "Text.h"

namespace editor
{
    using objects::EventHistory;
    using Entry = EventHistory::Entry;

    namespace
    {
        // Whether it's what a link did about that right away
        [[nodiscard]] bool isPartOf(const Entry& entry, const Entry& first)
        {
            CORE_ASSERT(entry.number != first.number);
            return first.kind == Entry::Kind::TOLD && entry.kind != Entry::Kind::TOLD && entry.event == first.event && entry.seconds == first.seconds;
        }

        [[nodiscard]] bool isAlike(const Entry& one, const Entry& other)
        {
            CORE_ASSERT(&one != &other);
            const auto isSame = [](const Entry::Heard& a, const Entry::Heard& b) { return a.type == b.type; };
            return one.kind == other.kind && one.event == other.event && one.who == other.who && one.what == other.what && one.isAside == other.isAside && std::equal(one.heard.begin(), one.heard.end(), other.heard.begin(), other.heard.end(), isSame);
        }

        [[nodiscard]] bool isFound(const Entry& entry, const std::string& search)
        {
            CORE_ASSERT(!search.empty());
            return hasText(entry.event, search) || hasText(entry.who, search) || hasText(entry.what, search) || hasText(makeLabel(entry.event), search);
        }
    }

    std::vector<HistoryRow> listHistoryRows(const EventHistory& history, const std::string& search)
    {
        const std::deque<Entry>& all = history.getEntries();
        const std::size_t shown = history.getShown();
        std::vector<HistoryRow> rows;
        CORE_ASSERT(shown <= all.size());
        for (std::size_t i = 0; i < all.size();)
        {
            HistoryRow row = { .start = i, .isLater = i >= shown };
            bool isWanted = search.empty() || isFound(all[i], search);
            // Bounded: by the last one
            while (i + row.count < all.size() && i + row.count != shown && isPartOf(all[i + row.count], all[i]))
            {
                isWanted = isWanted || isFound(all[i + row.count], search);
                row.count++;
            }
            i += row.count;
            if (!isWanted)
            {
                continue;
            }
            const auto isSame = [&all, &row](const HistoryRow& last)
            {
                bool isAll = last.count == row.count && last.isLater == row.isLater;
                for (std::size_t j = 0; j < row.count && isAll; j++)
                {
                    isAll = isAlike(all[last.start + j], all[row.start + j]);
                }
                return isAll;
            };
            if (!rows.empty() && isSame(rows.back()))
            {
                rows.back().start = row.start;
                rows.back().times++;
                continue;
            }
            rows.push_back(row);
        }
        CORE_ASSERT(rows.size() <= all.size());
        return rows;
    }

    std::string describeOutcome(const EventHistory& history, const HistoryRow& row)
    {
        const std::deque<Entry>& all = history.getEntries();
        CORE_ASSERT(row.count > 0);
        if (!CORE_ASSERT(row.start + row.count <= all.size()))
        {
            return {};
        }
        std::string text;
        std::map<std::string, int> types;
        for (const Entry::Heard& heard : all[row.start].heard)
        {
            types[heard.type]++;
        }
        for (const std::pair<const std::string, int>& type : types)
        {
            text += (text.empty() ? "" : "; ") + type.first + (type.second > 1 ? " x" + std::to_string(type.second) : "");
        }
        for (std::size_t i = row.start; i < row.start + row.count; i++)
        {
            if (all[i].kind != Entry::Kind::TOLD)
            {
                text += (text.empty() ? "" : "; ") + std::string(all[i].kind == Entry::Kind::HELD ? "held back, as " : "") + all[i].what;
            }
        }
        return text.empty() ? "Nobody heard it" : text;
    }
}
