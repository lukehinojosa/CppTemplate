#include <algorithm>
#include <array>
#include <filesystem>
#include <set>
#include <string>
#include <utility>

#include <core/Assert.h>
#include <objects/InputEvents.h>
#include <objects/Link.h>

#include "editor/Address.h"
#include "editor/Editor.h"

// Commands for the links that have something done when an event is told of
namespace editor
{
    namespace
    {
        using Outcome = core::Result<core::Data>;
        using objects::GameObject;
        using objects::Link;

        constexpr const char* ANYONE = "anyone";

        // Each of its values that can be given with the command, by the same name
        constexpr std::array<const char*, 7> STEPS = { "with", "onlyIf", "check", "against", "every", "once", "wait" };

        // Puts those that were given with the others. Fails when one makes no sense.
        core::Result<bool> readSteps(const core::Data& given, const objects::World& world, core::Data& values)
        {
            Link example;
            objects::Properties all;
            example.visit(all);
            for (const char* pName : STEPS)
            {
                const objects::Property* pProperty = all.find(pName);
                if (!given.has(pName) || !CORE_ASSERT(pProperty != nullptr))
                {
                    continue;
                }
                const core::Data& value = given.get(pName);
                const bool isText = value.getKind() == core::Data::Kind::TEXT;
                const Outcome read = isText ? readTyped(*pProperty, value.getText(), world) : Outcome(value);
                const std::string problem = read.isOk() ? pProperty->findProblem(read.getValue()) : read.getError();
                if (!problem.empty())
                {
                    return core::Result<bool>::failure(std::string(pName) + " " + problem);
                }
                values.set(pName, read.getValue());
            }
            CORE_ASSERT(values.isGroup());
            return true;
        }
    }

    std::vector<Link*> Editor::listLinksTo(const GameObject& object)
    {
        std::vector<Link*> links;
        for (const Edits* pEdits : listEdits())
        {
            for (const GameObject* pObject : pEdits->getWorld()->list())
            {
                for (const std::unique_ptr<objects::Component>& pComponent : pObject->getComponents())
                {
                    Link* pLink = pComponent->as<Link>();
                    if (pLink != nullptr && pObject != &object && pLink->findTarget() == &object)
                    {
                        links.push_back(pLink);
                    }
                }
            }
        }
        CORE_ASSERT(links.empty() || !listEdits().empty());
        return links;
    }

    std::vector<EventChart::Source> Editor::listSources()
    {
        std::vector<EventChart::Source> sources;
        const Edits* pGlobal = findGlobalEdits();
        for (const Edits* pEdits : listEdits())
        {
            CORE_ASSERT(pEdits->getWorld() != nullptr);
            sources.push_back({ pEdits->getWorld(), pEdits == pGlobal });
        }
        CORE_ASSERT(sources.size() <= 2);
        return sources;
    }

    std::vector<EventChart::Source> Editor::listEdited()
    {
        std::vector<EventChart::Source> sources;
        for (OpenScene* pScene : { &mScene, &mGlobal })
        {
            if (pScene->getEdits().getWorld() != nullptr)
            {
                sources.push_back({ pScene->getEdits().getWorld(), pScene == &mGlobal });
            }
        }
        CORE_ASSERT(sources.size() <= 2);
        return sources;
    }

    core::Data Editor::describeSteps(const EventChart::Part& link)
    {
        core::Data steps = core::Data::makeGroup();
        const GameObject* pObject = getEditsWith(link.object).find(link.object);
        objects::Object* pFound = pObject != nullptr ? pObject->getWorld().find(link.component) : nullptr;
        if (pFound == nullptr || !CORE_ASSERT(pFound->getType() == Link::TYPE))
        {
            return steps;
        }
        const core::Data all = pFound->save();
        for (const char* pName : STEPS)
        {
            CORE_ASSERT(all.has(pName));
            steps.set(pName, all.get(pName));
        }
        return steps;
    }

