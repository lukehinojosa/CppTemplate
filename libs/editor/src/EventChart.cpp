#include "editor/EventChart.h"

#include <algorithm>
#include <array>
#include <deque>
#include <unordered_map>
#include <utility>

#include <IconsFontAwesome6.h>

#include <core/Assert.h>
#include <objects/Actions.h>
#include <objects/InputEvents.h>
#include <objects/Link.h>
#include <objects/UsualEvents.h>

#include "Icons.h"
#include "Text.h"

namespace editor
{
    using objects::Component;
    using objects::Connection;
    using objects::GameObject;
    using objects::Id;
    using objects::Link;
    using Box = EventChart::Box;
    using Line = EventChart::Line;
    using Port = EventChart::Port;

    namespace
    {
        // One end of what will be a line: a port of an object, or an event for anyone when there's no object
        struct Spot
        {
            Id object{};
            Port port{};
            std::string gone{}; // What to say instead when it's neither
        };

        struct Wire
        {
            Spot from;
            Spot to;
            const Link* pLink = nullptr;
            std::string event;
            std::string text;
            bool isUsual = false; // One of the engine's own events, that anything may tell of
        };

        struct Seen
        {
            GameObject* pObject = nullptr;
            bool isGlobal = false;
            std::vector<Port> told{};
            std::string kin{};
        };

        // Without the number that copies get
        std::string dropNumber(const std::string& name)
        {
            const std::size_t last = name.find_last_not_of("0123456789 ()_-.");
            CORE_ASSERT(last == std::string::npos || last < name.size());
            return last != std::string::npos ? name.substr(0, last + 1) : name;
        }

        std::vector<std::string> nameSteps(const Link& link)
        {
            constexpr std::array<const char*, 6> CHECKS = { " is ", " is not ", " is at least ", " is at most ", " is more than ", " is less than " };
            std::vector<std::string> steps;
            CORE_ASSERT((std::size_t)link.check < CHECKS.size());
            CORE_ASSERT(link.every > 0);
            if (!link.onlyIf.empty())
            {
                const bool isYes = link.check == Link::Check::IS && link.against == "yes";
                steps.push_back(ICON_FA_FILTER " If " + link.onlyIf + (isYes ? "" : CHECKS[(std::size_t)link.check] + link.against));
            }
            if (link.every > 1)
            {
                steps.push_back(ICON_FA_REPEAT " Every " + std::to_string(link.every) + " times");
            }
            if (link.once)
            {
                steps.emplace_back(ICON_FA_1 " Only once");
            }
            if (link.wait > 0.0f)
            {
                steps.push_back(ICON_FA_CLOCK " Wait " + objects::showValue(objects::writeValue((double)link.wait)) + " s");
            }
            return steps;
        }
    }

    // Finds everything first, then which of it to show, and only then makes boxes and lines of that
    class ChartMaker
    {
    public:
        ChartMaker(EventChart& chart, const EventChart::Wish& wish) : mChart(&chart), mWish(&wish) {}

        void look(const std::vector<EventChart::Source>& sources);
        void pick();
        void build();

    private:
        void lookAt(Seen& seen);
        void wireHeard(Seen& seen, const Component& component, const Connection& heard);
        void wireLink(Seen& seen, const Link& link);
        void wireToAnyone();
        void pickChosen();
        [[nodiscard]] bool isEvent(const Spot& spot) const { return spot.object.isNone() && spot.gone.empty(); }
        [[nodiscard]] bool isHidden(const Spot& spot) const;
        const Seen* find(Id object) const;
        std::string findKin(const Seen& seen) const;
        std::string sign(const Seen& seen) const;
        std::string signEnd(const Seen& seen, const Spot& spot) const;
        void addObjects();
        void addEvents();
        std::size_t addGone(const Wire& wire, const Spot& spot);
        EventChart::End findEnd(const Wire& wire, bool isFrom);
        void addLine(const Wire& wire);
        void noteCircles();

        EventChart* mChart;
        const EventChart::Wish* mWish;
        std::deque<Seen> mSeen;
        std::unordered_map<std::uint64_t, std::size_t> mByObject; // Into those
        std::unordered_map<std::uint64_t, Id> mOwners; // The object of a component, and of itself
        std::vector<Wire> mWires;
        std::set<std::string, std::less<>> mEvents; // For anyone
        std::map<std::string, std::set<std::uint64_t>, std::less<>> mListeners; // Of each event for anyone, shown or not
        std::set<std::uint64_t> mShown;
        std::set<std::string, std::less<>> mShownEvents;
        std::unordered_map<std::uint64_t, std::size_t> mBoxes; // Of each object
        std::map<std::string, std::size_t, std::less<>> mEventBoxes;
    };

