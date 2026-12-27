#include <algorithm>
#include <utility>

#include <imgui.h>

#include <core/Assert.h>

#include "editor/Address.h"
#include "editor/Editor.h"

// Commands for scenes and what's in them. While the game plays, those for objects are about the ones in the game.
namespace editor
{
    namespace
    {
        using Outcome = core::Result<core::Data>;
        using objects::GameObject;

        const Argument OBJECT = { "object", "its name, a path such as Barn/Lamp, or an id such as #3f09a1c4be27; what's chosen unless given", false };

        Outcome say(const Edits::Outcome& outcome, core::Data answer = {})
        {
            return outcome.isOk() ? Outcome(std::move(answer)) : Outcome::failure(outcome.getError());
        }

        // Of the types named, separated by commas
        std::vector<std::string> splitTypes(const std::string& text)
        {
            std::vector<std::string> types;
            std::string type;
            for (const char letter : text + ",")
            {
                if (letter != ',' && letter != ' ')
                {
                    type += letter;
                }
                else if (!type.empty())
                {
                    types.push_back(std::exchange(type, std::string()));
                }
            }
            CORE_ASSERT(type.empty());
            CORE_ASSERT(types.size() <= text.size());
            return types;
        }
    }

    core::Result<core::Data> Editor::withNamed(const core::Data& given, const std::function<Edits::Outcome(Edits&, const Edits::Ids&)>& act)
    {
        const core::Result<Edits::Ids> ids = findNamed(given.get("object").getText());
        if (!ids.isOk())
        {
            return Outcome::failure(ids.getError());
        }
        CORE_ASSERT(!ids.getValue().empty());
        const Outcome outcome = say(act(getEditsWith(ids.getValue().front()), ids.getValue()));
        return outcome.isOk() ? Outcome(nameObjects(ids.getValue())) : outcome;
    }

    void Editor::addSceneCommands()
    {
        const auto open = [this](const core::Data& given) -> Outcome
        {
            const std::string path = OpenScene::findPath(given.get("name").getText());
            if (mGlobal.isOpen() && path == mGlobal.getPath())
            {
                return Outcome::failure(path + " is the Global scene, which is open already, above the others in the Hierarchy");
            }
            const Edits::Outcome opened = path.empty() ? Edits::Outcome::failure("a scene can't be called that") : mScene.open(path);
            return say(opened, path);
        };
        const auto make = [this](const core::Data& given) -> Outcome
        {
            const bool isPainted = given.get("tiles").getFlag();
            const Edits::Outcome made = mScene.make(OpenScene::findPath(given.get("name").getText()), isPainted ? OpenScene::Start::BARE : given.get("flat").getFlag() ? OpenScene::Start::FLAT : OpenScene::Start::USUAL);
            return made.isOk() && isPainted ? startLevel() : say(made, mScene.getPath());
        };
        const auto save = [this](const core::Data&) -> Outcome
        {
            const Edits::Outcome global = mGlobal.isSaved() ? Edits::Outcome(true) : mGlobal.save();
            const Edits::Outcome scene = mScene.isOpen() ? mScene.save() : Edits::Outcome(true);
            return say(scene.isOk() ? global : scene, mScene.isOpen() ? mScene.getPath() : mGlobal.getPath());
        };
        const auto list = [this](const core::Data&) -> Outcome
        {
            core::Data scenes = core::Data::makeList();
            for (const std::string& path : listScenes())
            {
                scenes.add(path);
            }
            return scenes;
        };
        const auto hasProject = [this]() { return mpProject != nullptr; };
        const auto hasScene = [this]() { return mScene.isOpen() || mGlobal.isOpen(); };
        const Argument name = { "name", "the file's, in the project's assets folder, such as yard" };
        const Argument discard = { "discard", "whether to give up changes that aren't saved", false, Argument::Kind::FLAG };
        mCommands.add({ .name = "scene new", .help = "Makes a scene with a camera, a sun, a sky and some ground, or a flat one with a floor", .run = make, .arguments = { name, { "flat", "whether it's for a 2D game", false, Argument::Kind::FLAG }, { "tiles", "the same, with ground that's painted with tiles", false, Argument::Kind::FLAG }, discard }, .canRun = hasProject, .losesChanges = true });
        mCommands.add({ .name = "scene open", .help = "Opens one of the project's scenes to work on, or a prefab such as post.prefab", .run = open, .arguments = { name, discard }, .canRun = hasProject, .losesChanges = true });
        mCommands.add({ .name = "scene save",
                        .help = "Saves the open scene, and the Global one if it has changed",
                        .run = save,
                        .menu = "File/Save Scene",
                        .startsSection = true,
                        .shortcut = ImGuiMod_Ctrl | ImGuiKey_S,
                        .canRun = hasScene,
                        .worksWhileTyping = true });
        mCommands.add({ .name = "scene list", .help = "Lists the project's scenes", .run = list });
        CORE_ASSERT(mCommands.find("scene save") != nullptr);
    }

