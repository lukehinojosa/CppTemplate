#include <algorithm>
#include <filesystem>
#include <optional>

#include <core/Assert.h>
#include <engine/Storage.h>
#include <objects/Component.h>

#include "CardWindow.h"
#include "Files.h"
#include "editor/Editor.h"
#include "editor/FileFacts.h"
#include "editor/FileGuess.h"
#include "editor/ReadyMades.h"

// Commands for what the game is made of: things by category, their parts, and what people ask each other for
namespace editor
{
    using Outcome = core::Result<core::Data>;

    namespace
    {
        const Argument THING = { "name", "of something in the Library, such as hero, or its file" };

        // The parts of all of them, for an argument's help
        std::string listParts()
        {
            std::string text;
            for (const PartLabel& label : getParts())
            {
                text.append(text.empty() ? "" : ", ").append(label.name);
            }
            CORE_ASSERT(!text.empty());
            return text;
        }

        std::vector<std::string> listRoles()
        {
            std::vector<std::string> names;
            std::for_each(getRoles().begin(), getRoles().end(), [&names](const RoleLabel& label) { names.emplace_back(label.name); });
            CORE_ASSERT(!names.empty());
            return names;
        }

        std::vector<std::string> listStarts()
        {
            std::vector<std::string> names;
            std::for_each(getReadyMades().begin(), getReadyMades().end(), [&names](const ReadyMade& made) { names.emplace_back(made.name); });
            CORE_ASSERT(!names.empty());
            return names;
        }

        // What there is to make things with
        core::Data describeStarts()
        {
            core::Data list = core::Data::makeList();
            for (const ReadyMade& made : getReadyMades())
            {
                core::Data shown = core::Data::makeGroup();
                shown.set("name", std::string(made.name));
                shown.set("help", made.pHelp);
                shown.set("as", std::string(made.kind));
                list.add(std::move(shown));
            }
            CORE_ASSERT(list.getCount() == getReadyMades().size());
            return list;
        }

        core::Data describeBehaviours()
        {
            core::Data list = core::Data::makeList();
            for (const Behaviour& behaviour : listBehaviours())
            {
                const objects::ComponentType* pType = objects::findComponentType(behaviour.name);
                const std::unique_ptr<objects::Component> pOne = pType != nullptr ? pType->make() : nullptr;
                core::Data values = core::Data::makeGroup();
                objects::Properties properties;
                pOne != nullptr ? pOne->visit(properties) : void();
                std::for_each(properties.getAll().begin(), properties.getAll().end(), [&values](const objects::Property& property) { values.set(property.name, std::string(property.hints.help)); });
                core::Data shown = core::Data::makeGroup();
                shown.set("name", behaviour.name);
                shown.set("help", behaviour.help);
                shown.set("own", behaviour.isOwn);
                shown.set("values", std::move(values));
                list.add(std::move(shown));
            }
            CORE_ASSERT(list.getCount() > 0);
            return list;
        }

        core::Data listNames(const std::vector<Part>& parts)
        {
            core::Data names = core::Data::makeList();
            std::for_each(parts.begin(), parts.end(), [&names](Part part) { names.add(std::string(getLabel(part).name)); });
            CORE_ASSERT(names.getCount() == parts.size());
            return names;
        }

        core::Result<std::vector<Part>> readParts(const std::string& text)
        {
            using Read = core::Result<std::vector<Part>>;
            std::vector<Part> parts;
            std::size_t at = 0;
            // Bounded: each pass reads up to one more comma
            while (at < text.size())
            {
                const std::size_t end = std::min(text.find(',', at), text.size());
                const std::size_t first = std::min(text.find_first_not_of(' ', at), end);
                const std::optional<Part> part = findPart(text.substr(first, end - first));
                if (!part.has_value())
                {
                    return Read::failure("the parts are " + listParts());
                }
                parts.push_back(*part);
                at = end + 1;
            }
            CORE_ASSERT(parts.empty() == text.empty());
            return parts;
        }

