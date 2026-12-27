#include "editor/Library.h"

#include <algorithm>
#include <cstdlib>
#include <filesystem>

#include <core/Assert.h>
#include <engine/EffectDesign.h>
#include <engine/Storage.h>
#include <objects/Cue.h>
#include <objects/HandChange.h>
#include <objects/MoveNames.h>
#include <objects/World.h>

#include "Files.h"
#include "ThingEdits.h"
#include "editor/Edits.h"
#include "editor/FileFacts.h"
#include "editor/FileGuess.h"
#include "editor/Importer.h"
#include "editor/ProjectFiles.h"
#include "editor/ReadyMades.h"

// Changes to the files of what's in the Library
namespace editor
{
    using objects::GameObject;
    using objects::World;
    using Outcome = Library::Outcome;
    using Changed = Library::Changed;

    namespace
    {
        constexpr const char* PREFAB = ".prefab";
        constexpr const char* IMPORT = ".import";

        std::string getStem(const std::string& path)
        {
            return std::filesystem::path(path).stem().string();
        }

        // Where in a move, such as "walk:2,6"
        struct Spot
        {
            std::string move;
            std::vector<float> places;
        };

        core::Result<Spot> readSpot(const std::string& text)
        {
            using Read = core::Result<Spot>;
            const std::size_t colon = text.rfind(':');
            if (colon == 0 || colon == std::string::npos || colon + 1 == text.size())
            {
                return Read::failure("say where in which move, such as walk:2,6 for its second and sixth frame");
            }
            Spot spot = { .move = text.substr(0, colon), .places = {} };
            std::size_t at = colon + 1;
            // Bounded: each pass reads up to one more comma
            while (at < text.size())
            {
                const std::size_t end = std::min(text.find(',', at), text.size());
                const std::string one = text.substr(at, end - at);
                char* pEnd = nullptr;
                const float place = std::strtof(one.c_str(), &pEnd);
                if (one.empty() || pEnd != one.c_str() + one.size() || place < 0.0f)
                {
                    return Read::failure("\"" + one + "\" isn't a place in a move");
                }
                spot.places.push_back(place);
                at = end + 1;
            }
            CORE_ASSERT(!spot.places.empty());
            return spot;
        }

        [[nodiscard]] bool isYes(const std::string& text)
        {
            CORE_ASSERT(text.size() < 1000);
            return text != "no" && text != "off" && text != "none" && text != "false";
        }
    }

    Changed Library::make(const std::string& name, const std::vector<std::string>& kinds, const std::string& view, const std::string& from)
    {
        if (name.empty() || !ProjectFiles::isNameFine(name))
        {
            return Changed::failure(name.empty() ? "it needs a name" : "a file can't be called " + name + " on every computer");
        }
        const ReadyMade* pFrom = findReadyMade(from);
        if (!from.empty() && pFrom == nullptr)
        {
            return Changed::failure("there's no " + from + " to start from; \"library starts\" lists what there is");
        }
        followProject();
        const std::vector<std::string> wanted = !kinds.empty() ? kinds : std::vector<std::string>{ pFrom != nullptr ? std::string(pFrom->kind) : "other" };
        const std::string path = findPlace(name, wanted);
        if (mFiles.find(path) != nullptr)
        {
            return Changed::failure("there's a " + name + " already, at " + path);
        }
        World world;
        GameObject& root = world.add(startLarge(name));
        pFrom != nullptr ? pFrom->make(root, view) : putStandIn(root, wanted, view);
        const auto write = [this, &world, &path, &wanted, &view]() -> Outcome
        {
            if (!writeFile(path, world.save().write() + "\n"))
            {
                return Outcome::failure("couldn't write to " + path);
            }
            engine::FileChoices choices;
            choices.kinds = wanted;
            choices.view = view;
            return mImporter.choose(path, choices);
        };
        const Outcome made = doStep("New " + startLarge(name), { path, path + IMPORT }, write);
        CORE_ASSERT(!made.isOk() || find(path) != nullptr);
        return made.isOk() ? Changed(path) : Changed::failure(made.getError());
    }