    void Editor::addObjectCommands()
    {
        const auto list = [this](const core::Data&) -> Outcome
        {
            const std::vector<Edits*> all = listEdits();
            std::vector<GameObject*> every;
            for (const Edits* pEdits : all)
            {
                const std::vector<GameObject*> its = pEdits->getWorld()->list();
                every.insert(every.end(), its.begin(), its.end());
            }
            core::Data objects = core::Data::makeList();
            for (const GameObject* pObject : every)
            {
                core::Data data = nameObject(*pObject);
                std::string components;
                for (const std::unique_ptr<objects::Component>& pComponent : pObject->getComponents())
                {
                    components.append(components.empty() ? "" : ", ").append(pComponent->getType());
                }
                data.set("components", components);
                objects.add(std::move(data));
            }
            return !all.empty() ? Outcome(objects) : Outcome::failure(mPlayer.isPlaying() ? "the game's scene isn't made of objects" : "there's no scene open");
        };
        const auto get = [this](const core::Data& given) -> Outcome { return describeObject(given); };
        const auto set = [this](const core::Data& given) -> Outcome { return setValue(given); };
        const auto add = [this](const core::Data& given) -> Outcome
        {
            const core::Result<Spot> found = findSpot(given.get("parent").getText());
            const std::vector<std::string> types = splitTypes(given.get("components").getText());
            const auto isUnknown = [](const std::string& type) { return objects::findComponentType(type) == nullptr; };
            const auto unknown = std::find_if(types.begin(), types.end(), isUnknown);
            if (!found.isOk() || unknown != types.end())
            {
                return Outcome::failure(found.isOk() ? "there's no component called " + *unknown + "; \"component list\" lists them" : found.getError());
            }
            const core::Result<Edits*> edits = openEdits(found.getValue().isGlobal);
            if (!edits.isOk())
            {
                return Outcome::failure(edits.getError());
            }
            const GameObject* pAdded = edits.getValue()->add({ .name = given.get("name").getText("Object"), .parent = found.getValue().parent, .components = types });
            return pAdded != nullptr ? Outcome(nameObject(*pAdded)) : Outcome::failure("there's no scene open");
        };
        const Argument value = { "value", "such as position, position.x, name or Light.intensity" };
        Argument object = OBJECT;
        mCommands.add({ .name = "object list", .help = "Lists every object in the scene, or in the game while it plays", .run = list });
        object.isNeeded = true;
        mCommands.add({ .name = "object get", .help = "Says all about an object, or gives one of its values", .run = get, .arguments = { object, { value.name, value.help, false } } });
        mCommands.add({ .name = "object set", .help = "Changes one of an object's values, or one of its components'", .run = set, .arguments = { object, value, { "to", "such as 4, yes, 0,1.5,3, #ffd9a0 or another object" } } });
        mCommands.add({ .name = "object add",
                        .help = "Adds an object and chooses it",
                        .run = add,
                        .arguments = { { "name", "what to call it" }, { "components", "what to make it of, such as Shape,Body", false }, { "parent", "the object to put it inside, or Global for being there in every scene", false } } });
        CORE_ASSERT(mCommands.find("object set") != nullptr);
    }

