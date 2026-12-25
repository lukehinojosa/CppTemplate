#include <algorithm>
#include <cmath>
#include <limits>
#include <numeric>
#include <utility>

#include <core/Assert.h>

#include "editor/EventChart.h"

// How large the boxes of an event chart are, and where they go
namespace editor
{
    using Box = EventChart::Box;
    using Line = EventChart::Line;
    using engine::Vector2;

    namespace
    {
        constexpr float NARROWEST = 150.0f;
        constexpr float WIDEST = 270.0f;
        constexpr float WIDEST_STEP = 230.0f;
        constexpr float COLUMN_GAP = 100.0f;
        constexpr float ROW_GAP = 30.0f;
        constexpr float GROUP_GAP = 70.0f;
        constexpr float NARROWEST_SHELF = 1200.0f;
        constexpr int SWEEPS = 12;

        using Numbers = std::vector<std::size_t>;

        // The boxes that have to do with each other, with a column for each and an order in that
        class Group
        {
        public:
            Group(const EventChart& chart, const std::vector<Vector2>& sizes, Numbers boxes) : mpChart(&chart), mpSizes(&sizes), mBoxes(std::move(boxes)), mColumns(sizes.size(), 0), mPlaces(sizes.size())
            {
                for (const Line& line : chart.getLines())
                {
                    if (line.from.box != line.to.box && std::find(mBoxes.begin(), mBoxes.end(), line.from.box) != mBoxes.end())
                    {
                        mLines.push_back(&line);
                    }
                }
            }

            Vector2 arrange(const ChartShape::Measure& measure)
            {
                findColumns();
                orderRows();
                for (int i = 0; i < SWEEPS; i++)
                {
                    for (Numbers& column : mRows)
                    {
                        level(column);
                    }
                }
                return settle(measure);
            }

            const Numbers& getBoxes() const { return mBoxes; }
            Vector2 getPlace(std::size_t box) const { return mPlaces[box]; }

        private:
            // Each one to the right of all that lead to it, but for one in each circle
            void findColumns()
            {
                Numbers left = mBoxes;
                const auto countBefore = [this, &left](std::size_t box)
                {
                    return std::count_if(mLines.begin(), mLines.end(), [box, &left](const Line* pLine) { return pLine->to.box == box && std::find(left.begin(), left.end(), pLine->from.box) != left.end(); });
                };
                // Bounded: each round takes one away
                while (!left.empty())
                {
                    const auto isFewer = [&countBefore](std::size_t one, std::size_t other) { return countBefore(one) < countBefore(other); };
                    const auto it = std::min_element(left.begin(), left.end(), isFewer);
                    const std::size_t box = *it;
                    left.erase(it);
                    for (const Line* pLine : mLines)
                    {
                        if (pLine->from.box == box && std::find(left.begin(), left.end(), pLine->to.box) != left.end())
                        {
                            mColumns[pLine->to.box] = std::max(mColumns[pLine->to.box], mColumns[box] + 1);
                        }
                    }
                }
                std::size_t last = 0;
                for (const std::size_t box : mBoxes)
                {
                    const bool isFirst = std::none_of(mLines.begin(), mLines.end(), [box](const Line* pLine) { return pLine->to.box == box; });
                    std::size_t next = mBoxes.size();
                    for (const Line* pLine : mLines)
                    {
                        next = isFirst && pLine->from.box == box ? std::min(next, mColumns[pLine->to.box]) : next;
                    }
                    mColumns[box] = isFirst && next > 0 && next < mBoxes.size() ? next - 1 : mColumns[box]; // Right beside what it leads to
                    last = std::max(last, mColumns[box]);
                }
                mRows.resize(last + 1);
                for (const std::size_t box : mBoxes)
                {
                    mRows[mColumns[box]].push_back(box);
                }
                CORE_ASSERT(mRows.size() <= std::max<std::size_t>(mBoxes.size(), 1));
            }

            // Each beside the middle of those it's joined to, back and forth, which has fewer lines cross
            void orderRows()
            {
                std::vector<float> ranks(mColumns.size(), 0.0f);
                const auto rank = [&ranks](const Numbers& column)
                {
                    for (std::size_t i = 0; i < column.size(); i++)
                    {
                        ranks[column[i]] = (float)i - (float)column.size() * 0.5f;
                    }
                };
                std::for_each(mRows.begin(), mRows.end(), rank);
                for (int i = 0; i < SWEEPS; i++)
                {
                    for (std::size_t j = 0; j < mRows.size(); j++)
                    {
                        const bool isForward = i % 2 == 0;
                        Numbers& column = mRows[isForward ? j : mRows.size() - 1 - j];
                        std::vector<std::pair<float, std::size_t>> wanted;
                        for (const std::size_t box : column)
                        {
                            wanted.emplace_back(findMiddle(box, isForward, ranks), box);
                        }
                        std::stable_sort(wanted.begin(), wanted.end(), [](const std::pair<float, std::size_t>& one, const std::pair<float, std::size_t>& other) { return one.first < other.first; });
                        std::transform(wanted.begin(), wanted.end(), column.begin(), [](const std::pair<float, std::size_t>& each) { return each.second; });
                        rank(column);
                    }
                }
                CORE_ASSERT(ranks.size() == mPlaces.size());
            }

