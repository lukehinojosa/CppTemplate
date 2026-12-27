#include <algorithm>
#include <iterator>
#include <optional>
#include <utility>

#include <core/Assert.h>
#include <engine/Tools.h>

#include "EffectWindow.h"
#include "StarterEffects.h"
#include "editor/Editor.h"

// Commands for effects: their files, layers and settings
namespace editor
{
    using Outcome = core::Result<core::Data>;
    using engine::EffectDesign;

    namespace
    {
        const Argument IN = { "in", "the effect's file, or the one in front unless given", false };
        const Argument LAYER = { "layer", "its name or its number from 1, or light, or the chosen one unless given", false };
        constexpr const char* NEW_FOLDER = "assets/effects/";

        template<typename T> core::Data describe(const T& settings, std::span<const engine::EffectValue<T>> values)
        {
            core::Data shown = core::Data::makeGroup();
            std::for_each(values.begin(), values.end(), [&settings, &shown](const engine::EffectValue<T>& value) { shown.set(value.pName, engine::readValue(settings, value)); });
            CORE_ASSERT(shown.getCount() == values.size());
            return shown;
        }

        template<typename T> core::Data explain(std::span<const engine::EffectValue<T>> values)
        {
            core::Data shown = core::Data::makeGroup();
            std::for_each(values.begin(), values.end(), [&shown](const engine::EffectValue<T>& value) { shown.set(value.pName, std::string(value.pHelp)); });
            CORE_ASSERT(shown.getCount() == values.size());
            return shown;
        }
    }

    core::Result<EffectFiles::Open*> Editor::findEffect(const core::Data& given)
    {
        using Found = core::Result<EffectFiles::Open*>;
        const std::string path = ProjectFiles::tidy(given.get("in").getText());
        CORE_ASSERT(mpProject != nullptr);
        if (!path.empty())
        {
            return mEffects.open(path);
        }
        return mEffects.getShown() != nullptr ? Found(mEffects.getShown()) : Found::failure("no effect is open; \"effect open\" opens one, and \"effect new\" makes one");
    }

    core::Data Editor::describeEffect(const EffectFiles::Open& effect) const
    {
        const EffectDesign& design = effect.draft.getDesign();
        core::Data shown = core::Data::makeGroup();
        shown.set("path", effect.path);
        shown.set("saved", effect.draft.isSaved());
        shown.set("front", mEffects.getShown() == &effect);
        shown.set("goesOn", design.isLasting());
        shown.set("seconds", (double)design.getSeconds());
        shown.set("chosen", effect.draft.getName(effect.draft.getChosen()));
        core::Data layers = core::Data::makeList();
        for (std::size_t i = 0; i < design.layers.size(); i++)
        {
            layers.add(effect.draft.getName((int)i));
        }
        shown.set("layers", std::move(layers));
        shown.set("light", design.light.strength > 0.0f);
        CORE_ASSERT(shown.isGroup());
        return shown;
    }

    Outcome Editor::openEffect(const std::string& path)
    {
        const core::Result<EffectFiles::Open*> opened = mEffects.open(path);
        if (!opened.isOk())
        {
            return Outcome::failure(opened.getError());
        }
        Window* pWindow = find(EffectWindow::TITLE);
        CORE_ASSERT(pWindow != nullptr);
        pWindow != nullptr ? show(*pWindow) : void();
        return describeEffect(*opened.getValue());
    }

    void Editor::startEffect(const std::string& name, const std::string& thing)
    {
        EffectWindow* pWindow = static_cast<EffectWindow*>(find(EffectWindow::TITLE));
        CORE_ASSERT(mpProject != nullptr);
        if (CORE_ASSERT(pWindow != nullptr))
        {
            pWindow->startNew(name, thing);
            show(*pWindow);
        }
    }