    Outcome Library::sort(const std::string& path, const std::vector<std::string>& kinds)
    {
        const Thing* pThing = find(path);
        if (pThing == nullptr || kinds.empty())
        {
            return Outcome::failure(pThing == nullptr ? path + " is no longer there" : "it has to be something, even if that's \"other\"");
        }
        engine::FileChoices choices = mImporter.getChoices(path);
        choices.kinds = kinds;
        CORE_ASSERT(!choices.kinds.empty());
        return doStep("What " + pThing->name + " Is", { path + IMPORT }, [this, &path, &choices]() { return mImporter.choose(path, choices); });
    }

    Outcome Library::addPart(GameObject& root, const Thing& thing, const Addition& addition, const std::string& when) const
    {
        const std::string guess = !when.empty() ? when : guessWhen(root, addition.what, thing.kinds);
        const bool isFile = addition.part == Part::EFFECTS && engine::EffectDesign::isOne(addition.what);
        const core::Result<engine::EffectDesign> design = isFile ? engine::EffectDesign::load(mFolder + "/" + addition.what) : engine::EffectDesign{};
        const std::string moment = guess == WHEN_TOLD && design.isOk() && design.getValue().isForLasting() ? ALWAYS : guess; // Such as a flame
        CORE_ASSERT(!addition.what.empty());
        switch (addition.part)
        {
            case Part::LOOKS: return putLooks(root, addition.what, thing.view);
            case Part::MOVES: return Outcome::failure("moves come with how it looks: a drawing or a model that has some");
            case Part::SOUNDS: putSound(root, addition.what, moment, addition.replaced); return true;
            case Part::EFFECTS: putEffect(root, addition.what, moment, addition.replaced); return true;
            case Part::BODY:
            {
                const FileLabel* pBody = findLabel(getFileBodies(), addition.what);
                if (pBody == nullptr)
                {
                    return Outcome::failure("a body is none, still, moves or walks");
                }
                putBody(root, std::string(pBody->name), thing.view);
                return true;
            }
            case Part::BEHAVIOURS: return putBehaviour(root, addition.what, thing.view, thing.kinds);
            case Part::CONTROLS: putControls(root, isYes(addition.what), thing.view); return true;
            case Part::EVENTS: return Outcome::failure("what's done about an event is set in the Event System window");
        }
        CORE_ASSERT(false);
        return false;
    }

    Changed Library::add(const std::string& path, const Addition& addition)
    {
        const Thing* pFound = find(path);
        if (pFound == nullptr || addition.what.empty())
        {
            return Changed::failure(pFound == nullptr ? path + " is no longer there" : "say what to add");
        }
        const Thing thing = *pFound;
        const FileFacts::Sort sort = FileFacts::findSort(addition.what);
        const bool isFile = addition.part == Part::LOOKS || ((addition.part == Part::SOUNDS || addition.part == Part::EFFECTS) && addition.what.find('.') != std::string::npos);
        const bool isOther = (addition.part == Part::SOUNDS && sort != FileFacts::Sort::SOUND) || (addition.part == Part::EFFECTS && !engine::EffectDesign::isOne(addition.what));
        if (isFile && (mFiles.find(addition.what) == nullptr || isOther))
        {
            return Changed::failure(mFiles.find(addition.what) == nullptr ? "there's no " + addition.what + " in the project" : addition.what + (addition.part == Part::SOUNDS ? " isn't a sound" : " isn't an effect"));
        }
        if (addition.part == Part::LOOKS && thing.path == addition.what)
        {
            return Changed::failure("it looks like that already");
        }
        const auto act = [this, &thing, &addition](GameObject& root) -> Outcome
        {
            std::string when = addition.when;
            if (!addition.at.empty())
            {
                const core::Result<std::string> marked = mark(thing, addition.at, getStem(addition.what));
                if (!marked.isOk())
                {
                    return Outcome::failure(marked.getError());
                }
                when = marked.getValue();
            }
            return addPart(root, thing, addition, when);
        };
        const Changed changed = change(path, "Add to " + thing.name, act);
        if (changed.isOk())
        {
            finishFor(path, changed.getValue(), addition);
        }
        CORE_ASSERT(changed.isOk() || !changed.getError().empty());
        return changed;
    }