            float findMiddle(std::size_t box, bool isBefore, const std::vector<float>& ranks) const
            {
                float sum = 0.0f;
                int count = 0;
                for (const Line* pLine : mLines)
                {
                    const EventChart::End& own = isBefore ? pLine->to : pLine->from;
                    const EventChart::End& other = isBefore ? pLine->from : pLine->to;
                    if (own.box == box)
                    {
                        sum += ranks[other.box] + (float)other.port * 0.01f; // So those from one box are in the order of its ports
                        count++;
                    }
                }
                CORE_ASSERT(box < ranks.size());
                return count > 0 ? sum / (float)count : ranks[box];
            }

            // As near as they can be to level with what they're joined to, in the order they're in and without touching
            void level(const Numbers& column)
            {
                struct Run
                {
                    float sum = 0.0f;
                    int count = 0;
                };
                std::vector<Run> runs;
                std::vector<float> above; // How far down each is in a stack without gaps wider than they have to be
                float down = 0.0f;
                for (const std::size_t box : column)
                {
                    above.push_back(down);
                    runs.push_back({ findLevel(box) - down, 1 });
                    down += (*mpSizes)[box].y + ROW_GAP;
                    // Bounded: each round has one less
                    while (runs.size() > 1 && runs[runs.size() - 2].sum / (float)runs[runs.size() - 2].count > runs.back().sum / (float)runs.back().count)
                    {
                        const Run last = runs.back();
                        runs.pop_back();
                        runs.back().sum += last.sum;
                        runs.back().count += last.count;
                    }
                }
                std::size_t i = 0;
                for (const Run& run : runs)
                {
                    CORE_ASSERT(run.count > 0);
                    for (int j = 0; j < run.count; j++, i++)
                    {
                        mPlaces[column[i]].y = above[i] + run.sum / (float)run.count;
                    }
                }
                CORE_ASSERT(i == column.size());
            }

            float findLevel(std::size_t box) const
            {
                const std::vector<Box>& boxes = mpChart->getBoxes();
                float sum = 0.0f;
                int count = 0;
                for (const Line* pLine : mLines)
                {
                    const bool isFrom = pLine->from.box == box;
                    if (!isFrom && pLine->to.box != box)
                    {
                        continue;
                    }
                    const EventChart::End& own = isFrom ? pLine->from : pLine->to;
                    const EventChart::End& other = isFrom ? pLine->to : pLine->from;
                    sum += mPlaces[other.box].y + ChartShape::findPort(boxes[other.box], other.port) - ChartShape::findPort(boxes[box], own.port);
                    count++;
                }
                CORE_ASSERT(box < boxes.size());
                return count > 0 ? sum / (float)count : mPlaces[box].y;
            }

            // Counted from its own corner. Gives how large it is.
            Vector2 settle(const ChartShape::Measure& measure)
            {
                float x = 0.0f;
                for (std::size_t i = 0; i < mRows.size(); i++)
                {
                    float widest = 0.0f;
                    float gap = COLUMN_GAP;
                    for (const std::size_t box : mRows[i])
                    {
                        widest = std::max(widest, (*mpSizes)[box].x);
                        mPlaces[box].x = x;
                    }
                    for (const Line* pLine : mLines)
                    {
                        for (const std::string& step : mColumns[pLine->from.box] == i ? pLine->steps : std::vector<std::string>())
                        {
                            gap = std::max(gap, ChartShape::findStepWidth(step, measure) + 80.0f);
                        }
                    }
                    x += widest + (i + 1 < mRows.size() ? gap : 0.0f);
                }
                float top = mPlaces[mBoxes.front()].y;
                float bottom = top;
                for (const std::size_t box : mBoxes)
                {
                    top = std::min(top, mPlaces[box].y);
                    bottom = std::max(bottom, mPlaces[box].y + (*mpSizes)[box].y);
                }
                for (const std::size_t box : mBoxes)
                {
                    mPlaces[box].y -= top;
                }
                CORE_ASSERT(x > 0.0f);
                return { x, bottom - top };
            }

