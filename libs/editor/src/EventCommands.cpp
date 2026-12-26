#include <algorithm>
#include <array>
#include <map>
#include <string>
#include <utility>
#include <vector>

#include <core/Assert.h>
#include <objects/InputEvents.h>
#include <objects/Link.h>

#include "Text.h"
#include "editor/Address.h"
#include "editor/Editor.h"

// Commands for the events that components tell of and hear, and for what they can be told to do
namespace editor
{
    namespace
    {
        using Outcome = core::Result<core::Data>;
        using objects::Connection;

        const std::string PLAYER = "The player";

        core::Data nameValues(const std::vector<objects::Property>& values)
        {
            core::Data names = core::Data::makeList();
            for (const objects::Property& value : values)
            {
                CORE_ASSERT(!value.name.empty());
                names.add(std::string(value.name));
            }
            return names;
        }

        std::string nameKind(const objects::Property& value)
        {
            constexpr std::array<const char*, 10> KINDS = { "yes or no", "a whole number", "a number", "text", "one of its choices", "a file", "2 numbers", "3 numbers", "a colour", "an object" };
            CORE_ASSERT((std::size_t)value.kind < KINDS.size());
            return KINDS[(std::size_t)value.kind];
        }

        // Such as "Coin x10, Chest", with those of a type together
        std::string nameEnds(const Editor::ShownEvent& event, Connection::Kind kind)
        {
            std::vector<std::pair<std::string, int>> types;
            for (const Editor::ShownEvent::End& end : event.ends)
            {
                const auto it = std::find_if(types.begin(), types.end(), [&end](const std::pair<std::string, int>& each) { return each.first == end.type; });
                if (end.connection.kind == kind && it == types.end())
                {
                    types.emplace_back(end.type, 1);
                }
                else if (end.connection.kind == kind)
                {
                    it->second++;
                }
            }
            std::string text;
            for (const std::pair<std::string, int>& each : types)
            {
                CORE_ASSERT(each.second > 0);
                text += (text.empty() ? "" : ", ") + each.first + (each.second > 1 ? " x" + std::to_string(each.second) : std::string());
            }
            return text;
        }

        core::Data sumUp(const Editor::ShownEvent& event)
        {
            core::Data data = core::Data::makeGroup();
            CORE_ASSERT(!event.ends.empty());
            data.set("name", event.name);
            const std::string told = nameEnds(event, Connection::Kind::TELLS);
            data.set("told_by", objects::isInputEvent(event.name) ? PLAYER + (told.empty() ? "" : ", " + told) : told);
            data.set("heard_by", nameEnds(event, Connection::Kind::HEARS));
            return data;
        }
    }

    std::vector<Editor::ShownEvent> Editor::listEvents()
    {
        std::map<std::string, ShownEvent, std::less<>> byName;
        for (const Edits* pEdits : listEdits())
        {
            for (const objects::GameObject* pObject : pEdits->getWorld()->list())
            {
                for (const std::unique_ptr<objects::Component>& pComponent : pObject->getComponents())
                {
                    objects::Events events(*pComponent);
                    pComponent->connect(events);
                    for (const Connection& connection : events.getAll())
                    {
                        const std::string name(connection.name);
                        if (connection.kind == Connection::Kind::DOES)
                        {
                            continue;
                        }
                        ShownEvent& event = byName.try_emplace(name, ShownEvent{ .name = name }).first->second;
                        event.ends.push_back({ pObject->getId(), pComponent->getId(), pComponent->getType(), connection });
                    }
                }
            }
        }
        std::vector<ShownEvent> all;
        for (std::pair<const std::string, ShownEvent>& each : byName)
        {
            CORE_ASSERT(!each.second.ends.empty());
            all.push_back(std::move(each.second));
        }
        CORE_ASSERT(all.size() == byName.size());
        return all;
    }

    std::vector<objects::Property> Editor::ShownEvent::listCarried() const
    {
        const auto it = std::find_if(ends.begin(), ends.end(), [](const End& end) { return !end.connection.values.empty(); });
        CORE_ASSERT(!name.empty());
        return it != ends.end() ? it->connection.values : objects::listCarried(name); // As a link doesn't know
    }