        // The component behind one of the lines of a card, by what's written there or what it's called, such as "step" or "Sound:2"
        core::Result<objects::Id> findLine(const Thing& thing, const std::string& name)
        {
            using Found = core::Result<objects::Id>;
            for (const ThingLine& line : thing.lines)
            {
                const bool isIt = line.address == name || startLarge(line.name) == startLarge(name) || objects::writeId(line.component) == name;
                if (isIt && !line.component.isNone())
                {
                    return line.component;
                }
            }
            CORE_ASSERT(!thing.path.empty());
            return Found::failure(thing.name + " has no " + name + " of its own; \"thing show\" lists what it has");
        }
    }

    std::string Editor::findThingProblem(const std::string& path) const
    {
        CORE_ASSERT(!path.empty());
        const bool isUnsaved = mScene.getPath() == path && !mScene.isSaved();
        return isUnsaved ? mScene.getName() + " is open with changes that aren't saved. Save it, and then this works." : std::string();
    }

    void Editor::showCard(const std::string& path)
    {
        CORE_ASSERT(find("Card") != nullptr);
        static_cast<CardWindow&>(*find("Card")).setThing(path);
        showBeside("Card", "Inspector");
    }

    void Editor::startAsking(const std::string& path, std::optional<Part> part, const std::string& at)
    {
        CORE_ASSERT(find("Library") != nullptr);
        const Thing* pThing = mLibrary.find(path);
        mAsking = { .title = pThing != nullptr ? "Something for " + pThing->name : "Something for the game", .request = { .id = {}, .thing = path, .part = part, .by = mAskedBy, .at = at }, .isNew = true };
        mAsking.request.text = part == Part::MOVES && !at.empty() ? "A move for " + at : std::string();
    }

    void Editor::startAnswering(const Request& request)
    {
        CORE_ASSERT(!request.id.empty());
        mAsking = { .title = "Answer", .request = request, .isAnswer = true, .isNew = true };
    }

    core::Data Editor::describeThing(const Thing& thing) const
    {
        CORE_ASSERT(!thing.path.empty());
        core::Data data = core::Data::makeGroup();
        core::Data kinds = core::Data::makeList();
        std::for_each(thing.kinds.begin(), thing.kinds.end(), [&kinds](const std::string& kind) { kinds.add(kind); });
        data.set("name", thing.name);
        data.set("path", thing.path);
        data.set("as", std::move(kinds));
        data.set("view", thing.view);
        data.set("needs", listNames(thing.listNeeds()));
        core::Data parts = core::Data::makeGroup();
        for (const PartLabel& label : getParts())
        {
            core::Data lines = core::Data::makeList();
            for (const ThingLine& line : thing.lines)
            {
                if (line.part != label.part)
                {
                    continue;
                }
                core::Data shown = core::Data::makeGroup();
                shown.set("name", line.name);
                shown.set("about", line.about);
                line.file.empty() ? void() : shown.set("file", line.file);
                line.address.empty() ? void() : shown.set("component", line.address);
                line.isStandIn ? shown.set("standsIn", true) : void();
                line.values.getCount() > 0 ? shown.set("values", line.values) : void();
                lines.add(std::move(shown));
            }
            parts.set(std::string(label.name), std::move(lines));
        }
        data.set("parts", std::move(parts));
        CORE_ASSERT(data.get("parts").getCount() == PART_COUNT);
        return data;
    }

    core::Data Editor::describeRequest(const Request& request) const
    {
        CORE_ASSERT(!request.id.empty());
        core::Data data = request.write();
        data.set("id", request.id);
        data.set("name", request.describe());
        CORE_ASSERT(data.has("id"));
        return data;
    }

