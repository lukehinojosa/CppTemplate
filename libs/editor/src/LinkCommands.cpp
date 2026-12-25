#include <array>
#include <string>
#include <utility>

#include <core/Assert.h>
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
        const objects::Id sender = fromIds.getValue().front();
        const objects::Id target = toIds.getValue().front();
        const bool isFromGlobal = &getEditsWith(sender) != &getEditsWith(target) && &getEditsWith(sender) == findGlobalEdits();
        const objects::Id keeper = isFromGlobal ? target : sender; // As what's Global can't point into a scene
        Edits& edits = getEditsWith(keeper);
        core::Data values = core::Data::makeGroup();
        values.set("event", given.get("event"));
        values.set("does", given.get("does"));
        values.set("from", isAnyone ? ANYONE : isFromGlobal ? "another object" : "this object");
        values.set("sender", isFromGlobal ? objects::writeId(sender) : std::string());
        values.set("to", target != keeper ? objects::writeId(target) : std::string());
        const core::Result<bool> steps = readSteps(given, *edits.getWorld(), values);
        const Edits::Outcome added = steps.isOk() ? edits.addComponent({ keeper }, Link::TYPE, values) : steps;
        if (!added.isOk())
        {
            return Outcome::failure(added.getError());
        }
        const GameObject* pKeeper = edits.find(keeper);
        CORE_ASSERT(pKeeper != nullptr);
        const Link& link = static_cast<const Link&>(*pKeeper->getComponents().back());
        CORE_ASSERT(link.getType() == Link::TYPE);
        core::Data data = core::Data::makeGroup();
        data.set("object", namePath(*pKeeper));
        data.set("component", nameComponent(link));
        data.set("says", link.describe());
        data.set("problem", link.findProblem());
        return data;
    }

    void Editor::addLinkCommands()
    {
        const auto isOpen = [this]() { return mpProject != nullptr; };
        const auto links = [this](const core::Data& given) -> Outcome { return listLinks(given); };
        const auto link = [this](const core::Data& given) -> Outcome { return addLink(given); };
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