    Outcome Editor::makeEffect(const core::Data& given)
    {
        const std::string name = given.get("name").getText();
        const std::string from = given.get("from").getText();
        const std::string thing = given.get("for").getText();
        const std::string path = ProjectFiles::tidy((name.starts_with("assets/") ? "" : NEW_FOLDER) + name + (EffectDesign::isOne(name) ? "" : std::string(EffectDesign::ENDING)));
        const StarterEffect* pStarter = findStarterEffect(from);
        const bool isCopied = EffectDesign::isOne(from);
        const std::vector<std::string>& usual = engine::listUsualEffects();
        const bool isUsual = pStarter == nullptr && std::find(usual.begin(), usual.end(), from) != usual.end();
        if (name.empty() || (!from.empty() && pStarter == nullptr && !isCopied && !isUsual))
        {
            return Outcome::failure(name.empty() ? "it needs a name, such as campfire" : "there's no ready-made effect called " + from + "; \"effect starters\" lists them");
        }
        EffectDesign design;
        design.layers = { readStarter(listStarterLayers().front()) };
        if (isCopied)
        {
            const core::Result<EffectDesign> read = EffectDesign::load(mFiles.getFolder() + "/" + ProjectFiles::tidy(from));
            if (!read.isOk())
            {
                return Outcome::failure("couldn't read " + from + ": " + read.getError());
            }
            design = read.getValue();
        }
        design = pStarter != nullptr ? readStarter(*pStarter) : isUsual ? engine::makeUsualEffect(from) : design;
        const core::Result<const Thing*> looked = thing.empty() ? core::Result<const Thing*>(nullptr) : mLibrary.findNamed(thing);
        const core::Result<bool> added = looked.isOk() ? mEffects.add(path, design) : core::Result<bool>::failure(looked.getError());
        if (!added.isOk())
        {
            return Outcome::failure(added.getError());
        }
        if (!thing.empty())
        {
            core::Data next = core::Data::makeGroup();
            next.set("name", thing);
            next.set("part", "effects");
            next.set("what", path);
            use("thing add", next);
        }
        CORE_ASSERT(mFiles.find(path) != nullptr);
        return openEffect(path);
    }

    Outcome Editor::saveEffects(const core::Data& given)
    {
        std::vector<EffectFiles::Open*> wanted;
        if (given.get("all").getFlag())
        {
            const std::vector<std::string> unsaved = mEffects.listUnsaved();
            std::transform(unsaved.begin(), unsaved.end(), std::back_inserter(wanted), [this](const std::string& path) { return mEffects.find(path); });
        }
        else
        {
            const core::Result<EffectFiles::Open*> found = findEffect(given);
            if (!found.isOk())
            {
                return Outcome::failure(found.getError());
            }
            wanted.push_back(found.getValue());
        }
        core::Data paths = core::Data::makeList();
        for (EffectFiles::Open* pEffect : wanted)
        {
            const core::Result<bool> saved = mEffects.save(*pEffect);
            if (!saved.isOk())
            {
                return Outcome::failure(saved.getError());
            }
            paths.add(pEffect->path);
        }
        CORE_ASSERT(paths.getCount() == wanted.size());
        return paths;
    }

    Outcome Editor::changeEffect(const core::Data& given, const EffectChange& change)
    {
        const core::Result<EffectFiles::Open*> found = findEffect(given);
        if (!found.isOk())
        {
            return Outcome::failure(found.getError());
        }
        EffectDraft& draft = found.getValue()->draft;
        const std::string name = given.get("layer").getText();
        const core::Result<int> layer = name.empty() ? core::Result<int>(draft.getChosen()) : draft.find(name);
        if (!layer.isOk())
        {
            return Outcome::failure(layer.getError());
        }
        const EffectDraft::Done done = change(draft, layer.getValue(), given);
        CORE_ASSERT(done.isOk() || !done.getError().empty());
        return done.isOk() ? Outcome(describeEffect(*found.getValue())) : Outcome::failure(done.getError());
    }

    Outcome Editor::showEffect(const core::Data& given)
    {
        const core::Result<EffectFiles::Open*> found = findEffect(given);
        if (!found.isOk())
        {
            return Outcome::failure(found.getError());
        }
        const EffectDraft& draft = found.getValue()->draft;
        const std::string name = given.get("layer").getText();
        const core::Result<int> layer = name.empty() ? core::Result<int>(draft.getChosen()) : draft.find(name);
        if (!layer.isOk())
        {
            return Outcome::failure(layer.getError());
        }
        const EffectDesign& design = draft.getDesign();
        if (!name.empty())
        {
            return layer.getValue() == EffectDraft::LIGHT ? describe(design.light, engine::listLightValues()) : describe(design.layers[(std::size_t)layer.getValue()], engine::listParticleValues());
        }
        core::Data shown = describeEffect(*found.getValue());
        shown.set("design", design.write());
        CORE_ASSERT(shown.isGroup());
        return shown;
    }