    Outcome Editor::listThings(const core::Data& given)
    {
        CORE_ASSERT(mpProject != nullptr);
        const std::string kind = given.get("category").getText();
        const std::optional<Role> role = findRole(given.get("needs").getText());
        const Category* pCategory = mLibrary.findCategory(kind);
        if (!kind.empty() && pCategory == nullptr)
        {
            return Outcome::failure("there's no category " + kind + "; \"library categories\" lists them");
        }
        core::Data list = core::Data::makeList();
        for (const Thing& thing : mLibrary.getThings())
        {
            const bool isInIt = pCategory == nullptr || std::find(thing.kinds.begin(), thing.kinds.end(), pCategory->name) != thing.kinds.end();
            if (!isInIt || (role.has_value() && !thing.needs(*role)))
            {
                continue;
            }
            core::Data shown = describeThing(thing);
            shown.remove("parts");
            list.add(std::move(shown));
        }
        CORE_ASSERT(list.getCount() <= mLibrary.getThings().size());
        return list;
    }

    Outcome Editor::changeCategory(const core::Data& given)
    {
        CORE_ASSERT(given.isGroup());
        const std::string label = given.get("name").getText();
        const std::string name = engine::makeFileName(label);
        const core::Result<std::vector<Part>> parts = readParts(given.get("parts").getText());
        const Category* pKnown = mLibrary.findCategory(label);
        if (!parts.isOk())
        {
            return Outcome::failure(parts.getError());
        }
        if (given.get("remove").getFlag())
        {
            const core::Result<bool> gone = mLibrary.forgetCategory(label);
            return gone.isOk() ? Outcome(core::Data(label)) : Outcome::failure(gone.getError());
        }
        Category category = pKnown != nullptr ? *pKnown : Category{ .name = name, .label = startLarge(label), .help = {}, .parts = { Part::LOOKS } };
        category.parts = given.has("parts") ? parts.getValue() : category.parts;
        category.help = given.get("help").getText(category.help);
        const core::Result<bool> kept = mLibrary.keepCategory(category);
        CORE_ASSERT(kept.isOk() || !kept.getError().empty());
        return kept.isOk() ? Outcome(category.write()) : Outcome::failure(kept.getError());
    }

    void Editor::addLibraryCommands()
    {
        CORE_ASSERT(mCommands.find("library list") == nullptr);
        const auto hasProject = [this]() { return mpProject != nullptr; };
        const auto categories = [this](const core::Data&) -> Outcome
        {
            core::Data list = core::Data::makeList();
            for (const Category& category : mLibrary.getCategories())
            {
                core::Data shown = category.write();
                shown.set("own", category.isOwn);
                list.add(std::move(shown));
            }
            return list;
        };
        const auto undo = [this](const core::Data&) -> Outcome
        {
            const core::Result<std::string> undone = mLibrary.undo();
            return undone.isOk() ? Outcome(core::Data(undone.getValue())) : Outcome::failure(undone.getError());
        };
        mCommands.add({ .name = "library list",
                        .help = "Lists what the game is made of, or only what's in a category or still needs something from someone",
                        .run = [this](const core::Data& given) { return listThings(given); },
                        .arguments = { { "category", "such as characters", false }, { .name = "needs", .help = "only what's waiting for them", .isNeeded = false, .choices = listRoles() } },
                        .canRun = hasProject });
        mCommands.add({ .name = "library categories", .help = "Lists the categories, with the parts that each kind of thing usually has", .run = categories, .canRun = hasProject });
        mCommands.add({ .name = "library category",
                        .help = "Makes a category of the project's own, or changes which parts one has",
                        .run = [this](const core::Data& given) { return changeCategory(given); },
                        .arguments = { { "name", "such as Vehicles" }, { "parts", "with commas between them: " + listParts(), false }, { "help", "what goes in it", false }, { "remove", "whether to take it away again", false, Argument::Kind::FLAG } },
                        .canRun = hasProject });
        mCommands.add({ .name = "library undo", .help = "Takes back the last change that was made in the Library or on a card", .run = undo, .canRun = [this]() { return !mLibrary.getUndoName().empty(); } });
        mCommands.add({ .name = "library starts", .help = "Lists what \"thing new --from\" can start from", .run = [](const core::Data&) -> Outcome { return describeStarts(); }, .canRun = hasProject });
        mCommands.add({ .name = "library behaviours", .help = "Lists what things can do by themselves, with what each can be set to", .run = [](const core::Data&) -> Outcome { return describeBehaviours(); }, .canRun = hasProject });
        addThingCommands();
        addRequestCommands();
        CORE_ASSERT(mCommands.find("library list") != nullptr);
    }