    Changed Library::setWhen(const std::string& path, objects::Id component, const std::string& when)
    {
        const Thing* pThing = find(path);
        CORE_ASSERT(!component.isNone());
        return change(path, "Change " + (pThing != nullptr ? pThing->name : path), [component, &when](GameObject& root) { return editor::setWhen(root, component, when); });
    }

    Changed Library::drop(const std::string& path, objects::Id component)
    {
        const Thing* pThing = find(path);
        CORE_ASSERT(!component.isNone());
        return change(path, "Take from " + (pThing != nullptr ? pThing->name : path), [component](GameObject& root) { return dropComponent(root, component); });
    }

    Changed Library::set(const std::string& path, const Setting& setting)
    {
        const Thing* pThing = find(path);
        const auto act = [&setting](GameObject& root) -> Outcome
        {
            objects::Object* pFound = root.getWorld().find(setting.component);
            const objects::Properties values = pFound != nullptr ? objects::listValues(*pFound) : objects::Properties();
            const auto it = std::find_if(values.getAll().begin(), values.getAll().end(), [&setting](const objects::Property& property) { return objects::isSameName(property.name, setting.value); });
            if (pFound == nullptr || it == values.getAll().end())
            {
                return Outcome::failure(pFound == nullptr ? "it's no longer there" : pFound->getType() + " has no value called " + setting.value);
            }
            const core::Result<core::Data> read = setting.isTyped ? objects::readTyped(*it, setting.to.getText(), root.getWorld()) : core::Result<core::Data>(setting.to);
            const std::string problem = read.isOk() ? it->findProblem(read.getValue()) : read.getError();
            if (!problem.empty())
            {
                return Outcome::failure(setting.value + " " + problem);
            }
            core::Data given = core::Data::makeGroup();
            given.set(it->name, read.getValue());
            objects::setValues(*pFound, given);
            return true;
        };
        CORE_ASSERT(!setting.value.empty());
        return change(path, "Change " + (pThing != nullptr ? pThing->name : path), act);
    }

    Changed Library::change(const std::string& path, const std::string& name, const Act& act)
    {
        const Thing* pFound = find(path);
        if (pFound == nullptr)
        {
            return Changed::failure(path + " is no longer there");
        }
        const Thing thing = *pFound; // As the list is made again meanwhile
        const std::string to = thing.isFile() ? findFree(ProjectFiles::findFolder(path), getStem(path)) : path;
        const std::string problem = mLinks.findProblem(to);
        if (!problem.empty())
        {
            return Changed::failure(problem);
        }
        std::vector<std::string> paths = { to, to + IMPORT };
        for (const ThingLine& line : thing.lines)
        {
            const bool isLook = line.part == Part::LOOKS && !line.file.empty() && std::find(paths.begin(), paths.end(), line.file + IMPORT) == paths.end();
            isLook ? paths.push_back(line.file + IMPORT) : void(); // Where its marks are
        }
        const Outcome done = doStep(name, paths, [this, &thing, &to, &act]() { return rewrite(thing, to, act); });
        CORE_ASSERT(to.ends_with(PREFAB));
        return done.isOk() ? Changed(to) : Changed::failure(done.getError());
    }

    Outcome Library::fill(World& world, const Thing& thing) const
    {
        CORE_ASSERT(world.getRoots().empty());
        if (thing.isFile())
        {
            Edits edits; // Which knows how files are put in a world
            edits.setWorld(&world);
            const core::Result<objects::Id> added = edits.addFile(thing.path);
            edits.setWorld(nullptr);
            if (!added.isOk())
            {
                return Outcome::failure(added.getError());
            }
            world.getRoots().front()->setName(thing.name);
            return true;
        }
        const core::Result<core::Data> data = core::Data::read(readWhole(mFolder + "/" + thing.path));
        Outcome loaded = data.isOk() ? world.load(data.getValue()) : Outcome::failure(data.getError());
        const bool isOne = loaded.isOk() && world.getRoots().size() == 1;
        CORE_ASSERT(!thing.path.empty());
        return isOne || !loaded.isOk() ? loaded : Outcome::failure(thing.path + " isn't one object with the rest inside it");
    }

