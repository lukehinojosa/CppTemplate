#include "editor/ChartCounts.h"

#include <algorithm>

#include <core/Assert.h>

namespace editor
{
    using objects::EventHistory;
    using objects::Id;
    using Count = ChartCounts::Count;

    namespace
    {
        constexpr double GLOW_SECONDS = 1.2;
        constexpr double WAY_SECONDS = 0.35;

        float fadeAfter(int times, double last, double now)
        {
            const double since = now - last;
            CORE_ASSERT(times >= 0);
            return times > 0 && since >= 0.0 && since < GLOW_SECONDS ? (float)(1.0 - since / GLOW_SECONDS) : 0.0f;
        }

        void addTo(Count& all, const EventHistory::Count& one)
        {
            CORE_ASSERT(one.times >= 0);
            all.times += one.times;
            all.last = one.times > 0 ? std::max(all.last, one.last) : all.last;
        }

        // The same for the same line of another chart
        std::string signLine(const EventChart& chart, const EventChart::Line& line)
        {
            const EventChart::Box& from = chart.getBoxes()[line.from.box];
            const EventChart::Box& to = chart.getBoxes()[line.to.box];
            CORE_ASSERT(line.from.port < from.outs.size() || from.kind != EventChart::Box::Kind::OBJECT);
            std::string text = from.key + "|" + line.event + "|" + to.key + "|" + (line.to.port < to.ins.size() ? to.ins[line.to.port].name : std::string());
            for (const std::string& step : line.steps)
            {
                text += "|" + step;
            }
            return text;
        }
    }

    void ChartCounts::forget()
    {
        *this = ChartCounts();
        CORE_ASSERT(mHomes.empty());
    }

    void ChartCounts::note(const EventChart& chart, const std::function<bool(Id)>& isThere)
    {
        const std::vector<EventChart::Box>& boxes = chart.getBoxes();
        const std::vector<EventChart::Line>& lines = chart.getLines();
        std::map<std::string, std::size_t, std::less<>> byKey;
        std::map<std::string, std::size_t, std::less<>> byLine;
        CORE_ASSERT(isThere != nullptr);
        mObjects.assign(boxes.size(), {});
        mLinks.assign(lines.size(), {});
        for (std::size_t i = 0; i < boxes.size(); i++)
        {
            mObjects[i] = boxes[i].objects;
            byKey.try_emplace(boxes[i].key, i);
            byKey.try_emplace("kin " + boxes[i].kin, i);
        }
        const auto isGone = [&isThere, &boxes](Id id) { return !isThere(id) && std::none_of(boxes.begin(), boxes.end(), [id](const EventChart::Box& box) { return std::find(box.objects.begin(), box.objects.end(), id) != box.objects.end(); }); };
        for (const std::pair<const std::uint64_t, Home>& each : mHomes)
        {
            const Id id = { each.first };
            const bool isAlike = each.second.key.starts_with(each.second.kin); // Or it had a box of its own
            const auto own = byKey.find(each.second.key);
            const auto it = own == byKey.end() && isAlike ? byKey.find("kin " + each.second.kin) : own;
            if (it != byKey.end() && isGone(id))
            {
                mObjects[it->second].push_back(id);
            }
        }
        for (std::size_t i = 0; i < lines.size(); i++)
        {
            byLine.try_emplace(signLine(chart, lines[i]), i);
            std::for_each(lines[i].links.begin(), lines[i].links.end(), [this, i](const EventChart::Part& part) { mLinks[i].push_back(part.component); });
        }
        for (const std::pair<const std::uint64_t, std::string>& each : mLinkHomes)
        {
            const Id id = { each.first };
            const auto it = byLine.find(each.second);
            if (it != byLine.end() && !isThere(id))
            {
                mLinks[it->second].push_back(id);
            }
        }
        for (const EventChart::Box& box : boxes)
        {
            std::for_each(box.objects.begin(), box.objects.end(), [this, &box](Id id) { mHomes[id.value] = { box.key, box.kin }; });
        }
        for (const EventChart::Line& line : lines)
        {
            const std::string text = signLine(chart, line);
            std::for_each(line.links.begin(), line.links.end(), [this, &text](const EventChart::Part& part) { mLinkHomes[part.component.value] = text; });
        }
    }

