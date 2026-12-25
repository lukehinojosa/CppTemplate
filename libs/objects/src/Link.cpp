#include "objects/Link.h"

#include <algorithm>
#include <array>
#include <optional>
#include <utility>

#include <core/Assert.h>
#include <engine/Tools.h>

#include "objects/Actions.h"
#include "objects/World.h"

namespace objects
{
    namespace
    {
        constexpr std::array<std::string_view, 6> CHECKS = { "is", "is not", "is at least", "is at most", "is more than", "is less than" };

        // Less than 0 when the first is less than the other, or nothing when the other can't be read as the same kind
        std::optional<int> compare(const core::Data& value, const std::string& other, const World& world)
        {
            using Kind = core::Data::Kind;
            const Kind kind = value.getKind();
            if (kind != Kind::FLAG && kind != Kind::WHOLE && kind != Kind::NUMBER)
            {
                return showValue(value).compare(other);
            }
            const core::Result<core::Data> read = readTyped({ .name = "it", .kind = kind == Kind::FLAG ? Property::Kind::FLAG : Property::Kind::NUMBER }, other, world);
            if (!read.isOk())
            {
                return std::nullopt;
            }
            CORE_ASSERT(!read.getValue().isNothing());
            const double one = kind == Kind::FLAG ? (value.getFlag() ? 1.0 : 0.0) : value.getNumber();
            const double two = kind == Kind::FLAG ? (read.getValue().getFlag() ? 1.0 : 0.0) : read.getValue().getNumber();
            return one < two ? -1 : one > two ? 1 : 0;
        }

        const Connection* findNamed(const std::vector<Connection>& all, std::string_view name)
        {
            const auto it = std::find_if(all.begin(), all.end(), [name](const Connection& each) { return each.name == name; });
            CORE_ASSERT(it == all.end() || it->kind == Connection::Kind::TELLS);
            return it != all.end() ? &*it : nullptr;
        }
    }

    void Link::visit(Properties& values)
    {
        const bool isAsking = !onlyIf.empty();
        values("event", event, { .help = "What has to happen, such as Clicked", .suggest = [this]() { return suggestEvents(); } });
        values("from", from, { .help = "Whose it has to be", .choices = { "this object", "another object", "anyone" } });
        values("sender", sender, { .help = "The object it has to come from", .isUsed = from == From::ANOTHER });
        values("to", to, { .help = "What does something about it, which is this object unless it's another", .none = "This object" });
        values("does", does, { .help = "What that does, such as Sound.play", .suggest = [this]() { return suggestActions(); } });
        values("with", with, { .help = "What it's given for that, if it takes anything. It can have what the event carries or a named value in it, such as {worth}", .suggest = [this]() { return suggestGiven(); } });
        values("onlyIf", onlyIf, { .help = "A named value, or something the event carries, that has to be right then. None for always.", .suggest = [this]() { return suggestNames(); } });
        values("check", check, { .help = "How that has to compare", .choices = { CHECKS.begin(), CHECKS.end() }, .isUsed = isAsking });
        values("against", against, { .help = "Such as 3, yes, or another one: {coins.full}", .isUsed = isAsking });
        values("every", every, { .help = "Only each time it has happened this many times, such as every third", .unit = "times", .least = 1.0, .most = 1000000.0 });
        values("once", once, { .help = "Never again after the first" });
        values("wait", wait, { .help = "Before it's done", .unit = "s", .least = 0.0, .most = 86400.0 });
        CORE_ASSERT(every >= 1);
        CORE_ASSERT(values.holds("wait"));
    }

    void Link::connect(Events& events)
    {
        if (event.empty())
        {
            return;
        }
        const Id own = hasObject() ? getObject().getId() : Id();
        const std::optional<Id> whose = from == From::ANYONE ? std::nullopt : std::optional<Id>(from == From::THIS ? own : sender.id);
        events.onNamed(event, whose, [this](const Told& told) { hear(told); });
        if (does == ANNOUNCE && !with.empty() && to.id.isNone())
        {
            events.tellsNamed(with);
        }
    }

    void Link::onChanged()
    {
        CORE_ASSERT(hasObject());
        mHasComplained = false;
        getWorld().noteConnected(*this); // As it may be another event
    }

    void Link::hear(const Told& told)
    {
        CORE_ASSERT(told.pEvent != nullptr);
        CORE_ASSERT(told.save != nullptr);
        if (once && mIsDone)
        {
            return;
        }
        const core::Data carried = told.save(told.pEvent);
        if (!isMet(carried) || ++mCount < every)
        {
            return;
        }
        mCount = 0;
        mIsDone = true;
        const std::optional<std::string> given = getWorld().fillText(with, carried);
        if (!given.has_value())
        {
            complain("there's nothing by a name in " + with);
            return;
        }
        if (wait > 0.0f)
        {
            mWaits.push_back(wait);
            mWaiting.push_back(*given);
            CORE_ASSERT(mWaits.size() == mWaiting.size());
            return;
        }
        act(*given);
    }