    core::Result<std::string> Editor::findOrBring(const std::string& file, const Thing& thing, bool isArt)
    {
        core::Result<std::string> found = findAsset(file);
        std::error_code error;
        if (found.isOk() || !std::filesystem::is_regular_file(file, error))
        {
            return found;
        }
        const std::string folder = ProjectFiles::findFolder(thing.path);
        const std::string there = folder + "/" + std::filesystem::path(file).filename().string();
        CORE_ASSERT(!folder.empty());
        if (mFiles.find(there) != nullptr)
        {
            const bool isSame = describeContents(mFiles.getFolder() + "/" + there) == describeContents(file);
            return isSame ? core::Result<std::string>(there) : core::Result<std::string>::failure("there's another " + there + " already; give yours another name, or use that one");
        }
        const Importer::Wish wish = { .kinds = isArt ? thing.kinds : std::vector<std::string>(), .view = isArt ? thing.view : std::string() };
        CORE_ASSERT(isArt || wish.kinds.empty());
        return mImporter.bringIn(file, folder, wish);
    }

    Outcome Editor::startAdding(const core::Data& given)
    {
        CORE_ASSERT(mpProject != nullptr);
        const core::Result<const Thing*> thing = mLibrary.findNamed(given.get("name").getText());
        const std::optional<Part> part = findPart(given.get("part").getText());
        if (!thing.isOk() || !part.has_value())
        {
            return Outcome::failure(thing.isOk() ? "the parts are " + listParts() : thing.getError());
        }
        const std::string what = given.get("what").getText();
        core::Data started = given;
        CORE_ASSERT(started.isGroup());
        const bool isArt = *part == Part::LOOKS || *part == Part::MOVES;
        const bool isFile = isArt || (*part == Part::SOUNDS && what.find('.') != std::string::npos);
        const core::Result<std::string> found = isFile ? findOrBring(what, *thing.getValue(), isArt) : core::Result<std::string>(what);
        if (!found.isOk())
        {
            return Outcome::failure(found.getError());
        }
        started.set("what", found.getValue());
        started.set("path", thing.getValue()->path);
        started.set("part", std::string(getLabel(*part == Part::MOVES ? Part::LOOKS : *part).name)); // Which come with it
        return started;
    }

    std::optional<Outcome> Editor::finishAdding(const core::Data& started)
    {
        CORE_ASSERT(started.isGroup());
        const std::string path = started.get("path").getText();
        const std::string what = started.get("what").getText();
        const Thing* pThing = mLibrary.find(path);
        if (pThing == nullptr)
        {
            return Outcome::failure(path + " is no longer there");
        }
        const bool isArt = mFiles.find(what) != nullptr && FileFacts::findSort(what) != FileFacts::Sort::SOUND && !engine::EffectDesign::isOne(what);
        const bool isReady = !isArt || (mImporter.isKnown(what) && !mImporter.isBusy(what));
        if (!isReady || (started.has("at") && !pThing->isWhole)) // Marks need its moves
        {
            return std::nullopt;
        }
        const std::string replaced = started.get("replaces").getText();
        const core::Result<objects::Id> line = replaced.empty() ? core::Result<objects::Id>(objects::Id()) : findLine(*pThing, replaced);
        if (!line.isOk())
        {
            return Outcome::failure(line.getError());
        }
        const Library::Addition addition = { .part = *findPart(started.get("part").getText()), .what = what, .when = started.get("when").getText(), .at = started.get("at").getText(), .replaced = line.getValue(), .request = started.get("request").getText() };
        const Library::Changed added = mLibrary.add(path, addition);
        if (!added.isOk())
        {
            return Outcome::failure(added.getError());
        }
        static_cast<CardWindow&>(*find("Card")).noteMoved(path, added.getValue());
        const Thing* pNow = mLibrary.find(added.getValue());
        CORE_ASSERT(pNow != nullptr);
        return describeThing(*pNow);
    }