    void ChartCounts::count(const EventChart& chart, const EventHistory& history)
    {
        const std::vector<EventChart::Box>& boxes = chart.getBoxes();
        const std::vector<EventChart::Line>& lines = chart.getLines();
        CORE_ASSERT(mObjects.size() == boxes.size());
        CORE_ASSERT(mLinks.size() == lines.size());
        mBoxes.assign(boxes.size(), {});
        mLines.assign(lines.size(), {});
        mOuts.assign(boxes.size(), {});
        for (std::size_t i = 0; i < boxes.size(); i++)
        {
            const EventChart::Box& box = boxes[i];
            mOuts[i].assign(box.outs.size(), {});
            if (box.kind == EventChart::Box::Kind::EVENT)
            {
                addTo(mBoxes[i], history.countTold(box.ins.front().name));
            }
            for (std::size_t j = 0; j < box.outs.size() && box.kind == EventChart::Box::Kind::OBJECT; j++)
            {
                for (const Id id : box.outs[j].name.empty() ? std::vector<Id>() : mObjects[i])
                {
                    addTo(mOuts[i][j], history.countTold(box.outs[j].name, id));
                }
            }
        }
        for (std::size_t i = 0; i < lines.size(); i++)
        {
            const EventChart::Line& line = lines[i];
            Count& all = mLines[i];
            for (const Id id : mLinks[i])
            {
                const EventHistory::Count held = history.countHeld(id);
                addTo(all, history.countDone(id));
                all.held += held.times;
                all.lastHeld = held.times > 0 ? std::max(all.lastHeld, held.last) : all.lastHeld;
            }
            const EventChart::Box& to = boxes[line.to.box];
            const bool isHeard = line.isCode() && line.to.port < to.ins.size() && to.ins[line.to.port].isHearing;
            for (const Id id : isHeard ? mObjects[line.to.box] : std::vector<Id>())
            {
                addTo(all, history.countHeard(line.event, id, to.ins[line.to.port].component));
            }
            if (line.isCode() && !isHeard && line.from.port < mOuts[line.from.box].size())
            {
                all = mOuts[line.from.box][line.from.port];
            }
        }
    }

    float ChartCounts::findGlow(const Count& count, double now)
    {
        const float glow = fadeAfter(count.times, count.last, now);
        CORE_ASSERT(glow >= 0.0f && glow <= 1.0f);
        return glow;
    }

    float ChartCounts::findHeldGlow(const Count& count, double now)
    {
        const float glow = fadeAfter(count.held, count.lastHeld, now);
        CORE_ASSERT(glow >= 0.0f && glow <= 1.0f);
        return glow;
    }

    std::optional<float> ChartCounts::findWay(const Count& count, double now)
    {
        const double since = now - count.last;
        CORE_ASSERT(count.times >= 0);
        return count.times > 0 && since >= 0.0 && since < WAY_SECONDS ? std::optional<float>((float)(since / WAY_SECONDS)) : std::nullopt;
    }

    std::string describeCount(const ChartCounts::Count& count, const std::string& what)
    {
        const auto say = [](int times) { return times == 1 ? std::string("once") : std::to_string(times) + " times"; };
        CORE_ASSERT(!what.empty());
        CORE_ASSERT(count.times >= 0 && count.held >= 0);
        if (count.times == 0)
        {
            return count.held > 0 ? "Held back " + say(count.held) : std::string();
        }
        return what + " " + say(count.times) + (count.held > 0 ? ", and held back " + say(count.held) : "");
    }
}
