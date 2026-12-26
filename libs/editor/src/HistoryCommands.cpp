#include <algorithm>
#include <string>
#include <utility>
#include <vector>

#include <core/Assert.h>
#include <engine/Tools.h>
#include <objects/Link.h>

#include "HistoryRows.h"
#include "Text.h"
#include "editor/Address.h"
#include "editor/Editor.h"

// Commands for what has happened in the game, for stopping it when something does, and for having it happen
namespace editor
{
    namespace
    {
        using Outcome = core::Result<core::Data>;
        using objects::EventHistory;
        using objects::GameObject;
        using objects::HandAct;
        using objects::Id;
        using Stop = EventHistory::Stop;

        constexpr std::int64_t USUAL_ROWS = 50;

        core::Data describeRow(const EventHistory& history, const HistoryRow& row, const std::function<std::string(Id)>& nameObject)
        {
            const EventHistory::Entry& entry = history.getEntries()[row.start];
            core::Data data = core::Data::makeGroup();
            CORE_ASSERT(row.times > 0);
            data.set("number", (std::int64_t)entry.number);
            data.set("seconds", std::round(entry.seconds * 1000.0) / 1000.0);
            data.set("event", entry.event);
            data.set("from", entry.who);
            data.set("carried", describeCarried(entry.carried, nameObject));
            data.set("came_of_it", describeOutcome(history, row));
            data.set("times", row.times);
            data.set("later", row.isLater); // Than the moment it was taken back to
            return data;
        }
    }

    std::string Editor::nameId(Id id)
    {
        const GameObject* pObject = getEditsWith(id).find(id);
        CORE_ASSERT(!id.isNone());
        return pObject != nullptr ? pObject->getName() : std::string();
    }

    bool Editor::hasStop(const Stop& stop) const
    {
        CORE_ASSERT(!stop.of.isNone() || !stop.event.empty());
        return std::find(mStops.begin(), mStops.end(), stop) != mStops.end();
    }

    void Editor::setStop(const Stop& stop, bool isOn)
    {
        std::erase(mStops, stop);
        if (isOn)
        {
            mStops.push_back(stop);
        }
        mPlayer.setStops(mStops);
        CORE_ASSERT(hasStop(stop) == isOn);
    }

    void Editor::loadStops(const core::Data& data)
    {
        mStops.clear();
        for (std::size_t i = 0; i < data.getCount() && data.isList(); i++)
        {
            const Stop stop = { objects::readId(data.at(i).get("of").getText()), data.at(i).get("event").getText() };
            if (!stop.of.isNone() || !stop.event.empty())
            {
                mStops.push_back(stop);
            }
        }
        mPlayer.setStops(mStops);
        CORE_ASSERT(mStops.size() <= data.getCount());
    }

    core::Data Editor::saveStops() const
    {
        core::Data all = core::Data::makeList();
        for (const Stop& stop : mStops)
        {
            core::Data data = core::Data::makeGroup();
            data.set("of", objects::writeId(stop.of));
            data.set("event", stop.event);
            all.add(std::move(data));
        }
        CORE_ASSERT(all.getCount() == mStops.size());
        return all;
    }

    void Editor::act(const HandAct& act)
    {
        const core::Result<bool> done = mPlayer.act(act);
        CORE_ASSERT(done.isOk() || !done.getError().empty());
        if (!done.isOk())
        {
            engine::logWarning("EDITOR: that couldn't be done: %s", done.getError().c_str());
        }
    }

    core::Result<core::Data> Editor::listHistory(const core::Data& given)
    {
        const EventHistory& history = mPlayer.getHistory();
        const std::vector<HistoryRow> rows = listHistoryRows(history, given.get("search").getText());
        const std::int64_t last = given.get("last").getWhole(USUAL_ROWS);
        if (last < 1)
        {
            return Outcome::failure("it has to be one at least");
        }
        core::Data all = core::Data::makeList();
        const std::size_t first = rows.size() > (std::size_t)last ? rows.size() - (std::size_t)last : 0;
        CORE_ASSERT(first <= rows.size());
        for (std::size_t i = first; i < rows.size(); i++)
        {
            all.add(describeRow(history, rows[i], [this](Id id) { return nameId(id); }));
        }
        return all;
    }

    core::Result<core::Data> Editor::changeStops(const core::Data& given)
    {
        const std::string event = given.get("event").getText();
        const std::string from = given.get("from").getText();
        const std::string link = given.get("link").getText();
        if (!link.empty() || !event.empty())
        {
            Stop stop = { {}, link.empty() ? event : std::string() };
            const core::Result<Edits::Ids> ids = !from.empty() || !link.empty() ? findNamed(from) : core::Result<Edits::Ids>(Edits::Ids());
            if (!ids.isOk())
            {
                return Outcome::failure(ids.getError());
            }
            if (!ids.getValue().empty())
            {
                stop.of = ids.getValue().front();
            }
            if (!link.empty())
            {
                const core::Result<Id> found = findLink(stop.of, link);
                if (!found.isOk())
                {
                    return Outcome::failure(found.getError());
                }
                stop.of = found.getValue();
            }
            setStop(stop, !given.get("off").getFlag());
        }
        core::Data all = core::Data::makeList();
        for (const Stop& stop : mStops)
        {
            const objects::World* pWorld = getEdits().getWorld();
            const objects::Object* pFound = !stop.of.isNone() && pWorld != nullptr ? findIn(*pWorld, stop.of) : nullptr;
            const bool isLink = stop.event.empty();
            const std::string who = pFound != nullptr ? pFound->getName() : stop.of.isNone() ? std::string("anyone") : "something that isn't here";
            all.add(isLink && pFound != nullptr && pFound->getType() == objects::Link::TYPE ? "A link of " + who + ": " + static_cast<const objects::Link*>(pFound)->describe() : isLink ? "A link of " + who : stop.event + " from " + who);
        }
        CORE_ASSERT(all.getCount() == mStops.size());
        return all;
    }