    Outcome Editor::changeLine(const core::Data& given, bool isDropped)
    {
        CORE_ASSERT(given.isGroup());
        const core::Result<const Thing*> thing = mLibrary.findNamed(given.get("name").getText());
        const core::Result<objects::Id> line = thing.isOk() ? findLine(*thing.getValue(), given.get("what").getText()) : core::Result<objects::Id>::failure(thing.getError());
        if (!line.isOk())
        {
            return Outcome::failure(line.getError());
        }
        const std::string path = thing.getValue()->path;
        const Library::Changed changed = isDropped ? mLibrary.drop(path, line.getValue()) : mLibrary.setWhen(path, line.getValue(), given.get("when").getText());
        CORE_ASSERT(changed.isOk() || !changed.getError().empty());
        return changed.isOk() ? Outcome(describeThing(*mLibrary.find(changed.getValue()))) : Outcome::failure(changed.getError());
    }

    Outcome Editor::setInThing(const core::Data& given)
    {
        const core::Result<const Thing*> thing = mLibrary.findNamed(given.get("name").getText());
        const std::string what = given.get("what").getText();
        const std::size_t dot = what.rfind('.');
        if (!thing.isOk() || dot == std::string::npos || dot == 0 || dot + 1 == what.size())
        {
            return Outcome::failure(thing.isOk() ? "say which value of what, such as Door.needs; \"thing show\" lists them" : thing.getError());
        }
        const core::Result<objects::Id> line = findLine(*thing.getValue(), what.substr(0, dot));
        if (!line.isOk())
        {
            return Outcome::failure(line.getError());
        }
        const Library::Changed changed = mLibrary.set(std::string(thing.getValue()->path), { .component = line.getValue(), .value = what.substr(dot + 1), .to = given.get("to").getText(), .isTyped = true });
        CORE_ASSERT(changed.isOk() || !changed.getError().empty());
        return changed.isOk() ? Outcome(describeThing(*mLibrary.find(changed.getValue()))) : Outcome::failure(changed.getError());
    }

    void Editor::addThingCommands()
    {
        const auto hasProject = [this]() { return mpProject != nullptr; };
        const auto withThing = [this](const core::Data& given, bool isShown) -> Outcome
        {
            const core::Result<const Thing*> thing = mLibrary.findNamed(given.get("name").getText());
            if (thing.isOk() && isShown)
            {
                showCard(thing.getValue()->path);
            }
            return thing.isOk() ? Outcome(core::Data(thing.getValue()->path)) : Outcome::failure(thing.getError());
        };
        const auto finishShow = [this](const core::Data& started) -> std::optional<Outcome>
        {
            const Thing* pThing = mLibrary.find(started.getText());
            const bool isWaiting = pThing != nullptr && !pThing->isWhole;
            return isWaiting ? std::nullopt : std::optional(pThing != nullptr ? Outcome(describeThing(*pThing)) : Outcome::failure(started.getText() + " is no longer there"));
        };
        const auto make = [this](const core::Data& given) -> Outcome
        {
            const core::Result<std::vector<std::string>> kinds = readKinds(given.get("as").getText());
            const Library::Changed made = kinds.isOk() ? mLibrary.make(given.get("name").getText(), kinds.getValue(), given.get("view").getText(), given.get("from").getText()) : Library::Changed::failure(kinds.getError());
            if (made.isOk())
            {
                showCard(made.getValue());
            }
            return made.isOk() ? Outcome(core::Data(made.getValue())) : Outcome::failure(made.getError());
        };
        const auto sort = [this](const core::Data& given) -> Outcome
        {
            const core::Result<const Thing*> thing = mLibrary.findNamed(given.get("name").getText());
            const core::Result<std::vector<std::string>> kinds = readKinds(given.get("as").getText());
            if (!thing.isOk() || !kinds.isOk())
            {
                return Outcome::failure(thing.isOk() ? kinds.getError() : thing.getError());
            }
            const std::string path = thing.getValue()->path;
            const core::Result<bool> sorted = mLibrary.sort(path, kinds.getValue());
            return sorted.isOk() ? Outcome(describeThing(*mLibrary.find(path))) : Outcome::failure(sorted.getError());
        };
        std::vector<std::string> views;
        std::for_each(getFileViews().begin(), getFileViews().end(), [&views](const FileLabel& label) { views.emplace_back(label.name); });
        mCommands.add({ .name = "thing show", .help = "Says all that something in the Library has, by part, and what it still needs", .run = [withThing](const core::Data& given) { return withThing(given, false); }, .arguments = { THING }, .finish = finishShow, .canRun = hasProject });
        mCommands.add({ .name = "thing open", .help = "Shows something's card", .run = [withThing](const core::Data& given) { return withThing(given, true); }, .arguments = { THING }, .canRun = hasProject });
        mCommands.add({ .name = "thing new",
                        .help = "Makes something new, which looks like something plain until there's art of it",
                        .run = make,
                        .arguments = { { "name", "such as Shopkeeper" }, { "as", "its category, or several with commas between them", false }, { .name = "view", .help = "where it's seen from", .isNeeded = false, .choices = views }, { .name = "from", .help = "something that works at once to start from", .isNeeded = false, .choices = listStarts() } },
                        .canRun = hasProject });
        mCommands.add({ .name = "thing sort", .help = "Puts something in another category", .run = sort, .arguments = { THING, { "as", "the category, or several with commas between them" } }, .canRun = hasProject });
        addPartCommands();
        CORE_ASSERT(mCommands.find("thing new") != nullptr);
    }