    core::Result<core::Data> Editor::describeObject(const core::Data& given)
    {
        const core::Result<Edits::Ids> ids = findNamed(given.get("object").getText());
        GameObject* pObject = ids.isOk() ? getEditsWith(ids.getValue().front()).find(ids.getValue().front()) : nullptr;
        if (pObject == nullptr)
        {
            return Outcome::failure(ids.getError());
        }
        const std::string value = given.get("value").getText();
        if (value.empty())
        {
            core::Data data = objects::World::describe(*pObject);
            data.set("path", namePath(*pObject));
            return data;
        }
        if (const objects::Component* pComponent = findComponent(*pObject, value)) // All of one
        {
            core::Data data = core::Data::makeGroup();
            const objects::Properties values = listValues(*pObject->getWorld().find(pComponent->getId()));
            for (const objects::Property& property : values.getAll())
            {
                data.set(property.name, property.read());
            }
            return data;
        }
        const core::Result<Address> address = readAddress(*pObject, value);
        const core::Result<Place> place = address.isOk() ? findPlace(*pObject, address.getValue()) : core::Result<Place>::failure(address.getError());
        if (!place.isOk())
        {
            return Outcome::failure(place.getError());
        }
        const core::Data now = place.getValue().property.read();
        CORE_ASSERT(place.getValue().axis < 3);
        return place.getValue().axis >= 0 ? now.at((std::size_t)place.getValue().axis) : now;
    }

    core::Result<core::Data> Editor::setValue(const core::Data& given)
    {
        const core::Result<Edits::Ids> ids = findNamed(given.get("object").getText());
        GameObject* pObject = ids.isOk() ? getEditsWith(ids.getValue().front()).find(ids.getValue().front()) : nullptr;
        if (pObject == nullptr)
        {
            return Outcome::failure(ids.getError());
        }
        const std::string value = given.get("value").getText();
        const core::Result<Address> address = readAddress(*pObject, value);
        const core::Result<Place> place = address.isOk() ? findPlace(*pObject, address.getValue()) : core::Result<Place>::failure(address.getError());
        if (!place.isOk())
        {
            return Outcome::failure(place.getError());
        }
        objects::Property property = place.getValue().property;
        CORE_ASSERT(property.read != nullptr);
        if (place.getValue().axis >= 0)
        {
            property.kind = objects::Property::Kind::NUMBER;
        }
        const Outcome typed = objects::readTyped(property, given.get("to").getText(), pObject->getWorld());
        if (!typed.isOk())
        {
            const Edits& level = getEdits();
            const bool isInScene = property.kind == objects::Property::Kind::REFERENCE && level.getWorld() != nullptr && level.getWorld() != &pObject->getWorld() && !level.getWorld()->findAll(given.get("to").getText()).empty();
            return Outcome::failure(isInScene ? given.get("to").getText() + " is in a scene, and something Global can't point at what comes and goes" : value + " " + typed.getError());
        }
        const Edits::Outcome outcome = getEditsWith(ids.getValue().front()).set(ids.getValue(), value, typed.getValue());
        CORE_ASSERT(outcome.isOk() || !outcome.getError().empty());
        core::Data now = given;
        now.set("object", "#" + objects::writeId(ids.getValue().front())); // As its name may be what was changed
        return outcome.isOk() ? describeObject(now) : say(outcome);
    }