    void Editor::addEffectCommands()
    {
        const auto hasProject = [this]() { return mpProject != nullptr; };
        const auto hasEffect = [this]() { return mEffects.getShown() != nullptr; };
        const auto start = [this](const core::Data& given) -> Outcome
        {
            startEffect(given.get("name").getText(), given.get("for").getText());
            return core::Data();
        };
        const auto list = [this](const core::Data&) -> Outcome
        {
            core::Data all = core::Data::makeList();
            std::for_each(mEffects.getAll().begin(), mEffects.getAll().end(), [this, &all](const std::unique_ptr<EffectFiles::Open>& pEffect) { all.add(describeEffect(*pEffect)); });
            return all;
        };
        const auto close = [this](const core::Data& given) -> Outcome
        {
            const core::Result<EffectFiles::Open*> found = findEffect(given);
            if (!found.isOk() || (!found.getValue()->draft.isSaved() && !given.get("discard").getFlag()))
            {
                return Outcome::failure(found.isOk() ? found.getValue()->path + " has changes that aren't saved. Save them with \"effect save\", or give them up with --discard" : found.getError());
            }
            const std::string path = found.getValue()->path;
            mEffects.close(path);
            return core::Data(path);
        };
        const auto starters = [](const core::Data&) -> Outcome
        {
            core::Data all = core::Data::makeGroup();
            std::for_each(listStarterEffects().begin(), listStarterEffects().end(), [&all](const StarterEffect& starter) { all.set(std::string(starter.name), std::string(starter.pHelp)); });
            return all;
        };
        const auto explainAll = [](const core::Data&) -> Outcome
        {
            core::Data all = core::Data::makeGroup();
            all.set("layer", explain(engine::listParticleValues()));
            all.set("light", explain(engine::listLightValues()));
            return all;
        };
        mCommands.add({ .name = "effect values", .help = "Lists what a layer and a light have, for \"effect set\"", .run = explainAll });
        mCommands.add({ .name = "effect new",
                        .help = "Makes an effect in the project and opens it in the Effect Editor",
                        .run = [this](const core::Data& given) { return makeEffect(given); },
                        .arguments = { { "name", "such as campfire, which is put in " + std::string(NEW_FOLDER) + ", or a whole path" }, { "from", "a ready-made one to begin with, as \"effect starters\" lists them, or the file of another, or one that's always there such as dust", false }, { "for", "something in the Library that it's added to", false } },
                        .canRun = hasProject });
        mCommands.add({ .name = "effect start", .help = "Shows ready-made effects to begin a new one with, in the Effect Editor", .run = start, .arguments = { { "name", "to begin with", false }, { "for", "something in the Library that it's added to", false } }, .menu = "File/New Effect...", .canRun = hasProject });
        mCommands.add({ .name = "effect starters", .help = "Lists the ready-made effects that a new one can begin with", .run = starters });
        mCommands.add({ .name = "effect open", .help = "Opens an .effect file in the Effect Editor", .run = [this](const core::Data& given) { return openEffect(ProjectFiles::tidy(given.get("path").getText())); }, .arguments = { { "path", "the file's, such as assets/effects/campfire.effect" } }, .canRun = hasProject });
        mCommands.add({ .name = "effect list", .help = "Lists the effects that are open, with their layers", .run = list, .canRun = hasProject });
        mCommands.add({ .name = "effect close", .help = "Closes an effect", .run = close, .arguments = { IN, { "discard", "whether to give up changes that aren't saved", false, Argument::Kind::FLAG } }, .canRun = hasEffect });
        mCommands.add({ .name = "effect save", .help = "Saves an effect, which the game has at once, even while it's played", .run = [this](const core::Data& given) { return saveEffects(given); }, .arguments = { IN, { "all", "whether to save all that are open", false, Argument::Kind::FLAG } }, .canRun = hasProject });
        mCommands.add({ .name = "effect show", .help = "Shows what an effect is made of, or every setting of one of its layers", .run = [this](const core::Data& given) { return showEffect(given); }, .arguments = { { "layer", "its name or its number from 1, or light, for all of its settings", false }, IN }, .canRun = hasProject });
        addEffectEdits();
        CORE_ASSERT(mCommands.find("effect new") != nullptr);
        CORE_ASSERT(mCommands.find("effect set") != nullptr);
    }