    core::Result<std::vector<EventChart::Part>> Editor::makeLinks(const LinkWish& wanted)
    {
        LinkWish wish = wanted;
        if (objects::isInputEvent(wish.event)) // Which no object tells of, so it's kept with the one that does something
        {
            const Edits::Ids senders = std::exchange(wish.senders, {});
            wish.targets = wish.targets.empty() ? senders : wish.targets;
        }
        using Made = core::Result<std::vector<EventChart::Part>>;
        const bool isAnyone = wish.senders.empty();
        if (isAnyone && wish.targets.empty())
        {
            return Made::failure("for an event from anyone it has to be given which object does something about it");
        }
        if (wish.senders.size() > 1 && wish.targets.size() > 1)
        {
            return Made::failure("that would link each of " + std::to_string(wish.senders.size()) + " to each of " + std::to_string(wish.targets.size()) + ", so choose one of them first");
        }
        const Edits* pSenders = !isAnyone ? &getEditsWith(wish.senders.front()) : nullptr;
        const Edits* pTargets = !wish.targets.empty() ? &getEditsWith(wish.targets.front()) : pSenders;
        const bool isFromGlobal = !isAnyone && pSenders != pTargets && pSenders == findGlobalEdits(); // Which can't point into a scene
        Edits& edits = getEditsWith(isAnyone || isFromGlobal ? wish.targets.front() : wish.senders.front());
        std::vector<Edits::Part> parts;
        const auto add = [&wish, &parts, isAnyone, isFromGlobal](objects::Id sender, objects::Id target)
        {
            core::Data values = wish.steps;
            const bool isAtTarget = isAnyone || isFromGlobal;
            values.set("event", wish.event);
            values.set("does", wish.does);
            values.set("from", isAnyone ? ANYONE : isFromGlobal ? "another object" : "this object");
            values.set("sender", isFromGlobal ? objects::writeId(sender) : std::string());
            values.set("to", isAtTarget || target.isNone() || target == sender ? std::string() : objects::writeId(target));
            parts.push_back({ .object = isAtTarget ? target : sender, .values = std::move(values) });
        };
        for (const objects::Id sender : isAnyone ? Edits::Ids{ {} } : wish.senders)
        {
            for (const objects::Id target : wish.targets.empty() ? Edits::Ids{ {} } : wish.targets)
            {
                add(sender, target);
            }
        }
        CORE_ASSERT(!parts.empty());
        return putLinks(edits, wish, std::move(parts));
    }

    core::Result<std::vector<EventChart::Part>> Editor::putLinks(Edits& edits, const LinkWish& wish, std::vector<Edits::Part> parts)
    {
        using Made = core::Result<std::vector<EventChart::Part>>;
        const std::size_t count = parts.size();
        std::vector<Edits::Part> elsewhere; // Those that go from the other world
        for (const EventChart::Part& old : wish.replaced)
        {
            const auto isFree = [&old](const Edits::Part& part) { return part.object == old.object && part.component.isNone(); };
            const auto it = std::find_if(parts.begin(), parts.begin() + (std::ptrdiff_t)count, isFree);
            if (it != parts.begin() + (std::ptrdiff_t)count)
            {
                it->component = old.component; // So that it stays the same one
                continue;
            }
            (&getEditsWith(old.object) == &edits ? parts : elsewhere).push_back({ .object = old.object, .component = old.component });
        }
        std::set<std::uint64_t> before;
        const auto forEachLink = [&edits, &parts, count](const std::function<void(const EventChart::Part&)>& act)
        {
            for (std::size_t i = 0; i < count; i++)
            {
                const GameObject* pObject = edits.find(parts[i].object);
                for (const std::unique_ptr<objects::Component>& pComponent : pObject != nullptr ? pObject->getComponents() : std::span<const std::unique_ptr<objects::Component>>())
                {
                    if (pComponent->getType() == Link::TYPE)
                    {
                        act({ parts[i].object, pComponent->getId() });
                    }
                }
            }
        };
        forEachLink([&before](const EventChart::Part& part) { before.insert(part.component.value); });
        const Edits::Outcome done = edits.changeParts((wish.replaced.empty() ? "Link " : "Change the link of ") + wish.event, Link::TYPE, parts);
        if (!done.isOk())
        {
            return Made::failure(done.getError());
        }
        const Edits::Outcome gone = !elsewhere.empty() ? getEditsWith(elsewhere.front().object).changeParts("Take away a link", Link::TYPE, elsewhere) : Edits::Outcome(true);
        CORE_ASSERT(gone.isOk());
        std::vector<EventChart::Part> made;
        const auto note = [&before, &made, &parts](const EventChart::Part& part)
        {
            const bool isKept = std::any_of(parts.begin(), parts.end(), [&part](const Edits::Part& each) { return each.component == part.component && each.values.has_value(); });
            if ((isKept || !before.contains(part.component.value)) && std::find(made.begin(), made.end(), part) == made.end())
            {
                made.push_back(part);
            }
        };
        forEachLink(note);
        CORE_ASSERT(made.size() == count);
        return made;
    }

    core::Result<core::Data> Editor::listLinks(const core::Data& given)
    {
        const std::string name = given.get("object").getText();
        const core::Result<Edits::Ids> ids = !name.empty() ? findNamed(name) : core::Result<Edits::Ids>(Edits::Ids());
        if (!ids.isOk())
        {
            return Outcome::failure(ids.getError());
        }
        const GameObject* pOnly = !name.empty() ? getEditsWith(ids.getValue().front()).find(ids.getValue().front()) : nullptr;
        core::Data all = core::Data::makeList();
        for (const Edits* pEdits : listEdits())
        {
            for (GameObject* pObject : pEdits->getWorld()->list())
            {
                for (const std::unique_ptr<objects::Component>& pComponent : pObject->getComponents())
                {
                    const Link* pLink = pComponent->as<Link>();
                    if (pLink == nullptr || (pOnly != nullptr && pOnly != pObject && pOnly != pLink->findTarget()))
                    {
                        continue;
                    }
                    core::Data data = core::Data::makeGroup();
                    data.set("object", namePath(*pObject));
                    data.set("component", nameComponent(*pLink));
                    data.set("says", pLink->describe());
                    data.set("on", pLink->isOn());
                    data.set("problem", pLink->findProblem());
                    all.add(std::move(data));
                }
            }
        }
        CORE_ASSERT(all.isList());
        return all;
    }