    bool Link::isMet(const core::Data& carried)
    {
        if (onlyIf.empty())
        {
            return true;
        }
        CORE_ASSERT(carried.isGroup());
        const World& world = getWorld();
        const core::Data now = carried.has(onlyIf) ? carried.get(onlyIf) : world.getValue(onlyIf);
        const std::optional<std::string> other = world.fillText(against, carried);
        if (now.isNothing() || !other.has_value())
        {
            complain("nothing is called " + (now.isNothing() ? onlyIf : against));
            return false;
        }
        const std::optional<int> order = compare(now, *other, world);
        if (!order.has_value())
        {
            complain(onlyIf + " can't be compared with " + *other);
            return false;
        }
        CORE_ASSERT((std::size_t)check < CHECKS.size());
        switch (check)
        {
        case Check::IS:
            return *order == 0;
        case Check::IS_NOT:
            return *order != 0;
        case Check::AT_LEAST:
            return *order >= 0;
        case Check::AT_MOST:
            return *order <= 0;
        case Check::MORE_THAN:
            return *order > 0;
        case Check::LESS_THAN:
            break;
        }
        return *order < 0;
    }

    void Link::onFixedUpdate(float dt)
    {
        if (mWaits.empty())
        {
            return;
        }
        CORE_ASSERT(mWaits.size() == mWaiting.size());
        std::vector<std::string> due; // Taken out first, as doing one can add more
        std::size_t kept = 0;
        for (std::size_t i = 0; i < mWaits.size(); i++)
        {
            const float left = mWaits[i] - dt;
            if (left <= 0.0f)
            {
                due.push_back(std::move(mWaiting[i]));
                continue;
            }
            mWaits[kept] = left;
            std::swap(mWaiting[kept], mWaiting[i]);
            kept++;
        }
        mWaits.resize(kept);
        mWaiting.resize(kept);
        for (const std::string& given : due)
        {
            act(given);
        }
        CORE_ASSERT(mWaits.size() >= kept);
    }

    void Link::act(const std::string& given)
    {
        GameObject* pTarget = findTarget();
        if (pTarget == nullptr || does.empty())
        {
            complain(does.empty() ? "it has nothing to do" : "what it's for has gone");
            return;
        }
        const core::Result<bool> done = pTarget->getWorld().act(*pTarget, does, given);
        CORE_ASSERT(done.isOk() || !done.getError().empty());
        if (!done.isOk())
        {
            complain(done.getError());
        }
    }

    void Link::complain(const std::string& problem)
    {
        CORE_ASSERT(!problem.empty());
        if (!std::exchange(mHasComplained, true))
        {
            engine::logWarning("OBJECTS: a link of %s did nothing, as %s (%s)", getName().c_str(), problem.c_str(), describe().c_str());
        }
    }

    GameObject* Link::findTarget() const
    {
        CORE_ASSERT(hasObject());
        return to.id.isNone() ? &getObject() : to.get(getWorld());
    }

    GameObject* Link::findSender() const
    {
        CORE_ASSERT(hasObject());
        return from == From::THIS ? &getObject() : from == From::ANOTHER ? sender.get(getWorld()) : nullptr;
    }

    std::string Link::describe() const
    {
        const GameObject* pSender = from == From::ANOTHER ? findSender() : nullptr;
        const GameObject* pTarget = findTarget();
        std::string text = "When " + (event.empty() ? "nothing yet" : event);
        text += from == From::ANYONE ? " anywhere" : from == From::ANOTHER ? " at " + (pSender != nullptr ? pSender->getName() : "something that's gone") : "";
        text += !onlyIf.empty() ? " and " + onlyIf + " " + std::string(CHECKS.at((std::size_t)check)) + " " + against : "";
        text += every > 1 ? ", every " + std::to_string(every) + " times" : "";
        text += once ? ", only once" : "";
        text += wait > 0.0f ? ", " + showValue(writeValue((double)wait)) + " s later" : "";
        text += ", " + (to.id.isNone() ? "this" : pTarget != nullptr ? pTarget->getName() : "something that's gone");
        if (does == ANNOUNCE)
        {
            return text + " announces " + (with.empty() ? "nothing yet" : with);
        }
        text += " does " + (does.empty() ? "nothing yet" : does) + (with.empty() ? "" : " with " + with);
        CORE_ASSERT(!text.empty());
        return text;
    }