            const EventChart* mpChart;
            const std::vector<Vector2>* mpSizes;
            Numbers mBoxes;
            std::vector<const Line*> mLines;
            Numbers mColumns; // Of every box there is, though only its own count
            std::vector<Numbers> mRows; // The boxes of each column
            std::vector<Vector2> mPlaces;
        };

        std::vector<Vector2> findSizes(const EventChart& chart, const ChartShape::Measure& measure)
        {
            std::vector<Vector2> sizes;
            for (const Box& box : chart.getBoxes())
            {
                sizes.push_back(ChartShape::findSize(box, measure));
                CORE_ASSERT(sizes.back().x > 0.0f);
            }
            return sizes;
        }

        // Those with lines first
        std::vector<Numbers> findGroups(const EventChart& chart)
        {
            Numbers groups(chart.getBoxes().size());
            std::iota(groups.begin(), groups.end(), (std::size_t)0);
            for (const Line& line : chart.getLines())
            {
                const std::size_t one = groups[line.from.box];
                const std::size_t other = groups[line.to.box];
                CORE_ASSERT(one < groups.size() && other < groups.size());
                std::replace(groups.begin(), groups.end(), std::max(one, other), std::min(one, other));
            }
            std::vector<Numbers> all;
            for (std::size_t i = 0; i < groups.size(); i++)
            {
                Numbers members;
                for (std::size_t j = 0; j < groups.size() && groups[i] == i; j++)
                {
                    if (groups[j] == i)
                    {
                        members.push_back(j);
                    }
                }
                if (!members.empty())
                {
                    all.push_back(std::move(members));
                }
            }
            std::stable_partition(all.begin(), all.end(), [](const Numbers& members) { return members.size() > 1; });
            return all;
        }

        // Each by itself, in rows from there
        ChartPlaces arrangeGroups(const EventChart& chart, const ChartShape::Measure& measure, std::vector<Numbers> all, Vector2 start)
        {
            const std::vector<Vector2> sizes = findSizes(chart, measure);
            std::vector<std::pair<Group, Vector2>> groups;
            float area = 0.0f;
            CORE_ASSERT(sizes.size() == chart.getBoxes().size());
            for (Numbers& members : all)
            {
                Group group(chart, sizes, std::move(members));
                const Vector2 size = group.arrange(measure);
                area += (size.x + GROUP_GAP) * (size.y + GROUP_GAP);
                groups.emplace_back(std::move(group), size);
            }
            const float widest = std::max(NARROWEST_SHELF, std::sqrt(area * 2.2f));
            ChartPlaces places;
            Vector2 corner = start;
            float tallest = 0.0f;
            for (const std::pair<Group, Vector2>& each : groups)
            {
                if (corner.x > start.x && corner.x + each.second.x > start.x + widest)
                {
                    corner = { start.x, corner.y + tallest + GROUP_GAP };
                    tallest = 0.0f;
                }
                for (const std::size_t box : each.first.getBoxes())
                {
                    const Vector2 place = each.first.getPlace(box);
                    places[chart.getBoxes()[box].key] = { std::round(corner.x + place.x), std::round(corner.y + place.y) };
                }
                corner.x += each.second.x + GROUP_GAP;
                tallest = std::max(tallest, each.second.y);
            }
            CORE_ASSERT(places.size() <= chart.getBoxes().size());
            return places;
        }

        // Whether it's joined to any that has a place, and has one beside that now
        [[nodiscard]] bool placeBeside(const EventChart& chart, const std::vector<Vector2>& sizes, std::size_t box, ChartPlaces& places)
        {
            const std::vector<Box>& boxes = chart.getBoxes();
            CORE_ASSERT(box < boxes.size());
            const auto isNext = [&boxes, &places, box](const Line& line) { return line.from.box != line.to.box && ((line.from.box == box && places.contains(boxes[line.to.box].key)) || (line.to.box == box && places.contains(boxes[line.from.box].key))); };
            const auto line = std::find_if(chart.getLines().begin(), chart.getLines().end(), isNext);
            if (line == chart.getLines().end())
            {
                return false;
            }
            const bool isAfter = line->to.box == box;
            const std::size_t beside = isAfter ? line->from.box : line->to.box;
            const Vector2 other = places.find(boxes[beside].key)->second;
            Vector2 place = { isAfter ? other.x + sizes[beside].x + COLUMN_GAP : other.x - sizes[box].x - COLUMN_GAP, other.y };
            for (std::size_t i = 0; i < boxes.size(); i++) // Down past those in the way, of which each can only be once
            {
                for (std::size_t j = 0; j < boxes.size(); j++)
                {
                    const auto it = places.find(boxes[j].key);
                    const bool isApart = it == places.end() || place.x >= it->second.x + sizes[j].x + ROW_GAP || place.x + sizes[box].x + ROW_GAP <= it->second.x || place.y >= it->second.y + sizes[j].y + ROW_GAP || place.y + sizes[box].y + ROW_GAP <= it->second.y;
                    place.y = isApart ? place.y : it->second.y + sizes[j].y + ROW_GAP;
                }
            }
            CORE_ASSERT(!places.contains(boxes[box].key));
            places[boxes[box].key] = place;
            return true;
        }
    }