    Outcome Library::rewrite(const Thing& thing, const std::string& to, const Act& act)
    {
        World world;
        Outcome filled = fill(world, thing);
        if (!filled.isOk())
        {
            return filled;
        }
        Outcome acted = act(*world.getRoots().front());
        if (!acted.isOk())
        {
            return acted;
        }
        if (!writeFile(to, world.save().write() + "\n"))
        {
            return Outcome::failure("couldn't write to " + to);
        }
        CORE_ASSERT(mFiles.find(to) != nullptr);
        if (!thing.isFile())
        {
            return true;
        }
        engine::FileChoices choices;
        choices.kinds = thing.kinds;
        choices.view = thing.view;
        return mImporter.choose(to, choices);
    }

    core::Result<std::string> Library::mark(const Thing& thing, const std::string& at, const std::string& what)
    {
        using Marked = core::Result<std::string>;
        const core::Result<Spot> spot = readSpot(at);
        const auto moves = std::find_if(thing.lines.begin(), thing.lines.end(), [](const ThingLine& line) { return line.part == Part::MOVES && !line.file.empty(); });
        const FileFacts* pFacts = spot.isOk() && moves != thing.lines.end() ? mImporter.findFacts(moves->file) : nullptr;
        if (pFacts == nullptr)
        {
            return Marked::failure(spot.isOk() ? thing.name + " has no moves of its own yet for that to be in" : spot.getError());
        }
        engine::FileChoices choices = mImporter.getChoices(moves->file);
        const std::vector<FileFacts::Move> named = pFacts->listMoves(choices);
        const auto it = std::find_if(named.begin(), named.end(), [&spot](const FileFacts::Move& move) { return objects::isSameName(move.name, spot.getValue().move); });
        if (it == named.end() || it->from.empty())
        {
            return Marked::failure(thing.name + " has no move called " + spot.getValue().move);
        }
        const FileFacts::Move& move = pFacts->moves[(std::size_t)(it - named.begin())]; // As fast as the file has it
        const bool isStep = objects::isSameName(it->name, "walk") || objects::isSameName(it->name, "run");
        const std::string name = isStep ? "footstep" : what;
        const engine::MoveChoices* pChosen = choices.findMove(it->from);
        std::vector<engine::AnimationEvent> marks = pChosen != nullptr && pChosen->marks.has_value() ? *pChosen->marks : move.marks;
        std::erase_if(marks, [&name](const engine::AnimationEvent& mark) { return mark.name == name; });
        for (const float place : spot.getValue().places)
        {
            const float seconds = move.frames > 0 ? (place - 1.0f) / (float)move.frames * move.seconds : place;
            if (seconds < 0.0f || seconds >= move.seconds)
            {
                return Marked::failure(move.frames > 0 ? it->name + " has frames 1 to " + std::to_string(move.frames) : it->name + " isn't as long as that; it's in seconds for a model");
            }
            marks.push_back({ .seconds = seconds, .name = name });
        }
        std::sort(marks.begin(), marks.end(), [](const engine::AnimationEvent& one, const engine::AnimationEvent& other) { return one.seconds < other.seconds; });
        choices.changeMove(it->from).marks = std::move(marks);
        const Outcome chosen = mImporter.choose(moves->file, choices);
        CORE_ASSERT(!name.empty());
        return chosen.isOk() ? Marked(name) : Marked::failure(chosen.getError());
    }