    core::Result<core::Data> Editor::addLink(const core::Data& given)
    {
        const std::string from = given.get("from").getText();
        const std::string to = given.get("to").getText();
        const bool isAnyone = from == ANYONE;
        if (isAnyone && to.empty())
        {
            return Outcome::failure("for an event from anyone it has to be given which object does something about it");
        }
        const core::Result<Edits::Ids> fromIds = findNamed(isAnyone ? to : from);
        const core::Result<Edits::Ids> toIds = findNamed(to.empty() ? from : to);
        if (!fromIds.isOk() || !toIds.isOk())
        {
            return Outcome::failure(fromIds.isOk() ? toIds.getError() : fromIds.getError());
        }
        const objects::Id target = toIds.getValue().front();
        LinkWish wish = { .event = given.get("event").getText(), .targets = { target }, .does = given.get("does").getText() };
        if (!isAnyone)
        {
            wish.senders.push_back(fromIds.getValue().front());
        }
        const core::Result<bool> steps = readSteps(given, *getEditsWith(target).getWorld(), wish.steps);
        const core::Result<std::vector<EventChart::Part>> made = steps.isOk() ? makeLinks(wish) : core::Result<std::vector<EventChart::Part>>::failure(steps.getError());
        if (!made.isOk())
        {
            return Outcome::failure(made.getError());
        }
        const EventChart::Part& part = made.getValue().front();
        const GameObject* pKeeper = getEditsWith(part.object).find(part.object);
        CORE_ASSERT(pKeeper != nullptr);
        const Link& link = static_cast<const Link&>(*pKeeper->getWorld().find(part.component));
        CORE_ASSERT(link.getType() == Link::TYPE);
        core::Data data = core::Data::makeGroup();
        data.set("object", namePath(*pKeeper));
        data.set("component", nameComponent(link));
        data.set("says", link.describe());
        data.set("problem", link.findProblem());
        return data;
    }

    core::Result<CodePlace> Editor::findConnection(const std::string& component, const std::string& event) const
    {
        using Found = core::Result<CodePlace>;
        CORE_ASSERT(!event.empty());
        if (mpProject == nullptr || component.empty())
        {
            return Found::failure("no project is open");
        }
        CodePlace place = editor::findConnection({ mpProject->folder + "/src", mWorkplace.folder + "/libs/objects" }, component, event);
        if (place.path.empty())
        {
            return Found::failure("there's no code for " + component + " in " + mpProject->name + " or libs/objects");
        }
        place.path = std::filesystem::path(place.path).lexically_relative(mWorkplace.folder).generic_string();
        return place;
    }

    void Editor::addLinkCommands()
    {
        const auto isOpen = [this]() { return mpProject != nullptr; };
        const auto links = [this](const core::Data& given) -> Outcome { return listLinks(given); };
        const auto link = [this](const core::Data& given) -> Outcome { return addLink(given); };
        const auto code = [this](const core::Data& given) -> Outcome
        {
            const core::Result<CodePlace> place = findConnection(given.get("component").getText(), given.get("event").getText());
            if (!place.isOk())
            {
                return Outcome::failure(place.getError());
            }
            if (given.get("open").getFlag())
            {
                openCode(place.getValue().path, place.getValue().line);
            }
            return core::Data(place.getValue().path + ":" + std::to_string(place.getValue().line));
        };
        mCommands.add({ .name = "event code",
                        .help = "Where the code of a component tells of an event or hears it",
                        .run = code,
                        .arguments = { { "component", "its kind, such as Rules" }, { "event", "such as CoinTaken" }, { "open", "also opens it there", false, Argument::Kind::FLAG } },
                        .canRun = isOpen });
        mCommands.add({ .name = "event links", .help = "Every link, or those of one object and to it, with what's wrong with it if anything is", .run = links, .arguments = { { "object", "its name, path or id", false } }, .canRun = isOpen });
        mCommands.add({ .name = "event link",
                        .help = "Has an object do something when an event is told of. It's a component of the one it comes from, so \"object set\" changes it and \"component remove\" takes it away.",
                        .run = link,
                        .arguments = { { "event", "such as Clicked" },
                                       { "from", "the object it comes from, or anyone" },
                                       { "does", "what's done, such as Sound.play; \"event actions\" lists what an object can do" },
                                       { "to", "the object that does it, unless it's the same one", false },
                                       { "with", "what it's given for that; {worth} is what the event carries by that name, or a named value", false },
                                       { "onlyIf", "one of those names, which has to be right then", false },
                                       { "check", "how it has to compare, such as \"is at least\"", false },
                                       { "against", "what with; yes, unless given", false },
                                       { "every", "only each time it has happened this many times", false, Argument::Kind::WHOLE },
                                       { "once", "never again after the first", false, Argument::Kind::FLAG },
                                       { "wait", "seconds before it's done", false, Argument::Kind::NUMBER } },
                        .canRun = isOpen });
        CORE_ASSERT(mCommands.find("event link") != nullptr);
        CORE_ASSERT(mCommands.find("event links") != nullptr);
    }
}