    void Editor::addPartCommands()
    {
        const auto hasProject = [this]() { return mpProject != nullptr; };
        CORE_ASSERT(mCommands.find("thing add") == nullptr);
        mCommands.add({ .name = "thing add",
                        .help = "Gives something a part, or another in its place. Whatever was asked for that it is, is done with.",
                        .run = [this](const core::Data& given) { return startAdding(given); },
                        .arguments = { THING,
                                       { "part", "one of " + listParts() },
                                       { "what", "a drawing, a model or a sound, from the project or anywhere; the name of an effect such as dust, or of a behaviour; a body (none, still, moves or walks); or yes for controls" },
                                       { "at", "for a sound or an effect: where in a move, such as walk:2,6 for two of its frames", false },
                                       { "when", "or with what: a move such as jump, a mark such as footstep, an event such as Opened, or always, start or told", false },
                                       { "replaces", "what it takes the place of, such as Sound:2", false },
                                       { "request", "the one it's for", false } },
                        .finish = [this](const core::Data& started) { return finishAdding(started); },
                        .canRun = hasProject });
        mCommands.add({ .name = "thing drop", .help = "Takes a part away from something", .run = [this](const core::Data& given) { return changeLine(given, true); }, .arguments = { THING, { "what", "such as step, or Sound:2" } }, .canRun = hasProject });
        mCommands.add({ .name = "thing when", .help = "Has a sound or an effect go off with something else", .run = [this](const core::Data& given) { return changeLine(given, false); }, .arguments = { THING, { "what", "such as step, or Sound:2" }, { "when", "a move, a mark, an event such as Opened, or always, start or told" } }, .canRun = hasProject });
        mCommands.add({ .name = "thing set",
                        .help = "Changes what a behaviour of something is set to, or any other part of it that has values",
                        .run = [this](const core::Data& given) { return setInThing(given); },
                        .arguments = { THING, { "what", "which value of what, such as Door.needs" }, { "to", "such as key, 1.5, yes, or [\"Hello!\", \"Bye!\"] for a list" } },
                        .canRun = hasProject });
        CORE_ASSERT(mCommands.find("thing add") != nullptr);
    }