    std::string Link::findProblem() const
    {
        const GameObject* pSender = findSender();
        GameObject* pTarget = findTarget();
        if (event.empty() || does.empty())
        {
            return event.empty() ? "It has no event yet" : "It has nothing to do yet";
        }
        if (pSender == nullptr && from == From::ANOTHER)
        {
            return sender.id.isNone() ? "It has no object for the event to come from" : "The object the event comes from has gone";
        }
        if (pTarget == nullptr)
        {
            return "The object that does it has gone";
        }
        if (does == ANNOUNCE && with.empty())
        {
            return "It has no event to announce yet";
        }
        if (does == ANNOUNCE && with == event && wait <= 0.0f && !once && (from == From::ANYONE || pSender == pTarget))
        {
            return "It announces the same event that sets it off, over and over";
        }
        if (pSender != nullptr && findNamed(listTold(*pSender), event) == nullptr && !isAnnounced(*pSender))
        {
            return "Nothing on " + pSender->getName() + " tells of " + event + ", so it has to be from another object or anyone";
        }
        const std::vector<Action> actions = listActions(*pTarget);
        const auto it = std::find_if(actions.begin(), actions.end(), [this](const Action& each) { return each.name == does; });
        if (it == actions.end())
        {
            return pTarget->getName() + " can't do " + does;
        }
        CORE_ASSERT(!it->name.empty());
        const bool isFixed = it->takes.has_value() && with.find('{') == std::string::npos; // The rest is only known once it happens
        const core::Result<core::Data> read = isFixed ? readTyped(*it->takes, with, getWorld()) : core::Result<core::Data>(core::Data());
        return read.isOk() ? std::string() : "What " + does + " is given " + read.getError();
    }

    bool Link::isAnnounced(const GameObject& by) const
    {
        const std::vector<std::string> names = listAnnounced(getWorld(), by.getId());
        CORE_ASSERT(!event.empty());
        return std::find(names.begin(), names.end(), event) != names.end();
    }

    std::vector<std::string> Link::suggestEvents() const
    {
        const GameObject* pSender = hasObject() ? findSender() : nullptr;
        std::vector<std::string> names;
        if (hasObject())
        {
            names = listAnnounced(getWorld(), pSender != nullptr ? pSender->getId() : Id());
        }
        const std::vector<Connection> own = pSender != nullptr ? listTold(*pSender) : std::vector<Connection>();
        for (const Connection& told : !own.empty() || !names.empty() ? own : listAllTold())
        {
            CORE_ASSERT(!told.name.empty());
            if (std::find(names.begin(), names.end(), told.name) == names.end())
            {
                names.emplace_back(told.name);
            }
        }
        return names;
    }

    std::vector<std::string> Link::suggestActions() const
    {
        std::vector<std::string> names;
        GameObject* pTarget = hasObject() ? findTarget() : nullptr;
        if (pTarget == nullptr)
        {
            return names;
        }
        for (const Action& action : listActions(*pTarget))
        {
            CORE_ASSERT(!action.name.empty());
            names.push_back(action.name);
        }
        return names;
    }

    std::vector<std::string> Link::suggestNames() const
    {
        std::vector<std::string> names;
        const std::vector<Connection> all = listAllTold();
        if (const Connection* pEvent = findNamed(all, event))
        {
            for (const Property& value : pEvent->values)
            {
                names.emplace_back(value.name);
            }
        }
        for (const NamedValue& value : hasObject() ? getWorld().listValues() : std::vector<NamedValue>())
        {
            CORE_ASSERT(!value.property.name.empty());
            names.emplace_back(value.property.name);
        }
        return names;
    }

    std::vector<std::string> Link::suggestGiven() const
    {
        std::vector<std::string> given;
        GameObject* pTarget = hasObject() ? findTarget() : nullptr;
        const std::vector<Action> actions = pTarget != nullptr ? listActions(*pTarget) : std::vector<Action>();
        const auto it = std::find_if(actions.begin(), actions.end(), [this](const Action& each) { return each.name == does; });
        const std::optional<Property> takes = it != actions.end() ? it->takes : std::nullopt;
        if (takes.has_value())
        {
            const Hints& hints = takes->hints;
            given.assign(hints.choices.begin(), hints.choices.end());
            const std::vector<std::string> usual = hints.suggest != nullptr ? hints.suggest() : std::vector<std::string>();
            given.insert(given.end(), usual.begin(), usual.end());
        }
        for (const std::string& name : suggestNames())
        {
            CORE_ASSERT(!name.empty());
            given.push_back("{" + name + "}");
        }
        return given;
    }
}