    const Seen* ChartMaker::find(Id object) const
    {
        const auto it = mByObject.find(object.value);
        CORE_ASSERT(it == mByObject.end() || it->second < mSeen.size());
        return it != mByObject.end() ? &mSeen[it->second] : nullptr;
    }

    void ChartMaker::look(const std::vector<EventChart::Source>& sources)
    {
        for (const EventChart::Source& source : sources)
        {
            CORE_ASSERT(source.pWorld != nullptr);
            for (GameObject* pObject : source.pWorld->list())
            {
                mByObject[pObject->getId().value] = mSeen.size();
                mOwners[pObject->getId().value] = pObject->getId();
                mSeen.push_back({ .pObject = pObject, .isGlobal = source.isGlobal });
                for (const std::unique_ptr<Component>& pComponent : pObject->getComponents())
                {
                    mOwners[pComponent->getId().value] = pObject->getId();
                }
            }
        }
        for (Seen& seen : mSeen)
        {
            seen.kin = findKin(seen);
            lookAt(seen);
        }
        wireToAnyone();
        CORE_ASSERT(mByObject.size() == mSeen.size());
    }

    void ChartMaker::lookAt(Seen& seen)
    {
        CORE_ASSERT(seen.pObject != nullptr);
        for (const std::unique_ptr<Component>& pComponent : seen.pObject->getComponents())
        {
            if (const Link* pLink = pComponent->as<Link>())
            {
                wireLink(seen, *pLink);
                continue;
            }
            objects::Events events(*pComponent);
            pComponent->connect(events);
            for (const Connection& connection : events.getAll())
            {
                const auto isSame = [&connection](const Port& port) { return port.name == connection.name; };
                if (connection.kind == Connection::Kind::TELLS && std::none_of(seen.told.begin(), seen.told.end(), isSame))
                {
                    seen.told.push_back({ .name = std::string(connection.name), .label = makeLabel(connection.name), .help = std::string(connection.help), .component = pComponent->getType() });
                }
                else if (connection.kind == Connection::Kind::HEARS && mWish->hasCode)
                {
                    wireHeard(seen, *pComponent, connection);
                }
            }
        }
        std::stable_partition(seen.told.begin(), seen.told.end(), [](const Port& port) { return !objects::isUsualEvent(port.name); });
    }

    void ChartMaker::wireHeard(Seen& seen, const Component& component, const Connection& heard)
    {
        const std::string event(heard.name);
        const auto it = mOwners.find(heard.from.value);
        if (heard.isFromOne && heard.from.isNone()) // It waits for someone to say which one
        {
            return;
        }
        Wire wire;
        wire.event = event;
        wire.from.object = heard.isFromOne && it != mOwners.end() ? it->second : Id();
        wire.from.gone = heard.isFromOne && it == mOwners.end() ? "Something that's gone" : "";
        wire.from.port = { .name = event, .label = makeLabel(event) };
        wire.to.object = seen.pObject->getId();
        wire.to.port = { .name = "on " + event + " " + component.getType(), .label = heard.help.empty() ? "On " + makeLabel(event) : std::string(heard.help), .component = component.getType(), .isHearing = true };
        wire.text = component.getType() + " hears " + event + (heard.isFromOne ? " from this one" : " from anyone") + (heard.help.empty() ? "" : ": " + std::string(heard.help));
        CORE_ASSERT(!wire.text.empty());
        mWires.push_back(std::move(wire));
    }