    void Library::finishFor(const std::string& before, const std::string& after, const Addition& addition)
    {
        const std::vector<Request> all = mRequests.getAll();
        Step step = mSteps.empty() ? Step() : mSteps.back(); // So that undoing it brings them back too
        std::vector<const Request*> same;
        for (const Request& request : all)
        {
            request.isFor(before, addition.part) ? same.push_back(&request) : void();
        }
        for (const Request& request : all)
        {
            const bool isMoment = !request.at.empty() ? request.at == addition.at || request.at == addition.when : same.size() == 1;
            const std::string file = mRequests.findPath(request.id);
            const std::optional<std::string> was = readFile(file);
            const bool isDone = request.id == addition.request || (addition.request.empty() && request.isFor(before, addition.part) && isMoment);
            if (isDone)
            {
                (void)mRequests.remove(request.id);
            }
            else if (request.thing == before && before != after) // It has a prefab from now on
            {
                Request moved = request;
                moved.thing = after;
                (void)mRequests.change(moved);
            }
            const std::optional<std::string> now = readFile(file);
            now != was ? step.files.push_back({ .path = file, .before = was, .after = now }) : void();
        }
        mSteps.empty() ? void() : (void)(mSteps.back() = std::move(step));
        readAll();
        CORE_ASSERT(find(after) != nullptr);
    }

    core::Result<std::string> Library::noteAsked(core::Result<std::string> id)
    {
        CORE_ASSERT(id.isOk() || !id.getError().empty());
        readAll();
        return id;
    }

    Outcome Library::answer(const std::string& id, const std::string& text)
    {
        const Request* pRequest = mRequests.find(id);
        if (pRequest == nullptr)
        {
            return Outcome::failure("there's no request " + id);
        }
        Request answered = *pRequest;
        answered.answer = text;
        const Outcome changed = mRequests.change(answered);
        CORE_ASSERT(!changed.isOk() || mRequests.find(id)->answer == text);
        readAll();
        return changed;
    }

    Outcome Library::finish(const std::string& id)
    {
        const Outcome removed = mRequests.remove(id);
        CORE_ASSERT(!removed.isOk() || mRequests.find(id) == nullptr);
        readAll();
        return removed;
    }

    Outcome Library::writeCategories(const std::string& without, const Category* pAdded)
    {
        core::Data list = core::Data::makeList();
        for (const Category& known : mCategories)
        {
            if (known.isOwn && known.name != without)
            {
                list.add(known.write());
            }
        }
        if (pAdded != nullptr)
        {
            list.add(pAdded->write());
        }
        core::Data data = core::Data::makeGroup();
        data.set("categories", std::move(list));
        CORE_ASSERT(!without.empty());
        return writeFile(FILE, data.write() + "\n") ? Outcome(true) : Outcome::failure("couldn't write to " + std::string(FILE));
    }

    Outcome Library::keepCategory(const Category& category)
    {
        if (category.name.empty() || category.label.empty())
        {
            return Outcome::failure("a category needs a name");
        }
        const Outcome kept = doStep("Category " + category.label, { FILE }, [this, &category]() { return writeCategories(category.name, &category); });
        CORE_ASSERT(!kept.isOk() || findCategory(category.name) != nullptr);
        return kept;
    }

    Outcome Library::forgetCategory(const std::string& name)
    {
        const Category* pCategory = findCategory(name);
        if (pCategory == nullptr || !pCategory->isOwn)
        {
            return Outcome::failure(pCategory == nullptr ? "there's no category " + name : pCategory->label + " is always there");
        }
        const std::string kept = pCategory->name;
        CORE_ASSERT(!kept.empty());
        return doStep("Take Away " + pCategory->label, { FILE }, [this, &kept]() { return writeCategories(kept, nullptr); });
    }

    std::string Library::findFree(const std::string& folder, const std::string& name) const
    {
        constexpr int MOST_TRIED = 1000;
        const std::string start = (folder.empty() ? std::string(ProjectFiles::ASSETS) : folder) + "/" + name;
        std::string path = start + PREFAB;
        for (int i = 2; i < MOST_TRIED && mFiles.find(path) != nullptr; i++)
        {
            path = start + " " + std::to_string(i) + PREFAB;
        }
        CORE_ASSERT(path.ends_with(PREFAB));
        return path;
    }