    Vector2 ChartShape::findSize(const Box& box, const Measure& measure)
    {
        CORE_ASSERT(measure != nullptr);
        if (box.kind != Box::Kind::OBJECT)
        {
            return { std::clamp(std::max(measure(box.title), measure(box.note)) + 64.0f, 120.0f, WIDEST), EVENT_HEIGHT };
        }
        float width = measure(box.title) + (box.objects.size() > 1 ? 90.0f : box.isGlobal ? 70.0f : 50.0f);
        const std::size_t rows = std::max(box.ins.size(), box.outs.size());
        for (std::size_t i = 0; i < rows; i++)
        {
            const float in = i < box.ins.size() ? measure(box.ins[i].label) : 0.0f;
            const float out = i < box.outs.size() ? measure(box.outs[i].label) : 0.0f;
            width = std::max(width, in + out + (in > 0.0f && out > 0.0f ? 48.0f : 28.0f));
        }
        CORE_ASSERT(width > 0.0f);
        return { std::ceil(std::clamp(width, NARROWEST, WIDEST)), HEAD + (float)rows * ROW + (rows > 0 ? FOOT * 2.0f : 0.0f) };
    }

    float ChartShape::findPort(const Box& box, std::size_t port)
    {
        CORE_ASSERT(port < std::max(box.ins.size(), box.outs.size()));
        return box.kind != Box::Kind::OBJECT ? EVENT_HEIGHT * 0.5f : HEAD + FOOT + ((float)port + 0.5f) * ROW;
    }

    float ChartShape::findStepWidth(const std::string& step, const Measure& measure)
    {
        CORE_ASSERT(!step.empty());
        CORE_ASSERT(measure != nullptr);
        return std::min(std::ceil(measure(step)) + 20.0f, WIDEST_STEP);
    }

    ChartPlaces arrangeChart(const EventChart& chart, const ChartShape::Measure& measure)
    {
        ChartPlaces places = arrangeGroups(chart, measure, findGroups(chart), { 0.0f, 0.0f });
        CORE_ASSERT(places.size() == chart.getBoxes().size());
        return places;
    }

    void placeNew(const EventChart& chart, const ChartShape::Measure& measure, ChartPlaces& places)
    {
        const std::vector<Box>& boxes = chart.getBoxes();
        const std::vector<Vector2> sizes = findSizes(chart, measure);
        const auto isPlaced = [&boxes, &places](std::size_t box) { return places.contains(boxes[box].key); };
        Vector2 corner = { std::numeric_limits<float>::max(), std::numeric_limits<float>::lowest() }; // Under all there are
        std::size_t left = 0;
        for (std::size_t i = 0; i < boxes.size(); i++)
        {
            const Vector2 place = isPlaced(i) ? places.find(boxes[i].key)->second : Vector2{ corner.x, corner.y - sizes[i].y };
            corner = { std::min(corner.x, place.x), std::max(corner.y, place.y + sizes[i].y) };
            left += isPlaced(i) ? 0 : 1;
        }
        if (left == 0 || left == boxes.size())
        {
            places.merge(left == 0 ? ChartPlaces() : arrangeChart(chart, measure));
            return;
        }
        std::vector<Numbers> fresh = findGroups(chart); // Those that have nothing to do with any that has a place
        std::erase_if(fresh, [&isPlaced](const Numbers& members) { return std::any_of(members.begin(), members.end(), isPlaced); });
        places.merge(arrangeGroups(chart, measure, std::move(fresh), { corner.x, corner.y + GROUP_GAP }));
        for (std::size_t round = 0; round < left; round++) // As each may be joined to one that only has a place by then
        {
            for (std::size_t i = 0; i < boxes.size(); i++)
            {
                if (!isPlaced(i) && placeBeside(chart, sizes, i, places))
                {
                    CORE_ASSERT(isPlaced(i));
                }
            }
        }
        CORE_ASSERT(places.size() >= boxes.size());
    }
}