    void ChartMaker::wireLink(Seen& seen, const Link& link)
    {
        const Id own = seen.pObject->getId();
        const Link::From from = link.findFrom();
        const Id sender = from == Link::From::THIS ? own : from == Link::From::ANOTHER ? link.sender.id : Id();
        const GameObject* pTarget = link.findTarget();
        const bool isAnnounced = link.does == objects::ANNOUNCE;
        Wire wire;
        wire.pLink = &link;
        wire.event = link.event;
        wire.text = link.describe();
        CORE_ASSERT(!wire.text.empty());
        wire.from.port = { .name = link.event, .label = link.event.empty() ? "Nothing yet" : makeLabel(link.event) };
        const bool isFromGone = from == Link::From::ANYONE ? link.event.empty() : !mByObject.contains(sender.value);
        wire.from.object = isFromGone ? Id() : sender;
        wire.from.gone = !isFromGone ? "" : from == Link::From::ANYONE ? "No event yet" : sender.isNone() ? "No object yet" : "Something that's gone";
        wire.to.port = { .name = link.does, .label = labelAction(link.does) };
        if (isAnnounced)
        {
            wire.to.port = { .name = link.with, .label = {} };
            wire.to.gone = link.with.empty() ? "No event yet" : pTarget == nullptr ? "Something that's gone" : "";
        }
        else
        {
            wire.to.object = pTarget != nullptr && mByObject.contains(pTarget->getId().value) ? pTarget->getId() : Id();
            wire.to.gone = wire.to.object.isNone() ? "Something that's gone" : "";
        }
        mWires.push_back(std::move(wire));
    }

    void ChartMaker::wireToAnyone()
    {
        std::set<std::string, std::less<>> toOne; // Heard from one object, and so only for anyone if somebody hears it so
        for (const Wire& wire : mWires)
        {
            for (const Spot* pSpot : { &wire.from, &wire.to })
            {
                if (isEvent(*pSpot))
                {
                    mEvents.insert(pSpot->port.name);
                }
            }
            if (!isEvent(wire.from))
            {
                toOne.insert(wire.event);
            }
        }
        mEvents.insert(mWish->made.begin(), mWish->made.end());
        std::vector<Wire> told;
        for (const Seen& seen : mSeen)
        {
            for (const Port& port : seen.told)
            {
                const bool isUsual = objects::isUsualEvent(port.name);
                CORE_ASSERT(!port.name.empty());
                if (mWish->hasCode && !isUsual && !toOne.contains(port.name))
                {
                    mEvents.insert(port.name);
                }
                if (mWish->hasCode && mEvents.contains(port.name))
                {
                    const std::string text = port.component + " tells of " + port.name + (port.help.empty() ? "" : ": " + port.help);
                    told.push_back({ .from = { .object = seen.pObject->getId(), .port = port }, .to = { .port = { .name = port.name, .label = {} } }, .event = port.name, .text = text, .isUsual = isUsual });
                }
            }
        }
        mWires.insert(mWires.begin(), std::make_move_iterator(told.begin()), std::make_move_iterator(told.end()));
        CORE_ASSERT(mWires.size() >= told.size());
    }

    bool ChartMaker::isHidden(const Spot& spot) const
    {
        const Seen* pSeen = !spot.object.isNone() ? find(spot.object) : nullptr;
        CORE_ASSERT(spot.object.isNone() || pSeen != nullptr);
        return (isEvent(spot) && !mWish->hasAnyone) || (pSeen != nullptr && pSeen->isGlobal && !mWish->hasGlobal);
    }

    void ChartMaker::pick()
    {
        for (const Wire& wire : mWires)
        {
            if (isEvent(wire.from))
            {
                mListeners[wire.from.port.name].insert(wire.to.object.value);
            }
        }
        std::erase_if(mWires, [this](const Wire& wire) { return isHidden(wire.from) || isHidden(wire.to); });
        const auto show = [this](Id object)
        {
            const Seen* pSeen = find(object);
            if (pSeen != nullptr && (mWish->hasGlobal || !pSeen->isGlobal))
            {
                mShown.insert(object.value);
            }
        };
        std::for_each(mWish->added.begin(), mWish->added.end(), show);
        if (mWish->hasAnyone)
        {
            mShownEvents.insert(mWish->made.begin(), mWish->made.end());
        }
        if (mWish->show == EventChart::Show::CHOSEN)
        {
            std::for_each(mWish->chosen.begin(), mWish->chosen.end(), show);
            pickChosen();
        }
        else if (mWish->hasAnyone)
        {
            mShownEvents.insert(mEvents.begin(), mEvents.end());
        }
        for (const Seen& seen : mSeen)
        {
            if (mWish->show == EventChart::Show::ALL && !seen.told.empty())
            {
                show(seen.pObject->getId());
            }
        }
        for (const Wire& wire : mWires)
        {
            if (!wire.isUsual) // Or everything solid would be there as soon as one hears of any Knocked
            {
                show(wire.from.object);
                show(wire.to.object);
            }
        }
        std::erase_if(mWires, [this](const Wire& wire) { return wire.isUsual && !mShown.contains(wire.from.object.value); });
        CORE_ASSERT(mShown.size() <= mSeen.size());
        CORE_ASSERT(mWish->hasAnyone || mShownEvents.empty());
    }