    void Editor::addEffectEdits()
    {
        const auto hasProject = [this]() { return mpProject != nullptr; };
        const auto change = [this, hasProject](const char* pName, const char* pHelp, std::vector<Argument> arguments, const EffectChange& act)
        {
            CORE_ASSERT(pName != nullptr && act != nullptr);
            arguments.push_back(IN);
            mCommands.add({ .name = pName, .help = pHelp, .run = [this, act](const core::Data& given) { return changeEffect(given, act); }, .arguments = std::move(arguments), .canRun = hasProject });
        };
        const auto set = [](EffectDraft& draft, int layer, const core::Data& given) { return draft.set(layer, given.get("what").getText(), given.get("value")); };
        const auto choose = [](EffectDraft& draft, int layer, const core::Data&) { return draft.choose(layer) ? EffectDraft::Done(true) : EffectDraft::Done::failure("it has no such layer"); };
        const auto add = [](EffectDraft& draft, int, const core::Data& given)
        {
            const std::string kind = given.get("kind").getText();
            const std::span<const StarterLayer> all = listStarterLayers();
            const auto it = std::find_if(all.begin(), all.end(), [&kind](const StarterLayer& each) { return each.name == kind; });
            std::string names;
            std::for_each(all.begin(), all.end(), [&names](const StarterLayer& each) { names += (names.empty() ? "" : ", ") + std::string(each.name); });
            return it != all.end() ? draft.addLayer(readStarter(*it)) : EffectDraft::Done::failure("a layer is one of " + names);
        };
        const auto remove = [](EffectDraft& draft, int layer, const core::Data&)
        {
            draft.removeLayer(layer);
            return EffectDraft::Done(true);
        };
        const auto resize = [](EffectDraft& draft, int, const core::Data& given)
        {
            const EffectDraft::Whole whole = { (float)given.get("size").getNumber(1.0), (float)given.get("speed").getNumber(1.0), (float)given.get("many").getNumber(1.0), (float)given.get("hue").getNumber() };
            if (whole.size <= 0.0f || whole.speed <= 0.0f || whole.many <= 0.0f)
            {
                return EffectDraft::Done::failure("those have to be more than 0");
            }
            draft.change(EffectDraft::resize(draft.getDesign(), whole), "All of It");
            return EffectDraft::Done(true);
        };
        const auto fill = [](EffectDraft& draft, int, const core::Data& given)
        {
            EffectDesign next = draft.getDesign();
            next.startsFull = given.get("on").getFlag(true);
            draft.change(std::move(next), "There From the Start");
            return EffectDraft::Done(true);
        };
        const auto undo = [](EffectDraft& draft, int, const core::Data&) { return draft.undo() ? EffectDraft::Done(true) : EffectDraft::Done::failure("there's nothing to undo"); };
        const auto redo = [](EffectDraft& draft, int, const core::Data&) { return draft.redo() ? EffectDraft::Done(true) : EffectDraft::Done::failure("there's nothing to do again"); };
        change("effect set", "Changes a setting of a layer, or of the light", { { "what", "the setting's name; \"effect values\" lists them" }, { "value", "such as 2, \"0.5 1\", ring or \"#ffbe50 #be1905\"" }, LAYER }, set);
        change("effect choose", "Chooses the layer that's worked on", { { "layer", "its name or its number from 1, or light" } }, choose);
        change("effect add", "Adds a layer", { { "kind", "such as glow, flames, smoke, sparks, dust, ring, stars or leaves" } }, add);
        change("effect copy", "Adds another layer like one", { LAYER }, [](EffectDraft& draft, int layer, const core::Data&) { return draft.copyLayer(layer); });
        change("effect remove", "Takes a layer out, or the light", { LAYER }, remove);
        change("effect resize", "Changes every layer together, each to so many times what it is", { { "size", "of all of it", false, Argument::Kind::NUMBER }, { "speed", "how quickly it all happens", false, Argument::Kind::NUMBER }, { "many", "how many there are", false, Argument::Kind::NUMBER }, { "hue", "degrees to turn every colour by", false, Argument::Kind::NUMBER } }, resize);
        change("effect fill", "Has one that goes on be there from the start, as if it had been going for a while", { { "on", "true or false", false, Argument::Kind::FLAG } }, fill);
        change("effect undo", "Undoes the last change to an effect", {}, undo);
        change("effect redo", "Does again what was undone", {}, redo);
        CORE_ASSERT(mCommands.find("effect undo") != nullptr);
    }
}