    std::string Library::findPlace(const std::string& name, const std::vector<std::string>& kinds) const
    {
        std::map<std::string, int> counts;
        for (const Thing& thing : mThings)
        {
            const bool isAlike = !thing.isFile() && std::find(thing.kinds.begin(), thing.kinds.end(), kinds.front()) != thing.kinds.end();
            counts[ProjectFiles::findFolder(thing.path)] += thing.isFile() ? 0 : isAlike ? 100 : 1;
        }
        const auto most = std::max_element(counts.begin(), counts.end(), [](const std::pair<const std::string, int>& one, const std::pair<const std::string, int>& other) { return one.second < other.second; });
        const std::string folder = most != counts.end() && most->second > 0 ? most->first : "assets/prefabs";
        CORE_ASSERT(!folder.empty());
        return folder + "/" + name + PREFAB;
    }

    std::optional<std::string> Library::readFile(const std::string& path) const
    {
        const std::string file = mFolder + "/" + path;
        CORE_ASSERT(!path.empty());
        return getFileTime(file) != 0 ? std::optional(readWhole(file)) : std::nullopt;
    }

    void Library::noteWritten(const std::string& path)
    {
        const bool isImport = path.ends_with(IMPORT);
        const std::string about = isImport ? path.substr(0, path.size() - std::string_view(IMPORT).size()) : path;
        mLinks.onChanged(mFiles.lookAgain());
        CORE_ASSERT(!about.empty());
        if (ProjectFiles::isAsset(about) && mFiles.find(about) != nullptr)
        {
            mFiles.hurry(about); // As it's shown from beside the built games
        }
    }

    bool Library::writeFile(const std::string& path, const std::optional<std::string>& text)
    {
        const std::string file = mFolder + "/" + path;
        if (!CORE_ASSERT(!mFolder.empty()))
        {
            return false;
        }
        if (text.has_value())
        {
            const bool isWritten = engine::writeText(file, *text);
            noteWritten(path);
            return isWritten;
        }
        if (mFiles.find(path) != nullptr)
        {
            const Outcome removed = mFiles.remove(path); // Into the trash, with what's beside it
            noteWritten(path);
            return removed.isOk();
        }
        std::error_code error;
        std::filesystem::remove(file, error);
        noteWritten(path);
        return !error;
    }

    Outcome Library::doStep(const std::string& name, const std::vector<std::string>& paths, const std::function<Outcome()>& act)
    {
        constexpr std::size_t MOST_KEPT = 100;
        followProject();
        Step step = { .name = name, .files = {} };
        std::for_each(paths.begin(), paths.end(), [this, &step](const std::string& path) { step.files.push_back({ .path = path, .before = readFile(path), .after = {} }); });
        const Outcome done = act();
        for (FileChange& file : step.files)
        {
            file.after = readFile(file.path);
            if (!done.isOk() && file.after != file.before)
            {
                (void)writeFile(file.path, file.before);
            }
        }
        std::erase_if(step.files, [](const FileChange& file) { return file.after == file.before; });
        if (done.isOk() && !step.files.empty())
        {
            mSteps.push_back(std::move(step));
            mSteps.size() > MOST_KEPT ? (void)mSteps.erase(mSteps.begin()) : void();
        }
        readAll();
        CORE_ASSERT(mSteps.size() <= MOST_KEPT);
        return done;
    }

    core::Result<std::string> Library::undo()
    {
        using Undone = core::Result<std::string>;
        if (mSteps.empty())
        {
            return Undone::failure("nothing was changed here yet");
        }
        const Step step = mSteps.back();
        for (const FileChange& file : step.files)
        {
            const std::string problem = file.path.ends_with(PREFAB) ? mLinks.findProblem(file.path) : std::string();
            if (readFile(file.path) != file.after || !problem.empty())
            {
                return Undone::failure(!problem.empty() ? problem : file.path + " was changed since, so that can't be undone here");
            }
        }
        mSteps.pop_back();
        for (std::size_t i = step.files.size(); i > 0; i--)
        {
            const FileChange& file = step.files[i - 1];
            if (!writeFile(file.path, file.before))
            {
                return Undone::failure("couldn't write to " + file.path);
            }
        }
        readAll();
        CORE_ASSERT(!step.name.empty());
        return step.name;
    }
}