    void ChartMaker::pickChosen()
    {
        const auto isChosen = [this](const Spot& spot) { return isEvent(spot) ? spot.port.name == mWish->event : !spot.object.isNone() && std::find(mWish->chosen.begin(), mWish->chosen.end(), spot.object) != mWish->chosen.end(); };
        std::set<std::string, std::less<>> told; // By what's chosen, and heard by it
        std::set<std::string, std::less<>> heard;
        for (const Wire& wire : mWires)
        {
            if (isChosen(wire.from) && isEvent(wire.to))
            {
                told.insert(wire.to.port.name);
            }
            if (isChosen(wire.to) && isEvent(wire.from))
            {
                heard.insert(wire.from.port.name);
            }
        }
        const auto isWanted = [this, &told, &heard, &isChosen](const Wire& wire)
        {
            const bool isOn = isEvent(wire.from) && told.contains(wire.from.port.name);
            const bool isBefore = isEvent(wire.to) && heard.contains(wire.to.port.name);
            return isChosen(wire.from) || isChosen(wire.to) || isOn || isBefore;
        };
        std::erase_if(mWires, [&isWanted](const Wire& wire) { return !isWanted(wire); });
        for (const Wire& wire : mWires)
        {
            for (const Spot* pSpot : { &wire.from, &wire.to })
            {
                if (isEvent(*pSpot))
                {
                    CORE_ASSERT(mWish->hasAnyone);
                    mShownEvents.insert(pSpot->port.name);
                }
            }
        }
        CORE_ASSERT(mWish->show == EventChart::Show::CHOSEN);
    }

    std::string ChartMaker::findKin(const Seen& seen) const
    {
        GameObject& object = *seen.pObject;
        const objects::World& world = object.getWorld();
        const GameObject* pInstance = world.findInstance(object);
        const std::string start = seen.isGlobal ? "global " : "";
        if (pInstance != nullptr)
        {
            return start + pInstance->getPrefab() + "#" + (pInstance == &object ? std::string() : objects::writeId(world.findOriginalId(object)));
        }
        std::string text = start + dropNumber(object.getName()) + " in " + (object.getParent() != nullptr ? objects::writeId(object.getParent()->getId()) : std::string("scene")) + " with";
        for (const std::unique_ptr<Component>& pComponent : object.getComponents())
        {
            CORE_ASSERT(pComponent != nullptr);
            text += " " + pComponent->getType();
        }
        CORE_ASSERT(!text.empty());
        return text;
    }

    std::string ChartMaker::signEnd(const Seen& seen, const Spot& spot) const
    {
        const Seen* pOther = !spot.object.isNone() ? find(spot.object) : nullptr;
        if (pOther == nullptr)
        {
            return spot.gone + ":" + spot.port.name;
        }
        const objects::World& world = seen.pObject->getWorld();
        const GameObject* pInstance = world.findInstance(*seen.pObject);
        const bool isBeside = pInstance != nullptr && &pOther->pObject->getWorld() == &world && world.findInstance(*pOther->pObject) == pInstance;
        CORE_ASSERT(pOther->pObject != nullptr);
        return (pOther == &seen ? std::string("self") : isBeside ? "in " + pOther->kin : objects::writeId(spot.object)) + ":" + spot.port.name;
    }

    // The same for those of a kin that all the same lines go from and to
    std::string ChartMaker::sign(const Seen& seen) const
    {
        const Id own = seen.pObject->getId();
        std::set<std::string> parts;
        CORE_ASSERT(!own.isNone());
        for (const Wire& wire : mWires)
        {
            if (wire.from.object != own && wire.to.object != own)
            {
                continue;
            }
            std::string part = signEnd(seen, wire.from) + ">" + signEnd(seen, wire.to);
            for (const std::string& step : wire.pLink != nullptr ? nameSteps(*wire.pLink) : std::vector<std::string>{ "code" })
            {
                part += "|" + step;
            }
            parts.insert(part + (wire.pLink != nullptr ? "|" + wire.pLink->with + (wire.pLink->isOn() ? "" : "|off") : ""));
        }
        std::string text;
        for (const std::string& part : parts)
        {
            text += part + ";";
        }
        return text;
    }