    Outcome Editor::addRequest(const core::Data& given)
    {
        CORE_ASSERT(given.isGroup());
        const std::string name = given.get("name").getText();
        const core::Result<const Thing*> thing = name.empty() ? core::Result<const Thing*>(nullptr) : mLibrary.findNamed(name);
        const std::optional<Part> part = findPart(given.get("part").getText());
        if (!thing.isOk() || (given.has("part") && !part.has_value()))
        {
            return Outcome::failure(thing.isOk() ? "the parts are " + listParts() : thing.getError());
        }
        const Request request = { .id = {}, .thing = thing.getValue() != nullptr ? thing.getValue()->path : std::string(), .part = part, .text = given.get("text").getText(), .by = findRole(given.get("by").getText()), .at = given.get("at").getText() };
        const core::Result<std::string> added = mLibrary.ask(request);
        CORE_ASSERT(added.isOk() || !added.getError().empty());
        return added.isOk() ? Outcome(core::Data(added.getValue())) : Outcome::failure(added.getError());
    }

    core::Result<const Request*> Editor::findRequest(const std::string& text) const
    {
        using Found = core::Result<const Request*>;
        std::vector<const Request*> fits;
        for (const Request& request : mLibrary.getRequests().getAll())
        {
            request.id == text || request.describe() == text ? fits.push_back(&request) : void();
        }
        CORE_ASSERT(fits.size() <= mLibrary.getRequests().getAll().size());
        return fits.size() == 1 ? Found(fits.front()) : Found::failure("there's no request " + text + "; \"request list\" gives their Ids");
    }

    void Editor::addRequestCommands()
    {
        CORE_ASSERT(mCommands.find("thing add") != nullptr);
        const auto hasProject = [this]() { return mpProject != nullptr; };
        const Argument request = { "request", "its Id, from \"request list\"" };
        const auto list = [this](const core::Data& given) -> Outcome
        {
            const std::optional<Role> role = findRole(given.get("for").getText());
            core::Data all = core::Data::makeList();
            for (const Request& each : mLibrary.getRequests().getAll())
            {
                const bool isTheirs = !each.part.has_value() || getLabel(*each.part).role == role;
                if (!role.has_value() || isTheirs)
                {
                    all.add(describeRequest(each));
                }
            }
            return all;
        };
        const auto answer = [this](const core::Data& given) -> Outcome
        {
            const core::Result<const Request*> found = findRequest(given.get("request").getText());
            const core::Result<bool> answered = found.isOk() ? mLibrary.answer(std::string(found.getValue()->id), given.get("text").getText()) : core::Result<bool>::failure(found.getError());
            return answered.isOk() ? Outcome(given.get("request")) : Outcome::failure(answered.getError());
        };
        const auto finish = [this](const core::Data& given) -> Outcome
        {
            const core::Result<const Request*> found = findRequest(given.get("request").getText());
            const core::Result<bool> done = found.isOk() ? mLibrary.finish(std::string(found.getValue()->id)) : core::Result<bool>::failure(found.getError());
            return done.isOk() ? Outcome(given.get("request")) : Outcome::failure(done.getError());
        };
        mCommands.add({ .name = "request list", .help = "Lists what people have asked each other for", .run = list, .arguments = { { .name = "for", .help = "only what they could do", .isNeeded = false, .choices = listRoles() } }, .canRun = hasProject });
        mCommands.add({ .name = "request add",
                        .help = "Asks whoever works on the game for something. It's kept in the project, so they all see it.",
                        .run = [this](const core::Data& given) { return addRequest(given); },
                        .arguments = { { "text", "what's needed, in your own words" },
                                       { "name", "what it's for, such as hero", false },
                                       { "part", "which part of that: " + listParts(), false },
                                       { "at", "the moment it's for, such as walk:2,6 or jump", false },
                                       { .name = "by", .help = "who asks", .isNeeded = false, .choices = listRoles() } },
                        .canRun = hasProject });
        mCommands.add({ .name = "request answer", .help = "Writes something back", .run = answer, .arguments = { request, { "text", "what to say" } }, .canRun = hasProject });
        mCommands.add({ .name = "request done", .help = "Takes a request off the list", .run = finish, .arguments = { request }, .canRun = hasProject });
        CORE_ASSERT(mCommands.find("request add") != nullptr);
    }
}