    core::Data Editor::describeEvent(const ShownEvent& event)
    {
        core::Data told = core::Data::makeList();
        core::Data heard = core::Data::makeList();
        CORE_ASSERT(!event.ends.empty());
        for (const ShownEvent::End& end : event.ends)
        {
            const objects::GameObject* pObject = getEditsWith(end.object).find(end.object);
            const objects::Object* pFound = pObject != nullptr ? pObject->getWorld().find(end.component) : nullptr;
            if (!CORE_ASSERT(pFound != nullptr))
            {
                continue;
            }
            core::Data data = core::Data::makeGroup();
            data.set("object", namePath(*pObject));
            data.set("component", nameComponent(static_cast<const objects::Component&>(*pFound)));
            const objects::Link* pLink = pFound->getType() == objects::Link::TYPE ? static_cast<const objects::Link*>(pFound) : nullptr;
            data.set("does", pLink != nullptr ? pLink->describe() : std::string(end.connection.help));
            if (end.connection.isFromOne)
            {
                const objects::Object* pFrom = objects::findIn(pObject->getWorld(), end.connection.from);
                data.set("from", pFrom != nullptr ? pFrom->getName() : std::string("none"));
            }
            (end.connection.kind == Connection::Kind::TELLS ? told : heard).add(std::move(data));
        }
        if (objects::isInputEvent(event.name))
        {
            core::Data player = core::Data::makeGroup();
            player.set("object", PLAYER);
            told.add(std::move(player));
        }
        core::Data data = core::Data::makeGroup();
        data.set("name", event.name);
        data.set("carries", nameValues(event.listCarried()));
        data.set("told_by", std::move(told));
        data.set("heard_by", std::move(heard));
        return data;
    }

    core::Result<core::Data> Editor::listActions(const core::Data& given)
    {
        const core::Result<Edits::Ids> ids = findNamed(given.get("object").getText());
        objects::GameObject* pObject = ids.isOk() ? getEditsWith(ids.getValue().front()).find(ids.getValue().front()) : nullptr;
        if (pObject == nullptr)
        {
            return Outcome::failure(ids.getError());
        }
        core::Data all = core::Data::makeList();
        for (const objects::Action& action : objects::listActions(*pObject))
        {
            core::Data data = core::Data::makeGroup();
            data.set("action", action.name);
            data.set("help", action.help);
            data.set("takes", action.takes.has_value() ? nameKind(*action.takes) : std::string());
            all.add(std::move(data));
        }
        CORE_ASSERT(all.isList());
        return all;
    }

    core::Result<core::Data> Editor::actOn(const core::Data& given)
    {
        const core::Result<Edits::Ids> ids = findNamed(given.get("object").getText());
        objects::GameObject* pObject = ids.isOk() ? getEditsWith(ids.getValue().front()).find(ids.getValue().front()) : nullptr;
        if (pObject == nullptr)
        {
            return Outcome::failure(ids.getError());
        }
        const core::Data object = nameObject(*pObject); // First, as it may go
        const core::Result<bool> done = mPlayer.act({ .of = pObject->getId(), .name = given.get("action").getText(), .with = given.get("with").getText() });
        CORE_ASSERT(done.isOk() || !done.getError().empty());
        return done.isOk() ? Outcome(object) : Outcome::failure(done.getError() + "; \"event actions\" says what it can do");
    }

    void Editor::addEventCommands()
    {
        const auto isOpen = [this]() { return mpProject != nullptr; };
        const auto isPlaying = [this]() { return mPlayer.isPlaying(); };
        const auto list = [this](const core::Data& given) -> Outcome
        {
            core::Data all = core::Data::makeList();
            for (const ShownEvent& event : listEvents())
            {
                if (hasText(event.name, given.get("search").getText()))
                {
                    all.add(sumUp(event));
                }
            }
            return all;
        };
        const auto get = [this](const core::Data& given) -> Outcome
        {
            const std::string name = given.get("name").getText();
            const std::vector<ShownEvent> all = listEvents();
            const auto it = std::find_if(all.begin(), all.end(), [&name](const ShownEvent& event) { return event.name == name; });
            return it != all.end() ? Outcome(describeEvent(*it)) : Outcome::failure("nothing here tells of " + name + " or hears it; \"event list\" says what there is");
        };
        const auto actions = [this](const core::Data& given) -> Outcome { return listActions(given); };
        const auto act = [this](const core::Data& given) -> Outcome { return actOn(given); };
        const Argument object = { "object", "its name, a path such as Barn/Lamp, or an id such as #3f09a1c4be27" };
        mCommands.add({ .name = "event list", .help = "Every event, with what tells of it and what hears it", .run = list, .arguments = { { "search", "only those with this in their name", false } }, .canRun = isOpen });
        mCommands.add({ .name = "event get", .help = "What an event carries, and each object that tells of it or hears it", .run = get, .arguments = { { "name", "the event's, such as CoinTaken" } }, .canRun = isOpen });
        mCommands.add({ .name = "event actions", .help = "What an object can be told to do", .run = actions, .arguments = { object }, .canRun = isOpen });
        mCommands.add({ .name = "event act", .help = "Has an object in the game do something it can be told to", .run = act, .arguments = { object, { "action", "such as Sound.play" }, { "with", "what it takes, if it takes anything", false } }, .canRun = isPlaying });
        addLinkCommands();
        addHistoryCommands();
        CORE_ASSERT(mCommands.find("event list") != nullptr);
        CORE_ASSERT(mCommands.find("event act") != nullptr);
    }
}