    void ChartMaker::addObjects()
    {
        std::map<std::string, std::vector<std::pair<std::string, std::size_t>>, std::less<>> kins; // How each of a kin's boxes is signed
        for (const Seen& seen : mSeen)
        {
            const Id id = seen.pObject->getId();
            if (!mShown.contains(id.value))
            {
                continue;
            }
            const bool isApart = mWish->apart.contains(seen.kin);
            const std::string signature = isApart ? objects::writeId(id) : sign(seen);
            std::vector<std::pair<std::string, std::size_t>>& boxes = kins[seen.kin];
            const auto it = std::find_if(boxes.begin(), boxes.end(), [&signature](const std::pair<std::string, std::size_t>& each) { return each.first == signature; });
            if (it != boxes.end())
            {
                Box& box = mChart->mBoxes[it->second];
                CORE_ASSERT(!box.objects.empty());
                box.objects.push_back(id);
                box.title = dropNumber(box.title);
                box.isOff = box.isOff && !seen.pObject->isInUse();
                mBoxes[id.value] = it->second;
                continue;
            }
            const std::string key = isApart ? objects::writeId(id) : seen.kin + "@" + std::to_string(boxes.size());
            boxes.emplace_back(signature, mChart->mBoxes.size());
            mBoxes[id.value] = mChart->mBoxes.size();
            Box box = { .kind = Box::Kind::OBJECT, .key = key, .kin = seen.kin, .title = seen.pObject->getName(), .objects = { id }, .pIcon = getObjectIcon(*seen.pObject), .isGlobal = seen.isGlobal };
            box.isPrefab = seen.pObject->getWorld().findInstance(*seen.pObject) != nullptr;
            box.isOff = !seen.pObject->isInUse();
            box.outs = seen.told;
            mChart->mBoxes.push_back(std::move(box));
        }
        CORE_ASSERT(mBoxes.size() <= mSeen.size());
    }

    void ChartMaker::addEvents()
    {
        for (const std::string& event : mShownEvents)
        {
            const std::size_t listeners = mListeners[event].size();
            bool isTold = std::any_of(mWires.begin(), mWires.end(), [this, &event](const Wire& wire) { return isEvent(wire.to) && wire.to.port.name == event; });
            const auto tells = [&event](const Seen& seen) { return std::any_of(seen.told.begin(), seen.told.end(), [&event](const Port& port) { return port.name == event; }); };
            isTold = isTold || std::any_of(mSeen.begin(), mSeen.end(), tells);
            CORE_ASSERT(!event.empty());
            Box box = { .kind = Box::Kind::EVENT, .key = "event:" + event, .title = makeLabel(event), .pIcon = getEventIcon(event) };
            const std::string heardBy = listeners == 0 ? "Nobody listens" : "Heard by " + std::to_string(listeners);
            box.note = isTold ? heardBy : objects::isInputEvent(event) ? "The player. " + heardBy : "Nobody tells of it";
            box.ins = { { .name = event, .label = {} } };
            box.outs = box.ins;
            mEventBoxes[event] = mChart->mBoxes.size();
            mChart->mBoxes.push_back(std::move(box));
        }
        CORE_ASSERT(mEventBoxes.size() == mShownEvents.size());
    }

    std::size_t ChartMaker::addGone(const Wire& wire, const Spot& spot)
    {
        CORE_ASSERT(!spot.gone.empty());
        const std::string key = "gone:" + wire.event + (wire.pLink != nullptr ? objects::writeId(wire.pLink->getId()) : objects::writeId(wire.to.object)) + (&spot == &wire.from ? "<" : ">");
        const auto it = std::find_if(mChart->mBoxes.begin(), mChart->mBoxes.end(), [&key](const Box& box) { return box.key == key; });
        if (it != mChart->mBoxes.end())
        {
            return (std::size_t)(it - mChart->mBoxes.begin());
        }
        mChart->mBoxes.push_back({ .kind = Box::Kind::GONE, .key = key, .title = spot.gone, .pIcon = ICON_FA_LINK_SLASH });
        return mChart->mBoxes.size() - 1;
    }