    core::Result<Id> Editor::findLink(Id object, const std::string& name)
    {
        GameObject* pObject = getEditsWith(object).find(object);
        const objects::Component* pLink = pObject != nullptr ? objects::findComponent(*pObject, name) : nullptr;
        if (pLink == nullptr || pLink->getType() != objects::Link::TYPE)
        {
            return core::Result<Id>::failure("it has no " + name + "; \"event links\" says what links there are");
        }
        CORE_ASSERT(!pLink->getId().isNone());
        return pLink->getId();
    }

    core::Result<core::Data> Editor::makeHappen(const core::Data& given, HandAct::Kind kind)
    {
        const std::string name = given.get(kind == HandAct::Kind::TELL ? "from" : "object").getText();
        const core::Result<Edits::Ids> ids = kind != HandAct::Kind::TELL || !name.empty() ? findNamed(name) : core::Result<Edits::Ids>(Edits::Ids());
        if (!ids.isOk())
        {
            return Outcome::failure(ids.getError());
        }
        HandAct act = { .kind = kind, .of = !ids.getValue().empty() ? ids.getValue().front() : Id(), .name = given.get("event").getText() };
        if (kind == HandAct::Kind::TRY)
        {
            const core::Result<Id> link = findLink(act.of, given.get("link").getText("Link"));
            if (!link.isOk())
            {
                return Outcome::failure(link.getError());
            }
            act.of = link.getValue();
        }
        const std::uint64_t version = mPlayer.getHistory().getVersion();
        const core::Result<bool> done = mPlayer.act(act);
        if (!done.isOk())
        {
            return Outcome::failure(done.getError());
        }
        const std::vector<HistoryRow> rows = listHistoryRows(mPlayer.getHistory(), {});
        const auto newest = std::find_if(rows.rbegin(), rows.rend(), [](const HistoryRow& row) { return !row.isLater; });
        CORE_ASSERT(mPlayer.isPlaying());
        const bool isNoted = mPlayer.getHistory().getVersion() != version && newest != rows.rend(); // Not yet when the game is somewhere else
        return isNoted ? describeRow(mPlayer.getHistory(), *newest, [this](Id id) { return nameId(id); }) : core::Data();
    }

    core::Result<core::Data> Editor::rewindToEvent(const core::Data& given)
    {
        const std::deque<EventHistory::Entry>& all = mPlayer.getHistory().getEntries();
        const std::int64_t number = given.get("number").getWhole();
        const auto it = std::find_if(all.begin(), all.end(), [number](const EventHistory::Entry& entry) { return (std::int64_t)entry.number == number; });
        if (it == all.end() || !mPlayer.canRewind())
        {
            return Outcome::failure(it == all.end() ? "there's no such number in \"event history\"" : "only a game that plays in the editor itself can go back");
        }
        CORE_ASSERT(number > 0);
        mPlayer.rewindAfter(EventHistory::Entry(*it));
        return finishRewind();
    }

    void Editor::addHistoryCommands()
    {
        const auto isOpen = [this]() { return mpProject != nullptr; };
        const auto isPlaying = [this]() { return mPlayer.isPlaying(); };
        const auto history = [this](const core::Data& given) -> Outcome { return listHistory(given); };
        const auto stop = [this](const core::Data& given) -> Outcome { return changeStops(given); };
        const auto tell = [this](const core::Data& given) -> Outcome { return makeHappen(given, HandAct::Kind::TELL); };
        const auto attempt = [this](const core::Data& given) -> Outcome { return makeHappen(given, HandAct::Kind::TRY); };
        const auto rewind = [this](const core::Data& given) -> Outcome { return rewindToEvent(given); };
        mCommands.add({ .name = "event history",
                        .help = "What has happened in the game that plays: each event with who told of it, what it carried and what came of it",
                        .run = history,
                        .arguments = { { "search", "only those with this in them", false }, { "last", "how many, 50 unless given", false, Argument::Kind::WHOLE } },
                        .canRun = isPlaying });
        mCommands.add({ .name = "event pause",
                        .help = "Pauses the game whenever something happens, and lists all that it pauses for",
                        .run = stop,
                        .arguments = { { "event", "such as CoinTaken", false }, { "from", "only when this object tells of it", false }, { "link", "instead of an event, a link of that object, such as Link or Link:2", false }, { "off", "no longer pauses for it", false, Argument::Kind::FLAG } },
                        .canRun = isOpen });
        mCommands.add({ .name = "event tell",
                        .help = "Has an event happen in the game that plays, carrying what it usually does",
                        .run = tell,
                        .arguments = { { "event", "such as CoinTaken" }, { "from", "the object that tells of it, or nobody", false } },
                        .canRun = isPlaying });
        mCommands.add({ .name = "event try",
                        .help = "Has a link do what it's for right now, without its event and whatever is on the way there",
                        .run = attempt,
                        .arguments = { { "object", "the one that has the link" }, { "link", "which, such as Link:2 for its second", false } },
                        .canRun = isPlaying });
        mCommands.add({ .name = "event rewind",
                        .help = "Holds the game as it was right after something happened",
                        .run = rewind,
                        .arguments = { { "number", "of it in \"event history\"", true, Argument::Kind::WHOLE } },
                        .canRun = isPlaying });
        CORE_ASSERT(mCommands.find("event history") != nullptr);
        CORE_ASSERT(mCommands.find("event rewind") != nullptr);
    }
}