    void Editor::addChosenCommands()
    {
        const auto remove = [this](const core::Data& given) -> Outcome
        {
            const Outcome outcome = withNamed(given, [](Edits& edits, const Edits::Ids& ids) { return edits.remove(ids); });
            return outcome.isOk() ? Outcome(core::Data()) : outcome;
        };
        const auto copy = [this](const core::Data& given) -> Outcome
        {
            const Outcome outcome = withNamed(given, [](Edits& edits, const Edits::Ids& ids) { return edits.copy(ids); });
            return outcome.isOk() ? Outcome(nameObjects(getChosenEdits().getChosen())) : outcome;
        };
        const auto move = [this](const core::Data& given) -> Outcome
        {
            const core::Result<Spot> found = findSpot(given.get("parent").getText());
            const std::int64_t place = given.get("place").getWhole(-1);
            const std::size_t to = place < 0 ? objects::World::AT_END : (std::size_t)place;
            const auto act = [this, &found, to](Edits&, const Edits::Ids& ids) { return moveObjects(ids, found.getValue().isGlobal, found.getValue().parent, to); };
            return found.isOk() ? withNamed(given, act) : Outcome::failure(found.getError());
        };
        const auto select = [this](const core::Data& given) -> Outcome
        {
            const bool isNone = given.get("object").getText().empty();
            const core::Result<Edits::Ids> found = isNone ? core::Result<Edits::Ids>(Edits::Ids()) : findNamed(given.get("object").getText());
            if (!found.isOk())
            {
                return Outcome::failure(found.getError());
            }
            Edits::Ids ids = given.get("also").getFlag() ? getChosenEdits().getChosen() : Edits::Ids();
            ids.insert(ids.end(), found.getValue().begin(), found.getValue().end());
            choose(ids);
            return nameObjects(getChosenEdits().getChosen());
        };
        Argument needed = OBJECT;
        needed.isNeeded = true;
        mCommands.add({ .name = "object copy", .help = "Copies an object with everything inside it, and chooses the copy", .run = copy, .arguments = { OBJECT }, .menu = "Edit/Duplicate", .startsSection = true, .shortcut = ImGuiMod_Ctrl | ImGuiKey_D });
        mCommands.add({ .name = "object delete", .help = "Deletes an object with everything inside it", .run = remove, .arguments = { OBJECT }, .menu = "Edit/Delete", .shortcut = ImGuiKey_Delete });
        mCommands.add({ .name = "object move", .help = "Puts an object inside another, or outside them all, leaving it where it is. With Global as the parent it's there in every scene.", .run = move, .arguments = { needed, { "parent", "the object to put it inside, Global, or none for outside all others in the scene", false }, { "place", "which of those beside it to be, from 0; the last unless given", false, Argument::Kind::WHOLE } } });
        mCommands.add({ .name = "object select", .help = "Chooses an object, as clicking it does, or nothing", .run = select, .arguments = { { OBJECT.name, "its name, path or id, or none to choose nothing", false }, { "also", "whether to keep those that are chosen already", false, Argument::Kind::FLAG } } });
        CORE_ASSERT(mCommands.find("object select") != nullptr);
    }

    void Editor::addComponentCommands()
    {
        const auto add = [this](const core::Data& given) -> Outcome { return withNamed(given, [&given](Edits& edits, const Edits::Ids& ids) { return edits.addComponent(ids, given.get("component").getText()); }); };
        const auto remove = [this](const core::Data& given) -> Outcome { return withNamed(given, [&given](Edits& edits, const Edits::Ids& ids) { return edits.removeComponent(ids, given.get("component").getText()); }); };
        const auto list = [](const core::Data&) -> Outcome
        {
            core::Data types = core::Data::makeList();
            for (const objects::ComponentType& type : objects::getComponentTypes())
            {
                types.add(type.name);
            }
            return types;
        };
        Argument object = OBJECT;
        object.isNeeded = true;
        mCommands.add({ .name = "component add", .help = "Adds a component to an object", .run = add, .arguments = { object, { "component", "such as Light" } } });
        mCommands.add({ .name = "component remove", .help = "Takes a component away from an object", .run = remove, .arguments = { object, { "component", "such as Light, or Light:2 for its second" } } });
        mCommands.add({ .name = "component list", .help = "Lists the components there are, with the game's own", .run = list });
        CORE_ASSERT(mCommands.find("component list") != nullptr);
    }

    void Editor::addEditCommands()
    {
        const auto undo = [this](const core::Data&) -> Outcome
        {
            return goBack(true);
        };
        const auto redo = [this](const core::Data&) -> Outcome
        {
            return goBack(false);
        };
        const auto canUndo = [this]()
        {
            const std::vector<Edits*> all = listEdits();
            return std::any_of(all.begin(), all.end(), [](const Edits* pEdits) { return pEdits->getHistory().getUndo() != nullptr; });
        };
        const auto canRedo = [this]()
        {
            const std::vector<Edits*> all = listEdits();
            return std::any_of(all.begin(), all.end(), [](const Edits* pEdits) { return pEdits->getHistory().getRedo() != nullptr; });
        };
        mCommands.add({ .name = "edit undo", .help = "Takes back the last change to the scene", .run = undo, .menu = "Edit/Undo", .shortcut = ImGuiMod_Ctrl | ImGuiKey_Z, .canRun = canUndo });
        mCommands.add({ .name = "edit redo", .help = "Makes the change again that was last taken back", .run = redo, .menu = "Edit/Redo", .shortcut = ImGuiMod_Ctrl | ImGuiKey_Y, .canRun = canRedo });
        CORE_ASSERT(mCommands.find("edit undo") != nullptr);
        CORE_ASSERT(mCommands.find("edit redo") != nullptr);
    }
}