    EventChart::End ChartMaker::findEnd(const Wire& wire, bool isFrom)
    {
        const Spot& spot = isFrom ? wire.from : wire.to;
        if (isEvent(spot))
        {
            CORE_ASSERT(mEventBoxes.contains(spot.port.name));
            return { mEventBoxes.at(spot.port.name), 0 };
        }
        const std::size_t box = spot.gone.empty() ? mBoxes.at(spot.object.value) : addGone(wire, spot);
        std::vector<Port>& ports = isFrom ? mChart->mBoxes[box].outs : mChart->mBoxes[box].ins;
        const auto it = std::find_if(ports.begin(), ports.end(), [&spot](const Port& port) { return port.name == spot.port.name; });
        const std::size_t port = (std::size_t)(it - ports.begin());
        if (it == ports.end())
        {
            ports.push_back(spot.port);
        }
        CORE_ASSERT(port < ports.size());
        return { box, port };
    }

    void ChartMaker::addLine(const Wire& wire)
    {
        Line line;
        line.from = findEnd(wire, true);
        line.to = findEnd(wire, false);
        line.event = wire.event;
        line.text = wire.text;
        CORE_ASSERT(line.from.box < mChart->mBoxes.size() && line.to.box < mChart->mBoxes.size());
        if (wire.pLink != nullptr)
        {
            line.links.push_back({ wire.pLink->getObject().getId(), wire.pLink->getId() });
            line.problem = wire.pLink->findProblem();
            line.steps = nameSteps(*wire.pLink);
            line.isOff = !wire.pLink->isInUse();
        }
        else if (!wire.from.gone.empty())
        {
            line.problem = "The object it hears it from has gone";
        }
        mChart->mBoxes[line.from.box].outs[line.from.port].isLinked = true;
        mChart->mBoxes[line.to.box].ins[line.to.port].isLinked = true;
        for (Line& other : mChart->mLines)
        {
            if (other.from != line.from || other.to != line.to)
            {
                continue;
            }
            if (other.isCode() == line.isCode() && other.steps == line.steps && other.isOff == line.isOff && other.problem == line.problem)
            {
                const auto isSame = [&line](const EventChart::Part& part) { return !line.links.empty() && part.object == line.links.front().object; };
                if (std::none_of(other.links.begin(), other.links.end(), isSame)) // Or one object would have two of the same, which can't be told apart
                {
                    other.links.insert(other.links.end(), line.links.begin(), line.links.end());
                    return;
                }
            }
            line.beside++;
        }
        mChart->mLines.push_back(std::move(line));
    }

    // Links that announce what sets off others that announce, and so on, back to the first
    void ChartMaker::noteCircles()
    {
        const auto isNext = [this](const Line& line) { return !line.isCode() && line.steps.empty() && line.problem.empty() && !line.isOff && mChart->mBoxes[line.from.box].kind == Box::Kind::EVENT && mChart->mBoxes[line.to.box].kind == Box::Kind::EVENT; };
        std::vector<Line*> left;
        for (Line& line : mChart->mLines)
        {
            if (isNext(line))
            {
                left.push_back(&line);
            }
        }
        std::size_t before = left.size() + 1;
        // Bounded: each round takes away one at least
        while (left.size() < before)
        {
            before = left.size();
            const std::vector<Line*> all = left;
            const auto isLoose = [&all](const Line* pLine)
            {
                const bool isLedTo = std::any_of(all.begin(), all.end(), [pLine](const Line* pEach) { return pEach->to.box == pLine->from.box; });
                const bool leadsOn = std::any_of(all.begin(), all.end(), [pLine](const Line* pEach) { return pEach->from.box == pLine->to.box; });
                return !isLedTo || !leadsOn;
            };
            std::erase_if(left, isLoose);
        }
        for (Line* pLine : left)
        {
            CORE_ASSERT(pLine != nullptr);
            pLine->problem = "It goes round in a circle: this sets itself off again";
        }
    }

    void ChartMaker::build()
    {
        CORE_ASSERT(mChart->mBoxes.empty());
        addObjects();
        addEvents();
        for (const Wire& wire : mWires)
        {
            addLine(wire);
        }
        noteCircles();
        CORE_ASSERT(mChart->mLines.size() <= mWires.size());
    }

    EventChart::EventChart(const std::vector<Source>& sources, const Wish& wish)
    {
        ChartMaker maker(*this, wish);
        maker.look(sources);
        maker.pick();
        maker.build();
        CORE_ASSERT(mLines.empty() || !mBoxes.empty());
    }

    const Box* EventChart::findBox(std::string_view key) const
    {
        const auto it = std::find_if(mBoxes.begin(), mBoxes.end(), [key](const Box& box) { return box.key == key; });
        CORE_ASSERT(!key.empty());
        return it != mBoxes.end() ? &*it : nullptr;
    }
}
